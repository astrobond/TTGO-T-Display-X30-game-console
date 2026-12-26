#ifndef INVADERS_COL_H
#define INVADERS_COL_H

#define INV_R 3
#define INV_C 5
struct InvCol { float x, y; bool actif; uint16_t col; int type; };
InvCol invGrille[INV_R * INV_C];

#define NB_BUNKERS_COL 3
#define BUNK_W 22
#define BUNK_H 12
uint8_t invBunkers[NB_BUNKERS_COL][BUNK_H][BUNK_W];
const int BUNK_X[NB_BUNKERS_COL] = { 16, 56, 96 };
const int BUNK_Y = GAME_H - 36;

struct UfoInvCol {
  float x;
  int vx;
  bool actif;
  unsigned long prochainPassageMs;
};
UfoInvCol invUfo;

float ufoMisX = 0, ufoMisY = 0;
bool ufoMisActif = false;

#define MAX_TIRS_INV_E 3
struct TirInvE { float x, y; bool actif; };
TirInvE invTirsE[MAX_TIRS_INV_E];

struct ParticuleEffetInv { float x, y, vx, vy; uint16_t col; int vie; };
#define MAX_EFFETS_INV 24
ParticuleEffetInv invEffets[MAX_EFFETS_INV];

struct ParticuleInv { float x, y, vx, vy; uint16_t col; bool actif; };
const int NB_PART_INV = 16;
ParticuleInv invEclats[NB_PART_INV];
bool invExplose = false;
unsigned long finExpInvMs = 0;

// Transition de 1 seconde entre deux niveaux
bool invTransitionNiv = false;
unsigned long finTransInvMs = 0;

float invJX = 60, invLX = 0, invLY = 0;
bool invLActif = false;
int invDir = 1;
int invNiveau = 1;
unsigned long lastAutoTirInv = 0;
EntreeScore topInvaders[MAX_TOP_SCORES];

void initBunkersCol() {
  for (int b = 0; b < NB_BUNKERS_COL; b++) {
    for (int y = 0; y < BUNK_H; y++) {
      for (int x = 0; x < BUNK_W; x++) {
        bool plein = true;
        if (y < 3 && (x < 3 - y || x >= BUNK_W - (3 - y))) plein = false;
        if (y >= BUNK_H - 4 && x >= 6 && x < BUNK_W - 6) plein = false;
        invBunkers[b][y][x] = plein ? 1 : 0;
      }
    }
  }
}

void ajouterExplosionEnnemi(float cx, float cy, uint16_t colBase, bool grosseUfo) {
  int nb = grosseUfo ? 18 : 6;
  const int NB_COLS_UFO = 4;
  uint16_t colsUfo[NB_COLS_UFO] = {TFT_RED, COL_ORANGE, TFT_YELLOW, TFT_WHITE};

  int crees = 0;
  for (int i = 0; i < MAX_EFFETS_INV && crees < nb; i++) {
    if (invEffets[i].vie <= 0) {
      invEffets[i].x = cx;
      invEffets[i].y = cy;
      float ang = random(0, 628) / 100.0;
      float vit = grosseUfo ? (random(8, 30) / 10.0) : (random(5, 18) / 10.0);
      invEffets[i].vx = cos(ang) * vit;
      invEffets[i].vy = sin(ang) * vit;
      invEffets[i].col = grosseUfo ? colsUfo[random(0, NB_COLS_UFO)] : colBase;
      invEffets[i].vie = grosseUfo ? random(16, 26) : random(8, 14);
      crees++;
    }
  }
}

void declencherExplosionCanon() {
  invExplose = true;
  finExpInvMs = millis() + 900;
  jouerSon(140, 110, 400);

  const int NB_COLS_INV = 4;
  uint16_t colsInv[NB_COLS_INV] = {TFT_GREEN, TFT_GREENYELLOW, TFT_YELLOW, COL_ORANGE};

  for (int i = 0; i < NB_PART_INV; i++) {
    invEclats[i].x = invJX + random(0, 16);
    invEclats[i].y = GAME_H - 10;
    invEclats[i].vx = (random(-25, 26) / 10.0);
    invEclats[i].vy = (random(-34, -8) / 10.0);
    invEclats[i].col = colsInv[random(0, NB_COLS_INV)];
    invEclats[i].actif = true;
  }
}

