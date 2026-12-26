#ifndef DONKEY_COL_H
#define DONKEY_COL_H

// ============================================================================
// DONNÉES TABLEAU 1 : 25M (POUTRELLES & TONNEAUX)
// ============================================================================
const int NB_ETAGES_DK = 6;
struct PoutrelleDK {
  int x1, y1, x2, y2;
};

const PoutrelleDK DK_ETAGES[NB_ETAGES_DK] = {
  { 0,   232, 134, 226 }, // Étage 0
  { 0,   192, 118, 198 }, // Étage 1
  { 16,  164, 134, 158 }, // Étage 2
  { 0,   124, 118, 130 }, // Étage 3
  { 16,  90,  134, 96  }, // Étage 4
  { 44,  58,  92,  58  }  // Étage 5 (Pauline)
};

const int NB_ECHELLES_DK = 6;
struct EchelleDK {
  int x;
  int etageBas;
  int etageHaut;
  bool cassee;
};

const EchelleDK DK_ECHELLES[NB_ECHELLES_DK] = {
  { 106, 0, 1, false },
  { 26,  1, 2, false },
  { 76,  1, 2, true  },
  { 104, 2, 3, false },
  { 30,  3, 4, false },
  { 78,  4, 5, false }
};

#define MAX_TONNEAUX_DK 7
struct TonneauDK {
  float x, y;
  int etage;
  float vx;
  bool tombeEchelle;
  bool chuteLibre;
  bool sauteParMario;
  bool actif;
};
TonneauDK dkTonneaux[MAX_TONNEAUX_DK];

// ============================================================================
// DONNÉES TABLEAU 2 : 100M (LES 8 RIVETS & CHUTE DE KONG)
// ============================================================================
const int DK_RIV_Y[4] = { 226, 184, 142, 100 }; // Y des 4 étages des rivets

struct RivetDK {
  int x;
  int etage;
  bool present;
  bool trouOuvert; // Devient vrai une fois que Mario a quitté le pont vert
};
RivetDK dkRivets[8];

struct EchelleRivDK {
  int x;
  int etageBas;
};
const EchelleRivDK DK_RIV_ECHELLES[7] = {
  { 12,  0 }, { 114, 0 }, // Étage 0 -> 1
  { 28,  1 }, { 98,  1 }, // Étage 1 -> 2
  { 14,  2 }, { 112, 2 }, // Étage 2 -> 3
  { 63,  3 }              // Étage 3 -> Pauline (y = 58)
};

struct FlammeDK {
  float x;
  int etage;
  float vx;
  bool actif;
};
FlammeDK dkFlammes[3];

// ============================================================================
// VARIABLES D'ÉTAT GÉNÉRALES
// ============================================================================
float dkMX = 16.0f, dkMY = 220.0f;
float dkMVY = 0.0f;
int dkMEtage = 0;
int dkMDir = 1;
bool dkEnSaut = false;
bool dkSurEchelle = false;
int dkDirEchelle = -1;       // -1 = monte, +1 = descend
int dkIgnoreEchelleX = -999; // Évite de reprendre instantanément l'échelle qu'on vient de quitter
unsigned long finMarteauDkMs = 0;
bool dkMarteauDispo = true;

int dkNiveau = 1;
int dkTypeTableau = 0; // 0 = 25m (Poutrelles), 1 = 100m (Rivets)
unsigned long dernierLancerDkMs = 0;
unsigned long finAnimLancerDkMs = 0;
int dkModeAnimLancer = 1;
bool dkPremierLancerNiv = true;

bool dkTransitionNiv = false;
unsigned long finTransDkMs = 0;
bool dkMortAnim = false;
unsigned long finMortDkMs = 0;

// Animation d'effondrement final (100m)
bool dkChuteFinalAnim = false;
unsigned long debutChuteFinalMs = 0;
float dkKongChuteY = 100.0f;

EntreeScore topDonkey[MAX_TOP_SCORES];

unsigned long lastClicGDkMs = 0;
unsigned long lastClicDDkMs = 0;
bool lastGDk = false, lastDDk = false;
bool sautSimulDejaFaitDk = false;

// ============================================================================
// FONCTIONS UTILITAIRES
// ============================================================================
float getSolYDK(int etage, float x) {
  if (dkTypeTableau == 1) {
    if (etage >= 4) return 58.0f;
    if (etage < 0) etage = 0;
    return (float)DK_RIV_Y[etage];
  }
  if (etage < 0) etage = 0;
  if (etage >= NB_ETAGES_DK) etage = NB_ETAGES_DK - 1;
  float x1 = DK_ETAGES[etage].x1;
  float y1 = DK_ETAGES[etage].y1;
  float x2 = DK_ETAGES[etage].x2;
  float y2 = DK_ETAGES[etage].y2;
  if (x2 == x1) return y1;
  float t = (x - x1) / (x2 - x1);
  if (t < 0.0f) t = 0.0f;
  if (t > 1.0f) t = 1.0f;
  return y1 + t * (y2 - y1);
}

