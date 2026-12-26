#ifndef DARTS_COL_H
#define DARTS_COL_H

// Centre et rayons des 5 anneaux concentriques (alternance Rouge / Blanc)
const int DT_CX = GAME_W / 2;
const int DT_CY = TOP_BAR_H + 84;

const int DT_R_10  = 58; // Anneau extérieur blanc : 10 pts
const int DT_R_20  = 46; // Anneau rouge : 20 pts
const int DT_R_30  = 35; // Anneau blanc : 30 pts
const int DT_R_50  = 23; // Anneau rouge : 50 pts
const int DT_R_100 = 11; // Cœur de cible blanc/rouge : 100 pts

// État du jeu de fléchettes (5 manches de 3 fléchettes)
int dtManche = 1;
const int DT_MAX_MANCHES = 5;
int dtFlechettesRestantes = 3;

// Curseur errant + Concentration 1s ([G]) + Tir ([D])
bool dtEnPauseResultat = false;
unsigned long dtFinPauseMs = 0;
unsigned long dtDebutPartieMs = 0;

float dtPhaseX = 0.0f;
float dtPhaseY = 1.2f;
float dtCurseurX = DT_CX;
float dtCurseurY = DT_CY;

bool dtFocusUtilise = false;
unsigned long dtFinFocusMs = 0;

bool lastGDt = false, lastDDt = false;
int dtDernierGain = 0;

// Fléchettes plantées sur la cible durant la manche en cours
struct FlechetteDt {
  int x, y;
  int points;
  bool active;
};
FlechetteDt dtPlantees[3];

EntreeScore topDarts[MAX_TOP_SCORES];

int calculerPointsCibleDt(int x, int y) {
  float d = hypot(x - DT_CX, y - DT_CY);
  if (d <= DT_R_100) return 100;
  if (d <= DT_R_50)  return 50;
  if (d <= DT_R_30)  return 30;
  if (d <= DT_R_20)  return 20;
  if (d <= DT_R_10)  return 10;
  return 0;
}

void preparerNouveauLancerDt() {
  dtEnPauseResultat = false;
  dtFocusUtilise = false;
  dtFinFocusMs = 0;
  // Démarre avec des phases aléatoires pour que chaque lancer soit imprévisible
  dtPhaseX = random(0, 628) / 100.0f;
  dtPhaseY = random(0, 628) / 100.0f;
}

void initMancheDarts(int manche) {
  dtManche = manche;
  dtFlechettesRestantes = 3;
  dtDernierGain = 0;
  for (int i = 0; i < 3; i++) {
    dtPlantees[i].active = false;
  }
  preparerNouveauLancerDt();
}

void dessinerCibleClaireDt() {
  // Anneaux concentriques alternés Blanc et Rouge haute lisibilité
  spr.fillCircle(DT_CX, DT_CY, DT_R_10,  TFT_WHITE);
  spr.fillCircle(DT_CX, DT_CY, DT_R_20,  TFT_RED);
  spr.fillCircle(DT_CX, DT_CY, DT_R_30,  TFT_WHITE);
  spr.fillCircle(DT_CX, DT_CY, DT_R_50,  TFT_RED);
  spr.fillCircle(DT_CX, DT_CY, DT_R_100, TFT_WHITE);
  spr.drawCircle(DT_CX, DT_CY, DT_R_100, TFT_RED);
  spr.drawCircle(DT_CX, DT_CY, DT_R_10,  COL_GREY);

  spr.setTextSize(1);

  // 100 au centre
  spr.setTextColor(TFT_RED);
  spr.setCursor(DT_CX - 8, DT_CY - 3);
  spr.print("100");

  // 50
  spr.setTextColor(TFT_WHITE);
  spr.setCursor(DT_CX - 5, DT_CY - 20);
  spr.print("50");
  spr.setCursor(DT_CX - 5, DT_CY + 14);
  spr.print("50");

  // 30
  spr.setTextColor(TFT_RED);
  spr.setCursor(DT_CX - 5, DT_CY - 32);
  spr.print("30");
  spr.setCursor(DT_CX - 5, DT_CY + 26);
  spr.print("30");

  // 20
  spr.setTextColor(TFT_WHITE);
  spr.setCursor(DT_CX - 5, DT_CY - 43);
  spr.print("20");
  spr.setCursor(DT_CX - 5, DT_CY + 37);
  spr.print("20");

  // 10
  spr.setTextColor(TFT_BLACK);
  spr.setCursor(DT_CX - 5, DT_CY - 55);
  spr.print("10");
  spr.setCursor(DT_CX - 5, DT_CY + 49);
  spr.print("10");
}

