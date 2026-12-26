#ifndef FLAPPY_COL_H
#define FLAPPY_COL_H

float flappyY = 110.0f, flappyVY = 0.0f;
const int OIS_X = 28;
const int OIS_W = 19; // Taille x1.5 (13 -> 19)
const int OIS_H = 18; // Taille x1.5 (12 -> 18)

struct TuyauCol { float x; int gapY; bool passe; };
const int NB_TUYAUX_COL = 2;
TuyauCol tuyaux[NB_TUYAUX_COL];
const int TUYAU_W = 22;
const int TUYAU_GAP = 68; // Légèrement ajusté pour l'oiseau agrandi
EntreeScore topFlappy[MAX_TOP_SCORES];
bool lastSautFlappy = HIGH;

// Défilements cumulés des 4 couches du décor parallaxe
float scrollNuagesFlap = 0.0f;
float scrollMontagnesFlap = 0.0f;
float scrollArbresFlap = 0.0f;
float scrollCollinesFlap = 0.0f;
float scrollSolFlap = 0.0f;

// Palette de dégradé de vert pour les tuyaux 3D
const int NB_NUANCES_VERT = 6;
const uint16_t DEGRADE_VERT[NB_NUANCES_VERT] = {
  0x9FE0, // Vert très clair (reflet spéculaire)
  0x4FE0, // Vert lime lumineux
  0x07E0, // Vert pur
  0x05E0, // Vert moyen
  0x0420, // Vert sombre
  0x0260  // Vert très foncé (ombre cylindrique)
};

void dessinerDecorParallaxeFlappy(int solY) {
  uint16_t colCiel = 0x5DFF;
  spr.fillRect(0, TOP_BAR_H, GAME_W, solY - TOP_BAR_H, colCiel);

  // --- PLAN 4 (le plus lent) : Nuages blancs ---
  const int PERIODE_NUAGES = 180;
  int offNuage = (int)scrollNuagesFlap % PERIODE_NUAGES;
  for (int base = -offNuage; base < GAME_W + 40; base += PERIODE_NUAGES) {
    spr.fillCircle(base + 18, TOP_BAR_H + 22, 8, TFT_WHITE);
    spr.fillCircle(base + 28, TOP_BAR_H + 20, 10, TFT_WHITE);
    spr.fillCircle(base + 38, TOP_BAR_H + 23, 7, TFT_WHITE);
    spr.fillRect(base + 16, TOP_BAR_H + 22, 24, 8, TFT_WHITE);

    spr.fillCircle(base + 102, TOP_BAR_H + 38, 6, TFT_WHITE);
    spr.fillCircle(base + 111, TOP_BAR_H + 36, 8, TFT_WHITE);
    spr.fillCircle(base + 120, TOP_BAR_H + 39, 6, TFT_WHITE);
    spr.fillRect(base + 101, TOP_BAR_H + 38, 20, 6, TFT_WHITE);
  }

  // --- PLAN 3 : Montagnes stylisées avec neiges éternelles ---
  const int PERIODE_MONT = 160;
  int offMont = (int)scrollMontagnesFlap % PERIODE_MONT;
  uint16_t colMont1 = 0x5B95;
  uint16_t colMont2 = 0x426F;

  for (int base = -offMont; base < GAME_W + 80; base += PERIODE_MONT) {
    int m1X = base + 35;
    int m1Top = solY - 92;
    spr.fillTriangle(m1X - 42, solY, m1X, m1Top, m1X + 42, solY, colMont1);
    spr.fillTriangle(m1X - 11, m1Top + 24, m1X, m1Top, m1X + 11, m1Top + 24, TFT_WHITE);

    int m2X = base + 112;
    int m2Top = solY - 72;
    spr.fillTriangle(m2X - 36, solY, m2X, m2Top, m2X + 36, solY, colMont2);
    spr.fillTriangle(m2X - 9, m2Top + 18, m2X, m2Top, m2X + 9, m2Top + 18, 0xDEFB);
  }

  // --- PLAN 2 : Arbres stylisés ---
  const int PERIODE_ARBRES = 120;
  int offArbre = (int)scrollArbresFlap % PERIODE_ARBRES;
  uint16_t troncCol = 0x7A00;
  uint16_t feuillageFonce = 0x1B83;
  uint16_t feuillageClair = 0x2CE5;

  for (int base = -offArbre; base < GAME_W + 40; base += PERIODE_ARBRES) {
    int a1 = base + 18;
    spr.fillRect(a1 - 2, solY - 26, 4, 12, troncCol);
    spr.fillTriangle(a1 - 10, solY - 24, a1, solY - 46, a1 + 10, solY - 24, feuillageFonce);
    spr.fillTriangle(a1 - 8, solY - 34, a1, solY - 52, a1 + 8, solY - 34, feuillageClair);

    int a2 = base + 58;
    spr.fillRect(a2 - 2, solY - 24, 4, 12, troncCol);
    spr.fillCircle(a2, solY - 32, 10, feuillageFonce);
    spr.fillCircle(a2 - 2, solY - 34, 7, feuillageClair);

    int a3 = base + 96;
    spr.fillRect(a3 - 1, solY - 22, 3, 10, troncCol);
    spr.fillTriangle(a3 - 8, solY - 20, a3, solY - 40, a3 + 8, solY - 20, feuillageClair);
  }

  // --- PLAN 1 (juste derrière les tuyaux) : Collines vallonnées ---
  const int PERIODE_COLLINE = 90;
  int offColline = (int)scrollCollinesFlap % PERIODE_COLLINE;
  uint16_t colColline = 0x35C6;
  uint16_t colBordColline = 0x5EE9;

  for (int base = -offColline; base < GAME_W + 60; base += PERIODE_COLLINE) {
    spr.fillCircle(base + 22, solY + 4, 24, colColline);
    spr.drawCircle(base + 22, solY + 4, 24, colBordColline);
    spr.fillCircle(base + 66, solY + 8, 22, colColline);
    spr.drawCircle(base + 66, solY + 8, 22, colBordColline);
  }
}

