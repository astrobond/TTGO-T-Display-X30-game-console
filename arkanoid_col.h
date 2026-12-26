#ifndef ARKANOID_COL_H
#define ARKANOID_COL_H

#define ARK_COLS 8
#define ARK_ROWS 7
#define ARK_BW 15
#define ARK_BH 6
#define ARK_OX 4
#define ARK_OY (TOP_BAR_H + 14)

struct BriqueArkCol {
  int x, y;
  int hp;       // 0 = détruite, 1 = normal, 2 = argent, 3 = blindée rouge, 99 = or incassable
  int typeBase; // Code couleur d'origine
};
BriqueArkCol arkMur[ARK_ROWS][ARK_COLS];

const int NB_PATTERNS_ARK = 6;
const uint8_t ARK_PATTERNS[NB_PATTERNS_ARK][ARK_ROWS][ARK_COLS] = {
  {
    {5,5,5,5,5,5,5,5},
    {4,4,4,4,4,4,4,4},
    {3,3,3,3,3,3,3,3},
    {2,2,2,2,2,2,2,2},
    {1,1,1,1,1,1,1,1},
    {0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0}
  },
  {
    {6,4,3,2,2,3,4,6},
    {0,5,3,2,2,3,5,0},
    {0,0,5,3,3,5,0,0},
    {0,0,0,6,6,0,0,0},
    {0,0,1,1,1,1,0,0},
    {0,1,1,0,0,1,1,0},
    {0,0,0,0,0,0,0,0}
  },
  {
    {6,6,6,6,6,6,6,6},
    {5,3,3,3,3,3,3,5},
    {9,9,9,0,0,9,9,9},
    {2,2,2,4,4,2,2,2},
    {1,1,1,4,4,1,1,1},
    {9,9,0,0,0,0,9,9},
    {0,0,1,1,1,1,0,0}
  },
  {
    {5,0,6,0,6,0,5,0},
    {4,0,4,0,4,0,4,0},
    {3,0,3,0,3,0,3,0},
    {2,0,2,0,2,0,2,0},
    {1,0,1,0,1,0,1,0},
    {5,0,5,0,5,0,5,0},
    {0,0,0,0,0,0,0,0}
  },
  {
    {0,0,0,6,6,0,0,0},
    {0,0,5,4,4,5,0,0},
    {0,5,3,2,2,3,5,0},
    {6,4,2,9,9,2,4,6},
    {0,5,3,2,2,3,5,0},
    {0,0,5,1,1,5,0,0},
    {0,0,0,5,5,0,0,0}
  },
  {
    {6,6,6,6,6,6,6,6},
    {6,5,5,5,5,5,5,6},
    {5,4,3,2,2,3,4,5},
    {5,3,2,1,1,2,3,5},
    {9,9,9,5,5,9,9,9},
    {0,0,0,0,0,0,0,0},
    {1,1,1,0,0,1,1,1}
  }
};

const uint8_t GLYPHES_ARK_8C[38][5] = {
  {0b01, 0b11, 0b11, 0b11, 0b11}, {0b10, 0b11, 0b10, 0b11, 0b11},
  {0b11, 0b10, 0b10, 0b10, 0b11}, {0b10, 0b11, 0b11, 0b11, 0b10},
  {0b11, 0b10, 0b11, 0b10, 0b11}, {0b11, 0b10, 0b11, 0b10, 0b10},
  {0b11, 0b10, 0b11, 0b11, 0b11}, {0b11, 0b11, 0b11, 0b11, 0b11},
  {0b11, 0b10, 0b10, 0b10, 0b11}, {0b01, 0b01, 0b01, 0b11, 0b11},
  {0b11, 0b10, 0b10, 0b11, 0b11}, {0b10, 0b10, 0b10, 0b10, 0b11},
  {0b11, 0b11, 0b11, 0b10, 0b10}, {0b11, 0b11, 0b11, 0b11, 0b11},
  {0b11, 0b11, 0b11, 0b11, 0b11}, {0b11, 0b11, 0b11, 0b10, 0b10},
  {0b11, 0b11, 0b11, 0b11, 0b01}, {0b11, 0b11, 0b10, 0b11, 0b11},
  {0b11, 0b10, 0b11, 0b01, 0b11}, {0b11, 0b10, 0b10, 0b10, 0b10},
  {0b11, 0b11, 0b11, 0b11, 0b11}, {0b11, 0b11, 0b11, 0b10, 0b01},
  {0b10, 0b10, 0b11, 0b11, 0b11}, {0b11, 0b11, 0b01, 0b11, 0b11},
  {0b11, 0b11, 0b01, 0b01, 0b01}, {0b11, 0b01, 0b11, 0b10, 0b11},
  {0b11, 0b11, 0b11, 0b11, 0b11}, {0b01, 0b11, 0b01, 0b01, 0b01},
  {0b11, 0b01, 0b11, 0b10, 0b11}, {0b11, 0b01, 0b11, 0b01, 0b11},
  {0b11, 0b11, 0b11, 0b01, 0b01}, {0b11, 0b10, 0b11, 0b01, 0b11},
  {0b10, 0b10, 0b11, 0b11, 0b11}, {0b11, 0b01, 0b01, 0b01, 0b01},
  {0b11, 0b11, 0b11, 0b11, 0b11}, {0b11, 0b11, 0b11, 0b01, 0b01},
  {0b00, 0b00, 0b11, 0b00, 0b00}, {0b00, 0b00, 0b00, 0b00, 0b00}
};

