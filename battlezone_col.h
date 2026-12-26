#ifndef BATTLEZONE_COL_H
#define BATTLEZONE_COL_H

// Couleurs vectorielles Atari Battlezone (filaire vert et rouge sur fond noir)
#define BZ_GREEN_BRIGHT 0x07E0
#define BZ_GREEN_DIM    0x03E0
#define BZ_RED_BRIGHT   0xF800
#define BZ_RED_DIM      0x7800

// État du char du joueur (TTGO 135x240)
float bzCarX = 0.0f;
float bzCarZ = 0.0f;
float bzCarYaw = 0.0f;
float bzReculCam = 0.0f;
bool bzMotionBlocked = false;
unsigned long finInvincBzMs = 0;
unsigned long bzLastFrameMs = 0;

struct ObusBz {
  bool actif;
  float x, y, z;
  float vx, vz;
  float vie;
};
ObusBz bzObusJ;
ObusBz bzObusE;

#define MAX_OBS_BZ 10
struct ObstacleBz {
  float x, z;
  float taille;
  int forme; // 0 = Pyramide, 1 = Cube
};
ObstacleBz bzObs[MAX_OBS_BZ];

#define MAX_ENN_BZ 3
struct EnnemiBz {
  bool actif;
  float x, z;
  float yaw;
  int type; // 0 = Tank vert, 1 = Super-Tank rouge, 2 = Soucoupe UFO
  int hp;
  unsigned long nextTirMs;
  unsigned long nextManoeuvreMs;
  float cibleYaw;
};
EnnemiBz bzEnn[MAX_ENN_BZ];

#define MAX_DEBRIS_BZ 12
struct DebrisBz {
  float x, y, z;
  float vx, vy, vz;
  float vie;
};
DebrisBz bzDebris[MAX_DEBRIS_BZ];

int bzVague = 1;
unsigned long lastSonMoteurBzMs = 0;
bool tirSimulDejaFaitBz = false;

EntreeScore topBattlezone[MAX_TOP_SCORES];

void bzDrawLineSafe(int x0, int y0, int x1, int y1, uint16_t col) {
  if (x0 < -180 || x0 > GAME_W + 180 || y0 < -180 || y0 > GAME_H + 180) return;
  if (x1 < -180 || x1 > GAME_W + 180 || y1 < -180 || y1 > GAME_H + 180) return;
  spr.drawLine(x0, y0, x1, y1, col);
}

bool projeterBz3D(float wx, float wy, float wz, float dirX, float dirZ, int &sx, int &sy, float &zProf) {
  float rx = wx - bzCarX;
  float rz = wz - bzCarZ;

  float xCam = rx * dirZ - rz * dirX;
  float zCam = rx * dirX + rz * dirZ;
  float yCam = wy - 10.0f;

  if (zCam < 14.0f || zCam > 420.0f) return false;

  const float FOCALE = 125.0f;
  int horizonY = TOP_BAR_H + 104 + (int)bzReculCam;

  sx = (GAME_W / 2) + (int)((xCam * FOCALE) / zCam);
  sy = horizonY - (int)((yCam * FOCALE) / zCam);
  zProf = zCam;

  if (sx < -180 || sx > GAME_W + 180 || sy < -180 || sy > GAME_H + 180) return false;
  return true;
}

void creerExplosionBz(float x, float z) {
  for (int i = 0; i < MAX_DEBRIS_BZ; i++) {
    bzDebris[i].x = x;
    bzDebris[i].y = 8.0f;
    bzDebris[i].z = z;
    float ang = random(0, 628) / 100.0f;
    float spd = (random(15, 45)) / 10.0f;
    bzDebris[i].vx = sin(ang) * spd;
    bzDebris[i].vy = (random(15, 40)) / 10.0f;
    bzDebris[i].vz = cos(ang) * spd;
    bzDebris[i].vie = 18.0f;
  }
}

