#ifndef TEMPEST_COL_H
#define TEMPEST_COL_H

#define NB_LANES_TP 12
float tpOuterX[NB_LANES_TP];
float tpOuterY[NB_LANES_TP];
float tpInnerX[NB_LANES_TP];
float tpInnerY[NB_LANES_TP];

int tpPlayerLane = 0;
int tpNiveau = 1;
bool tpSuperzapperDispo = true;
unsigned long tpFlashZapperMs = 0;
unsigned long tpFinInvincMs = 0;
unsigned long tpLastTirMs = 0;
bool tpPrevG = false;
bool tpPrevD = false;
bool tpZapperDejaFait = false;
unsigned long tpDebutPartieMs = 0;

// Onde de choc du Superzapper
bool tpOndeZapActif = false;
float tpOndeZapZ = 0.0f;

bool tpEnWarp = false;
float tpWarpZ = 0.0f;

#define MAX_TIRS_TP 14
struct TirTp {
  int lane;
  float z;
  bool actif;
};
TirTp tpTirs[MAX_TIRS_TP];

#define MAX_ENN_TP 12
struct EnnemiTp {
  int lane;
  float z;
  float vitesse;
  int type;
  bool surRebord;
  int dirRebord;
  unsigned long nextFlipMs;
  bool actif;
};
EnnemiTp tpEnn[MAX_ENN_TP];

float tpSpikeHeight[NB_LANES_TP];

int tpEnnemisRestantsASpawner = 0;
unsigned long tpNextSpawnMs = 0;

EntreeScore topTempest[MAX_TOP_SCORES];

void construireTubeTempest(int niveau) {
  int forme = (niveau - 1) % 5;
  float cx = GAME_W / 2.0f;
  float cy = TOP_BAR_H + 114.0f;

  for (int i = 0; i < NB_LANES_TP; i++) {
    float ang = (i * 2.0f * M_PI) / NB_LANES_TP - (M_PI / 2.0f);
    float rx = 58.0f;
    float ry = 76.0f;

    if (forme == 0) {
      rx = 58.0f;
      ry = 76.0f;
    } else if (forme == 1) {
      float c = abs(cos(ang));
      float s = abs(sin(ang));
      float m = max(c, s);
      if (m < 0.1f) m = 0.1f;
      rx = 54.0f / m;
      ry = 68.0f / m;
      if (rx > 62.0f) rx = 62.0f;
      if (ry > 82.0f) ry = 82.0f;
    } else if (forme == 2) {
      float mod = (i % 2 == 0) ? 1.06f : 0.68f;
      rx = 58.0f * mod;
      ry = 76.0f * mod;
    } else if (forme == 3) {
      float mod = 0.78f + 0.28f * cos(4.0f * ang);
      rx = 58.0f * mod;
      ry = 76.0f * mod;
    } else {
      float mod = 0.76f + 0.30f * cos(3.0f * ang);
      rx = 58.0f * mod;
      ry = 76.0f * mod;
    }

    tpOuterX[i] = cx + cos(ang) * rx;
    tpOuterY[i] = cy + sin(ang) * ry;

    tpInnerX[i] = cx + cos(ang) * (rx * 0.20f);
    tpInnerY[i] = (cy - 12.0f) + sin(ang) * (ry * 0.20f);
  }
}

void getPointTubeTp(int idx, float z, float &xOut, float &yOut) {
  int i = ((idx % NB_LANES_TP) + NB_LANES_TP) % NB_LANES_TP;
  float zClamp = constrain(z, 0.0f, 1.0f);
  float persp = 1.0f - pow(1.0f - zClamp, 1.45f);
  xOut = tpOuterX[i] + (tpInnerX[i] - tpOuterX[i]) * persp;
  yOut = tpOuterY[i] + (tpInnerY[i] - tpOuterY[i]) * persp;
}

void getCentreCouloirTp(int lane, float z, float &xOut, float &yOut) {
  float x1, y1, x2, y2;
  getPointTubeTp(lane, z, x1, y1);
  getPointTubeTp(lane + 1, z, x2, y2);
  xOut = (x1 + x2) * 0.5f;
  yOut = (y1 + y2) * 0.5f;
}

uint16_t getCouleurTubeTp(int niveau) {
  int idx = (niveau - 1) % 5;
  if (idx == 0) return TFT_BLUE;
  if (idx == 1) return TFT_RED;
  if (idx == 2) return TFT_YELLOW;
  if (idx == 3) return TFT_CYAN;
  return COL_PURPLE;
}