void dessinerAlienArcade(int x, int y, int type, uint16_t col, bool frameAlt) {
  if (type == 0) {
    spr.fillRect(x + 4, y, 4, 2, col);
    spr.fillRect(x + 2, y + 2, 8, 3, col);
    spr.fillRect(x + 1, y + 4, 10, 2, col);
    spr.drawPixel(x + 3, y + 3, TFT_BLACK);
    spr.drawPixel(x + 8, y + 3, TFT_BLACK);
    if (frameAlt) {
      spr.drawPixel(x + 2, y + 6, col); spr.drawPixel(x + 5, y + 6, col);
      spr.drawPixel(x + 6, y + 6, col); spr.drawPixel(x + 9, y + 6, col);
      spr.drawPixel(x + 1, y + 7, col); spr.drawPixel(x + 10, y + 7, col);
    } else {
      spr.drawPixel(x + 3, y + 6, col); spr.drawPixel(x + 8, y + 6, col);
      spr.drawPixel(x + 2, y + 7, col); spr.drawPixel(x + 5, y + 7, col);
      spr.drawPixel(x + 6, y + 7, col); spr.drawPixel(x + 9, y + 7, col);
    }
  } else if (type == 1) {
    spr.drawPixel(x + 2, y, col); spr.drawPixel(x + 9, y, col);
    spr.drawPixel(x + 3, y + 1, col); spr.drawPixel(x + 8, y + 1, col);
    spr.fillRect(x + 2, y + 2, 8, 4, col);
    spr.fillRect(x + 1, y + 3, 10, 2, col);
    spr.drawPixel(x + 3, y + 3, TFT_BLACK);
    spr.drawPixel(x + 8, y + 3, TFT_BLACK);
    if (frameAlt) {
      spr.drawFastVLine(x, y + 2, 4, col);
      spr.drawFastVLine(x + 11, y + 2, 4, col);
      spr.drawPixel(x + 3, y + 6, col); spr.drawPixel(x + 8, y + 6, col);
      spr.drawPixel(x + 4, y + 7, col); spr.drawPixel(x + 7, y + 7, col);
    } else {
      spr.drawFastVLine(x, y + 4, 3, col);
      spr.drawFastVLine(x + 11, y + 4, 3, col);
      spr.drawPixel(x + 2, y + 6, col); spr.drawPixel(x + 9, y + 6, col);
      spr.drawPixel(x + 1, y + 7, col); spr.drawPixel(x + 10, y + 7, col);
    }
  } else {
    spr.fillRect(x + 3, y, 6, 2, col);
    spr.fillRect(x + 1, y + 2, 10, 4, col);
    spr.fillRect(x, y + 3, 12, 2, col);
    spr.fillRect(x + 3, y + 3, 2, 2, TFT_BLACK);
    spr.fillRect(x + 7, y + 3, 2, 2, TFT_BLACK);
    if (frameAlt) {
      spr.drawPixel(x + 2, y + 6, col); spr.drawPixel(x + 5, y + 6, col);
      spr.drawPixel(x + 6, y + 6, col); spr.drawPixel(x + 9, y + 6, col);
      spr.drawPixel(x + 1, y + 7, col); spr.drawPixel(x + 4, y + 7, col);
      spr.drawPixel(x + 7, y + 7, col); spr.drawPixel(x + 10, y + 7, col);
    } else {
      spr.drawPixel(x + 3, y + 6, col); spr.drawPixel(x + 8, y + 6, col);
      spr.drawPixel(x + 2, y + 7, col); spr.drawPixel(x + 9, y + 7, col);
    }
  }
}

void initInvadersCol() {
  uint16_t c[INV_R] = {COL_PURPLE, TFT_CYAN, TFT_GREEN};
  for (int r = 0; r < INV_R; r++) {
    for (int col = 0; col < INV_C; col++) {
      invGrille[r * INV_C + col] = {12.0f + col * 22, (float)TOP_BAR_H + 18 + r * 15, true, c[r], r};
    }
  }
  invDir = 1;
  invUfo.actif = false;
  ufoMisActif = false;
  for (int t = 0; t < MAX_TIRS_INV_E; t++) invTirsE[t].actif = false;
  for (int e = 0; e < MAX_EFFETS_INV; e++) invEffets[e].vie = 0;
  invUfo.prochainPassageMs = millis() + random(5000, 10000);
  initBunkersCol();
}