void initRivetsTableauDK() {
  for (int e = 0; e < 4; e++) {
    dkRivets[e * 2].x = 44;
    dkRivets[e * 2].etage = e;
    dkRivets[e * 2].present = true;
    dkRivets[e * 2].trouOuvert = false;

    dkRivets[e * 2 + 1].x = 88;
    dkRivets[e * 2 + 1].etage = e;
    dkRivets[e * 2 + 1].present = true;
    dkRivets[e * 2 + 1].trouOuvert = false;
  }

  int nbFlammes = (dkNiveau >= 4) ? 3 : 2;
  for (int i = 0; i < 3; i++) {
    if (i < nbFlammes) {
      dkFlammes[i].etage = (i == 0) ? 1 : ((i == 1) ? 2 : 0);
      dkFlammes[i].x = (i % 2 == 0) ? 16.0f : 110.0f;
      float vit = 0.65f + ((dkNiveau - 1) * 0.08f);
      if (vit > 1.25f) vit = 1.25f;
      dkFlammes[i].vx = (i % 2 == 0) ? vit : -vit;
      dkFlammes[i].actif = true;
    } else {
      dkFlammes[i].actif = false;
    }
  }
}

void lancerTonneauDK() {
  for (int i = 0; i < MAX_TONNEAUX_DK; i++) {
    if (!dkTonneaux[i].actif) {
      bool lancerBas = dkPremierLancerNiv || (random(0, 100) < 30);
      dkPremierLancerNiv = false;

      dkTonneaux[i].etage = 4;
      dkTonneaux[i].sauteParMario = false;
      dkTonneaux[i].tombeEchelle = false;
      dkTonneaux[i].actif = true;

      if (lancerBas) {
        dkTonneaux[i].x = 19.0f;
        dkTonneaux[i].y = getSolYDK(4, 19.0f) - 4.0f;
        dkTonneaux[i].vx = 0.0f;
        dkTonneaux[i].chuteLibre = true;
        dkModeAnimLancer = 2;
        jouerSon(210, 55, 35);
      } else {
        dkTonneaux[i].x = 34.0f;
        dkTonneaux[i].y = getSolYDK(4, 34.0f) - 7.0f;
        float vit = 1.15f + ((dkNiveau - 1) * 0.12f);
        if (vit > 1.95f) vit = 1.95f;
        dkTonneaux[i].vx = vit;
        dkTonneaux[i].chuteLibre = false;
        dkModeAnimLancer = 1;
        jouerSon(280, 40, 25);
      }

      finAnimLancerDkMs = millis() + 450;
      break;
    }
  }
}

void replacerMarioDepartDK() {
  dkTypeTableau = ((dkNiveau - 1) % 2);
  dkMEtage = 0;
  dkMX = (dkTypeTableau == 0) ? 16.0f : 18.0f;
  dkMY = getSolYDK(0, dkMX) - 11.0f;
  dkMVY = 0.0f;
  dkMDir = 1;
  dkEnSaut = false;
  dkSurEchelle = false;
  dkDirEchelle = -1;
  dkIgnoreEchelleX = -999;
  finMarteauDkMs = 0;
  dkMarteauDispo = true;
  lastGDk = false;
  lastDDk = false;
  sautSimulDejaFaitDk = false;
  dkPremierLancerNiv = true;
  dkChuteFinalAnim = false;

  for (int i = 0; i < MAX_TONNEAUX_DK; i++) dkTonneaux[i].actif = false;
  if (dkTypeTableau == 1) {
    initRivetsTableauDK();
  }
  dernierLancerDkMs = millis() - 1200;
}

void resetDonkey() {
  score = 0;
  vies = 3;
  dkNiveau = 1;
  gameOver = false;
  recordBattu = false;
  dkTransitionNiv = false;
  dkMortAnim = false;
  dkChuteFinalAnim = false;
  chargerTop10("dk", topDonkey);
  replacerMarioDepartDK();
}

