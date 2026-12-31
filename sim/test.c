#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "sim.c"
static uint32_t T0 = 100; static int fails; static double pk;
static void run(int ms) { static double acc; acc += ms * 44.1; while (acc >= 256) { float *f = render(4096); for (int i = 0; i < 512; i++) { if (!(fabsf(f[i]) <= 1)) { fails++; puts("audio fuori scala"); } if (fabsf(f[i]) > pk) pk = fabsf(f[i]); } acc -= 256; T0 += 6; frame(T0); } }
static void shot(const char *n) { char p[99]; snprintf(p, 99, "out/%s.ppm", n); FILE *f = fopen(p, "wb"); uint8_t *r = frame(T0); fprintf(f, "P6 240 240 255\n"); for (int i = 0; i < 57600; i++) fwrite(r + 4 * i, 1, 3, f); fclose(f); }
static void tap(int b) { button(b, 1); run(30); button(b, 0); run(30); }
static void tapk(int k, int ms) { key(k, 1); run(ms); key(k, 0); run(30); }
#define OK(c) do { if (!(c)) { fails++; printf("NO: %s (riga %d)\n", #c, __LINE__); } } while (0)
int main(void) {
    boot(); run(60); shot("0_vuoto"); OK(pj.g[G_PRESET] == 0 && !dirty);            /* prima accensione: il preset vuoto */
    tap(B_PLAY); run(1500); OK(sq_play && trig_n[0] == 0); tap(B_PLAY); OK(!sq_play);   /* vuoto: suona il silenzio */
    turn(EN_PRESET, 1); run(60); OK(pj.g[G_PRESET] == 1); shot("1_avvio");          /* GROVE e' il secondo */
    tapk(BK[2], 40); OK(ui.cur == 2); OK(trig_n[2] == 1);                      /* nero: sceglie e suona */
    int v0 = pj.s[2][1].vel; tapk(WK[1], 60); OK(!v0 && pj.s[2][1].vel == 100);  /* bianco: accende */
    tapk(WK[1], 60); OK(pj.s[2][1].vel == 0);                                    /* e spegne */
    key(WK[4], 1); run(30); turn(EN_K1, -5); turn(EN_K3, 2); run(20); shot("4_step"); int v = pj.s[2][4].vel; key(WK[4], 0); run(30);
    OK(pj.s[2][4].vel == v && v == 98 && (pj.s[2][4].pr >> 4) == 2);             /* tenuto + manopola: modifica senza spegnere */
    turn(EN_ALGO, 1); run(30); OK(pj.p[2][P_SOUND] == PRESETS[1].snd[2] + 1);
    { int8_t o = pj.p[2][P_SOUND]; pj.p[2][P_SOUND] = 31; turn(EN_ALGO, 1); run(30); OK((uint8_t)pj.p[2][P_SOUND] == 130 && pj_ok(&pj)); shot("snap_x");
      for (int i = 0; i < 8; i++) { turn(EN_ALGO, 1); run(30); } OK(pj.p[2][P_SOUND] == 32); turn(EN_ALGO, -1); run(30); OK((uint8_t)pj.p[2][P_SOUND] == 137);
      for (int i = 0; i < N_SOUNDS; i++) { turn(EN_ALGO, 1); run(20); } OK((uint8_t)pj.p[2][P_SOUND] == 137);   /* il giro passa da tutti e torna */
      pj.p[2][P_SOUND] = (int8_t)146; run(30); ui.redraw = 0xFFFFu; run(60); shot("long_name"); pj.p[2][P_SOUND] = o; run(30); }
    turn(EN_K2, -10); run(20); OK(pj.p[2][P_DECAY] == 80);
    tap(B_PLAY); run(3000); OK(sq_play); OK(trig_n[0] >= 5); run(1500); shot("2_suona");
    tap(B_FX); shot("5_spazio"); tap(B_LFO); tapk(BK[7], 40); run(200); shot("3_sfondo"); tap(B_GLO); run(1500); shot("6_tempo");
    button(B_SEL, 1); run(20); tapk(BK[0], 40); button(B_SEL, 0); run(20); OK(pj.p[0][P_MUTE] == 1);
    uint32_t n0 = trig_n[0]; run(2000); OK(trig_n[0] == n0);                      /* muto davvero */
    button(B_SAVE, 1); run(20); tapk(WK[5], 40); button(B_SAVE, 0); run(20); OK(set.slot == 5 && !dirty && s_len[OBJ_PJ0 + 5] == sizeof(project_t));
    turn(EN_PRESET, 1); run(20); OK(pj.g[G_PRESET] == 2 && pj.p[0][P_MUTE] == 0);
    button(B_SEL, 1); run(20); tapk(WK[5], 40); button(B_SEL, 0); run(20); OK(pj.p[0][P_MUTE] == 1 && pj.g[G_PRESET] == 1);
    button(B_SEL, 1); run(20); tap(B_HOME); button(B_SEL, 0); run(20); OK(pj.g[G_PRESET] == 2);   /* annulla */
    button(B_SEQ, 1); run(20); tapk(WK[0], 40); OK(pj.g[G_BARS] == 1); tapk(WK[3], 40); button(B_SEQ, 0); run(20); OK(pj.g[G_BARS] == 4);
    turn(EN_SELECT, 1); run(20); OK(pj.g[G_TEMPO] == PRESETS[2].g[0] + 1);
    OK(!pj.g[G_NOISE]); tap(B_ARP); OK(pj.g[G_NOISE] && ui.page == 3); run(400); shot("7_noise"); turn(EN_K1, 1); run(20); turn(EN_PRESET, 1); run(20); OK(pj.g[G_NOISE]);   /* resta acceso cambiando preset */
    { int a = pj.g[G_AMB], l = pj.g[G_AMBLVL]; for (int i = 0; i < 5; i++) { turn(EN_PRESET, 1); run(20); } OK(pj.g[G_AMB] == a && pj.g[G_AMBLVL] == l && pj.g[G_PUMP] == 0);
      for (int i = 0; i < 5; i++) { turn(EN_PRESET, -1); run(20); } }                 /* rumore acceso: tipo e volume non cambiano col preset */
    tap(B_ARP); OK(!pj.g[G_NOISE]); shot("8_noise_off"); turn(EN_K2, 1); run(20); OK(pj.g[G_NOISE]); tap(B_ARP); turn(EN_PRESET, -1); run(20);
    button(B_SEQ, 1); run(20); tapk(WK[3], 40); button(B_SEQ, 0); run(20);
    { double q = 0; int m = 0; tap(B_PLAY); run(4000); for (int b = 0; b < 60; b++) { float *f = render(4096); for (int k = 0; k < 512; k++) if (fabsf(f[k]) > q) q = fabsf(f[k]); m++; } printf("fermo, rumore spento: %.6f\n", q); OK(q < 0.0005 && m); tap(B_PLAY); run(300); }
    OK(pj.s[0][32].vel == pj.s[0][0].vel);
for (int i = 0; i < 64; i++) pj.s[10][i].vel = 0;
    tap(B_REC); run(333); tapk(BK[10], 40); { int found = 0; for (int i = 0; i < 64; i++) found += pj.s[10][i].vel == 104; OK(found == 1); } tap(B_REC); button(B_SEL, 1); run(20); tap(B_REC); button(B_SEL, 0); run(20); for (int i = 0; i < 64; i++) OK(!pj.s[10][i].vel);
    { static float ref[60][512]; int e;           /* ogni effetto: cambia il suono, resta nei limiti, poi lascia pulito */
      for (e = -1; e < NFX; e++) { double df = 0, on = 0; int b;
        app_panic(); render(4096); e_seed = 77; for (int t = 0; t < 11; t++) for (int q = 0; q < NP; q++) if (q == P_HUMAN) pj.p[t][q] = 0; want_play = 1; for (b = 0; b < 30; b++) render(4096);
        if (e >= 0) { button(B_FX, 1); frame(T0 += 6); key(WK[e], 1); frame(T0 += 6); OK(fx_mask == 1u << e); }
        for (b = 0; b < 60; b++) { float *f = render(4096); for (int k = 0; k < 512; k++) { OK(f[k] <= 1 && f[k] >= -1); if (e < 0) ref[b][k] = f[k]; else df += fabs(f[k] - ref[b][k]); on += fabs(f[k]); } }
        if (e >= 0) { key(WK[e], 0); button(B_FX, 0); frame(T0 += 6); OK(!fx_mask); if (df / (60 * 512) < 0.002) { fails++; } printf("%s %.3f/%.3f  ", FXS[e], df / 30720, on / 30720); } }
      puts(""); }
    ui.page = 0; tap(B_FX); OK(ui.page == 2 && !ui.perf); tap(B_FX); OK(ui.perf && ui.page == 5); key(WK[7], 1); run(300); OK(fx_mask == 1u << 7); shot("9_live"); key(WK[7], 0); run(20); OK(!fx_mask);
    button(B_SEL, 1); run(20); tapk(WK[12], 40); button(B_SEL, 0); run(20); OK(fx_mask == 1u << 12); tapk(WK[12], 40); OK(!fx_mask); tap(B_FX); OK(!ui.perf);
    if (!sq_play) tap(B_PLAY);
    tap(B_PLAY); run(50); OK(!sq_play);
    midi(0xFA0F); for (int i = 0; i < 48; i++) { midi(0xF80F); run(20); } OK(sq_ext && sq_step == 7); midi(0xFC0F); run(20); OK(!sq_play);  /* clock esterno: 48 / 6 = 8 step */
    midi(0x7F240000u >> 8 << 8 | 0x99u << 8 | 9u); run(20);
    app_init(); OK(pj.g[G_PRESET] == 1 && pj.p[0][P_MUTE] == 1);   /* riaccensione: ricarica l'ultimo salvataggio */
    ui.follow = 1; ui.page = 0; tap(B_HOME); OK(ui.cine);
    for (int q = 0; q < (int)N_PRESETS; q++) { preset_load(&pj, q, 0); OK(pj_ok(&pj)); }
    { int n = 0; preset_load(&pj, 0, 0); for (int t = 0; t < NT; t++) for (int k = 0; k < NS; k++) n += pj.s[t][k].vel != 0; OK(n == 0 && N_PRESETS == 55); }   /* il preset 0 e' vuoto */
    for (int q = 0; q < 8; q++) { preset_load(&pj, 9 + 4 * q, 0); if (!sq_play) tap(B_PLAY); run(2300 + 400 * q); char n[9] = "c0"; n[1] = '0' + q; shot(n); }
    turn(EN_K3, -6); run(60); shot("d_caption"); { int m0 = pj.p[ui.cur][P_TONE]; OK(m0 == TRACK_DEF[ui.cur][P_TONE] - 12); }
    tap(B_HOME); OK(!ui.cine); run(200); for (int q = 0; q < 8; q++) { preset_load(&pj, 10 + 4 * q, 0); ui.redraw = 31; ui.cur = q + 2; run(900); char n[9] = "e0"; n[1] = '0' + q; shot(n); } tap(B_PLAY);
    srand(7); tap(B_PLAY); for (int i = 0; i < 6000; i++) { int r = rand(); if (r % 3 == 0) key(r / 3 % 27, r / 99 & 1); else if (r % 3 == 1) button(r / 3 % NB, r / 99 & 1); else turn(r / 3 % NE, r / 99 % 9 - 4); run(8); } OK(pj_ok(&pj));
    printf("progetto %zu B, picco %.2f, errori %d\n", sizeof(project_t), pk, fails); return fails != 0;
}
