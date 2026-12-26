#ifndef CENTIPEDE_COL_H
#define CENTIPEDE_COL_H

// Grille de champignons (15 colonnes x 23 lignes de 9x9 pixels)
#define CP_COLS 15
#define CP_ROWS 23
#define CP_CELL 9
#define CP_OFF_X 0
#define CP_OFF_Y (TOP_BAR_H + 6)

uint8_t cpGrid[CP_ROWS][CP_COLS]; // 0 = vide, 1..4 = points de vie du champignon

// État du joueur (Bug Blaster)
float cpPlayerX = 67.0f;
const float CP_PLAYER_Y = GAME_H - 10.0f;
int cpVague = 1;
unsigned long cpFinInvincMs = 0;
unsigned long cpLastTirMs = 0;

// Fléchettes laser du joueur
#define MAX_TIRS_CP 10
struct TirCp {
  float x, y;
  bool actif;
};
TirCp cpTirs[MAX_TIRS_CP];

// Segments du Mille-Pattes
#define MAX_SEG_CP 14
struct SegCentipede {
  float x, y;
  int dirX;       // -1 = gauche, +1 = droite
  int dirY;       // +1 = descend, -1 = remonte
  bool enDescente;
  float cibleY;
  bool actif;
};
SegCentipede cpSegs[MAX_SEG_CP];

// Araignée bondissante (Spider)
struct AraigneeCp {
  bool actif;
  float x, y;
  float vx, vy;
  unsigned long nextChangeMs;
};
AraigneeCp cpSpider;

// Puce verticale (Flea) avec compteur exact de champignons largués
struct PuceCp {
  bool actif;
  float x, y;
  int hp;
  int dropsRestants;
  int nextDropRow;
};
PuceCp cpFlea;

// Petites explosions lors d'un impact sur un ennemi
#define MAX_EFFETS_CP 36
struct ParticuleEffetCp {
  float x, y, vx, vy;
  uint16_t col;
  int vie;
};
ParticuleEffetCp cpEffets[MAX_EFFETS_CP];

EntreeScore topCentipede[MAX_TOP_SCORES];

void ajouterExplosionCp(float cx, float cy, uint16_t colBase, int nbParticules = 8) {
  int crees = 0;
  for (int i = 0; i < MAX_EFFETS_CP && crees < nbParticules; i++) {
    ParticuleEffetCp *p = cpEffets + i;
    if (p->vie <= 0) {
      p->x = cx;
      p->y = cy;
      float ang = random(0, 628) / 100.0f;
      float vit = random(7, 22) / 10.0f;
      p->vx = cos(ang) * vit;
      p->vy = sin(ang) * vit;
      p->col = (crees % 3 == 0) ? TFT_YELLOW : ((crees % 3 == 1) ? colBase : TFT_WHITE);
      p->vie = random(8, 15);
      crees++;
    }
  }
}

void dessinerEtAnimerEffetsCp() {
  for (int i = 0; i < MAX_EFFETS_CP; i++) {
    ParticuleEffetCp *p = cpEffets + i;
    if (p->vie > 0) {
      p->x += p->vx;
      p->y += p->vy;
      p->vx *= 0.92f;
      p->vy *= 0.92f;
      p->vie--;
      spr.fillRect((int)p->x, (int)p->y, 2, 2, p->col);
    }
  }
}

uint8_t getCpCell(int r, int c) {
  if (r < 0 || r >= CP_ROWS || c < 0 || c >= CP_COLS) return 0;
  return *(*(cpGrid + r) + c);
}

void setCpCell(int r, int c, uint8_t val) {
  if (r < 0 || r >= CP_ROWS || c < 0 || c >= CP_COLS) return;
  *(*(cpGrid + r) + c) = val;
}