void spawnerEnnemiBz(int idx) {
  float ang = bzCarYaw + ((random(0, 2) == 0) ? 1.1f : -1.1f) + (random(-40, 40) / 100.0f);
  float dist = random(170, 260);
  bzEnn[idx].x = bzCarX + sin(ang) * dist;
  bzEnn[idx].z = bzCarZ + cos(ang) * dist;
  bzEnn[idx].yaw = ang + M_PI;

  int tirage = random(0, 10);
  if (tirage < 2) {
    bzEnn[idx].type = 2;
    bzEnn[idx].hp = 1;
  } else if (tirage < 5 + bzVague) {
    bzEnn[idx].type = 1;
    bzEnn[idx].hp = 2;
  } else {
    bzEnn[idx].type = 0;
    bzEnn[idx].hp = 1;
  }

  bzEnn[idx].actif = true;
  bzEnn[idx].nextTirMs = millis() + random(2400, 4000);
  bzEnn[idx].nextManoeuvreMs = millis() + random(1200, 2500);
  bzEnn[idx].cibleYaw = bzEnn[idx].yaw;
}

void dessinerPyramideFilaire3D(float cx, float cz, float r, float dirX, float dirZ) {
  int x0, y0, x1, y1, x2, y2, x3, y3, xt, yt;
  float z0, z1, z2, z3, zt;

  bool b0 = projeterBz3D(cx - r, 0.0f, cz - r, dirX, dirZ, x0, y0, z0);
  bool b1 = projeterBz3D(cx + r, 0.0f, cz - r, dirX, dirZ, x1, y1, z1);
  bool b2 = projeterBz3D(cx + r, 0.0f, cz + r, dirX, dirZ, x2, y2, z2);
  bool b3 = projeterBz3D(cx - r, 0.0f, cz + r, dirX, dirZ, x3, y3, z3);
  bool bt = projeterBz3D(cx, r * 1.6f, cz, dirX, dirZ, xt, yt, zt);

  if (!bt) return;
  uint16_t col = (zt > 240.0f) ? BZ_GREEN_DIM : BZ_GREEN_BRIGHT;

  if (b0 && b1) bzDrawLineSafe(x0, y0, x1, y1, col);
  if (b1 && b2) bzDrawLineSafe(x1, y1, x2, y2, col);
  if (b2 && b3) bzDrawLineSafe(x2, y2, x3, y3, col);
  if (b3 && b0) bzDrawLineSafe(x3, y3, x0, y0, col);

  if (b0) bzDrawLineSafe(x0, y0, xt, yt, col);
  if (b1) bzDrawLineSafe(x1, y1, xt, yt, col);
  if (b2) bzDrawLineSafe(x2, y2, xt, yt, col);
  if (b3) bzDrawLineSafe(x3, y3, xt, yt, col);
}

void dessinerCubeFilaire3D(float cx, float cz, float r, float dirX, float dirZ) {
  float h = r * 1.7f;
  int bx0, by0, bx1, by1, bx2, by2, bx3, by3;
  int tx0, ty0, tx1, ty1, tx2, ty2, tx3, ty3;
  float zTmp;

  bool ok0 = projeterBz3D(cx - r, 0.0f, cz - r, dirX, dirZ, bx0, by0, zTmp);
  bool ok1 = projeterBz3D(cx + r, 0.0f, cz - r, dirX, dirZ, bx1, by1, zTmp);
  bool ok2 = projeterBz3D(cx + r, 0.0f, cz + r, dirX, dirZ, bx2, by2, zTmp);
  bool ok3 = projeterBz3D(cx - r, 0.0f, cz + r, dirX, dirZ, bx3, by3, zTmp);

  bool tk0 = projeterBz3D(cx - r, h, cz - r, dirX, dirZ, tx0, ty0, zTmp);
  bool tk1 = projeterBz3D(cx + r, h, cz - r, dirX, dirZ, tx1, ty1, zTmp);
  bool tk2 = projeterBz3D(cx + r, h, cz + r, dirX, dirZ, tx2, ty2, zTmp);
  bool tk3 = projeterBz3D(cx - r, h, cz + r, dirX, dirZ, tx3, ty3, zTmp);

  if (!ok0 || !ok1 || !ok2 || !ok3 || !tk0 || !tk1 || !tk2 || !tk3) return;
  uint16_t col = (zTmp > 240.0f) ? BZ_GREEN_DIM : BZ_GREEN_BRIGHT;

  bzDrawLineSafe(bx0, by0, bx1, by1, col);
  bzDrawLineSafe(bx1, by1, bx2, by2, col);
  bzDrawLineSafe(bx2, by2, bx3, by3, col);
  bzDrawLineSafe(bx3, by3, bx0, by0, col);

  bzDrawLineSafe(tx0, ty0, tx1, ty1, col);
  bzDrawLineSafe(tx1, ty1, tx2, ty2, col);
  bzDrawLineSafe(tx2, ty2, tx3, ty3, col);
  bzDrawLineSafe(tx3, ty3, tx0, ty0, col);

  bzDrawLineSafe(bx0, by0, tx0, ty0, col);
  bzDrawLineSafe(bx1, by1, tx1, ty1, col);
  bzDrawLineSafe(bx2, by2, tx2, ty2, col);
  bzDrawLineSafe(bx3, by3, tx3, ty3, col);
}