// ============================================================================
// DESSIN DES DÉCORS & PERSONNAGES
// ============================================================================
void dessinerPoutrellesEtEchellesDK() {
  for (int i = 0; i < NB_ECHELLES_DK; i++) {
    int ex = DK_ECHELLES[i].x;
    int yBas = (int)getSolYDK(DK_ECHELLES[i].etageBas, ex + 4);
    int yHaut = (int)getSolYDK(DK_ECHELLES[i].etageHaut, ex + 4);

    if (!DK_ECHELLES[i].cassee) {
      spr.drawFastVLine(ex, yHaut, yBas - yHaut, TFT_CYAN);
      spr.drawFastVLine(ex + 8, yHaut, yBas - yHaut, TFT_CYAN);
      for (int y = yHaut + 3; y < yBas - 2; y += 5) {
        spr.drawFastHLine(ex, y, 9, TFT_CYAN);
      }
    } else {
      spr.drawFastVLine(ex, yHaut, 8, TFT_CYAN);
      spr.drawFastVLine(ex + 8, yHaut, 8, TFT_CYAN);
      spr.drawFastHLine(ex, yHaut + 4, 9, TFT_CYAN);

      spr.drawFastVLine(ex, yBas - 8, 8, TFT_CYAN);
      spr.drawFastVLine(ex + 8, yBas - 8, 8, TFT_CYAN);
      spr.drawFastHLine(ex, yBas - 4, 9, TFT_CYAN);
    }
  }

  uint16_t rougePoutre = 0xD800;
  for (int e = 0; e < NB_ETAGES_DK; e++) {
    int x1 = DK_ETAGES[e].x1;
    int y1 = DK_ETAGES[e].y1;
    int x2 = DK_ETAGES[e].x2;
    int y2 = DK_ETAGES[e].y2;

    spr.drawLine(x1, y1, x2, y2, TFT_RED);
    spr.drawLine(x1, y1 + 4, x2, y2 + 4, rougePoutre);

    for (int x = x1; x < x2 - 4; x += 6) {
      int ym = (int)getSolYDK(e, x);
      spr.drawLine(x, ym, x + 3, ym + 4, rougePoutre);
      spr.drawLine(x + 3, ym + 4, x + 6, ym, rougePoutre);
    }
  }

  int yDK = (int)getSolYDK(4, 14);
  for (int b = 0; b < 2; b++) {
    spr.fillRoundRect(2, yDK - 10 - (b * 10), 8, 9, 2, TFT_BLUE);
    spr.drawFastHLine(2, yDK - 7 - (b * 10), 8, TFT_CYAN);
  }

  int yOil = (int)getSolYDK(0, 6);
  spr.fillRect(2, yOil - 11, 9, 11, TFT_BLUE);
  spr.setTextSize(1);
  spr.setTextColor(TFT_CYAN);
  spr.setCursor(3, yOil - 9);
  spr.print("O");
  if ((millis() / 110) % 2 == 0) {
    spr.fillTriangle(2, yOil - 11, 6, yOil - 18, 10, yOil - 11, COL_ORANGE);
    spr.fillTriangle(4, yOil - 11, 6, yOil - 15, 8, yOil - 11, TFT_YELLOW);
  } else {
    spr.fillTriangle(3, yOil - 11, 6, yOil - 16, 9, yOil - 11, TFT_RED);
  }
}

