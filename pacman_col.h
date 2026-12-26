#ifndef PACMAN_COL_H
#define PACMAN_COL_H

#define PC_W 15
#define PC_H 21
#define PC_T 9
#define PC_OX 0
#define PC_OY 34

const uint8_t PC_MAP[PC_H][PC_W] = {
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,3,2,2,2,2,2,1,2,2,2,2,2,3,1},
  {1,2,1,1,2,1,2,1,2,1,2,1,1,2,1},
  {1,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
  {1,2,1,1,2,1,1,1,1,1,2,1,1,2,1},
  {1,2,2,2,2,2,2,1,2,2,2,2,2,2,1},
  {1,1,1,1,2,1,0,0,0,1,2,1,1,1,1},
  {0,0,0,1,2,1,0,1,0,1,2,1,0,0,0},
  {1,1,1,1,2,1,0,1,0,1,2,1,1,1,1},
  {0,0,0,0,2,0,0,0,0,0,2,0,0,0,0},
  {1,1,1,1,2,1,1,1,1,1,2,1,1,1,1},
  {0,0,0,1,2,0,0,0,0,0,2,1,0,0,0},
  {1,1,1,1,2,1,1,1,1,1,2,1,1,1,1},
  {1,2,2,2,2,2,2,1,2,2,2,2,2,2,1},
  {1,2,1,1,2,1,2,1,2,1,2,1,1,2,1},
  {1,2,2,1,2,2,2,0,2,2,2,1,2,2,1},
  {1,1,2,1,2,1,1,1,1,1,2,1,2,1,1},
  {1,2,2,2,2,2,2,1,2,2,2,2,2,2,1},
  {1,2,1,1,1,1,2,1,2,1,1,1,1,2,1},
  {1,3,2,2,2,2,2,2,2,2,2,2,2,3,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

uint8_t pcGrille[PC_H][PC_W];

float pcFX = 7.0, pcFY = 15.0;
int pcDir = 1, pcNext = 1;

struct FantCol {
  float fx, fy;
  int dir;
  int lastCaseX, lastCaseY;
  uint16_t col;
  int agressivite;
};
const int NB_FANT_COL = 4;
FantCol pcFant[NB_FANT_COL];

int pcPastilles = 0, pcNiveau = 1;
EntreeScore topPacman[MAX_TOP_SCORES];
unsigned long finSuperCol = 0;
bool lastGPc = HIGH, lastDPc = HIGH;

// Transition de 1 seconde entre deux niveaux
bool pcTransitionNiv = false;
unsigned long finTransPcMs = 0;

// Chronomètres de détection du double-clic pour le demi-tour rapide
unsigned long lastClickGMs = 0;
unsigned long lastClickDMs = 0;
const unsigned long DELAI_DOUBLE_CLIC_PC = 280;

void initLabCol() {
  pcPastilles = 0;
  for (int y = 0; y < PC_H; y++) {
    for (int x = 0; x < PC_W; x++) {
      pcGrille[y][x] = PC_MAP[y][x];
      if (pcGrille[y][x] == 2 || pcGrille[y][x] == 3) pcPastilles++;
    }
  }
}

void resetPersoCol() {
  const int F_BLINKY = 0;
  const int F_INKY   = 1;
  const int F_PINKY  = 2;
  const int F_CLYDE  = 3;

  pcFX = 7.0; pcFY = 15.0;
  pcDir = 1; pcNext = 1;
  lastClickGMs = 0; lastClickDMs = 0;

  pcFant[F_BLINKY] = {6.0, 9.0,  0, -1, -1, TFT_RED,    80};
  pcFant[F_INKY]   = {8.0, 9.0,  2, -1, -1, TFT_CYAN,   60};
  pcFant[F_PINKY]  = {6.0, 11.0, 1, -1, -1, COL_PURPLE, 70};
  pcFant[F_CLYDE]  = {8.0, 11.0, 3, -1, -1, COL_ORANGE, 35};
  finSuperCol = 0;
}

void resetPacman() {
  score = 0; vies = 3; pcNiveau = 1;
  gameOver = false; recordBattu = false;
  pcTransitionNiv = false;
  chargerTop10("pac", topPacman);
  initLabCol();
  resetPersoCol();
}

bool pcLibre(int nx, int ny) {
  if (nx < 0 || nx >= PC_W) return true;
  if (ny < 0 || ny >= PC_H) return false;
  return pcGrille[ny][nx] != 1;
}

void bouclePacman() {
  if (gameOver) { gererEcranGameOver("pac", topPacman, resetPacman); return; }
  if (verifierQuitterEnPartie()) return;

  // HUD supérieur : Score à gauche et Pac-Man (Vies) à droite
  spr.setTextSize(1);
  spr.setCursor(4, 7);
  spr.setTextColor(TFT_WHITE, COL_DARKBG);
  spr.print("S:"); spr.print(score);

  for (int v = 0; v < vies; v++) {
    int px = 100 - (v * 10); // Positions X = 100, 90, 80 (juste à gauche de la batterie)
    spr.fillCircle(px, 10, 4, TFT_YELLOW);                                      // Corps jaune
    spr.fillTriangle(px, 10, px + 4, 7, px + 4, 13, COL_DARKBG);                // Bouche ouverte (couleur du bandeau)
  }

  if (pcTransitionNiv) {
    spr.setTextSize(2);
    spr.setTextColor(TFT_CYAN);
    spr.setCursor(18, 105);
    spr.print("NIVEAU ");
    spr.setTextColor(TFT_YELLOW);
    spr.print(pcNiveau);
    spr.setTextSize(1);

    if (millis() > finTransPcMs) {
      pcTransitionNiv = false;
      initLabCol();
      resetPersoCol();
    }
    return;
  }

  const int NB_DIRS = 4;
  const int dx[NB_DIRS] = {0, 1, 0, -1};
  const int dy[NB_DIRS] = {-1, 0, 1, 0};

  int cx = (int)round(pcFX);
  int cy = (int)round(pcFY);

  bool cg = digitalRead(BTN_G), cd = digitalRead(BTN_D);

  if (cg == LOW && lastGPc == HIGH) {
    unsigned long maintenant = millis();
    if (maintenant - lastClickGMs < DELAI_DOUBLE_CLIC_PC) {
      int dirOpposee = (pcDir + 2) % 4;
      if (pcLibre(cx + dx[dirOpposee], cy + dy[dirOpposee])) {
        pcDir = dirOpposee;
        pcNext = dirOpposee;
        jouerSon(520, 30, 15);
      }
      lastClickGMs = 0;
    } else {
      pcNext = (pcDir + 3) % 4;
      lastClickGMs = maintenant;
    }
    lastClickDMs = 0;
  }

  if (cd == LOW && lastDPc == HIGH) {
    unsigned long maintenant = millis();
    if (maintenant - lastClickDMs < DELAI_DOUBLE_CLIC_PC) {
      int dirOpposee = (pcDir + 2) % 4;
      if (pcLibre(cx + dx[dirOpposee], cy + dy[dirOpposee])) {
        pcDir = dirOpposee;
        pcNext = dirOpposee;
        jouerSon(520, 30, 15);
      }
      lastClickDMs = 0;
    } else {
      pcNext = (pcDir + 1) % 4;
      lastClickDMs = maintenant;
    }
    lastClickGMs = 0;
  }

  lastGPc = cg;
  lastDPc = cd;

  float vitPac = 0.055 + ((pcNiveau - 1) * 0.004);
  if (vitPac > 0.085) vitPac = 0.085;

  if (pcNext != pcDir) {
    bool demiTour = (pcNext == (pcDir + 2) % 4);
    if (demiTour) {
      pcDir = pcNext;
    } else if (abs(pcFX - cx) < 0.16 && abs(pcFY - cy) < 0.16) {
      if (pcLibre(cx + dx[pcNext], cy + dy[pcNext])) {
        pcFX = (float)cx;
        pcFY = (float)cy;
        pcDir = pcNext;
      }
    }
  }

  float nextFX = pcFX + dx[pcDir] * vitPac;
  float nextFY = pcFY + dy[pcDir] * vitPac;

  int cibleX = cx + dx[pcDir];
  int cibleY = cy + dy[pcDir];
  if (!pcLibre(cibleX, cibleY)) {
    if (pcDir == 0 && nextFY < cy) nextFY = cy;
    if (pcDir == 1 && nextFX > cx) nextFX = cx;
    if (pcDir == 2 && nextFY > cy) nextFY = cy;
    if (pcDir == 3 && nextFX < cx) nextFX = cx;
  }

  pcFX = nextFX;
  pcFY = nextFY;

  if (pcFX < -0.5) pcFX += PC_W;
  if (pcFX >= PC_W - 0.5) pcFX -= PC_W;

  int casePacX = (int)round(pcFX);
  int casePacY = (int)round(pcFY);
  if (casePacX >= 0 && casePacX < PC_W && casePacY >= 0 && casePacY < PC_H) {
    if (pcGrille[casePacY][casePacX] == 2) {
      pcGrille[casePacY][casePacX] = 0;
      score += 10;
      pcPastilles--;
      jouerSon(700, 25, 12);
    } else if (pcGrille[casePacY][casePacX] == 3) {
      pcGrille[casePacY][casePacX] = 0;
      score += 50;
      pcPastilles--;
      jouerSon(1150, 70, 70);
      unsigned long dureeSuper = 7000 - ((pcNiveau - 1) * 500);
      if (dureeSuper < 3500) dureeSuper = 3500;
      finSuperCol = millis() + dureeSuper;
    }
  }

  bool chasse = (millis() < finSuperCol);
  float vitBaseFant = 0.044 + ((pcNiveau - 1) * 0.005);
  if (vitBaseFant > 0.080) vitBaseFant = 0.080;
  float vitFant = chasse ? (vitBaseFant * 0.70) : vitBaseFant;

  for (int f = 0; f < NB_FANT_COL; f++) {
    int fcx = (int)round(pcFant[f].fx);
    int fcy = (int)round(pcFant[f].fy);

    if (abs(pcFant[f].fx - fcx) < 0.09 && abs(pcFant[f].fy - fcy) < 0.09) {
      if (fcx != pcFant[f].lastCaseX || fcy != pcFant[f].lastCaseY) {
        pcFant[f].fx = (float)fcx;
        pcFant[f].fy = (float)fcy;
        pcFant[f].lastCaseX = fcx;
        pcFant[f].lastCaseY = fcy;

        int vd[NB_DIRS], nv = 0;
        int opp = (pcFant[f].dir + 2) % 4;
        for (int d = 0; d < NB_DIRS; d++) {
          if (d != opp && pcLibre(fcx + dx[d], fcy + dy[d])) vd[nv++] = d;
        }
        if (nv == 0 && pcLibre(fcx + dx[opp], fcy + dy[opp])) vd[nv++] = opp;

        if (nv > 0) {
          int ch = vd[random(0, nv)];
          if (nv > 1 && random(0, 100) < pcFant[f].agressivite) {
            int bd = chasse ? -1 : 9999;
            for (int k = 0; k < nv; k++) {
              int d = vd[k];
              int dist = abs((fcx + dx[d]) - casePacX) + abs((fcy + dy[d]) - casePacY);
              if ((!chasse && dist < bd) || (chasse && dist > bd)) {
                bd = dist;
                ch = d;
              }
            }
          }
          pcFant[f].dir = ch;
        }
      }
    }

    pcFant[f].fx += dx[pcFant[f].dir] * vitFant;
    pcFant[f].fy += dy[pcFant[f].dir] * vitFant;

    if (pcFant[f].fx < -0.5) pcFant[f].fx += PC_W;
    if (pcFant[f].fx >= PC_W - 0.5) pcFant[f].fx -= PC_W;

    if (hypot(pcFant[f].fx - pcFX, pcFant[f].fy - pcFY) < 0.65) {
      if (chasse) {
        score += 100;
        jouerSon(1400, 85, 80);
        pcFant[f].fx = 7.0;
        pcFant[f].fy = 9.0;
        pcFant[f].lastCaseX = -1;
      } else {
        vies--;
        jouerSonGameOver();
        if (vies <= 0) {
          gameOver = true;
          tempsGameOverMs = millis();
        } else {
          delay(400);
          resetPersoCol();
          return;
        }
      }
    }
  }

  if (pcPastilles <= 0) {
    pcNiveau++;
    pcTransitionNiv = true;
    finTransPcMs = millis() + 1000;
    jouerMelodieVictoire();
    return;
  }

  for (int y = 0; y < PC_H; y++) {
    for (int x = 0; x < PC_W; x++) {
      int px = PC_OX + x * PC_T, py = PC_OY + y * PC_T;
      if (pcGrille[y][x] == 1) {
        if (y > 0 && pcGrille[y - 1][x] != 1) spr.drawFastHLine(px, py, PC_T, TFT_BLUE);
        if (y < PC_H - 1 && pcGrille[y + 1][x] != 1) spr.drawFastHLine(px, py + PC_T - 1, PC_T, TFT_BLUE);
        if (x > 0 && pcGrille[y][x - 1] != 1) spr.drawFastVLine(px, py, PC_T, TFT_BLUE);
        if (x < PC_W - 1 && pcGrille[y][x + 1] != 1) spr.drawFastVLine(px + PC_T - 1, py, PC_T, TFT_BLUE);
      } else if (pcGrille[y][x] == 2) {
        spr.fillCircle(px + 4, py + 4, 1, COL_ORANGE);
      } else if (pcGrille[y][x] == 3 && ((millis() / 150) % 2 == 0)) {
        spr.fillCircle(px + 4, py + 4, 3, TFT_WHITE);
      }
    }
  }

  int pmX = (int)(PC_OX + pcFX * PC_T + 4);
  int pmY = (int)(PC_OY + pcFY * PC_T + 4);
  spr.fillCircle(pmX, pmY, 4, TFT_YELLOW);
  if ((millis() / 100) % 2 == 0) {
    if (pcDir == 0) spr.fillTriangle(pmX, pmY, pmX - 3, pmY - 5, pmX + 3, pmY - 5, TFT_BLACK);
    if (pcDir == 1) spr.fillTriangle(pmX, pmY, pmX + 5, pmY - 3, pmX + 5, pmY + 3, TFT_BLACK);
    if (pcDir == 2) spr.fillTriangle(pmX, pmY, pmX - 3, pmY + 5, pmX + 3, pmY + 5, TFT_BLACK);
    if (pcDir == 3) spr.fillTriangle(pmX, pmY, pmX - 5, pmY - 3, pmX - 5, pmY + 3, TFT_BLACK);
  }

  for (int f = 0; f < NB_FANT_COL; f++) {
    int fx = (int)(PC_OX + pcFant[f].fx * PC_T + 1);
    int fy = (int)(PC_OY + pcFant[f].fy * PC_T + 1);
    uint16_t fc = chasse ? (((millis() / 120) % 2 == 0) ? TFT_BLUE : TFT_WHITE) : pcFant[f].col;
spr.fillRoundRect(fx, fy, 7, 7, 3, fc);
spr.fillRect(fx, fy + 4, 7, 3, fc);
spr.drawPixel(fx + 2, fy + 2, TFT_WHITE);
spr.drawPixel(fx + 5, fy + 2, TFT_WHITE);
}
}
#endif