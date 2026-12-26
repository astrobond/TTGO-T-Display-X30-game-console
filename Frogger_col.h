#ifndef FROGGER_COL_H
#define FROGGER_COL_H

#define FRG_COLS 9
#define FRG_ROWS 13
#define FRG_T 15
#define FRG_OX 0
#define FRG_OY 28

float frgX = 60.0f;
int frgRow = 12;
int frgMaxRowAtteinte = 12;
int frgDir = 0; // 0=Haut, 1=Droite, 2=Bas, 3=Gauche

// Les 5 abris (nénuphars) élargis en haut (rangée 0)
const int NB_ABRIS_FRG = 5;
const int ABRIS_X[NB_ABRIS_FRG] = { 5, 31, 58, 85, 111 };
bool frgAbrisOccupes[NB_ABRIS_FRG];

#define MAX_OBJ_FRG 24
struct ObjetFrogger {
  int row;
  float x;
  int w;
  float vx;
  int type; // 0=Voiture, 1=Camion, 2=Tronc, 3=Tortues
  bool plonge;
  unsigned long phaseMs;
  uint16_t col;
  bool actif;
};
ObjetFrogger frgObjets[MAX_OBJ_FRG];

unsigned long debutGrenouilleMs = 0;
const unsigned long TEMPS_MAX_FRG = 30000;
bool frgMortAnim = false;
unsigned long finMortFrgMs = 0;
float frgMortX = 0, frgMortY = 0;

int frgNiveau = 1;
bool frgTransitionNiv = false;
unsigned long finTransFrgMs = 0;

EntreeScore topFrogger[MAX_TOP_SCORES];

bool attenteDoubleFrg = false;
unsigned long tPremierAppuiFrg = 0;
bool actionDejaFaiteFrg = false;

void ajouterObjetFrg(int &idx, int row, float x, int w, float vx, int type, uint16_t col, unsigned long phase) {
  if (idx >= MAX_OBJ_FRG) return;
  frgObjets[idx] = { row, x, w, vx, type, false, phase, col, true };
  idx++;
}

void initVoiesFrogger() {
  for (int i = 0; i < MAX_OBJ_FRG; i++) frgObjets[i].actif = false;
  int idx = 0;
  float multVit = 1.0f + ((frgNiveau - 1) * 0.14f);
  if (multVit > 1.85f) multVit = 1.85f;

  // --- RIVIÈRE (Rangées 1 à 5) ---
  ajouterObjetFrg(idx, 1, 10,  44,  0.80f * multVit, 2, 0x8A22, 0);
  ajouterObjetFrg(idx, 1, 82,  44,  0.80f * multVit, 2, 0x8A22, 0);

  ajouterObjetFrg(idx, 2, 15,  28, -0.70f * multVit, 3, TFT_RED, 0);
  ajouterObjetFrg(idx, 2, 85,  28, -0.70f * multVit, 3, TFT_RED, 2500);

  ajouterObjetFrg(idx, 3, 5,   52,  1.10f * multVit, 2, 0x8A22, 0);
  ajouterObjetFrg(idx, 3, 85,  52,  1.10f * multVit, 2, 0x8A22, 0);

  ajouterObjetFrg(idx, 4, 12,  32, -0.60f * multVit, 2, 0x8A22, 0);
  ajouterObjetFrg(idx, 4, 65,  32, -0.60f * multVit, 2, 0x8A22, 0);
  ajouterObjetFrg(idx, 4, 115, 32, -0.60f * multVit, 2, 0x8A22, 0);

  ajouterObjetFrg(idx, 5, 20,  30,  0.65f * multVit, 3, TFT_RED, 1200);
  ajouterObjetFrg(idx, 5, 85,  30,  0.65f * multVit, 3, TFT_RED, 4000);

  // --- ROUTE (Rangées 7 à 11) ---
  ajouterObjetFrg(idx, 7, 15,  28, -0.65f * multVit, 1, TFT_WHITE, 0);
  ajouterObjetFrg(idx, 7, 85,  28, -0.65f * multVit, 1, TFT_WHITE, 0);

  ajouterObjetFrg(idx, 8, 30,  16,  1.45f * multVit, 0, TFT_YELLOW, 0);

  ajouterObjetFrg(idx, 9, 10,  16, -0.80f * multVit, 0, COL_PURPLE, 0);
  ajouterObjetFrg(idx, 9, 60,  16, -0.80f * multVit, 0, COL_PURPLE, 0);
  ajouterObjetFrg(idx, 9, 110, 16, -0.80f * multVit, 0, COL_PURPLE, 0);

  ajouterObjetFrg(idx, 10, 20, 18,  0.55f * multVit, 1, COL_ORANGE, 0);
  ajouterObjetFrg(idx, 10, 80, 18,  0.55f * multVit, 1, COL_ORANGE, 0);

  ajouterObjetFrg(idx, 11, 15, 16, -0.95f * multVit, 0, TFT_CYAN, 0);
  ajouterObjetFrg(idx, 11, 75, 16, -0.95f * multVit, 0, TFT_CYAN, 0);
}