int getIndexGlypheArkTTGO(char c) {
  if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
  if (c >= 'A' && c <= 'Z') return c - 'A';
  if (c >= '0' && c <= '9') return 26 + (c - '0');
  if (c == '-') return 36;
  return 37;
}

struct CapsuleArk {
  float x, y;
  int type;
  bool actif;
};
#define MAX_CAPS_ARK 4
CapsuleArk arkCapsules[MAX_CAPS_ARK];

struct LaserArk { float x, y; bool actif; };
#define MAX_LASERS_ARK 8
LaserArk arkLasers[MAX_LASERS_ARK];
unsigned long lastTirLaserArk = 0;

#define MAX_BALLES_ARK 3
struct BalleArk {
  float x, y, vx, vy;
  bool collee;
  float offsetColle;
  unsigned long debutColleMs;
  bool actif;
};
BalleArk arkBalles[MAX_BALLES_ARK];

float arkRaqX = 56;
int arkRaqL = 22;
bool arkModeLaser = false;
bool arkModeAimant = false;
bool arkMegaBalle = false;
unsigned long arkFinMegaMs = 0;

float arkVitBase = -2.9;
int arkRestantes = 0;
int arkNiveau = 1;
int arkRebondsSansDegat = 0;
EntreeScore topArkanoid[MAX_TOP_SCORES];

bool arkTransitionNiv = false;
unsigned long finTransArkMs = 0;

struct ParticuleArk { float x, y, vx, vy; uint16_t col; bool actif; };
const int NB_PART_ARK = 16;
ParticuleArk arkEclats[NB_PART_ARK];
bool arkExplose = false;
unsigned long finExpArkMs = 0;

uint16_t obtenirCouleurBriqueArk(int typeBase, int hp) {
  if (typeBase == 9) return 0xFEA0;
  if (typeBase == 6) {
    if (hp >= 3) return TFT_RED;
    if (hp == 2) return COL_ORANGE;
    return TFT_YELLOW;
  }
  if (typeBase == 5) {
    return (hp >= 2) ? 0xCE79 : COL_GREY;
  }
  if (typeBase == 4) return COL_ORANGE;
  if (typeBase == 3) return TFT_YELLOW;
  if (typeBase == 2) return TFT_GREEN;
  return TFT_CYAN;
}

void placerBalleSurVausArk() {
  for (int i = 0; i < MAX_BALLES_ARK; i++) arkBalles[i].actif = false;
  arkBalles[0].actif = true;
  arkBalles[0].collee = true;
  arkBalles[0].offsetColle = arkRaqL / 2.0f;
  arkBalles[0].debutColleMs = millis();
  arkBalles[0].x = arkRaqX + arkBalles[0].offsetColle;
  arkBalles[0].y = GAME_H - 14;
  arkBalles[0].vx = (random(0, 2) == 0) ? -1.8f : 1.8f;
  arkBalles[0].vy = arkVitBase;
}