void dessinerCharEnnemi3D(EnnemiBz &e, float dirX, float dirZ) {
  float rightX = dirZ;
  float rightZ = -dirX;

  if (e.type == 2) {
    int cx, cy, topX, topY, botX, botY, gX, gY, dX, dY;
    float zTmp;
    if (!projeterBz3D(e.x, 12.0f, e.z, dirX, dirZ, cx, cy, zTmp)) return;
    if (!projeterBz3D(e.x, 17.0f, e.z, dirX, dirZ, topX, topY, zTmp)) return;
    if (!projeterBz3D(e.x, 8.0f,  e.z, dirX, dirZ, botX, botY, zTmp)) return;
    if (!projeterBz3D(e.x - 10.0f * rightX, 12.0f, e.z - 10.0f * rightZ, dirX, dirZ, gX, gY, zTmp)) return;
    if (!projeterBz3D(e.x + 10.0f * rightX, 12.0f, e.z + 10.0f * rightZ, dirX, dirZ, dX, dY, zTmp)) return;

    bzDrawLineSafe(gX, gY, topX, topY, BZ_RED_BRIGHT);
    bzDrawLineSafe(dX, dY, topX, topY, BZ_RED_BRIGHT);
    bzDrawLineSafe(gX, gY, botX, botY, BZ_GREEN_BRIGHT);
    bzDrawLineSafe(dX, dY, botX, botY, BZ_GREEN_BRIGHT);
    bzDrawLineSafe(gX, gY, dX, dY, BZ_RED_BRIGHT);
    return;
  }

  float eDirX = sin(e.yaw);
  float eDirZ = cos(e.yaw);
  float eRightX = eDirZ;
  float eRightZ = -eDirX;

  float L = 11.0f;
  float W = 7.5f;

  float px0 = e.x - eRightX * W - eDirX * L, pz0 = e.z - eRightZ * W - eDirZ * L;
  float px1 = e.x + eRightX * W - eDirX * L, pz1 = e.z + eRightZ * W - eDirZ * L;
  float px2 = e.x + eRightX * W + eDirX * L, pz2 = e.z + eRightZ * W + eDirZ * L;
  float px3 = e.x - eRightX * W + eDirX * L, pz3 = e.z - eRightZ * W + eDirZ * L;

  int b0x, b0y, b1x, b1y, b2x, b2y, b3x, b3y;
  int t0x, t0y, t1x, t1y, t2x, t2y, t3x, t3y;
  float zTmp;

  if (!projeterBz3D(px0, 1.5f, pz0, dirX, dirZ, b0x, b0y, zTmp)) return;
  if (!projeterBz3D(px1, 1.5f, pz1, dirX, dirZ, b1x, b1y, zTmp)) return;
  if (!projeterBz3D(px2, 1.5f, pz2, dirX, dirZ, b2x, b2y, zTmp)) return;
  if (!projeterBz3D(px3, 1.5f, pz3, dirX, dirZ, b3x, b3y, zTmp)) return;

  if (!projeterBz3D(px0, 6.5f, pz0, dirX, dirZ, t0x, t0y, zTmp)) return;
  if (!projeterBz3D(px1, 6.5f, pz1, dirX, dirZ, t1x, t1y, zTmp)) return;
  if (!projeterBz3D(px2, 6.5f, pz2, dirX, dirZ, t2x, t2y, zTmp)) return;
  if (!projeterBz3D(px3, 6.5f, pz3, dirX, dirZ, t3x, t3y, zTmp)) return;

  uint16_t colChar = (e.type == 1) ? BZ_RED_BRIGHT : BZ_GREEN_BRIGHT;

  bzDrawLineSafe(b0x, b0y, b1x, b1y, colChar);
  bzDrawLineSafe(b1x, b1y, b2x, b2y, colChar);
  bzDrawLineSafe(b2x, b2y, b3x, b3y, colChar);
  bzDrawLineSafe(b3x, b3y, b0x, b0y, colChar);

  bzDrawLineSafe(t0x, t0y, t1x, t1y, colChar);
  bzDrawLineSafe(t1x, t1y, t2x, t2y, colChar);
  bzDrawLineSafe(t2x, t2y, t3x, t3y, colChar);
  bzDrawLineSafe(t3x, t3y, t0x, t0y, colChar);

  bzDrawLineSafe(b0x, b0y, t0x, t0y, colChar);
  bzDrawLineSafe(b1x, b1y, t1x, t1y, colChar);
  bzDrawLineSafe(b2x, b2y, t2x, t2y, colChar);
  bzDrawLineSafe(b3x, b3y, t3x, t3y, colChar);

  int turX, turY, canX, canY;
  if (projeterBz3D(e.x, 9.5f, e.z, dirX, dirZ, turX, turY, zTmp) &&
      projeterBz3D(e.x + eDirX * 16.0f, 9.5f, e.z + eDirZ * 16.0f, dirX, dirZ, canX, canY, zTmp)) {
    if (turX > 4 && turX < GAME_W - 4 && turY > TOP_BAR_H && turY < GAME_H - 4) {
      spr.drawRect(turX - 3, turY - 2, 7, 4, colChar);
    }
    bzDrawLineSafe(turX, turY, canX, canY, BZ_RED_BRIGHT);
  }
}