void replacerGrenouilleDepart() {
  frgX = 60.0f;
  frgRow = 12;
  frgMaxRowAtteinte = 12;
  frgDir = 0;
  debutGrenouilleMs = millis();
  attenteDoubleFrg = false;
  actionDejaFaiteFrg = false;
}

void declencherMortFrogger() {
  frgMortAnim = true;
  finMortFrgMs = millis() + 850;
  frgMortX = frgX;
  frgMortY = FRG_OY + frgRow * FRG_T;
  jouerSon(180, 100, 320);
}

void resetFrogger() {
  score = 0;
  vies = 3;
  frgNiveau = 1;
  gameOver = false;
  recordBattu = false;
  frgMortAnim = false;
  frgTransitionNiv = false;

  for (int i = 0; i < NB_ABRIS_FRG; i++) frgAbrisOccupes[i] = false;

  chargerTop10("frg", topFrogger);
  initVoiesFrogger();
  replacerGrenouilleDepart();
}

void dessinerGrenouille(int x, int y, int dir) {
  uint16_t vertClair = TFT_GREENYELLOW;
  uint16_t vertFonce = 0x05E0;

  spr.fillRect(x + 1, y + 2, 2, 4, vertFonce);
  spr.fillRect(x + 11, y + 2, 2, 4, vertFonce);
  spr.fillRect(x + 1, y + 9, 2, 4, vertFonce);
  spr.fillRect(x + 11, y + 9, 2, 4, vertFonce);

  spr.fillRoundRect(x + 3, y + 2, 8, 10, 3, vertClair);
  spr.fillRect(x + 5, y + 4, 4, 5, TFT_YELLOW);

  if (dir == 0) {
    spr.fillRect(x + 3, y + 1, 2, 2, TFT_RED);
    spr.fillRect(x + 9, y + 1, 2, 2, TFT_RED);
  } else if (dir == 1) {
    spr.fillRect(x + 9, y + 2, 2, 2, TFT_RED);
    spr.fillRect(x + 9, y + 9, 2, 2, TFT_RED);
  } else if (dir == 2) {
    spr.fillRect(x + 3, y + 10, 2, 2, TFT_RED);
    spr.fillRect(x + 9, y + 10, 2, 2, TFT_RED);
  } else {
    spr.fillRect(x + 3, y + 2, 2, 2, TFT_RED);
    spr.fillRect(x + 3, y + 9, 2, 2, TFT_RED);
  }
}