void activerMultiBallesArk() {
  int idxSrc = -1;
  for (int i = 0; i < MAX_BALLES_ARK; i++) {
    if (arkBalles[i].actif) { idxSrc = i; break; }
  }
  if (idxSrc == -1) return;

  for (int i = 0; i < MAX_BALLES_ARK; i++) {
    if (!arkBalles[i].actif) {
      arkBalles[i] = arkBalles[idxSrc];
      arkBalles[i].collee = false;
      arkBalles[i].vx = (i == 1) ? -2.1f : 2.1f;
      arkBalles[i].vy = arkVitBase;
      arkBalles[i].actif = true;
    }
  }
}

void initBriquesArk() {
  int etapeCycle = (arkNiveau - 1) % (NB_PATTERNS_ARK + 2);
  bool estNiveauLettres = (etapeCycle == 1 || etapeCycle == (NB_PATTERNS_ARK + 1));
  char lettresSurprise[3] = { 'A', 'S', 'T' };
  uint8_t codesCouleurLettres[3] = { 1, 3, 2 };

  if (etapeCycle == 1) {
    String nomTrim = nomConsole;
    nomTrim.trim();
    if (nomTrim.length() == 0) nomTrim = "AST";
    for (int i = 0; i < 3; i++) {
      lettresSurprise[i] = (i < (int)nomTrim.length()) ? nomTrim.charAt(i) : ' ';
    }
  } else if (etapeCycle == (NB_PATTERNS_ARK + 1)) {
    EntreeScore record1 = getTopItem(0);
    if (record1.pts > 0) {
      lettresSurprise[0] = record1.c1;
      lettresSurprise[1] = record1.c2;
      lettresSurprise[2] = record1.c3;
    } else {
      lettresSurprise[0] = 'T';
      lettresSurprise[1] = 'O';
      lettresSurprise[2] = 'P';
    }
    codesCouleurLettres[0] = 3;
    codesCouleurLettres[1] = 4;
    codesCouleurLettres[2] = 2;
  }

  int pat = (etapeCycle == 0) ? 0 : (etapeCycle - 1);
  arkRestantes = 0;
  arkRebondsSansDegat = 0;
  arkMegaBalle = false;
  arkFinMegaMs = 0;

  for (int t = 0; t < MAX_CAPS_ARK; t++) arkCapsules[t].actif = false;
  for (int l = 0; l < MAX_LASERS_ARK; l++) arkLasers[l].actif = false;

  for (int r = 0; r < ARK_ROWS; r++) {
    for (int c = 0; c < ARK_COLS; c++) {
      arkMur[r][c].x = ARK_OX + c * (ARK_BW + 1);
      arkMur[r][c].y = ARK_OY + r * (ARK_BH + 1);

      uint8_t code = 0;
      if (estNiveauLettres) {
        if (r == 0 || r == 6) {
          code = 5;
        } else if (c != 2 && c != 5) {
          int idxLettre = (c < 2) ? 0 : ((c < 5) ? 1 : 2);
          int bitCol = (c == 0 || c == 3 || c == 6) ? 1 : 0;
          int idxGlyphe = getIndexGlypheArkTTGO(lettresSurprise[idxLettre]);
          bool pixelActif = (GLYPHES_ARK_8C[idxGlyphe][r - 1] >> bitCol) & 0x01;
          if (pixelActif) {
            code = codesCouleurLettres[idxLettre];
          }
        }
      } else {
        code = ARK_PATTERNS[pat][r][c];
      }

      arkMur[r][c].typeBase = code;

      if (code == 0) {
        arkMur[r][c].hp = 0;
      } else if (code == 9) {
        arkMur[r][c].hp = 99;
      } else if (code == 6) {
        arkMur[r][c].hp = 3;
        arkRestantes++;
      } else if (code == 5) {
        arkMur[r][c].hp = 2;
        arkRestantes++;
      } else {
        arkMur[r][c].hp = 1;
        arkRestantes++;
      }
    }
  }
}

void tenterDropCapsuleArk(int bx, int by, int chancePct = 30) {
  if (random(0, 100) >= chancePct) return;
  for (int i = 0; i < MAX_CAPS_ARK; i++) {
    if (!arkCapsules[i].actif) {
      arkCapsules[i].x = bx + 2;
      arkCapsules[i].y = by;
      int r = random(0, 100);
      if (r < 18) arkCapsules[i].type = 0;
      else if (r < 36) arkCapsules[i].type = 1;
      else if (r < 48) arkCapsules[i].type = 2;
      else if (r < 58) arkCapsules[i].type = 3;
      else if (r < 64) arkCapsules[i].type = 4;
      else if (r < 78) arkCapsules[i].type = 5;
      else if (r < 90) arkCapsules[i].type = 6;
      else arkCapsules[i].type = 7;
      arkCapsules[i].actif = true;
      break;
    }
  }
}