void spawnerEnnemiTp() {
  for (int i = 0; i < MAX_ENN_TP; i++) {
    if (!tpEnn[i].actif) {
      int lane = random(0, NB_LANES_TP);
      int tirage = random(0, 10);
      int type = 0;
      if (tpNiveau >= 2 && tirage >= 7) type = 1;
      else if (tpNiveau >= 2 && tirage >= 5) type = 2;
      else if (tpNiveau >= 3 && tirage == 4) type = 3;

      float vitBase = 0.0055f + (tpNiveau * 0.0007f);
      if (type == 3) vitBase *= 1.35f;
      if (type == 1) vitBase *= 0.80f;

      tpEnn[i].lane = lane;
      tpEnn[i].z = 0.98f;
      tpEnn[i].vitesse = vitBase;
      tpEnn[i].type = type;
      tpEnn[i].surRebord = false;
      tpEnn[i].dirRebord = (random(0, 2) == 0) ? -1 : 1;
      tpEnn[i].nextFlipMs = millis() + 800;
      tpEnn[i].actif = true;
      break;
    }
  }
}

void initNiveauTempest(int niv) {
  tpNiveau = niv;
  construireTubeTempest(tpNiveau);
  tpSuperzapperDispo = true;
  tpOndeZapActif = false;
  tpOndeZapZ = 0.0f;
  tpEnWarp = false;
  tpWarpZ = 0.0f;

  for (int i = 0; i < NB_LANES_TP; i++) tpSpikeHeight[i] = 0.0f;
  for (int i = 0; i < MAX_TIRS_TP; i++) tpTirs[i].actif = false;
  for (int i = 0; i < MAX_ENN_TP; i++) tpEnn[i].actif = false;

  tpEnnemisRestantsASpawner = 6 + (tpNiveau * 3);
  if (tpEnnemisRestantsASpawner > 26) tpEnnemisRestantsASpawner = 26;

  for (int k = 0; k < 3 && tpEnnemisRestantsASpawner > 0; k++) {
    spawnerEnnemiTp();
    tpEnnemisRestantsASpawner--;
  }
  tpNextSpawnMs = millis() + 1400;
}

void dessinerTubeEtSpikesTp(float zoomWarp) {
  uint16_t colTube = getCouleurTubeTp(tpNiveau);
  if (millis() < tpFlashZapperMs) {
    colTube = ((millis() / 40) % 2 == 0) ? TFT_WHITE : TFT_CYAN;
  }

  float cx = GAME_W / 2.0f;
  float cy = TOP_BAR_H + 102.0f;

  for (int i = 0; i < NB_LANES_TP; i++) {
    int iNext = (i + 1) % NB_LANES_TP;

    float ox1 = cx + (tpOuterX[i] - cx) * zoomWarp;
    float oy1 = cy + (tpOuterY[i] - cy) * zoomWarp;
    float ox2 = cx + (tpOuterX[iNext] - cx) * zoomWarp;
    float oy2 = cy + (tpOuterY[iNext] - cy) * zoomWarp;

    float ix1 = cx + (tpInnerX[i] - cx) * zoomWarp;
    float iy1 = cy + (tpInnerY[i] - cy) * zoomWarp;
    float ix2 = cx + (tpInnerX[iNext] - cx) * zoomWarp;
    float iy2 = cy + (tpInnerY[iNext] - cy) * zoomWarp;

    uint16_t colBordExt = (!tpEnWarp && i == tpPlayerLane) ? TFT_YELLOW : colTube;
    uint16_t colAreteG  = (!tpEnWarp && (i == tpPlayerLane || i == (tpPlayerLane + 1) % NB_LANES_TP)) ? TFT_YELLOW : colTube;

    spr.drawLine((int)ox1, (int)oy1, (int)ox2, (int)oy2, colBordExt);
    spr.drawLine((int)ix1, (int)iy1, (int)ix2, (int)iy2, colTube);
    spr.drawLine((int)ox1, (int)oy1, (int)ix1, (int)iy1, colAreteG);

    if (tpSpikeHeight[i] > 0.02f) {
      float sxFond, syFond, sxHaut, syHaut;
      getCentreCouloirTp(i, 1.0f, sxFond, syFond);
      getCentreCouloirTp(i, 1.0f - tpSpikeHeight[i], sxHaut, syHaut);
      sxFond = cx + (sxFond - cx) * zoomWarp;
      syFond = cy + (syFond - cy) * zoomWarp;
      sxHaut = cx + (sxHaut - cx) * zoomWarp;
      syHaut = cy + (syHaut - cy) * zoomWarp;

      spr.drawLine((int)sxFond, (int)syFond, (int)sxHaut, (int)syHaut, TFT_GREEN);
      spr.fillCircle((int)sxHaut, (int)syHaut, 2, TFT_WHITE);
    }
  }
}