void dessinerSolFlappy(int solY) {
  spr.fillRect(0, solY, GAME_W, 3, TFT_GREENYELLOW);
  spr.fillRect(0, solY + 3, GAME_W, 5, 0x0320);

  int offSol = (int)scrollSolFlap % 12;
  for (int x = -offSol; x < GAME_W + 12; x += 12) {
    spr.drawLine(x, solY, x - 3, solY + 2, 0x05E0);
  }
}

void dessinerTuyau3D(int tx, int yTop, int hauteur, bool rebordEnBas) {
  if (hauteur <= 0) return;

  for (int dx = 0; dx < TUYAU_W; dx++) {
    int idxCouleur = map(dx, 0, TUYAU_W - 1, 0, NB_NUANCES_VERT - 1);
    spr.drawFastVLine(tx + dx, yTop, hauteur, DEGRADE_VERT[idxCouleur]);
  }
  spr.drawFastVLine(tx, yTop, hauteur, 0x0140);
  spr.drawFastVLine(tx + TUYAU_W - 1, yTop, hauteur, 0x0140);

  int rebordH = 7;
  int rebordY = rebordEnBas ? (yTop + hauteur - rebordH) : yTop;
  int rebordX = tx - 2;
  int rebordW = TUYAU_W + 4;

  for (int dx = 0; dx < rebordW; dx++) {
    int idxCouleur = map(dx, 0, rebordW - 1, 0, NB_NUANCES_VERT - 1);
    spr.drawFastVLine(rebordX + dx, rebordY, rebordH, DEGRADE_VERT[idxCouleur]);
  }
  spr.drawRect(rebordX, rebordY, rebordW, rebordH, 0x0140);
}

void initTuyauCol(int idx, float startX) {
  tuyaux[idx].x = startX;
  tuyaux[idx].gapY = random(TOP_BAR_H + 24, GAME_H - TUYAU_GAP - 24);
  tuyaux[idx].passe = false;
}

void resetFlappy() {
  const int T0 = 0; const int T1 = 1;
  flappyY = 105.0f; flappyVY = 0.0f;
  score = 0; gameOver = false; recordBattu = false; lastSautFlappy = HIGH;

  scrollNuagesFlap = 0.0f;
  scrollMontagnesFlap = 0.0f;
  scrollArbresFlap = 0.0f;
  scrollCollinesFlap = 0.0f;
  scrollSolFlap = 0.0f;

  chargerTop10("flap", topFlappy);
  initTuyauCol(T0, GAME_W + 20);
  initTuyauCol(T1, GAME_W + 20 + 95);
}