void reinitialiserEquipementVaus() {
  arkRaqL = 22;
  arkModeLaser = false;
  arkModeAimant = false;
  arkMegaBalle = false;
  arkFinMegaMs = 0;
  for (int t = 0; t < MAX_CAPS_ARK; t++) arkCapsules[t].actif = false;
  for (int l = 0; l < MAX_LASERS_ARK; l++) arkLasers[l].actif = false;
}

void declencherExplosionRaquette() {
  arkExplose = true;
  finExpArkMs = millis() + 850;
  jouerSon(150, 100, 350);
  const int NB_COLS_EXP = 4;
  uint16_t colsExp[NB_COLS_EXP] = {TFT_WHITE, TFT_YELLOW, COL_ORANGE, TFT_RED};
  for (int i = 0; i < NB_PART_ARK; i++) {
    arkEclats[i].x = arkRaqX + random(0, arkRaqL);
    arkEclats[i].y = GAME_H - 9;
    arkEclats[i].vx = (random(-25, 26) / 10.0);
    arkEclats[i].vy = (random(-32, -8) / 10.0);
    arkEclats[i].col = colsExp[random(0, NB_COLS_EXP)];
    arkEclats[i].actif = true;
  }
}

void resetArkanoid() {
  reinitialiserEquipementVaus();
  arkRaqX = (GAME_W - arkRaqL) / 2;
  arkVitBase = -2.9;
  arkNiveau = 1;
  arkRebondsSansDegat = 0;
  arkExplose = false;
  arkTransitionNiv = false;
  score = 0; vies = 3; gameOver = false; recordBattu = false;
  chargerTop10("ark", topArkanoid);
  initBriquesArk();
  placerBalleSurVausArk();
}