void dessinerDecorRivetsDK(int decalageEffondrement) {
  for (int i = 0; i < 7; i++) {
    int ex = DK_RIV_ECHELLES[i].x;
    int eb = DK_RIV_ECHELLES[i].etageBas;
    int yBas = DK_RIV_Y[eb];
    int yHaut = (eb == 3) ? 58 : DK_RIV_Y[eb + 1];

    spr.drawFastVLine(ex, yHaut, yBas - yHaut, TFT_CYAN);
    spr.drawFastVLine(ex + 8, yHaut, yBas - yHaut, TFT_CYAN);
    for (int y = yHaut + 3; y < yBas - 2; y += 5) {
      spr.drawFastHLine(ex, y, 9, TFT_CYAN);
    }
  }

  spr.drawFastHLine(44, 58, 48, TFT_RED);
  spr.drawFastHLine(44, 62, 48, 0xD800);

  uint16_t rougePoutre = 0xD800;
  for (int e = 0; e < 4; e++) {
    int y = DK_RIV_Y[e] + decalageEffondrement;
    if (y > GAME_H) continue;

    int xDebut = 4 + (e * 2);
    int xFin = 130 - (e * 2);

    for (int x = xDebut; x < xFin; x += 4) {
      if (x >= 40 && x <= 47) continue;
      if (x >= 84 && x <= 91) continue;

      spr.drawFastHLine(x, y, 4, TFT_RED);
      spr.drawFastHLine(x, y + 4, 4, rougePoutre);
      spr.drawLine(x, y, x + 2, y + 4, rougePoutre);
    }
  }

  for (int r = 0; r < 8; r++) {
    if (dkRivets[r].present) {
      int rx = dkRivets[r].x;
int ry = DK_RIV_Y[dkRivets[r].etage] + decalageEffondrement;
if (ry > GAME_H) continue;
spr.fillRect(rx - 4, ry, 9, 4, TFT_GREEN);
spr.drawFastHLine(rx - 4, ry, 9, TFT_WHITE);
spr.fillRect(rx - 2, ry - 3, 5, 3, TFT_YELLOW);
}
}
}
void dessinerDonkeyKong(int x, int y, int modeLancer, bool renverse = false) {
uint16_t marronDK = 0x8A22;
uint16_t beigeDK = 0xFD8E;
if (renverse) {
spr.fillRoundRect(x + 3, y - 16, 14, 12, 3, marronDK);
spr.fillRect(x + 6, y - 13, 8, 7, beigeDK);
spr.fillRoundRect(x + 5, y - 5, 10, 7, 2, marronDK);
spr.fillRect(x + 7, y - 4, 7, 4, beigeDK);
spr.fillRect(x, y - 20, 4, 8, marronDK);
spr.fillRect(x + 16, y - 20, 4, 8, marronDK);
return;
}
spr.fillRoundRect(x + 3, y - 16, 14, 12, 3, marronDK);
spr.fillRect(x + 6, y - 13, 8, 7, beigeDK);
spr.fillRoundRect(x + 5, y - 22, 10, 7, 2, marronDK);
spr.fillRect(x + 7, y - 19, 7, 4, beigeDK);
spr.drawPixel(x + 8, y - 20, TFT_WHITE);
spr.drawPixel(x + 12, y - 20, TFT_WHITE);
spr.fillRect(x + 2, y - 5, 5, 5, marronDK);
spr.fillRect(x + 13, y - 5, 5, 5, marronDK);
if (modeLancer == 1) {
spr.fillRect(x + 15, y - 15, 6, 4, marronDK);
spr.fillRoundRect(x + 18, y - 16, 6, 6, 2, COL_ORANGE);
} else if (modeLancer == 2) {
spr.fillRect(x + 2, y - 13, 4, 6, marronDK);
spr.fillRect(x + 14, y - 13, 4, 6, marronDK);
spr.fillRoundRect(x + 6, y - 10, 8, 6, 2, TFT_BLUE);
spr.drawFastHLine(x + 6, y - 8, 8, TFT_CYAN);
} else if (modeLancer == 3) {
spr.fillRect(x, y - 23, 4, 9, marronDK);
spr.fillRect(x + 16, y - 23, 4, 9, marronDK);
} else if ((millis() / 350) % 2 == 0) {
spr.fillRect(x, y - 18, 4, 8, marronDK);
spr.fillRect(x + 16, y - 14, 4, 7, marronDK);
} else {
spr.fillRect(x, y - 14, 4, 7, marronDK);
spr.fillRect(x + 16, y - 18, 4, 8, marronDK);
}
}
void dessinerPauline(int x, int y) {
spr.fillTriangle(x + 4, y - 8, x + 1, y, x + 7, y, COL_PURPLE);
spr.fillRect(x + 2, y - 11, 4, 4, 0xFD8E);
spr.fillRect(x + 1, y - 12, 6, 3, TFT_YELLOW);
if ((millis() / 450) % 2 == 0) {
spr.setTextSize(1);
spr.setTextColor(TFT_CYAN);
spr.setCursor(x + 10, y - 13);
spr.print("HELP!");
}
}
void dessinerMarioDK(int x, int y, int dir, bool marteauActif) {
spr.fillRect(x + 2, y, 6, 2, TFT_RED);
spr.fillRect(x + 2, y + 2, 5, 3, 0xFD8E);
spr.fillRect(x + 2, y + 5, 6, 4, TFT_BLUE);
spr.drawPixel(x + 3, y + 6, TFT_YELLOW);
spr.drawPixel(x + 6, y + 6, TFT_YELLOW);
if ((millis() / 90) % 2 == 0) {
spr.fillRect(x + 1, y + 9, 3, 2, 0x8A22);
spr.fillRect(x + 6, y + 9, 3, 2, 0x8A22);
} else {
spr.fillRect(x + 3, y + 9, 4, 2, 0x8A22);
}
if (marteauActif) {
bool frappeBas = ((millis() / 120) % 2 == 0);
if (frappeBas) {
int mx = (dir == 1) ? (x + 8) : (x - 7);
spr.drawFastHLine(x + 4, y + 5, (dir == 1) ? 6 : -6, TFT_YELLOW);
spr.fillRect(mx, y + 2, 6, 6, COL_ORANGE);
} else {
spr.drawFastVLine(x + 4, y - 6, 6, TFT_YELLOW);
spr.fillRect(x + 1, y - 10, 7, 5, COL_ORANGE);
}
}
}
// ============================================================================
// BOUCLE PRINCIPALE
// ============================================================================
void boucleDonkey() {
if (gameOver) { gererEcranGameOver("dk", topDonkey, resetDonkey); return; }
if (verifierQuitterEnPartie()) return;
// HUD supérieur
spr.setTextSize(1);
spr.setCursor(4, 7);
spr.setTextColor(TFT_WHITE, COL_DARKBG);
spr.print("S:"); spr.print(score);
for (int v = 0; v < vies; v++) {
int mx = 98 - (v * 10);
spr.fillRoundRect(mx, 6, 6, 4, 1, TFT_RED);
spr.fillRect(mx + 2, 9, 6, 2, TFT_RED);
spr.drawPixel(mx + 3, 7, TFT_WHITE);
}
// Écran d'annonce de niveau
if (dkTransitionNiv) {
spr.setTextSize(2);
spr.setTextColor(TFT_CYAN);
spr.setCursor(18, 95);
spr.print("NIVEAU ");
spr.setTextColor(TFT_YELLOW);
spr.print(dkNiveau);
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(34, 120);
spr.print(((dkNiveau - 1) % 2 == 0) ? "25M - POUTRES" : "100M - RIVETS");
if (millis() > finTransDkMs) {
dkTransitionNiv = false;
replacerMarioDepartDK();
}
return;
}
// --- ANIMATION DE FIN DU 100M : EFFONDREMENT DES ÉTAGES & CHUTE DE KONG ---
if (dkChuteFinalAnim) {
unsigned long ecoule = millis() - debutChuteFinalMs;
int decalage = (ecoule > 500) ? (int)((ecoule - 500) / 8) : 0;
dessinerDecorRivetsDK(decalage);
dessinerPauline(54, 58);
dessinerMarioDK(74, 47, -1, false);
if (ecoule < 500) {
int sautPanique = ((ecoule / 70) % 2 == 0) ? -4 : 0;
dessinerDonkeyKong(57, DK_RIV_Y[3] + sautPanique, 3, false);
} else {
dkKongChuteY += 2.6f;
if (dkKongChuteY < GAME_H + 15) {
dessinerDonkeyKong(57, (int)dkKongChuteY, 0, true);
}
if (ecoule % 120 < 30) jouerSon(180 - min(100, (int)(ecoule / 15)), 30, 20);
}
if (ecoule > 2100) {
dkChuteFinalAnim = false;
score += 800;
dkNiveau++;
dkTransitionNiv = true;
finTransDkMs = millis() + 1100;
jouerMelodieVictoire();
}
return;
}
// Dessin du décor selon le tableau actif
if (dkTypeTableau == 0) {
dessinerPoutrellesEtEchellesDK();
int yDK = (int)getSolYDK(4, 18);
int modeAnimDK = (millis() < finAnimLancerDkMs) ? dkModeAnimLancer : 0;
dessinerDonkeyKong(12, yDK, modeAnimDK);
dessinerPauline(56, (int)getSolYDK(5, 56));
} else {
dessinerDecorRivetsDK(0);
unsigned long cycleSautDK = millis() % 2200;
int sautDKY = 0;
int modeDK = 0;
if (cycleSautDK < 350) {
sautDKY = -7;
modeDK = 3;
if (cycleSautDK < 30) jouerSon(140, 40, 25);
}
dessinerDonkeyKong(57, DK_RIV_Y[3] + sautDKY, modeDK);
dessinerPauline(54, 58);
}
int hx = (dkTypeTableau == 0) ? 22 : 18;
int hy = (dkTypeTableau == 0) ? 142 : 120;
if (dkMarteauDispo) {
spr.fillRect(hx, hy, 7, 5, COL_ORANGE);
spr.drawFastVLine(hx + 3, hy + 5, 5, TFT_YELLOW);
}
if (dkMortAnim) {
int mx = (int)dkMX + 5;
int my = (int)dkMY + 5;
spr.drawCircle(mx, my, 6, TFT_RED);
spr.drawLine(mx - 4, my - 4, mx + 4, my + 4, TFT_YELLOW);
spr.drawLine(mx + 4, my - 4, mx - 4, my + 4, TFT_YELLOW);
if (millis() > finMortDkMs) {
dkMortAnim = false;
vies--;
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
} else {
replacerMarioDepartDK();
}
}
return;
}
// Lancement des tonneaux uniquement sur le tableau 25m
if (dkTypeTableau == 0) {
unsigned long cadenceLancer = 2600 - ((dkNiveau - 1) * 220);
if (cadenceLancer < 1300) cadenceLancer = 1300;
if (millis() - dernierLancerDkMs > cadenceLancer) {
lancerTonneauDK();
dernierLancerDkMs = millis();
}
}
bool g = (digitalRead(BTN_G) == LOW);
bool d = (digitalRead(BTN_D) == LOW);
bool marteauActif = (millis() < finMarteauDkMs);
// Détection du saut
bool declencherSaut = false;
if (g && d) {
if (!sautSimulDejaFaitDk && !dkEnSaut && !dkSurEchelle) {
declencherSaut = true;
sautSimulDejaFaitDk = true;
}
} else {
sautSimulDejaFaitDk = false;
}
if (g && !lastGDk) {
if (millis() - lastClicGDkMs < 240 && !dkEnSaut && !dkSurEchelle) {
declencherSaut = true;
lastClicGDkMs = 0;
} else {
lastClicGDkMs = millis();
}
}
if (d && !lastDDk) {
if (millis() - lastClicDDkMs < 240 && !dkEnSaut && !dkSurEchelle) {
declencherSaut = true;
lastClicDDkMs = 0;
} else {
lastClicDDkMs = millis();
}
}
lastGDk = g;
lastDDk = d;
// --- DÉPLACEMENT DE MARIO ---
if (dkSurEchelle) {
if (dkDirEchelle == -1) {
// Montée d'échelle
dkMY -= 1.35f;
if (millis() % 140 < 30) jouerSon(520, 25, 18);
float yCibleHaut = getSolYDK(dkMEtage + 1, dkMX + 4) - 11.0f;
if (dkMY <= yCibleHaut) {
dkMEtage++;
dkMY = yCibleHaut;
dkSurEchelle = false;
dkIgnoreEchelleX = (int)dkMX;
score += 20;
}
} else {
// Descente d'échelle
dkMY += 1.45f;
if (millis() % 140 < 30) jouerSon(440, 25, 18);
float yCibleBas = getSolYDK(dkMEtage - 1, dkMX + 4) - 11.0f;
if (dkMY >= yCibleBas) {
dkMEtage--;
dkMY = yCibleBas;
dkSurEchelle = false;
dkIgnoreEchelleX = (int)dkMX;
}
}
} else {
if (g && !d) {
dkMX -= 1.75f;
dkMDir = -1;
if (!dkEnSaut && millis() % 150 < 30) jouerSon(380, 20, 15);
} else if (d && !g) {
dkMX += 1.75f;
dkMDir = 1;
if (!dkEnSaut && millis() % 150 < 30) jouerSon(420, 20, 15);
}
// Réactive la détection d'échelle dès que Mario s'est éloigné de celle qu'il vient d'utiliser
if (abs((int)dkMX - dkIgnoreEchelleX) > 6) {
dkIgnoreEchelleX = -999;
}
if (dkTypeTableau == 0) {
if (dkMX < DK_ETAGES[dkMEtage].x1) dkMX = DK_ETAGES[dkMEtage].x1;
if (dkMX > DK_ETAGES[dkMEtage].x2 - 9) dkMX = DK_ETAGES[dkMEtage].x2 - 9;
} else {
int xMin = 4 + (dkMEtage * 2);
int xMax = 130 - (dkMEtage * 2) - 9;
if (dkMX < xMin) dkMX = xMin;
if (dkMX > xMax) dkMX = xMax;
// Zone centrale occupée par DK à l'étage 3
if (dkMEtage == 3 && dkMX + 8 > 56 && dkMX < 77) {
if (dkMDir == 1) dkMX = 48;
else dkMX = 77;
}
}
if (declencherSaut) {
dkEnSaut = true;
dkMVY = -3.35f;
jouerSon(780, 55, 35);
}
float solActuelY = getSolYDK(dkMEtage, dkMX + 4) - 11.0f;
if (dkEnSaut) {
dkMVY += 0.24f;
dkMY += dkMVY;
if (dkMY >= solActuelY) {
dkMY = solActuelY;
dkMVY = 0.0f;
dkEnSaut = false;
}
} else {
dkMY = solActuelY;
// Gestion des ponts verts et des rivets (100m)
if (dkTypeTableau == 1 && dkMEtage < 4) {
int centreM = (int)(dkMX + 4);
for (int r = 0; r < 8; r++) {
if (dkRivets[r].etage != dkMEtage) continue;
bool surZoneRivet = (abs(centreM - dkRivets[r].x) <= 4);
if (surZoneRivet) {
if (dkRivets[r].present) {
dkRivets[r].present = false;
dkRivets[r].trouOuvert = false;
score += 100;
jouerSon(950, 45, 30);
} else if (dkRivets[r].trouOuvert && abs(centreM - dkRivets[r].x) <= 2) {
dkMortAnim = true;
finMortDkMs = millis() + 850;
jouerSon(160, 110, 350);
return;
}
} else if (!dkRivets[r].present && !dkRivets[r].trouOuvert) {
dkRivets[r].trouOuvert = true;
}
}
}
// Prise automatique des échelles (en montant OU en redescendant par le haut)
if (!marteauActif && (g || d)) {
if (dkTypeTableau == 0) {
for (int e = 0; e < NB_ECHELLES_DK; e++) {
if (DK_ECHELLES[e].cassee) continue;
if (abs(DK_ECHELLES[e].x - dkIgnoreEchelleX) <= 4) continue;
if (abs((dkMX + 4) - (DK_ECHELLES[e].x + 4)) <= 3.0f) {
if (DK_ECHELLES[e].etageBas == dkMEtage) {
dkMX = DK_ECHELLES[e].x;
dkSurEchelle = true;
dkDirEchelle = -1; // Monte
break;
} else if (DK_ECHELLES[e].etageHaut == dkMEtage) {
dkMX = DK_ECHELLES[e].x;
dkSurEchelle = true;
dkDirEchelle = 1;  // Redescend par le haut
break;
}
}
}
} else {
for (int e = 0; e < 7; e++) {
if (abs(DK_RIV_ECHELLES[e].x - dkIgnoreEchelleX) <= 4) continue;
if (abs((dkMX + 4) - (DK_RIV_ECHELLES[e].x + 4)) <= 3.0f) {
if (DK_RIV_ECHELLES[e].etageBas == dkMEtage) {
dkMX = DK_RIV_ECHELLES[e].x;
dkSurEchelle = true;
dkDirEchelle = -1; // Monte
break;
} else if ((DK_RIV_ECHELLES[e].etageBas + 1) == dkMEtage) {
dkMX = DK_RIV_ECHELLES[e].x;
dkSurEchelle = true;
dkDirEchelle = 1;  // Redescend par le haut
break;
}
}
}
}
}
}
}
if (dkMarteauDispo && abs(dkMX - hx) < 10 && abs(dkMY - hy) < 12) {
dkMarteauDispo = false;
finMarteauDkMs = millis() + 7000;
jouerMelodieVictoire();
}
// ==========================================================================
// LOGIQUE SPÉCIFIQUE AU TABLEAU 1 (25M : TONNEAUX)
// ==========================================================================
if (dkTypeTableau == 0) {
for (int i = 0; i < MAX_TONNEAUX_DK; i++) {
if (!dkTonneaux[i].actif) continue;
if (dkTonneaux[i].chuteLibre) {
float vitChute = 2.0f + ((dkNiveau - 1) * 0.15f);
if (vitChute > 2.9f) vitChute = 2.9f;
dkTonneaux[i].y += vitChute;
if (dkTonneaux[i].y > getSolYDK(0, dkTonneaux[i].x) - 5.0f) {
dkTonneaux[i].actif = false;
continue;
}
} else if (dkTonneaux[i].tombeEchelle) {
dkTonneaux[i].y += 1.6f;
float ySolInf = getSolYDK(dkTonneaux[i].etage - 1, dkTonneaux[i].x + 3) - 7.0f;
if (dkTonneaux[i].y >= ySolInf) {
dkTonneaux[i].etage--;
dkTonneaux[i].y = ySolInf;
dkTonneaux[i].tombeEchelle = false;
float vitAbs = abs(dkTonneaux[i].vx);
dkTonneaux[i].vx = (dkTonneaux[i].etage % 2 == 0) ? -vitAbs : vitAbs;
}
} else {
dkTonneaux[i].x += dkTonneaux[i].vx;
dkTonneaux[i].y = getSolYDK(dkTonneaux[i].etage, dkTonneaux[i].x + 3) - 7.0f;
if (dkTonneaux[i].etage > 0) {
for (int e = 0; e < NB_ECHELLES_DK; e++) {
if (DK_ECHELLES[e].etageHaut == dkTonneaux[i].etage &&
abs((dkTonneaux[i].x + 3) - (DK_ECHELLES[e].x + 4)) < 1.5f) {
if (random(0, 100) < 35) {
dkTonneaux[i].tombeEchelle = true;
break;
}
}
}
}
if (!dkTonneaux[i].tombeEchelle) {
if (dkTonneaux[i].vx > 0 && dkTonneaux[i].x > DK_ETAGES[dkTonneaux[i].etage].x2) {
if (dkTonneaux[i].etage == 0) dkTonneaux[i].actif = false;
else dkTonneaux[i].tombeEchelle = true;
} else if (dkTonneaux[i].vx < 0 && dkTonneaux[i].x < DK_ETAGES[dkTonneaux[i].etage].x1 - 6) {
if (dkTonneaux[i].etage == 0) {
dkTonneaux[i].actif = false;
} else {
dkTonneaux[i].tombeEchelle = true;
}
}
}
}
int tx = (int)dkTonneaux[i].x;
int ty = (int)dkTonneaux[i].y;
if (dkTonneaux[i].chuteLibre) {
spr.fillRoundRect(tx, ty, 8, 6, 2, TFT_BLUE);
spr.drawRoundRect(tx, ty, 8, 6, 2, TFT_CYAN);
if ((millis() / 90) % 2 == 0) {
spr.drawFastVLine(tx + 2, ty + 1, 4, TFT_WHITE);
spr.drawFastVLine(tx + 5, ty + 1, 4, TFT_WHITE);
} else {
spr.drawFastHLine(tx + 1, ty + 2, 6, TFT_CYAN);
}
} else {
spr.fillRoundRect(tx, ty, 7, 7, 2, COL_ORANGE);
spr.drawRoundRect(tx, ty, 7, 7, 2, 0x8A22);
if ((millis() / 100) % 2 == 0) {
spr.drawFastHLine(tx + 1, ty + 2, 5, TFT_YELLOW);
spr.drawFastHLine(tx + 1, ty + 4, 5, TFT_YELLOW);
} else {
spr.drawFastVLine(tx + 2, ty + 1, 5, TFT_YELLOW);
spr.drawFastVLine(tx + 4, ty + 1, 5, TFT_YELLOW);
}
}
if (dkEnSaut && !dkTonneaux[i].sauteParMario) {
bool memeHauteur = dkTonneaux[i].chuteLibre
? (abs(dkMY - ty) < 16)
: (dkTonneaux[i].etage == dkMEtage);
if (memeHauteur && abs((dkMX + 4) - (tx + 3)) < 6 && dkMY + 11 < ty) {
dkTonneaux[i].sauteParMario = true;
score += 100;
jouerSon(1050, 50, 30);
}
}
if (dkMX + 7 >= tx && dkMX + 1 <= tx + 7 && dkMY + 10 >= ty && dkMY + 1 <= ty + 7) {
if (marteauActif) {
dkTonneaux[i].actif = false;
score += 300;
jouerSon(1250, 80, 55);
} else {
dkMortAnim = true;
finMortDkMs = millis() + 850;
jouerSon(160, 110, 350);
return;
}
}
}
if (dkMEtage == 5) {
score += 500;
dkNiveau++;
dkTransitionNiv = true;
finTransDkMs = millis() + 1100;
jouerMelodieVictoire();
return;
}
}
// ==========================================================================
// LOGIQUE SPÉCIFIQUE AU TABLEAU 2 (100M : FLAMMES & 8 RIVETS)
// ==========================================================================
else {
int rivetsRestants = 0;
for (int r = 0; r < 8; r++) {
if (dkRivets[r].present) rivetsRestants++;
}
if (rivetsRestants == 0) {
dkChuteFinalAnim = true;
debutChuteFinalMs = millis();
dkKongChuteY = (float)DK_RIV_Y[3];
jouerMelodieVictoire();
return;
}
// Déplacement et affichage des flammes
for (int f = 0; f < 3; f++) {
if (!dkFlammes[f].actif) continue;
dkFlammes[f].x += dkFlammes[f].vx;
int e = dkFlammes[f].etage;
int xMin = 6 + (e * 2);
int xMax = 122 - (e * 2);
bool bordAtteint = (dkFlammes[f].x <= xMin || dkFlammes[f].x >= xMax);
bool devantTrou = false;
if (!dkRivets[e * 2].present && abs((dkFlammes[f].x + 3) - 44) < 5) devantTrou = true;
if (!dkRivets[e * 2 + 1].present && abs((dkFlammes[f].x + 3) - 88) < 5) devantTrou = true;
if (bordAtteint || devantTrou) {
dkFlammes[f].vx = -dkFlammes[f].vx;
dkFlammes[f].x += dkFlammes[f].vx * 2;
}
int fx = (int)dkFlammes[f].x;
int fy = DK_RIV_Y[e] - 8;
if ((millis() / 100) % 2 == 0) {
spr.fillTriangle(fx, fy + 8, fx + 3, fy, fx + 7, fy + 8, COL_ORANGE);
spr.fillTriangle(fx + 2, fy + 8, fx + 3, fy + 3, fx + 5, fy + 8, TFT_YELLOW);
} else {
spr.fillTriangle(fx + 1, fy + 8, fx + 4, fy + 1, fx + 7, fy + 8, TFT_RED);
spr.fillTriangle(fx + 2, fy + 8, fx + 4, fy + 4, fx + 6, fy + 8, TFT_YELLOW);
}
if (dkMX + 7 >= fx && dkMX + 1 <= fx + 7 && dkMY + 10 >= fy && dkMY + 1 <= fy + 8) {
if (marteauActif) {
dkFlammes[f].actif = false;
score += 500;
jouerSon(1250, 80, 55);
} else {
dkMortAnim = true;
finMortDkMs = millis() + 850;
jouerSon(160, 110, 350);
return;
}
}
}
}
dessinerMarioDK((int)dkMX, (int)dkMY, dkMDir, marteauActif);
}
#endif