void dessinerHorizonVectorielBz() {
  int horizonY = TOP_BAR_H + 104 + (int)bzReculCam;
  spr.drawFastHLine(0, horizonY, GAME_W, BZ_GREEN_DIM);

  int tourPx = 480;
  int dec = ((int)(bzCarYaw * (tourPx / (2.0f * M_PI)))) % tourPx;
  if (dec < 0) dec += tourPx;

  for (int rep = -1; rep <= 1; rep++) {
    int baseX = rep * tourPx - dec;

    spr.drawLine(baseX + 0,   horizonY, baseX + 45,  horizonY - 18, BZ_GREEN_BRIGHT);
    spr.drawLine(baseX + 45,  horizonY - 18, baseX + 95,  horizonY - 6,  BZ_GREEN_BRIGHT);
    spr.drawLine(baseX + 95,  horizonY - 6,  baseX + 145, horizonY - 24, BZ_GREEN_BRIGHT);
    spr.drawLine(baseX + 145, horizonY - 24, baseX + 195, horizonY,      BZ_GREEN_BRIGHT);

    spr.drawLine(baseX + 215, horizonY,      baseX + 245, horizonY - 30, BZ_GREEN_BRIGHT);
    spr.drawLine(baseX + 245, horizonY - 30, baseX + 265, horizonY - 30, BZ_RED_BRIGHT);
    spr.drawLine(baseX + 265, horizonY - 30, baseX + 295, horizonY,      BZ_GREEN_BRIGHT);
int panache = ((millis() / 220) % 2 == 0) ? 0 : 2;
spr.drawLine(baseX + 250, horizonY - 31, baseX + 244, horizonY - 38 - panache, BZ_RED_BRIGHT);
spr.drawLine(baseX + 260, horizonY - 31, baseX + 268, horizonY - 39 + panache, BZ_RED_BRIGHT);
spr.drawLine(baseX + 295, horizonY,      baseX + 360, horizonY - 20, BZ_GREEN_BRIGHT);
spr.drawLine(baseX + 360, horizonY - 20, baseX + 420, horizonY - 8,  BZ_GREEN_BRIGHT);
spr.drawLine(baseX + 420, horizonY - 8,  baseX + 480, horizonY,      BZ_GREEN_BRIGHT);
}
}
void dessinerRadarEtHudBz(bool cibleVerrouillee, float dirX, float dirZ) {
int radX = GAME_W / 2;
int radY = TOP_BAR_H + 22;
int radR = 18;
spr.drawCircle(radX, radY, radR, BZ_RED_BRIGHT);
spr.drawLine(radX, radY, radX - 11, radY - 14, BZ_RED_DIM);
spr.drawLine(radX, radY, radX + 11, radY - 14, BZ_RED_DIM);
float angBalayage = (millis() / 320.0f);
spr.drawLine(radX, radY, radX + (int)(sin(angBalayage) * (radR - 2)), radY - (int)(cos(angBalayage) * (radR - 2)), BZ_RED_BRIGHT);
for (int i = 0; i < MAX_ENN_BZ; i++) {
if (!bzEnn[i].actif) continue;
float rx = bzEnn[i].x - bzCarX;
float rz = bzEnn[i].z - bzCarZ;
float xLoc = rx * dirZ - rz * dirX;
float zLoc = rx * dirX + rz * dirZ;
int px = radX + (int)(xLoc / 18.0f);
int py = radY - (int)(zLoc / 18.0f);
if (hypot(px - radX, py - radY) < radR - 2) {
spr.fillRect(px - 1, py - 1, 2, 2, (bzEnn[i].type == 0) ? BZ_GREEN_BRIGHT : BZ_RED_BRIGHT);
}
}
for (int v = 0; v < vies; v++) {
int vx = GAME_W - 14 - (v * 13);
int vy = TOP_BAR_H + 8;
spr.drawRect(vx, vy + 3, 10, 4, BZ_RED_BRIGHT);
spr.drawRect(vx + 3, vy, 4, 3, BZ_RED_BRIGHT);
}
if (bzMotionBlocked) {
spr.setTextSize(1);
spr.setTextColor(BZ_RED_BRIGHT);
spr.setCursor(26, TOP_BAR_H + 45);
spr.print("MOTION BLOCKED");
}
int cx = GAME_W / 2;
int cy = TOP_BAR_H + 104;
uint16_t colViseur = cibleVerrouillee ? BZ_RED_BRIGHT : BZ_GREEN_BRIGHT;
spr.drawFastHLine(cx - 24, cy - 16, 8, colViseur);
spr.drawFastVLine(cx - 24, cy - 16, 8, colViseur);
spr.drawFastHLine(cx + 17, cy - 16, 8, colViseur);
spr.drawFastVLine(cx + 24, cy - 16, 8, colViseur);
spr.drawFastHLine(cx - 24, cy + 16, 8, colViseur);
spr.drawFastVLine(cx - 24, cy + 9,  8, colViseur);
spr.drawFastHLine(cx + 17, cy + 16, 8, colViseur);
spr.drawFastVLine(cx + 24, cy + 9,  8, colViseur);
spr.drawFastHLine(cx - 10, cy, 6, colViseur);
spr.drawFastHLine(cx + 5,  cy, 6, colViseur);
spr.drawFastVLine(cx, cy - 10, 6, colViseur);
spr.drawFastVLine(cx, cy + 5,  6, colViseur);
if (cibleVerrouillee) {
spr.drawRect(cx - 5, cy - 5, 11, 11, BZ_RED_BRIGHT);
}
}
void resetBattlezone() {
score = 0;
vies = 3;
bzVague = 1;
bzCarX = 0.0f;
bzCarZ = 0.0f;
bzCarYaw = 0.0f;
bzReculCam = 0.0f;
bzMotionBlocked = false;
finInvincBzMs = millis() + 2000;
bzLastFrameMs = millis();
tirSimulDejaFaitBz = false;
bzObusJ.actif = false;
bzObusE.actif = false;
for (int i = 0; i < MAX_OBS_BZ; i++) {
float ang = (i * 2.0f * M_PI) / MAX_OBS_BZ;
float dist = 95.0f + (i % 3) * 65.0f;
bzObs[i].x = sin(ang) * dist;
bzObs[i].z = cos(ang) * dist;
bzObs[i].taille = 12.0f;
bzObs[i].forme = i % 2;
}
for (int i = 0; i < MAX_ENN_BZ; i++) bzEnn[i].actif = false;
spawnerEnnemiBz(0);
spawnerEnnemiBz(1);
for (int i = 0; i < MAX_DEBRIS_BZ; i++) bzDebris[i].vie = 0.0f;
gameOver = false;
recordBattu = false;
chargerTop10("btlz", topBattlezone);
}
void boucleBattlezone() {
if (gameOver) { gererEcranGameOver("btlz", topBattlezone, resetBattlezone); return; }
if (verifierQuitterEnPartie()) return;
unsigned long maintenant = millis();
float dt = (maintenant - bzLastFrameMs) / 1000.0f;
if (dt <= 0.0f || dt > 0.1f) dt = 0.030f;
bzLastFrameMs = maintenant;
float ts = dt * 33.33f;
spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, TFT_BLACK);
// --- 1. COMMANDES DU CHAR ([G] = Gauche, [D] = Droite, [G+D] = Tir) ---
bool g = (digitalRead(BTN_G) == LOW);
bool d = (digitalRead(BTN_D) == LOW);
float vitAvance = 0.85f;
if (g && d) {
if (!tirSimulDejaFaitBz && !bzObusJ.actif) {
bzObusJ.actif = true;
bzObusJ.x = bzCarX + sin(bzCarYaw) * 12.0f;
bzObusJ.y = 8.0f;
bzObusJ.z = bzCarZ + cos(bzCarYaw) * 12.0f;
bzObusJ.vx = sin(bzCarYaw) * 7.8f;
bzObusJ.vz = cos(bzCarYaw) * 7.8f;
bzObusJ.vie = 50.0f;
bzReculCam = 5.0f;
tirSimulDejaFaitBz = true;
jouerSon(220, 95, 95);
}
} else {
tirSimulDejaFaitBz = false;
if (g) {
bzCarYaw -= 0.045f * ts;
vitAvance = 1.25f;
} else if (d) {
bzCarYaw += 0.045f * ts;
vitAvance = 1.25f;
}
}
if (bzCarYaw > M_PI)  bzCarYaw -= 2.0f * M_PI;
if (bzCarYaw < -M_PI) bzCarYaw += 2.0f * M_PI;
float dirX = sin(bzCarYaw);
float dirZ = cos(bzCarYaw);
if ((g || d) && (maintenant - lastSonMoteurBzMs > 160)) {
jouerSon(95, 10, 8);
lastSonMoteurBzMs = maintenant;
} else if (maintenant - lastSonMoteurBzMs > 320) {
jouerSon(70, 10, 6);
lastSonMoteurBzMs = maintenant;
}
float nextX = bzCarX + dirX * vitAvance * ts;
float nextZ = bzCarZ + dirZ * vitAvance * ts;
bzMotionBlocked = false;
for (int i = 0; i < MAX_OBS_BZ; i++) {
if (hypot(nextX - bzObs[i].x, nextZ - bzObs[i].z) < (bzObs[i].taille + 11.0f)) {
bzMotionBlocked = true;
break;
}
}
if (!bzMotionBlocked) {
bzCarX = nextX;
bzCarZ = nextZ;
}
bzReculCam *= powf(0.72f, ts);
// --- 2. HORIZON VECTORIEL & OBSTACLES 3D ---
dessinerHorizonVectorielBz();
for (int i = 0; i < MAX_OBS_BZ; i++) {
if (hypot(bzObs[i].x - bzCarX, bzObs[i].z - bzCarZ) > 380.0f) {
float ang = bzCarYaw + (random(-110, 110) / 100.0f);
bzObs[i].x = bzCarX + sin(ang) * 320.0f;
bzObs[i].z = bzCarZ + cos(ang) * 320.0f;
}
if (bzObs[i].forme == 0) dessinerPyramideFilaire3D(bzObs[i].x, bzObs[i].z, bzObs[i].taille, dirX, dirZ);
else dessinerCubeFilaire3D(bzObs[i].x, bzObs[i].z, bzObs[i].taille, dirX, dirZ);
}
// --- 3. ENNEMIS 3D ---
bool cibleVerrouillee = false;
int actifs = 0;
for (int i = 0; i < MAX_ENN_BZ; i++) {
if (!bzEnn[i].actif) continue;
actifs++;
if (maintenant > bzEnn[i].nextManoeuvreMs) {
float angVersJoueur = atan2(bzCarX - bzEnn[i].x, bzCarZ - bzEnn[i].z);
bzEnn[i].cibleYaw = angVersJoueur + (random(-70, 70) / 100.0f);
bzEnn[i].nextManoeuvreMs = maintenant + random(1400, 2600);
}
float diffYaw = bzEnn[i].cibleYaw - bzEnn[i].yaw;
bzEnn[i].yaw += diffYaw * min(1.0f, 0.05f * ts);
float vitE = (bzEnn[i].type == 1) ? 1.10f : ((bzEnn[i].type == 2) ? 1.30f : 0.75f);
bzEnn[i].x += sin(bzEnn[i].yaw) * vitE * ts;
bzEnn[i].z += cos(bzEnn[i].yaw) * vitE * ts;
float rx = bzEnn[i].x - bzCarX;
float rz = bzEnn[i].z - bzCarZ;
float xLoc = rx * dirZ - rz * dirX;
float zLoc = rx * dirX + rz * dirZ;
if (zLoc > 18.0f && zLoc < 340.0f && abs(xLoc) < 14.0f) {
cibleVerrouillee = true;
}
if (bzEnn[i].type != 2 && !bzObusE.actif && maintenant > bzEnn[i].nextTirMs && zLoc > 35.0f && zLoc < 280.0f) {
float angTir = atan2(bzCarX - bzEnn[i].x, bzCarZ - bzEnn[i].z);
bzObusE.actif = true;
bzObusE.x = bzEnn[i].x + sin(angTir) * 14.0f;
bzObusE.y = 8.0f;
bzObusE.z = bzEnn[i].z + cos(angTir) * 14.0f;
bzObusE.vx = sin(angTir) * 4.2f;
bzObusE.vz = cos(angTir) * 4.2f;
bzObusE.vie = 60.0f;
bzEnn[i].nextTirMs = maintenant + random(2600, 4200);
jouerSon(340, 55, 60);
}
dessinerCharEnnemi3D(bzEnn[i], dirX, dirZ);
}
if (actifs < 2) {
for (int i = 0; i < MAX_ENN_BZ; i++) {
if (!bzEnn[i].actif) {
spawnerEnnemiBz(i);
break;
}
}
}
// --- 4. OBUS DU JOUEUR ---
if (bzObusJ.actif) {
float prevOX = bzObusJ.x, prevOZ = bzObusJ.z;
bzObusJ.x += bzObusJ.vx * ts;
bzObusJ.z += bzObusJ.vz * ts;
bzObusJ.vie -= ts;
int sx1, sy1, sx2, sy2;
float z1, z2;
if (projeterBz3D(prevOX, 8.0f, prevOZ, dirX, dirZ, sx1, sy1, z1) &&
projeterBz3D(bzObusJ.x, 8.0f, bzObusJ.z, dirX, dirZ, sx2, sy2, z2)) {
bzDrawLineSafe(sx1, sy1, sx2, sy2, BZ_RED_BRIGHT);
if (sx2 > 2 && sx2 < GAME_W - 2 && sy2 > TOP_BAR_H && sy2 < GAME_H - 2) {
spr.fillCircle(sx2, sy2, 2, BZ_GREEN_BRIGHT);
}
}
for (int o = 0; o < MAX_OBS_BZ; o++) {
if (hypot(bzObusJ.x - bzObs[o].x, bzObusJ.z - bzObs[o].z) < bzObs[o].taille) {
bzObusJ.actif = false;
jouerSon(480, 40, 25);
break;
}
}
if (bzObusJ.actif) {
for (int e = 0; e < MAX_ENN_BZ; e++) {
if (!bzEnn[e].actif) continue;
if (hypot(bzObusJ.x - bzEnn[e].x, bzObusJ.z - bzEnn[e].z) < 14.0f) {
bzObusJ.actif = false;
bzEnn[e].hp--;
if (bzEnn[e].hp <= 0) {
bzEnn[e].actif = false;
creerExplosionBz(bzEnn[e].x, bzEnn[e].z);
jouerMelodieVictoire();
score += (bzEnn[e].type == 2) ? 5000 : ((bzEnn[e].type == 1) ? 3000 : 1000);
if (score / 10000 >= bzVague) bzVague++;
} else {
jouerSon(520, 70, 50);
}
break;
}
}
}
if (bzObusJ.vie <= 0.0f) bzObusJ.actif = false;
}
// --- 5. OBUS ENNEMI ---
if (bzObusE.actif) {
float prevEX = bzObusE.x, prevEZ = bzObusE.z;
bzObusE.x += bzObusE.vx * ts;
bzObusE.z += bzObusE.vz * ts;
bzObusE.vie -= ts;
int sx1, sy1, sx2, sy2;
float z1, z2;
if (projeterBz3D(prevEX, 8.0f, prevEZ, dirX, dirZ, sx1, sy1, z1) &&
projeterBz3D(bzObusE.x, 8.0f, bzObusE.z, dirX, dirZ, sx2, sy2, z2)) {
bzDrawLineSafe(sx1, sy1, sx2, sy2, BZ_RED_BRIGHT);
if (sx2 > 3 && sx2 < GAME_W - 3 && sy2 > TOP_BAR_H && sy2 < GAME_H - 3) {
spr.drawCircle(sx2, sy2, 3, BZ_RED_BRIGHT);
}
}
for (int o = 0; o < MAX_OBS_BZ; o++) {
if (hypot(bzObusE.x - bzObs[o].x, bzObusE.z - bzObs[o].z) < bzObs[o].taille) {
bzObusE.actif = false;
break;
}
}
if (bzObusE.actif && hypot(bzObusE.x - bzCarX, bzObusE.z - bzCarZ) < 11.0f) {
bzObusE.actif = false;
if (maintenant > finInvincBzMs) {
vies--;
bzReculCam = 10.0f;
finInvincBzMs = maintenant + 2200;
jouerSon(130, 110, 220);
spr.drawLine(0, TOP_BAR_H + 20, 55, TOP_BAR_H + 95, BZ_RED_BRIGHT);
spr.drawLine(55, TOP_BAR_H + 95, 35, GAME_H, BZ_RED_BRIGHT);
spr.drawLine(GAME_W, TOP_BAR_H + 40, 75, TOP_BAR_H + 110, BZ_RED_BRIGHT);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
if (bzObusE.vie <= 0.0f) bzObusE.actif = false;
}
// --- 6. DÉBRIS VECTORIELS D'EXPLOSION 3D ---
for (int i = 0; i < MAX_DEBRIS_BZ; i++) {
if (bzDebris[i].vie > 0.0f) {
bzDebris[i].x += bzDebris[i].vx * ts;
bzDebris[i].y += bzDebris[i].vy * ts;
bzDebris[i].z += bzDebris[i].vz * ts;
bzDebris[i].vy -= 0.22f * ts;
int dx1, dy1, dx2, dy2;
float zTmp;
if (projeterBz3D(bzDebris[i].x, bzDebris[i].y, bzDebris[i].z, dirX, dirZ, dx1, dy1, zTmp) &&
projeterBz3D(bzDebris[i].x + bzDebris[i].vx * 1.5f, bzDebris[i].y + 2.0f, bzDebris[i].z + bzDebris[i].vz * 1.5f, dirX, dirZ, dx2, dy2, zTmp)) {
uint16_t colDeb = (i % 2 == 0) ? BZ_GREEN_BRIGHT : BZ_RED_BRIGHT;
bzDrawLineSafe(dx1, dy1, dx2, dy2, colDeb);
}
bzDebris[i].vie -= ts;
}
}
// --- 7. RADAR SUPÉRIEUR & VISEUR PÉRISCOPE ---
dessinerRadarEtHudBz(cibleVerrouillee, dirX, dirZ);
}
#endif