void boucleFlappy() {
  if (gameOver) { gererEcranGameOver("flap", topFlappy, resetFlappy); return; }
  if (verifierQuitterEnPartie()) return;

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
  int solY = GAME_H - 8;

  dessinerDecorParallaxeFlappy(solY);
  dessinerSolFlappy(solY);

  // Impulsion légèrement renforcée (-3.4 au lieu de -2.8)
  bool btnSaut = (digitalRead(BTN_G) == LOW || digitalRead(BTN_D) == LOW);
  if (btnSaut && lastSautFlappy == HIGH) {
    flappyVY = -3.4f;
    jouerSon(750, 45, 25);
  }
  lastSautFlappy = btnSaut ? LOW : HIGH;

  // Gravité légèrement augmentée (0.27 au lieu de 0.20)
  flappyVY += 0.27f;
  if (flappyVY > 5.4f) flappyVY = 5.4f;
  flappyY += flappyVY;

  bool crash = false;
  if (flappyY < TOP_BAR_H + 2) { flappyY = TOP_BAR_H + 2; flappyVY = 0; }
  if (flappyY + OIS_H >= solY) crash = true;

  float vit = 1.8f + (score * 0.03f);
  if (vit > 3.2f) vit = 3.2f;

  scrollNuagesFlap    += vit * 0.14f;
  scrollMontagnesFlap += vit * 0.30f;
  scrollArbresFlap    += vit * 0.55f;
  scrollCollinesFlap  += vit * 0.80f;
  scrollSolFlap       += vit;

  for (int i = 0; i < NB_TUYAUX_COL; i++) {
    tuyaux[i].x -= vit;
    if (tuyaux[i].x + TUYAU_W < 0) initTuyauCol(i, tuyaux[(i + 1) % NB_TUYAUX_COL].x + 95);

    if (!tuyaux[i].passe && tuyaux[i].x + TUYAU_W < OIS_X) {
      tuyaux[i].passe = true;
      score++;
      jouerSon(1100, 60, 40);
    }

    int tx = (int)tuyaux[i].x;
    int hBas = tuyaux[i].gapY;
    int bHaut = tuyaux[i].gapY + TUYAU_GAP;

    if (hBas > TOP_BAR_H) {
      dessinerTuyau3D(tx, TOP_BAR_H, hBas - TOP_BAR_H, true);
    }
    if (bHaut < solY) {
      dessinerTuyau3D(tx, bHaut, solY - bHaut, false);
    }

    // Hitbox adaptée à la taille x1.5 de l'oiseau (avec petite marge de tolérance de 2px)
    if (OIS_X + OIS_W - 2 >= tx && OIS_X + 2 <= tx + TUYAU_W) {
      if ((int)flappyY + 2 < hBas || (int)flappyY + OIS_H - 2 > bHaut) crash = true;
    }
  }

  // Dessin de l'oiseau agrandi x1.5 (19x18 pixels) avec contour noir
  int by = (int)flappyY;
  spr.fillRoundRect(OIS_X, by, OIS_W, OIS_H, 7, TFT_YELLOW);
  spr.drawRoundRect(OIS_X, by, OIS_W, OIS_H, 7, TFT_BLACK);

  // Œil blanc avec pupille noire
  spr.fillCircle(OIS_X + 13, by + 6, 3, TFT_WHITE);
  spr.drawCircle(OIS_X + 13, by + 6, 3, TFT_BLACK);
  spr.fillRect(OIS_X + 14, by + 5, 2, 2, TFT_BLACK);

  // Bec orange double lèvre
  spr.fillTriangle(OIS_X + 18, by + 7, OIS_X + 24, by + 10, OIS_X + 18, by + 13, COL_ORANGE);
  spr.drawLine(OIS_X + 18, by + 10, OIS_X + 23, by + 10, TFT_BLACK);

  // Aile blanche animée selon la montée ou la descente
  int aileY = by + (flappyVY < 0 ? 9 : 5);
  spr.fillRoundRect(OIS_X + 3, aileY, 9, 6, 3, TFT_WHITE);
  spr.drawRoundRect(OIS_X + 3, aileY, 9, 6, 3, TFT_BLACK);

  if (crash) {
    gameOver = true;
    tempsGameOverMs = millis();
    jouerSonGameOver();
  }
}
#endif