void resetInvaders() {
  invJX = GAME_W / 2; invLActif = false;
  ufoMisActif = false; invExplose = false;
  invTransitionNiv = false; invNiveau = 1;
  score = 0; vies = 3; gameOver = false; recordBattu = false;
  chargerTop10("inv", topInvaders);
  initInvadersCol();
}

bool toucherBunkerCol(int tx, int ty, int rayonImpact) {
  if (ty < BUNK_Y || ty >= BUNK_Y + BUNK_H) return false;
  for (int b = 0; b < NB_BUNKERS_COL; b++) {
    if (tx >= BUNK_X[b] && tx < BUNK_X[b] + BUNK_W) {
      int lx = tx - BUNK_X[b];
      int ly = ty - BUNK_Y;
      if (invBunkers[b][ly][lx] == 1) {
        for (int dy = -rayonImpact; dy <= rayonImpact; dy++) {
          for (int dx = -rayonImpact; dx <= rayonImpact; dx++) {
            int nx = lx + dx;
            int ny = ly + dy;
            if (nx >= 0 && nx < BUNK_W && ny >= 0 && ny < BUNK_H && random(0, 100) < 85) {
              invBunkers[b][ny][nx] = 0;
            }
          }
        }
        return true;
      }
    }
  }
  return false;
}

void dessinerBunkersCol() {
  for (int b = 0; b < NB_BUNKERS_COL; b++) {
    for (int y = 0; y < BUNK_H; y++) {
      for (int x = 0; x < BUNK_W; x++) {
        if (invBunkers[b][y][x] == 1) {
          spr.drawPixel(BUNK_X[b] + x, BUNK_Y + y, TFT_GREEN);
        }
      }
    }
  }
}

void dessinerEtAnimerEffetsInv() {
  for (int e = 0; e < MAX_EFFETS_INV; e++) {
    if (invEffets[e].vie > 0) {
      invEffets[e].x += invEffets[e].vx;
      invEffets[e].y += invEffets[e].vy;
      invEffets[e].vie--;
      spr.fillRect((int)invEffets[e].x, (int)invEffets[e].y, 2, 2, invEffets[e].col);
    }
  }
}