void boucleFrogger() {
  if (gameOver) { gererEcranGameOver("frg", topFrogger, resetFrogger); return; }
  if (verifierQuitterEnPartie()) return;

  // HUD supérieur : Score à gauche et Grenouilles (Vies) à droite
  spr.setTextSize(1);
  spr.setCursor(4, 7);
  spr.setTextColor(TFT_WHITE, COL_DARKBG);
  spr.print("S:"); spr.print(score);

  for (int v = 0; v < vies; v++) {
    int fx = 100 - (v * 10); // Positions X = 100, 90, 80 (juste à gauche de la batterie)
    spr.fillCircle(fx, 10, 3, TFT_GREEN);        // Corps de la grenouille
    spr.drawPixel(fx - 2, 7, TFT_YELLOW);        // Œil gauche
    spr.drawPixel(fx + 2, 7, TFT_YELLOW);        // Œil droit
    spr.drawPixel(fx - 3, 12, TFT_GREEN);        // Patte gauche
    spr.drawPixel(fx + 3, 12, TFT_GREEN);        // Patte droite
  }

  if (frgTransitionNiv) {
    spr.setTextSize(2);
    spr.setTextColor(TFT_CYAN);
    spr.setCursor(18, 105);
    spr.print("NIVEAU ");
    spr.setTextColor(TFT_YELLOW);
    spr.print(frgNiveau);
    spr.setTextSize(1);

    if (millis() > finTransFrgMs) {
      frgTransitionNiv = false;
      for (int i = 0; i < NB_ABRIS_FRG; i++) frgAbrisOccupes[i] = false;
      initVoiesFrogger();
      replacerGrenouilleDepart();
    }
    return;
  }

  // --- 1. DÉCOR FIXE ---
  spr.fillRect(0, FRG_OY, GAME_W, 6 * FRG_T, 0x0013);
  // Berge haute verte avec piliers séparateurs bien visibles
  spr.fillRect(0, FRG_OY, GAME_W, FRG_T, 0x0420);
  for (int i = 0; i < NB_ABRIS_FRG; i++) {
    int ax = ABRIS_X[i];
    // Creuse l'encoche bleue de l'abri et place un nénuphar large (19px)
    spr.fillRect(ax - 2, FRG_OY + 2, 19, 13, 0x0013);
    spr.fillRoundRect(ax - 1, FRG_OY + 3, 17, 11, 3, 0x05E0);
    if (frgAbrisOccupes[i]) {
      dessinerGrenouille(ax + 1, FRG_OY + 2, 0);
    }
  }

  // Berge médiane violette
  spr.fillRect(0, FRG_OY + 6 * FRG_T, GAME_W, FRG_T, 0x4010);
  spr.drawFastHLine(0, FRG_OY + 6 * FRG_T, GAME_W, COL_PURPLE);

  // Route asphaltée
  spr.fillRect(0, FRG_OY + 7 * FRG_T, GAME_W, 5 * FRG_T, 0x18E3);
  for (int r = 8; r <= 11; r++) {
    int ly = FRG_OY + r * FRG_T;
    for (int x = 4; x < GAME_W; x += 14) {
      spr.drawFastHLine(x, ly, 6, COL_GREY);
    }
  }

  // Berge de départ violette
  spr.fillRect(0, FRG_OY + 12 * FRG_T, GAME_W, FRG_T, 0x4010);
  spr.drawFastHLine(0, FRG_OY + 12 * FRG_T, GAME_W, COL_PURPLE);

  // Barre de temps
  unsigned long ecoule = millis() - debutGrenouilleMs;
  int tempsRestantPct = 100 - (int)((ecoule * 100) / TEMPS_MAX_FRG);
  if (tempsRestantPct < 0) tempsRestantPct = 0;
  int wTime = map(tempsRestantPct, 0, 100, 0, 100);
  spr.setTextSize(1);
  spr.setTextColor(TFT_YELLOW);
  spr.setCursor(4, 228);
  spr.print("TIME");
  spr.drawRect(31, 228, 102, 7, COL_GREY);
  if (wTime > 0) {
    spr.fillRect(32, 229, wTime, 5, tempsRestantPct < 25 ? TFT_RED : TFT_GREEN);
  }

  // --- 2. OBJETS MOBILES ---
  for (int i = 0; i < MAX_OBJ_FRG; i++) {
    if (!frgObjets[i].actif) continue;

    frgObjets[i].x += frgObjets[i].vx;
    if (frgObjets[i].vx > 0 && frgObjets[i].x > GAME_W + 6) {
      frgObjets[i].x = -frgObjets[i].w - 4;
    } else if (frgObjets[i].vx < 0 && frgObjets[i].x + frgObjets[i].w < -6) {
      frgObjets[i].x = GAME_W + 4;
    }

    int ox = (int)frgObjets[i].x;
    int oy = FRG_OY + frgObjets[i].row * FRG_T + 2;
    int ow = frgObjets[i].w;

    if (frgObjets[i].type == 2) {
      spr.fillRoundRect(ox, oy, ow, 11, 3, 0x8A22);
      spr.drawFastHLine(ox + 3, oy + 3, ow - 6, COL_ORANGE);
      spr.drawCircle(ox + ow - 4, oy + 5, 3, TFT_YELLOW);
    } else if (frgObjets[i].type == 3) {
      unsigned long cycle = (millis() + frgObjets[i].phaseMs) % 6500;
      frgObjets[i].plonge = (cycle > 5200);
      bool alertePlongee = (cycle > 4100 && cycle <= 5200);

      if (!frgObjets[i].plonge) {
        uint16_t colTortue = (alertePlongee && ((millis() / 120) % 2 == 0)) ? TFT_WHITE : TFT_RED;
        for (int tx = ox + 2; tx < ox + ow - 8; tx += 13) {
          spr.fillCircle(tx + 5, oy + 5, 4, colTortue);
          spr.drawPixel(tx + 5, oy + 5, TFT_YELLOW);
          spr.drawFastHLine(tx + 1, oy + 2, 8, TFT_GREEN);
          spr.drawFastHLine(tx + 1, oy + 8, 8, TFT_GREEN);
        }
      } else {
        spr.drawPixel(ox + 6, oy + 4, TFT_CYAN);
        spr.drawPixel(ox + 16, oy + 7, TFT_CYAN);
      }
    } else if (frgObjets[i].type == 1) {
      spr.fillRoundRect(ox, oy, ow, 11, 2, frgObjets[i].col);
      int cabineX = (frgObjets[i].vx > 0) ? (ox + ow - 7) : ox;
      spr.fillRect(cabineX, oy + 1, 7, 9, COL_LBLUE);
      spr.fillRect(ox + 3, oy + 10, 4, 2, TFT_BLACK);
      spr.fillRect(ox + ow - 7, oy + 10, 4, 2, TFT_BLACK);
    } else {
      spr.fillRoundRect(ox, oy + 1, ow, 9, 3, frgObjets[i].col);
      spr.fillRect(ox + 4, oy + 2, ow - 8, 7, TFT_WHITE);
      spr.fillRect(ox + 2, oy, 3, 2, TFT_BLACK);
      spr.fillRect(ox + ow - 5, oy, 3, 2, TFT_BLACK);
      spr.fillRect(ox + 2, oy + 9, 3, 2, TFT_BLACK);
      spr.fillRect(ox + ow - 5, oy + 9, 3, 2, TFT_BLACK);
    }
  }

  if (frgMortAnim) {
    int mx = (int)frgMortX + 7;
    int my = (int)frgMortY + 7;
    spr.drawLine(mx - 5, my - 5, mx + 5, my + 5, TFT_RED);
    spr.drawLine(mx + 5, my - 5, mx - 5, my + 5, TFT_RED);
    spr.drawCircle(mx, my, 6, TFT_YELLOW);

    if (millis() > finMortFrgMs) {
      frgMortAnim = false;
      vies--;
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
} else {
replacerGrenouilleDepart();
}
}
return;
}
// --- 3. COMMANDES ---
bool g = (digitalRead(BTN_G) == LOW);
bool d = (digitalRead(BTN_D) == LOW);
bool sautAvant = false;
if (!g && !d) {
attenteDoubleFrg = false;
actionDejaFaiteFrg = false;
} else if (!actionDejaFaiteFrg) {
if (g && d) {
sautAvant = true;
actionDejaFaiteFrg = true;
attenteDoubleFrg = false;
} else if (!attenteDoubleFrg) {
attenteDoubleFrg = true;
tPremierAppuiFrg = millis();
} else if (millis() - tPremierAppuiFrg > 65) {
if (g) {
frgX -= 13.0f;
if (frgX < 0) frgX = 0;
frgDir = 3;
jouerSon(650, 40, 20);
} else if (d) {
frgX += 13.0f;
if (frgX > GAME_W - 14) frgX = GAME_W - 14;
frgDir = 1;
jouerSon(650, 40, 20);
}
actionDejaFaiteFrg = true;
attenteDoubleFrg = false;
}
}
if (sautAvant) {
frgDir = 0;
if (frgRow > 0) {
frgRow--;
jouerSon(820, 50, 25);
if (frgRow < frgMaxRowAtteinte) {
frgMaxRowAtteinte = frgRow;
score += 10;
}
}
}
// --- 4. COLLISIONS ET ARRIVÉE AUX NÉNUPHARS ---
if (ecoule >= TEMPS_MAX_FRG) {
declencherMortFrogger();
return;
}
if (frgRow == 0) {
int abriTrouve = -1;
float centreGrenouille = frgX + 7.0f;
// Recherche de l'abri libre le plus proche avec tolérance élargie (±13 pixels)
float meilleureDist = 999.0f;
for (int i = 0; i < NB_ABRIS_FRG; i++) {
float centreAbri = ABRIS_X[i] + 7.5f;
float dist = abs(centreGrenouille - centreAbri);
if (!frgAbrisOccupes[i] && dist <= 13.0f && dist < meilleureDist) {
meilleureDist = dist;
abriTrouve = i;
}
}
if (abriTrouve != -1) {
frgAbrisOccupes[abriTrouve] = true;
score += 100 + (tempsRestantPct * 2);
jouerMelodieVictoire();
bool tousRemplis = true;
for (int i = 0; i < NB_ABRIS_FRG; i++) {
if (!frgAbrisOccupes[i]) tousRemplis = false;
}
if (tousRemplis) {
score += 500;
frgNiveau++;
frgTransitionNiv = true;
finTransFrgMs = millis() + 1000;
} else {
replacerGrenouilleDepart();
}
return;
} else {
declencherMortFrogger();
return;
}
} else if (frgRow >= 1 && frgRow <= 5) {
bool surPlateforme = false;
float vitesseCourant = 0.0f;
for (int i = 0; i < MAX_OBJ_FRG; i++) {
if (!frgObjets[i].actif || frgObjets[i].row != frgRow) continue;
if (frgObjets[i].type == 3 && frgObjets[i].plonge) continue;
if (frgX + 10 >= frgObjets[i].x && frgX + 4 <= frgObjets[i].x + frgObjets[i].w) {
surPlateforme = true;
vitesseCourant = frgObjets[i].vx;
break;
}
}
if (!surPlateforme) {
declencherMortFrogger();
return;
} else {
frgX += vitesseCourant;
if (frgX < -2 || frgX > GAME_W - 12) {
declencherMortFrogger();
return;
}
}
} else if (frgRow >= 7 && frgRow <= 11) {
for (int i = 0; i < MAX_OBJ_FRG; i++) {
if (!frgObjets[i].actif || frgObjets[i].row != frgRow) continue;
if (frgX + 11 >= frgObjets[i].x + 1 && frgX + 3 <= frgObjets[i].x + frgObjets[i].w - 1) {
declencherMortFrogger();
return;
}
}
}
dessinerGrenouille((int)frgX, FRG_OY + frgRow * FRG_T + 1, frgDir);
}
#endif