void dessinerOndeZapperTp(float zOnde) {
  float zTrainee = max(0.0f, zOnde - 0.06f);
  for (int i = 0; i < NB_LANES_TP; i++) {
    int iNext = (i + 1) % NB_LANES_TP;
    float x1, y1, x2, y2;
    getPointTubeTp(i, zOnde, x1, y1);
    getPointTubeTp(iNext, zOnde, x2, y2);
    spr.drawLine((int)x1, (int)y1, (int)x2, (int)y2, TFT_WHITE);

    if (zOnde > 0.04f) {
      float tx1, ty1, tx2, ty2;
      getPointTubeTp(i, zTrainee, tx1, ty1);
      getPointTubeTp(iNext, zTrainee, tx2, ty2);
      spr.drawLine((int)tx1, (int)ty1, (int)tx2, (int)ty2, TFT_CYAN);
    }
  }
}

void dessinerBlasterJoueurTp(int lane) {
  int i1 = ((lane % NB_LANES_TP) + NB_LANES_TP) % NB_LANES_TP;
  int i2 = (i1 + 1) % NB_LANES_TP;

  float x1 = tpOuterX[i1], y1 = tpOuterY[i1];
  float x2 = tpOuterX[i2], y2 = tpOuterY[i2];
  float mx = (x1 + x2) * 0.5f;
  float my = (y1 + y2) * 0.5f;

  float ix, iy;
  getCentreCouloirTp(i1, 0.14f, ix, iy);

  spr.drawLine((int)x1, (int)y1, (int)ix, (int)iy, TFT_YELLOW);
  spr.drawLine((int)x2, (int)y2, (int)ix, (int)iy, TFT_YELLOW);
  spr.drawLine((int)x1, (int)y1, (int)mx, (int)my, COL_ORANGE);
  spr.drawLine((int)x2, (int)y2, (int)mx, (int)my, COL_ORANGE);
}

void dessinerEnnemiTp(EnnemiTp &e) {
  float cx, cy;
  getCentreCouloirTp(e.lane, e.z, cx, cy);
  float echelle = 1.0f - (e.z * 0.72f);
  int r = max(3, (int)(9.0f * echelle));

  if (e.type == 0) {
    spr.drawLine((int)cx - r, (int)cy - r / 2, (int)cx + r, (int)cy + r / 2, TFT_RED);
    spr.drawLine((int)cx + r, (int)cy - r / 2, (int)cx - r, (int)cy + r / 2, TFT_RED);
    spr.drawLine((int)cx - r, (int)cy - r / 2, (int)cx - r, (int)cy + r / 2, COL_ORANGE);
    spr.drawLine((int)cx + r, (int)cy - r / 2, (int)cx + r, (int)cy + r / 2, COL_ORANGE);
  } else if (e.type == 1) {
    spr.drawLine((int)cx, (int)cy - r, (int)cx + r, (int)cy, COL_PURPLE);
    spr.drawLine((int)cx + r, (int)cy, (int)cx, (int)cy + r, COL_PURPLE);
    spr.drawLine((int)cx, (int)cy + r, (int)cx - r, (int)cy, COL_PURPLE);
    spr.drawLine((int)cx - r, (int)cy, (int)cx, (int)cy - r, COL_PURPLE);
    spr.drawCircle((int)cx, (int)cy, max(2, r / 2), TFT_CYAN);
  } else if (e.type == 2) {
    spr.drawCircle((int)cx, (int)cy, r, TFT_GREEN);
    spr.drawLine((int)cx - r, (int)cy, (int)cx + r, (int)cy, TFT_WHITE);
    spr.drawLine((int)cx, (int)cy - r, (int)cx, (int)cy + r, TFT_WHITE);
  } else {
    uint16_t colF = ((millis() / 60) % 2 == 0) ? TFT_YELLOW : TFT_CYAN;
    spr.drawLine((int)cx - r, (int)cy - r, (int)cx + r, (int)cy + r, colF);
    spr.drawLine((int)cx - r, (int)cy + r, (int)cx + r, (int)cy - r, TFT_RED);
  }
}

void resetTempest() {
  score = 0;
  vies = 3;
  tpPlayerLane = 0;
  tpFinInvincMs = millis() + 2000;
  tpLastTirMs = 0;
  tpPrevG = false;
  tpPrevD = false;
  tpZapperDejaFait = false;
  tpOndeZapActif = false;
  tpOndeZapZ = 0.0f;
  tpDebutPartieMs = millis();
  tpFlashZapperMs = 0;

  initNiveauTempest(1);

  gameOver = false;
  recordBattu = false;
  chargerTop10("temp", topTempest);
}