void boucleInvaders() {
  if (gameOver) { gererEcranGameOver("inv", topInvaders, resetInvaders); return; }
  if (verifierQuitterEnPartie()) return;

  // HUD supérieur : Score à gauche et Canons laser (Vies) à droite
  spr.setTextSize(1);
  spr.setCursor(4, 7);
  spr.setTextColor(TFT_WHITE, COL_DARKBG);
  spr.print("S:"); spr.print(score);

  for (int v = 0; v < vies; v++) {
    int ix = 100 - (v * 10); // Positions X = 100, 90, 80 (juste à gauche de la batterie)
    spr.fillRect(ix - 3, 10, 7, 3, TFT_GREEN); // Base du canon
    spr.fillRect(ix - 1, 8, 3, 2, TFT_GREEN);  // Tourelle centrale
    spr.drawFastVLine(ix, 6, 2, TFT_GREEN);    // Pointe du canon laser
  }

  if (invTransitionNiv) {
    spr.setTextSize(2);
    spr.setTextColor(TFT_CYAN);
    spr.setCursor(18, 105);
    spr.print("NIVEAU ");
    spr.setTextColor(TFT_YELLOW);
    spr.print(invNiveau);
    spr.setTextSize(1);

    if (millis() > finTransInvMs) {
      invTransitionNiv = false;
      initInvadersCol();
      invLActif = false;
    }
    return;
  }

  bool frameAlt = ((millis() / 320) % 2 == 0);

  if (invExplose) {
    dessinerBunkersCol();
    for (int i = 0; i < INV_R * INV_C; i++) {
      if (!invGrille[i].actif) continue;
      dessinerAlienArcade((int)invGrille[i].x, (int)invGrille[i].y, invGrille[i].type, invGrille[i].col, frameAlt);
    }
    dessinerEtAnimerEffetsInv();
    for (int i = 0; i < NB_PART_INV; i++) {
      if (!invEclats[i].actif) continue;
      invEclats[i].x += invEclats[i].vx;
      invEclats[i].y += invEclats[i].vy;
      invEclats[i].vy += 0.14;
      spr.fillRect((int)invEclats[i].x, (int)invEclats[i].y, 2, 2, invEclats[i].col);
    }

    if (millis() > finExpInvMs) {
      invExplose = false;
      if (vies <= 0) {
        gameOver = true;
        tempsGameOverMs = millis();
        jouerSonGameOver();
      } else {
        invJX = GAME_W / 2;
        for (int t = 0; t < MAX_TIRS_INV_E; t++) invTirsE[t].actif = false;
        ufoMisActif = false;
      }
    }
    return;
  }

  if (digitalRead(BTN_G) == LOW && invJX > 6) invJX -= 2.6;
  if (digitalRead(BTN_D) == LOW && invJX < GAME_W - 22) invJX += 2.6;

  int ufoY = TOP_BAR_H + 4;
  if (!invUfo.actif && millis() > invUfo.prochainPassageMs) {
    invUfo.actif = true;
    bool deGauche = (random(0, 2) == 0);
    invUfo.x = deGauche ? -18 : GAME_W;
    invUfo.vx = deGauche ? 1 : -1;
  }

  if (invUfo.actif) {
    invUfo.x += invUfo.vx * 1.3;
    int ux = (int)invUfo.x;
    spr.fillRoundRect(ux + 4, ufoY, 10, 4, 2, COL_ORANGE);
    spr.fillRoundRect(ux, ufoY + 3, 18, 4, 2, TFT_RED);
    if ((millis() / 120) % 2 == 0) {
      spr.drawPixel(ux + 4, ufoY + 5, TFT_YELLOW);
      spr.drawPixel(ux + 9, ufoY + 5, TFT_YELLOW);
      spr.drawPixel(ux + 14, ufoY + 5, TFT_YELLOW);
      jouerSon(950, 20, 12);
    }

if (!ufoMisActif && invUfo.x > 10 && invUfo.x < GAME_W - 28 && random(0, 100) < 4) {
ufoMisX = invUfo.x + 7;
ufoMisY = ufoY + 8;
ufoMisActif = true;
jouerSon(320, 50, 40);
}
if ((invUfo.vx > 0 && invUfo.x > GAME_W + 4) || (invUfo.vx < 0 && invUfo.x < -22)) {
invUfo.actif = false;
invUfo.prochainPassageMs = millis() + random(8000, 15000);
}
}
if (ufoMisActif) {
ufoMisY += 2.6;
int mx = (int)ufoMisX, my = (int)ufoMisY;
spr.fillRect(mx, my, 4, 8, COL_ORANGE);
spr.fillRect(mx + 1, my + 2, 2, 6, TFT_RED);
spr.fillRect(mx + 1, my + 8, 2, 2, TFT_YELLOW);
if (toucherBunkerCol(mx + 1, my + 9, 2) || toucherBunkerCol(mx + 2, my + 9, 2)) {
ufoMisActif = false;
jouerSon(200, 45, 25);
}
if (ufoMisY > GAME_H) ufoMisActif = false;
if (ufoMisActif && mx + 3 >= invJX && mx <= invJX + 16 && my + 9 >= GAME_H - 14) {
ufoMisActif = false;
vies--;
declencherExplosionCanon();
return;
}
}
if (!invLActif && millis() - lastAutoTirInv > 420) {
invLX = invJX + 7; invLY = GAME_H - 16; invLActif = true; lastAutoTirInv = millis();
jouerSon(1200, 25, 18);
}
if (invLActif) {
invLY -= 5.2;
spr.fillRect((int)invLX, (int)invLY, 2, 7, TFT_GREENYELLOW);
if (toucherBunkerCol((int)invLX, (int)invLY, 1)) {
invLActif = false;
}
if (invLActif && invUfo.actif && invLX >= invUfo.x && invLX <= invUfo.x + 18 && invLY <= ufoY + 7 && invLY >= ufoY) {
invLActif = false;
invUfo.actif = false;
ajouterExplosionEnnemi(invUfo.x + 9, ufoY + 4, TFT_RED, true);
jouerSon(1500, 90, 120);
invUfo.prochainPassageMs = millis() + random(9000, 16000);
const int NB_BONUS_UFO = 3;
int bonusUfo[NB_BONUS_UFO] = {100, 150, 300};
score += bonusUfo[random(0, NB_BONUS_UFO)];
}
if (invLY < TOP_BAR_H) invLActif = false;
}
dessinerBunkersCol();
float vitesseFlotte = 0.65 + ((invNiveau - 1) * 0.08);
if (vitesseFlotte > 1.35) vitesseFlotte = 1.35;
bool toucherBord = false, tousMorts = true;
for (int i = 0; i < INV_R * INV_C; i++) {
if (!invGrille[i].actif) continue;
tousMorts = false;
invGrille[i].x += invDir * vitesseFlotte;
if (invGrille[i].x < 4 || invGrille[i].x > GAME_W - 16) toucherBord = true;
}
if (toucherBord) {
invDir = -invDir;
for (int i = 0; i < INV_R * INV_C; i++) if (invGrille[i].actif) invGrille[i].y += 6;
}
for (int i = 0; i < INV_R * INV_C; i++) {
if (!invGrille[i].actif) continue;
int ax = (int)invGrille[i].x, ay = (int)invGrille[i].y;
dessinerAlienArcade(ax, ay, invGrille[i].type, invGrille[i].col, frameAlt);
if (ay + 8 >= BUNK_Y) {
for (int b = 0; b < NB_BUNKERS_COL; b++) {
if (ax + 12 >= BUNK_X[b] && ax <= BUNK_X[b] + BUNK_W) {
int maxRow = (ay + 8) - BUNK_Y;
if (maxRow > BUNK_H) maxRow = BUNK_H;
for (int r = 0; r < maxRow; r++)
for (int c = 0; c < BUNK_W; c++) invBunkers[b][r][c] = 0;
}
}
}
if (invLActif && invLX >= ax && invLX <= ax + 12 && invLY >= ay && invLY <= ay + 8) {
invLActif = false;
invGrille[i].actif = false;
ajouterExplosionEnnemi(ax + 6, ay + 4, invGrille[i].col, false);
jouerSon(750, 60, 35);
score += 20;
}
if (ay + 8 >= GAME_H - 14) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
}
}
if (!tousMorts && random(0, 100) < 9) {
int c = random(0, INV_R * INV_C);
if (invGrille[c].actif) {
for (int t = 0; t < MAX_TIRS_INV_E; t++) {
if (!invTirsE[t].actif) {
invTirsE[t].x = invGrille[c].x + 6;
invTirsE[t].y = invGrille[c].y + 9;
invTirsE[t].actif = true;
break;
}
}
}
}
for (int t = 0; t < MAX_TIRS_INV_E; t++) {
if (!invTirsE[t].actif) continue;
invTirsE[t].y += 3.2;
spr.fillRect((int)invTirsE[t].x, (int)invTirsE[t].y, 2, 6, TFT_RED);
if (toucherBunkerCol((int)invTirsE[t].x, (int)invTirsE[t].y + 5, 1)) {
invTirsE[t].actif = false;
}
if (invTirsE[t].y > GAME_H) invTirsE[t].actif = false;
if (invTirsE[t].actif && invTirsE[t].x >= invJX && invTirsE[t].x <= invJX + 16 && invTirsE[t].y >= GAME_H - 14) {
invTirsE[t].actif = false;
vies--;
declencherExplosionCanon();
return;
}
}
dessinerEtAnimerEffetsInv();
if (tousMorts) {
invNiveau++;
invTransitionNiv = true;
finTransInvMs = millis() + 1000;
jouerMelodieVictoire();
return;
}
spr.fillRect((int)invJX, GAME_H - 11, 16, 6, TFT_GREEN);
spr.fillRect((int)invJX + 6, GAME_H - 15, 4, 4, TFT_GREEN);
}
#endif