void initVagueCentipede(int vague) {
  cpVague = vague;
  for (int i = 0; i < MAX_TIRS_CP; i++) (cpTirs + i)->actif = false;

  int nbSegs = min(MAX_SEG_CP, 10 + vague);
  int dirDep = (random(0, 2) == 0) ? 1 : -1;
  for (int i = 0; i < MAX_SEG_CP; i++) {
    if (i < nbSegs) {
      (cpSegs + i)->x = (GAME_W / 2.0f) - (i * 7.5f * dirDep);
      (cpSegs + i)->y = CP_OFF_Y + 4.0f;
      (cpSegs + i)->dirX = dirDep;
      (cpSegs + i)->dirY = 1;
      (cpSegs + i)->enDescente = false;
      (cpSegs + i)->cibleY = (cpSegs + i)->y;
      (cpSegs + i)->actif = true;
    } else {
      (cpSegs + i)->actif = false;
    }
  }

  cpSpider.actif = false;
  cpSpider.nextChangeMs = millis() + 2500;
  cpFlea.actif = false;
}

void dessinerChampignonCp(int c, int r, uint8_t hp) {
  int x = CP_OFF_X + c * CP_CELL;
  int y = CP_OFF_Y + r * CP_CELL;

  uint16_t colChapeau = (cpVague % 3 == 1) ? TFT_GREEN : ((cpVague % 3 == 2) ? TFT_CYAN : COL_ORANGE);
  uint16_t colPied    = (cpVague % 3 == 1) ? TFT_RED : ((cpVague % 3 == 2) ? TFT_YELLOW : COL_PURPLE);

  int hChapeau = (hp >= 3) ? 5 : ((hp == 2) ? 4 : 3);
  spr.fillRoundRect(x + 1, y + 1, CP_CELL - 2, hChapeau, 2, colChapeau);

  if (hp >= 2) {
    int hPied = (hp == 4) ? 3 : 2;
    spr.fillRect(x + 3, y + 1 + hChapeau, 3, hPied, colPied);
  }
}

void dessinerVaisseauBlasterCp(int x, int y) {
  spr.fillTriangle(x, y - 6, x - 5, y + 4, x + 5, y + 4, TFT_WHITE);
  spr.fillRect(x - 1, y - 8, 3, 4, TFT_RED);
  spr.drawPixel(x - 4, y + 2, TFT_GREEN);
  spr.drawPixel(x + 4, y + 2, TFT_GREEN);
}

void resetCentipede() {
  score = 0;
  vies = 3;
  cpPlayerX = GAME_W / 2.0f;
  cpFinInvincMs = millis() + 2000;
  cpLastTirMs = 0;

  for (int i = 0; i < MAX_EFFETS_CP; i++) (cpEffets + i)->vie = 0;

  for (int r = 0; r < CP_ROWS; r++) {
    for (int c = 0; c < CP_COLS; c++) {
      if (r >= 1 && r <= CP_ROWS - 3 && random(0, 100) < 16) {
        setCpCell(r, c, 4);
      } else {
        setCpCell(r, c, 0);
      }
    }
  }

  initVagueCentipede(1);

  gameOver = false;
  recordBattu = false;
  chargerTop10("cent", topCentipede);
}