void toucherBriqueArk(int r, int c, bool parBalle = true) {
  if (arkMur[r][c].hp <= 0) return;
  if (arkMur[r][c].hp == 99) {
    arkRebondsSansDegat++;
    jouerSon(1400, 50, 20);
    if (parBalle) {
      tenterDropCapsuleArk(arkMur[r][c].x, arkMur[r][c].y, 25);
    }
    return;
  }
  arkRebondsSansDegat = 0;
  arkMur[r][c].hp--;
if (arkMur[r][c].hp <= 0) {
arkRestantes--;
int pts = (arkMur[r][c].typeBase >= 5) ? 60 : (arkMur[r][c].typeBase * 10);
score += pts;
jouerSon(920, 60, 35);
tenterDropCapsuleArk(arkMur[r][c].x, arkMur[r][c].y, 30);
} else {
jouerSon(460, 65, 30);
}
}
void boucleArkanoid() {
if (gameOver) { gererEcranGameOver("ark", topArkanoid, resetArkanoid); return; }
if (verifierQuitterEnPartie()) return;
unsigned long maintenant = millis();
spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
for (int v = 0; v < vies; v++) {
int vx = 97 - (v * 10);
spr.fillRoundRect(vx, 8, 8, 3, 1, TFT_WHITE);
spr.drawFastVLine(vx, 8, 3, TFT_RED);
spr.drawFastVLine(vx + 7, 8, 3, TFT_RED);
}
spr.drawFastVLine(0, TOP_BAR_H, GAME_H - TOP_BAR_H, COL_GREY);
spr.drawFastVLine(GAME_W - 1, TOP_BAR_H, GAME_H - TOP_BAR_H, COL_GREY);
if (arkTransitionNiv) {
spr.setTextSize(2);
spr.setTextColor(TFT_CYAN);
spr.setCursor(18, 105);
spr.print("NIVEAU ");
spr.setTextColor(TFT_YELLOW);
spr.print(arkNiveau);
spr.setTextSize(1);
if (maintenant > finTransArkMs) {
arkTransitionNiv = false;
reinitialiserEquipementVaus();
initBriquesArk();
arkRaqX = (GAME_W - arkRaqL) / 2;
placerBalleSurVausArk();
}
return;
}
if (arkMegaBalle && maintenant > arkFinMegaMs) {
arkMegaBalle = false;
}
for (int r = 0; r < ARK_ROWS; r++) {
for (int c = 0; c < ARK_COLS; c++) {
int hp = arkMur[r][c].hp;
if (hp <= 0) continue;
int bx = arkMur[r][c].x;
int by = arkMur[r][c].y;
uint16_t col = obtenirCouleurBriqueArk(arkMur[r][c].typeBase, hp);
spr.fillRect(bx, by, ARK_BW, ARK_BH, col);
spr.drawFastHLine(bx, by, ARK_BW - 1, TFT_WHITE);
if ((arkMur[r][c].typeBase == 5 && hp == 1) || (arkMur[r][c].typeBase == 6 && hp < 3)) {
spr.drawLine(bx + 3, by + 1, bx + 10, by + 4, TFT_BLACK);
}
}
}
if (arkExplose) {
for (int i = 0; i < NB_PART_ARK; i++) {
if (!arkEclats[i].actif) continue;
arkEclats[i].x += arkEclats[i].vx;
arkEclats[i].y += arkEclats[i].vy;
arkEclats[i].vy += 0.14;
spr.fillRect((int)arkEclats[i].x, (int)arkEclats[i].y, 2, 2, arkEclats[i].col);
if (arkEclats[i].y > GAME_H || arkEclats[i].x < 0 || arkEclats[i].x > GAME_W) {
arkEclats[i].actif = false;
}
}
if (maintenant > finExpArkMs) {
arkExplose = false;
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
} else {
reinitialiserEquipementVaus();
arkRaqX = (GAME_W - arkRaqL) / 2;
placerBalleSurVausArk();
}
}
return;
}
bool g = (digitalRead(BTN_G) == LOW);
bool d = (digitalRead(BTN_D) == LOW);
if (g && !d && arkRaqX > 2) arkRaqX -= 3.1;
if (d && !g && arkRaqX < GAME_W - arkRaqL - 2) arkRaqX += 3.1;
for (int i = 0; i < MAX_BALLES_ARK; i++) {
if (arkBalles[i].actif && arkBalles[i].collee) {
if ((g && d) || (maintenant - arkBalles[i].debutColleMs > 2500)) {
arkBalles[i].collee = false;
arkBalles[i].vy = arkVitBase;
jouerSon(780, 50, 25);
}
}
}
if (arkModeLaser && maintenant - lastTirLaserArk > 420) {
int slotG = -1, slotD = -1;
for (int l = 0; l < MAX_LASERS_ARK; l++) {
if (!arkLasers[l].actif) {
if (slotG == -1) slotG = l;
else if (slotD == -1) { slotD = l; break; }
}
}
if (slotG != -1 && slotD != -1) {
arkLasers[slotG].x = arkRaqX + 2;
arkLasers[slotG].y = GAME_H - 14;
arkLasers[slotG].actif = true;
arkLasers[slotD].x = arkRaqX + arkRaqL - 4;
arkLasers[slotD].y = GAME_H - 14;
arkLasers[slotD].actif = true;
lastTirLaserArk = maintenant;
jouerSon(1350, 25, 15);
}
}
for (int l = 0; l < MAX_LASERS_ARK; l++) {
if (!arkLasers[l].actif) continue;
arkLasers[l].y -= 4.8;
spr.fillRect((int)arkLasers[l].x, (int)arkLasers[l].y, 2, 6, TFT_RED);
if (arkLasers[l].y < TOP_BAR_H) {
arkLasers[l].actif = false;
continue;
}
for (int r = 0; r < ARK_ROWS && arkLasers[l].actif; r++) {
for (int c = 0; c < ARK_COLS; c++) {
if (arkMur[r][c].hp <= 0) continue;
if (arkLasers[l].x + 1 >= arkMur[r][c].x && arkLasers[l].x <= arkMur[r][c].x + ARK_BW &&
arkLasers[l].y <= arkMur[r][c].y + ARK_BH && arkLasers[l].y + 6 >= arkMur[r][c].y) {
arkLasers[l].actif = false;
toucherBriqueArk(r, c, false);
break;
}
}
}
}
const uint16_t COLS_CAPS[8] = {COL_LBLUE, TFT_RED, COL_ORANGE, TFT_GREEN, COL_PURPLE, TFT_YELLOW, TFT_CYAN, TFT_GREENYELLOW};
const char LETTRES_CAPS[8]  = {'E', 'L', 'S', 'B', 'V', 'M', 'D', 'C'};
for (int i = 0; i < MAX_CAPS_ARK; i++) {
if (!arkCapsules[i].actif) continue;
arkCapsules[i].y += 1.5;
int cx = (int)arkCapsules[i].x;
int cy = (int)arkCapsules[i].y;
int tp = arkCapsules[i].type;
uint16_t colCap = (tp == 5) ? (((maintenant / 80) % 2 == 0) ? COL_PURPLE : TFT_YELLOW) : COLS_CAPS[tp];
spr.fillRoundRect(cx, cy, 11, 7, 3, colCap);
spr.setTextSize(1);
spr.setTextColor((tp == 5 || tp == 6 || tp == 7) ? TFT_BLACK : TFT_WHITE);
spr.setCursor(cx + 3, cy);
spr.print(LETTRES_CAPS[tp]);
if (cy + 7 >= GAME_H - 12 && cy <= GAME_H - 6 && cx + 11 >= arkRaqX && cx <= arkRaqX + arkRaqL) {
arkCapsules[i].actif = false;
jouerSon(1150, 75, 65);
score += 30;
if (tp == 0) {
arkModeLaser = false;
arkRaqL = 32;
if (arkRaqX + arkRaqL > GAME_W - 2) arkRaqX = GAME_W - arkRaqL - 2;
} else if (tp == 1) {
arkRaqL = 22;
arkModeLaser = true;
} else if (tp == 2) {
for (int b = 0; b < MAX_BALLES_ARK; b++) {
if (arkBalles[b].actif) {
arkBalles[b].vy = (arkBalles[b].vy < 0) ? -2.3f : 2.3f;
arkBalles[b].vx *= 0.8f;
}
}
} else if (tp == 3) {
score += 150;
} else if (tp == 4) {
if (vies < 5) vies++;
} else if (tp == 5) {
arkMegaBalle = true;
arkFinMegaMs = maintenant + 10000;
} else if (tp == 6) {
activerMultiBallesArk();
} else if (tp == 7) {
arkModeAimant = true;
}
} else if (cy > GAME_H) {
arkCapsules[i].actif = false;
}
}
int ballesActives = 0;
for (int b = 0; b < MAX_BALLES_ARK; b++) {
if (!arkBalles[b].actif) continue;
ballesActives++;
if (arkBalles[b].collee) {
arkBalles[b].x = arkRaqX + arkBalles[b].offsetColle;
arkBalles[b].y = GAME_H - 14;
} else {
if (arkMegaBalle) {
spr.fillCircle((int)(arkBalles[b].x - arkBalles[b].vx), (int)(arkBalles[b].y - arkBalles[b].vy), 2, COL_ORANGE);
}
arkBalles[b].x += arkBalles[b].vx;
arkBalles[b].y += arkBalles[b].vy;
if (arkBalles[b].x < 3) { arkBalles[b].x = 3; arkBalles[b].vx = -arkBalles[b].vx; jouerSon(520, 40, 20); }
if (arkBalles[b].x > GAME_W - 4) { arkBalles[b].x = GAME_W - 4; arkBalles[b].vx = -arkBalles[b].vx; jouerSon(520, 40, 20); }
if (arkBalles[b].y < TOP_BAR_H + 3) { arkBalles[b].y = TOP_BAR_H + 3; arkBalles[b].vy = -arkBalles[b].vy; jouerSon(580, 40, 20); }
if (arkBalles[b].vy > 0 && arkBalles[b].y >= GAME_H - 14 && arkBalles[b].y <= GAME_H - 8) {
if (arkBalles[b].x >= arkRaqX - 2 && arkBalles[b].x <= arkRaqX + arkRaqL + 2) {
arkBalles[b].vy = -abs(arkBalles[b].vy);
arkBalles[b].y = GAME_H - 15;
arkBalles[b].vx = (arkBalles[b].x - (arkRaqX + arkRaqL / 2.0f)) * 0.24f;
arkRebondsSansDegat = 0;
if (arkModeAimant) {
arkBalles[b].collee = true;
arkBalles[b].offsetColle = constrain(arkBalles[b].x - arkRaqX, 3.0f, (float)(arkRaqL - 3));
arkBalles[b].debutColleMs = maintenant;
}
jouerSon(680, 50, 25);
}
}
if (arkBalles[b].y > GAME_H) {
arkBalles[b].actif = false;
ballesActives--;
continue;
}
bool briqueTouchee = false;
for (int r = 0; r < ARK_ROWS && !briqueTouchee; r++) {
for (int c = 0; c < ARK_COLS; c++) {
if (arkMur[r][c].hp <= 0) continue;
int bx = arkMur[r][c].x;
int by = arkMur[r][c].y;
if (arkBalles[b].x + 2 >= bx && arkBalles[b].x - 2 <= bx + ARK_BW &&
arkBalles[b].y + 2 >= by && arkBalles[b].y - 2 <= by + ARK_BH) {
if (arkMegaBalle) {
if (arkMur[r][c].hp == 99) {
arkMur[r][c].hp = 0;
arkRebondsSansDegat = 0;
score += 80;
jouerSon(1100, 65, 35);
tenterDropCapsuleArk(bx, by, 30);
} else {
arkMur[r][c].hp = 1;
toucherBriqueArk(r, c, true);
}
briqueTouchee = true;
break;
} else {
float prevX = arkBalles[b].x - arkBalles[b].vx;
if (prevX + 2 < bx) {
arkBalles[b].vx = -abs(arkBalles[b].vx);
arkBalles[b].x = bx - 3;
} else if (prevX - 2 > bx + ARK_BW) {
arkBalles[b].vx = abs(arkBalles[b].vx);
arkBalles[b].x = bx + ARK_BW + 3;
} else {
if (arkBalles[b].vy > 0) {
arkBalles[b].vy = -abs(arkBalles[b].vy);
arkBalles[b].y = by - 3;
} else {
arkBalles[b].vy = abs(arkBalles[b].vy);
arkBalles[b].y = by + ARK_BH + 3;
}
}
toucherBriqueArk(r, c, true);
briqueTouchee = true;
break;
}
}
}
}
if (arkRebondsSansDegat >= 12) {
arkRebondsSansDegat = 0;
float decalage = (random(0, 2) == 0) ? 0.55f : -0.55f;
arkBalles[b].vx = constrain(arkBalles[b].vx + decalage, -2.8f, 2.8f);
if (abs(arkBalles[b].vx) < 0.7f) arkBalles[b].vx = (arkBalles[b].vx >= 0) ? 0.9f : -0.9f;
}
}
if (arkBalles[b].actif) {
if (arkMegaBalle) {
uint16_t colMega = ((maintenant / 60) % 2 == 0) ? TFT_YELLOW : TFT_WHITE;
spr.fillCircle((int)arkBalles[b].x, (int)arkBalles[b].y, 3, colMega);
spr.drawCircle((int)arkBalles[b].x, (int)arkBalles[b].y, 4, TFT_RED);
} else {
spr.fillCircle((int)arkBalles[b].x, (int)arkBalles[b].y, 2, TFT_YELLOW);
}
}
}
if (ballesActives == 0) {
vies--;
declencherExplosionRaquette();
return;
}
if (arkRestantes <= 0) {
arkNiveau++;
arkVitBase *= 1.08;
if (arkVitBase < -4.8) arkVitBase = -4.8;
arkTransitionNiv = true;
finTransArkMs = maintenant + 1000;
jouerMelodieVictoire();
return;
}
int rx = (int)arkRaqX;
int ry = GAME_H - 11;
uint16_t colVaus = arkModeLaser ? TFT_YELLOW : (arkModeAimant ? TFT_GREENYELLOW : TFT_WHITE);
spr.fillRoundRect(rx, ry, arkRaqL, 5, 2, colVaus);
spr.fillRect(rx, ry + 1, 3, 3, TFT_RED);
spr.fillRect(rx + arkRaqL - 3, ry + 1, 3, 3, TFT_RED);
if (arkModeLaser) {
spr.drawFastVLine(rx + 2, ry - 2, 2, TFT_RED);
spr.drawFastVLine(rx + arkRaqL - 3, ry - 2, 2, TFT_RED);
}
}
#endif