void dessinerFlechettePlanteeDt(int px, int py) {
  spr.drawLine(px + 1, py + 1, px + 13, py - 11, TFT_BLACK);
  spr.drawLine(px,     py + 1, px + 12, py - 11, TFT_BLACK);

  spr.fillCircle(px, py, 2, TFT_BLACK);
  spr.drawPixel(px, py, TFT_YELLOW);

  spr.drawLine(px, py, px + 12, py - 12, TFT_WHITE);
  spr.drawLine(px + 1, py, px + 13, py - 12, TFT_CYAN);

  spr.fillTriangle(px + 9, py - 9, px + 15, py - 16, px + 16, py - 10, TFT_CYAN);
  spr.fillTriangle(px + 9, py - 9, px + 10, py - 16, px + 15, py - 16, TFT_YELLOW);
  spr.drawLine(px + 10, py - 16, px + 16, py - 10, TFT_BLACK);
}

void resetDarts() {
  score = 0;
  dtDebutPartieMs = millis();
  lastGDt = false;
  lastDDt = false;

  initMancheDarts(1);

  gameOver = false;
  recordBattu = false;
  chargerTop10("dart", topDarts);
}

void boucleDarts() {
  if (gameOver) { gererEcranGameOver("dart", topDarts, resetDarts); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();

  // HUD supérieur : Score total + Manche en cours
  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
  spr.setCursor(74, 7); spr.setTextColor(TFT_CYAN); spr.print("M:"); spr.print(dtManche); spr.print("/"); spr.print(DT_MAX_MANCHES);
  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, COL_DARKBG);

  // --- 1. DESSIN DE LA CIBLE CONCENTRIQUE ---
  dessinerCibleClaireDt();

  // --- 2. INDICATEUR DES FLÉCHETTES RESTANTES EN BAS À GAUCHE ---
  for (int f = 0; f < dtFlechettesRestantes; f++) {
    int fx = 6 + (f * 11);
    int fy = GAME_H - 12;
    spr.drawLine(fx, fy + 6, fx + 6, fy, TFT_WHITE);
    spr.fillTriangle(fx + 4, fy + 2, fx + 8, fy - 2, fx + 8, fy + 3, TFT_CYAN);
  }

  // --- 3. FLÉCHETTES DÉJÀ PLANTÉES SUR LA CIBLE ---
  for (int i = 0; i < 3; i++) {
    if (dtPlantees[i].active) {
      dessinerFlechettePlanteeDt(dtPlantees[i].x, dtPlantees[i].y);
    }
  }

  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);
  bool clicG = (g && !lastGDt) && (maintenant - dtDebutPartieMs > 300);
  bool clicD = (d && !lastDDt) && (maintenant - dtDebutPartieMs > 300);
  lastGDt = g;
  lastDDt = d;

  // --- 4. MOUVEMENT ERRANT DU CURSEUR + CONCENTRATION 1s ([G]) + TIR ([D]) ---
  if (!dtEnPauseResultat) {
    // [G] active le ralentissement pendant 1 seconde (1 fois par lancer)
    if (clicG && !dtFocusUtilise) {
      dtFocusUtilise = true;
      dtFinFocusMs = maintenant + 1000;
      jouerSon(580, 40, 25);
    }

    bool enFocus = (maintenant < dtFinFocusMs);
    float facteurVitesse = enFocus ? 0.25f : 1.0f;
    float vitBase = (0.042f + (dtManche * 0.006f)) * facteurVitesse;

    // Trajectoire errante de Lissajous à fréquences incommensurables (imprévisible)
    dtPhaseX += vitBase;
    dtPhaseY += vitBase * 1.37f;

    float amp = DT_R_10 + 4.0f;
    dtCurseurX = DT_CX + (sin(dtPhaseX) * 0.68f + cos(dtPhaseX * 1.73f) * 0.32f) * amp;
    dtCurseurY = DT_CY + (cos(dtPhaseY) * 0.68f + sin(dtPhaseY * 1.41f) * 0.32f) * amp;

    int cx = (int)dtCurseurX;
    int cy = (int)dtCurseurY;

    // Réticule de visée haute visibilité (noir + vert, ou cyan en mode concentration)
    uint16_t colVis = enFocus ? TFT_CYAN : TFT_GREEN;
    spr.drawCircle(cx, cy, 6, TFT_BLACK);
    spr.drawCircle(cx, cy, 5, colVis);
    spr.drawFastHLine(cx - 8, cy, 17, TFT_BLACK);
    spr.drawFastVLine(cx, cy - 8, 17, TFT_BLACK);
    spr.drawFastHLine(cx - 7, cy, 15, colVis);
    spr.drawFastVLine(cx, cy - 7, 15, colVis);

    // Indication des commandes en bas à droite
    spr.setTextSize(1);
    spr.setCursor(44, GAME_H - 14);
    if (enFocus) {
      spr.setTextColor(TFT_CYAN);
      spr.print("FOCUS! [D]TIR");
    } else if (!dtFocusUtilise) {
      spr.setTextColor(TFT_GREEN);
      spr.print("[G]LENT [D]TIR");
    } else {
      spr.setTextColor(TFT_YELLOW);
      spr.print("[D] TIRER!");
    }

    // [D] envoie immédiatement la fléchette !
    if (clicD) {
      int pts = calculerPointsCibleDt(cx, cy);
      dtDernierGain = pts;
      score += pts;

      int idxFleche = 3 - dtFlechettesRestantes;
      if (idxFleche >= 0 && idxFleche < 3) {
        dtPlantees[idxFleche].x = cx;
        dtPlantees[idxFleche].y = cy;
        dtPlantees[idxFleche].points = pts;
        dtPlantees[idxFleche].active = true;
      }

      dtFlechettesRestantes--;
      dtEnPauseResultat = true;
      dtFinPauseMs = maintenant + 750;

      if (pts == 100) jouerMelodieVictoire();
      else if (pts > 0) jouerSon(950, 50, 35);
      else jouerSon(180, 70, 50);
    }
  } else {
    // Affichage du gain juste après le lancer
    spr.setTextSize(1);
    spr.setCursor(54, GAME_H - 14);
    if (dtDernierGain == 100) {
      spr.setTextColor(TFT_YELLOW);
      spr.print("BULL +100!");
    } else if (dtDernierGain > 0) {
      spr.setTextColor(TFT_GREEN);
      spr.print("+"); spr.print(dtDernierGain); spr.print(" PTS");
    } else {
      spr.setTextColor(TFT_RED);
      spr.print("RATE!");
    }

    if (maintenant >= dtFinPauseMs) {
      if (dtFlechettesRestantes > 0) {
        preparerNouveauLancerDt();
      } else if (dtManche < DT_MAX_MANCHES) {
        initMancheDarts(dtManche + 1);
      } else {
        gameOver = true;
        tempsGameOverMs = millis();
        jouerMelodieVictoire();
        return;
      }
    }
  }
}
#endif