void boucleCentipede() {
  if (gameOver) { gererEcranGameOver("cent", topCentipede, resetCentipede); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();

  // HUD supérieur : Score, Vague et Vies
  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
  spr.setCursor(52, 7); spr.setTextColor(TFT_CYAN); spr.print("W:"); spr.print(cpVague);

  for (int v = 0; v < vies; v++) {
    int vx = 100 - (v * 10);
    spr.fillTriangle(vx, 5, vx - 3, 13, vx + 3, 13, TFT_WHITE);
    spr.drawPixel(vx, 4, TFT_RED);
  }

  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, TFT_BLACK);

  // --- 1. DÉPLACEMENT DU BUG BLASTER ---
  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);

  float vitJoueur = 2.6f;
  if (g && !d) cpPlayerX -= vitJoueur;
  if (d && !g) cpPlayerX += vitJoueur;
  if (cpPlayerX < 6.0f) cpPlayerX = 6.0f;
  if (cpPlayerX > GAME_W - 6.0f) cpPlayerX = GAME_W - 6.0f;

  // --- 2. TIR RAPIDE AUTOMATIQUE ---
  if (maintenant - cpLastTirMs > 135) {
    for (int i = 0; i < MAX_TIRS_CP; i++) {
      if (!(cpTirs + i)->actif) {
        (cpTirs + i)->x = cpPlayerX;
        (cpTirs + i)->y = CP_PLAYER_Y - 8.0f;
        (cpTirs + i)->actif = true;
        jouerSon(1400, 18, 10);
        break;
      }
    }
    cpLastTirMs = maintenant;
  }

  // --- 3. AFFICHAGE DE LA GRILLE DE CHAMPIGNONS ---
  int nbChampignonsBas = 0;
  for (int r = 0; r < CP_ROWS; r++) {
    for (int c = 0; c < CP_COLS; c++) {
      uint8_t hp = getCpCell(r, c);
      if (hp > 0) {
        dessinerChampignonCp(c, r, hp);
        if (r >= CP_ROWS - 6) nbChampignonsBas++;
      }
    }
  }

  // --- 4. GESTION DES FLÉCHETTES LASER ---
  for (int i = 0; i < MAX_TIRS_CP; i++) {
    TirCp *t = cpTirs + i;
    if (!t->actif) continue;
    t->y -= 6.2f;

    spr.drawFastVLine((int)t->x, (int)t->y, 6, TFT_YELLOW);

    if (t->y < TOP_BAR_H + 2) {
      t->actif = false;
      continue;
    }

    int col = ((int)t->x - CP_OFF_X) / CP_CELL;
    int row = ((int)t->y - CP_OFF_Y) / CP_CELL;
    uint8_t hp = getCpCell(row, col);
    if (hp > 0) {
      t->actif = false;
      hp--;
      setCpCell(row, col, hp);
      if (hp == 0) {
        score += 5;
        jouerSon(500, 25, 12);
      } else {
        score += 1;
        jouerSon(750, 18, 10);
      }
      continue;
    }

    // Impact sur l'araignée -> Explosion violette/jaune (14 particules)
    if (cpSpider.actif && hypot(t->x - cpSpider.x, t->y - cpSpider.y) < 9.0f) {
      t->actif = false;
      ajouterExplosionCp(cpSpider.x, cpSpider.y, COL_PURPLE, 14);
      cpSpider.actif = false;
      cpSpider.nextChangeMs = maintenant + random(3500, 6000);
      score += 600;
      jouerMelodieVictoire();
      continue;
    }

    // Impact sur la puce -> Petite explosion cyan (6 particules au 1er coup, 12 au coup fatal)
    if (cpFlea.actif && hypot(t->x - cpFlea.x, t->y - cpFlea.y) < 8.5f) {
      t->actif = false;
      cpFlea.hp--;
      if (cpFlea.hp <= 0) {
        ajouterExplosionCp(cpFlea.x, cpFlea.y, TFT_CYAN, 12);
        cpFlea.actif = false;
        score += 200;
        jouerSon(350, 70, 45);
      } else {
        ajouterExplosionCp(cpFlea.x, cpFlea.y, TFT_CYAN, 6);
        jouerSon(850, 40, 20);
      }
      continue;
    }
  }

  // --- 5. MOUVEMENT DU MILLE-PATTES & DIVISION (SANS BLOCAGE DE BORD) ---
  float vitSeg = 1.15f + (cpVague * 0.14f);
  if (vitSeg > 2.4f) vitSeg = 2.4f;
  int actifs = 0;

  for (int i = 0; i < MAX_SEG_CP; i++) {
    SegCentipede *s = cpSegs + i;
    if (!s->actif) continue;
    actifs++;

    if (s->enDescente) {
      s->y += vitSeg * s->dirY;
      if ((s->dirY > 0 && s->y >= s->cibleY) || (s->dirY < 0 && s->y <= s->cibleY)) {
        s->y = s->cibleY;
        s->enDescente = false;
        s->dirX = -s->dirX;
        if (s->x < 6.0f) s->x = 6.0f;
        if (s->x > GAME_W - 6.0f) s->x = GAME_W - 6.0f;
        s->x += s->dirX * 2.0f;
      }
    } else {
      float nextX = s->x + s->dirX * vitSeg;
      int colDevant = ((int)(nextX + s->dirX * 4.0f) - CP_OFF_X) / CP_CELL;
      int rowActuel = ((int)s->y - CP_OFF_Y) / CP_CELL;

      bool hitBord = (s->dirX < 0 && nextX <= 5.0f) || (s->dirX > 0 && nextX >= GAME_W - 5.0f);
      bool hitChamp = (colDevant >= 0 && colDevant < CP_COLS && getCpCell(rowActuel, colDevant) > 0);

      if (hitBord || hitChamp) {
        s->enDescente = true;
        if (s->dirY > 0 && s->y >= CP_PLAYER_Y - 2.0f) s->dirY = -1;
        else if (s->dirY < 0 && s->y <= GAME_H - 64.0f) s->dirY = 1;
        s->cibleY = s->y + (CP_CELL * s->dirY);
      } else {
        s->x = nextX;
      }
    }

    bool estTete = (i == 0 || !(cpSegs + i - 1)->actif);
    uint16_t colCorps = estTete ? TFT_RED : TFT_GREEN;
    spr.fillCircle((int)s->x, (int)s->y, 4, colCorps);
    if (estTete) {
      spr.drawPixel((int)s->x + s->dirX * 2, (int)s->y - 2, TFT_YELLOW);
      spr.drawPixel((int)s->x + s->dirX * 2, (int)s->y + 2, TFT_YELLOW);
    } else {
      int patteOff = ((millis() / 60 + i) % 2 == 0) ? -1 : 1;
      spr.drawPixel((int)s->x + patteOff, (int)s->y + 4, COL_ORANGE);
    }

    bool touche = false;
    for (int t = 0; t < MAX_TIRS_CP; t++) {
      if (!(cpTirs + t)->actif) continue;
      if (hypot((cpTirs + t)->x - s->x, (cpTirs + t)->y - s->y) < 6.5f) {
        (cpTirs + t)->actif = false;
        touche = true;
        break;
      }
    }
if (touche) {
  int colM = ((int)s->x - CP_OFF_X) / CP_CELL;
int rowM = ((int)s->y - CP_OFF_Y) / CP_CELL;
if (rowM >= 1 && rowM < CP_ROWS - 1) setCpCell(rowM, colM, 4);
// Petite explosion colorée selon qu'il s'agit d'une tête (rouge) ou d'un anneau (vert)
ajouterExplosionCp(s->x, s->y, colCorps, estTete ? 11 : 8);
s->actif = false;
actifs--;
score += estTete ? 100 : 25;
jouerSon(380, 65, 35);
continue;
}
if (maintenant > cpFinInvincMs && hypot(s->x - cpPlayerX, s->y - CP_PLAYER_Y) < 8.5f) {
ajouterExplosionCp(cpPlayerX, CP_PLAYER_Y, TFT_RED, 16);
vies--;
cpFinInvincMs = maintenant + 2200;
jouerSon(140, 100, 180);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
// Tous les segments du mille-pattes ont été détruits -> Vague suivante !
if (actifs <= 0) {
score += 500;
jouerMelodieVictoire();
initVagueCentipede(cpVague + 1);
return;
}
// --- 6. ARAIGNÉE BONDISSANTE (SPIDER) ---
if (!cpSpider.actif && maintenant > cpSpider.nextChangeMs) {
cpSpider.actif = true;
bool deGauche = (random(0, 2) == 0);
cpSpider.x = deGauche ? 6.0f : (GAME_W - 6.0f);
cpSpider.y = GAME_H - 55.0f;
cpSpider.vx = deGauche ? 1.1f : -1.1f;
cpSpider.vy = -1.6f;
cpSpider.nextChangeMs = maintenant + 450;
}
if (cpSpider.actif) {
if (maintenant > cpSpider.nextChangeMs) {
int choix = random(0, 3);
if (choix == 0) cpSpider.vx = 0.0f;
else if (abs(cpSpider.vx) < 0.1f) cpSpider.vx = (cpSpider.x < GAME_W / 2) ? 1.1f : -1.1f;
cpSpider.vy = (cpSpider.y > GAME_H - 25.0f) ? -1.8f : 1.7f;
cpSpider.nextChangeMs = maintenant + random(350, 650);
}
cpSpider.x += cpSpider.vx;
cpSpider.y += cpSpider.vy;
if (cpSpider.y < GAME_H - 72.0f) cpSpider.vy = abs(cpSpider.vy);
if (cpSpider.y > GAME_H - 10.0f) cpSpider.vy = -abs(cpSpider.vy);
int colS = ((int)cpSpider.x - CP_OFF_X) / CP_CELL;
int rowS = ((int)cpSpider.y - CP_OFF_Y) / CP_CELL;
if (getCpCell(rowS, colS) > 0 && random(0, 10) < 4) setCpCell(rowS, colS, 0);
int sx = (int)cpSpider.x, sy = (int)cpSpider.y;
int patte = ((millis() / 70) % 2 == 0) ? 2 : -2;
spr.fillCircle(sx, sy, 3, COL_PURPLE);
spr.drawLine(sx - 3, sy, sx - 7, sy - 3 + patte, TFT_RED);
spr.drawLine(sx - 3, sy + 1, sx - 7, sy + 4 - patte, TFT_RED);
spr.drawLine(sx + 3, sy, sx + 7, sy - 3 + patte, TFT_RED);
spr.drawLine(sx + 3, sy + 1, sx + 7, sy + 4 - patte, TFT_RED);
if (cpSpider.x < -8.0f || cpSpider.x > GAME_W + 8.0f) {
cpSpider.actif = false;
cpSpider.nextChangeMs = maintenant + random(3000, 5000);
} else if (maintenant > cpFinInvincMs && hypot(cpSpider.x - cpPlayerX, cpSpider.y - CP_PLAYER_Y) < 9.5f) {
ajouterExplosionCp(cpPlayerX, CP_PLAYER_Y, TFT_RED, 16);
cpSpider.actif = false;
vies--;
cpFinInvincMs = maintenant + 2200;
jouerSon(140, 100, 180);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
// --- 7. LA PUCE VERTICALE (FLEA) : DÉPOSE EXACTEMENT 3 CHAMPIGNONS ESPACÉS ---
if (!cpFlea.actif && nbChampignonsBas < 4 && random(0, 140) == 0) {
cpFlea.actif = true;
cpFlea.x = (random(1, CP_COLS - 1) * CP_CELL) + 4.0f;
cpFlea.y = CP_OFF_Y;
cpFlea.hp = 2;
cpFlea.dropsRestants = 3;
cpFlea.nextDropRow = random(4, 8);
}
if (cpFlea.actif) {
cpFlea.y += (cpFlea.hp == 1) ? 3.0f : 2.0f;
int colF = ((int)cpFlea.x - CP_OFF_X) / CP_CELL;
int rowF = ((int)cpFlea.y - CP_OFF_Y) / CP_CELL;
if (cpFlea.dropsRestants > 0 && rowF >= cpFlea.nextDropRow && rowF < CP_ROWS - 3) {
if (getCpCell(rowF, colF) == 0) {
setCpCell(rowF, colF, 4);
}
cpFlea.dropsRestants--;
cpFlea.nextDropRow = rowF + random(4, 6);
}
int fx = (int)cpFlea.x, fy = (int)cpFlea.y;
spr.fillRoundRect(fx - 3, fy - 3, 7, 6, 2, TFT_CYAN);
spr.drawPixel(fx - 2, fy + 3, TFT_YELLOW);
spr.drawPixel(fx + 2, fy + 3, TFT_YELLOW);
if (cpFlea.y > GAME_H) {
cpFlea.actif = false;
} else if (maintenant > cpFinInvincMs && hypot(cpFlea.x - cpPlayerX, cpFlea.y - CP_PLAYER_Y) < 8.5f) {
ajouterExplosionCp(cpPlayerX, CP_PLAYER_Y, TFT_RED, 16);
cpFlea.actif = false;
vies--;
cpFinInvincMs = maintenant + 2200;
jouerSon(140, 100, 180);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
// --- 8. ANIMATION DES EXPLOSIONS ---
dessinerEtAnimerEffetsCp();
// --- 9. VAISSEAU DU JOUEUR ---
if (maintenant > cpFinInvincMs || ((maintenant / 70) % 2 == 0)) {
dessinerVaisseauBlasterCp((int)cpPlayerX, (int)CP_PLAYER_Y);
}
}
#endif