void boucleTempest() {
  if (gameOver) { gererEcranGameOver("temp", topTempest, resetTempest); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, TFT_BLACK);

  if (tpSuperzapperDispo) {
    spr.setTextSize(1);
    spr.setTextColor(TFT_CYAN);
    spr.setCursor(4, TOP_BAR_H + 3);
    spr.print("ZAP");
  }
  for (int v = 0; v < vies; v++) {
    int vx = GAME_W - 10 - (v * 10);
    int vy = TOP_BAR_H + 3;
    spr.drawTriangle(vx, vy + 6, vx - 3, vy, vx + 3, vy, TFT_YELLOW);
  }

  // --- 1. DÉPLACEMENT DU BLASTER & DÉCLENCHEMENT ONDE ZAP ---
bool g = (digitalRead(BTN_G) == LOW);
bool d = (digitalRead(BTN_D) == LOW);
if (!tpEnWarp && g && d && (maintenant - tpDebutPartieMs > 300)) {
if (!tpZapperDejaFait && tpSuperzapperDispo) {
tpSuperzapperDispo = false;
tpZapperDejaFait = true;
tpFlashZapperMs = maintenant + 300;
tpOndeZapActif = true;
tpOndeZapZ = 0.0f;
jouerMelodieVictoire();
}
} else if (!g || !d) {
tpZapperDejaFait = false;
bool appuiG = (g && !tpPrevG);
bool appuiD = (d && !tpPrevD);
if (appuiG || appuiD) {
if (appuiG) tpPlayerLane = (tpPlayerLane + 1) % NB_LANES_TP;
if (appuiD) tpPlayerLane = (tpPlayerLane - 1 + NB_LANES_TP) % NB_LANES_TP;
jouerSon(520, 20, 12);
}
}
tpPrevG = g;
tpPrevD = d;
// --- 2. PHASE DE PLONGEON (WARP) ---
if (tpEnWarp) {
tpWarpZ += 0.035f;
float zoom = 1.0f + tpWarpZ * 2.2f;
dessinerTubeEtSpikesTp(zoom);
dessinerBlasterJoueurTp(tpPlayerLane);
spr.setTextSize(1);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(28, TOP_BAR_H + 14);
spr.print("WARP NIV "); spr.print(tpNiveau + 1);
if (tpWarpZ > 0.45f && tpWarpZ < 0.55f && tpSpikeHeight[tpPlayerLane] > 0.35f) {
tpSpikeHeight[tpPlayerLane] = 0.0f;
if (maintenant > tpFinInvincMs) {
vies--;
tpFinInvincMs = maintenant + 2000;
jouerSon(150, 90, 150);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
if (tpWarpZ >= 1.0f) {
score += 500 * tpNiveau;
initNiveauTempest(tpNiveau + 1);
}
return;
}
// --- 3. TUBE 3D & ONDE DE ZAP ---
dessinerTubeEtSpikesTp(1.0f);
if (tpOndeZapActif) {
tpOndeZapZ += 0.055f;
dessinerOndeZapperTp(tpOndeZapZ);
if (tpOndeZapZ >= 1.0f) {
tpOndeZapActif = false;
}
}
// --- 4. TIR AUTOMATIQUE DU BLASTER ---
if (maintenant - tpLastTirMs > 165) {
for (int i = 0; i < MAX_TIRS_TP; i++) {
if (!tpTirs[i].actif) {
tpTirs[i].lane = tpPlayerLane;
tpTirs[i].z = 0.04f;
tpTirs[i].actif = true;
jouerSon(1250, 20, 10);
break;
}
}
tpLastTirMs = maintenant;
}
for (int i = 0; i < MAX_TIRS_TP; i++) {
if (!tpTirs[i].actif) continue;
float zPrev = tpTirs[i].z;
tpTirs[i].z += 0.065f;
float x1, y1, x2, y2;
getCentreCouloirTp(tpTirs[i].lane, zPrev, x1, y1);
getCentreCouloirTp(tpTirs[i].lane, tpTirs[i].z, x2, y2);
spr.drawLine((int)x1, (int)y1, (int)x2, (int)y2, TFT_YELLOW);
int laneTir = ((tpTirs[i].lane % NB_LANES_TP) + NB_LANES_TP) % NB_LANES_TP;
float zRail = 1.0f - tpSpikeHeight[laneTir];
if (tpSpikeHeight[laneTir] > 0.02f && tpTirs[i].z >= zRail) {
tpSpikeHeight[laneTir] -= 0.08f;
if (tpSpikeHeight[laneTir] < 0.0f) tpSpikeHeight[laneTir] = 0.0f;
tpTirs[i].actif = false;
score += 10;
jouerSon(700, 30, 10);
continue;
}
if (tpTirs[i].z >= 1.0f) {
tpTirs[i].actif = false;
}
}
// --- 5. ENNEMIS ---
int actifs = 0;
for (int i = 0; i < MAX_ENN_TP; i++) {
if (!tpEnn[i].actif) continue;
// Élimination au passage de l'onde du Superzapper
if (tpOndeZapActif && tpEnn[i].z <= tpOndeZapZ) {
tpEnn[i].actif = false;
score += 150;
jouerSon(880, 25, 15);
continue;
}
actifs++;
int laneE = ((tpEnn[i].lane % NB_LANES_TP) + NB_LANES_TP) % NB_LANES_TP;
tpEnn[i].lane = laneE;
if (!tpEnn[i].surRebord) {
tpEnn[i].z -= tpEnn[i].vitesse;
if (tpEnn[i].type == 2) {
float h = 1.0f - tpEnn[i].z;
if (h > tpSpikeHeight[laneE] && h < 0.85f) {
tpSpikeHeight[laneE] = h;
}
}
if (tpEnn[i].z <= 0.02f) {
tpEnn[i].z = 0.02f;
tpEnn[i].surRebord = true;
tpEnn[i].nextFlipMs = maintenant + 550;
}
} else {
if (maintenant > tpEnn[i].nextFlipMs) {
int diff = (tpPlayerLane - laneE + NB_LANES_TP) % NB_LANES_TP;
int step = (diff <= NB_LANES_TP / 2) ? 1 : -1;
tpEnn[i].lane = (laneE + step + NB_LANES_TP) % NB_LANES_TP;
tpEnn[i].nextFlipMs = maintenant + 650;
jouerSon(300, 30, 15);
}
}
dessinerEnnemiTp(tpEnn[i]);
bool touche = false;
for (int t = 0; t < MAX_TIRS_TP; t++) {
if (!tpTirs[t].actif) continue;
if (tpTirs[t].lane == tpEnn[i].lane && abs(tpTirs[t].z - tpEnn[i].z) < 0.08f) {
tpTirs[t].actif = false;
touche = true;
break;
}
}
if (touche) {
int ancienType = tpEnn[i].type;
int ancienLane = tpEnn[i].lane;
float ancienneZ = tpEnn[i].z;
tpEnn[i].actif = false;
jouerSon(420, 60, 35);
score += (ancienType == 1) ? 250 : ((ancienType == 3) ? 300 : 150);
if (ancienType == 1) {
int crees = 0;
for (int k = 0; k < MAX_ENN_TP && crees < 2; k++) {
if (!tpEnn[k].actif && k != i) {
tpEnn[k].lane = (ancienLane + (crees == 0 ? 1 : -1) + NB_LANES_TP) % NB_LANES_TP;
tpEnn[k].z = ancienneZ;
tpEnn[k].vitesse = 0.0065f + (tpNiveau * 0.0007f);
tpEnn[k].type = 0;
tpEnn[k].surRebord = false;
tpEnn[k].nextFlipMs = maintenant + 800;
tpEnn[k].actif = true;
crees++;
}
}
}
continue;
}
if (tpEnn[i].z <= 0.06f && tpEnn[i].lane == tpPlayerLane) {
tpEnn[i].actif = false;
if (maintenant > tpFinInvincMs) {
vies--;
tpFinInvincMs = maintenant + 2200;
jouerSon(140, 100, 180);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
}
if (tpEnnemisRestantsASpawner > 0 && actifs < 5 && maintenant > tpNextSpawnMs) {
spawnerEnnemiTp();
tpEnnemisRestantsASpawner--;
unsigned long delai = 1500 - (tpNiveau * 90);
if (delai < 650) delai = 650;
tpNextSpawnMs = maintenant + delai;
}
if (tpEnnemisRestantsASpawner == 0 && actifs == 0 && !tpOndeZapActif) {
tpEnWarp = true;
tpWarpZ = 0.0f;
jouerMelodieVictoire();
}
// --- 6. BLASTER DU JOUEUR ---
if (maintenant > tpFinInvincMs || ((maintenant / 70) % 2 == 0)) {
dessinerBlasterJoueurTp(tpPlayerLane);
}
}
#endif