#ifndef QIX_COL_H
#define QIX_COL_H

// Grille de territoire Qix (43 colonnes x 66 lignes de cellules 3x3 pixels)
#define QX_COLS 43
#define QX_ROWS 66
#define QX_CELL 3
#define QX_OFF_X 3
#define QX_OFF_Y (TOP_BAR_H + 14)

// États des cellules : 0 = vide, 1 = bordure acquise, 2 = rempli, 3 = tracé en cours (Stix)
uint8_t qxGrid[QX_ROWS][QX_COLS];
uint8_t qxFillMark[QX_ROWS][QX_COLS];

// État du marqueur du joueur
int qxX = 21;
int qxY = 0;
int qxDir = 0; // 0 = Droite, 1 = Bas, 2 = Gauche, 3 = Haut
bool qxEnTrace = false;
int qxNiveau = 1;
int qxPctConquis = 0;
unsigned long qxFinInvincMs = 0;
unsigned long qxLastMoveMs = 0;
bool lastGQx = false, lastDQx = false;

// Le Qix (faisceau de lignes géométriques dansant au centre)
float qxBossX = 21.0f, qxBossY = 33.0f;
float qxBossVX = 0.7f, qxBossVY = 0.6f;
float qxBossAng = 0.0f;

// Les Sparx (étincelles patrouillant sur les bordures)
#define MAX_SPARX_QX 2
struct SparxQx {
  int x, y;
  int dir;
  bool actif;
};
SparxQx qxSparx[MAX_SPARX_QX];
unsigned long qxLastSparxMs = 0;

EntreeScore topQix[MAX_TOP_SCORES];

uint8_t getQxCell(int r, int c) {
  if (r < 0 || r >= QX_ROWS || c < 0 || c >= QX_COLS) return 2;
  return *(*(qxGrid + r) + c);
}

void setQxCell(int r, int c, uint8_t val) {
  if (r < 0 || r >= QX_ROWS || c < 0 || c >= QX_COLS) return;
  *(*(qxGrid + r) + c) = val;
}

uint8_t getQxMark(int r, int c) {
  if (r < 0 || r >= QX_ROWS || c < 0 || c >= QX_COLS) return 1;
  return *(*(qxFillMark + r) + c);
}

void setQxMark(int r, int c, uint8_t val) {
  if (r < 0 || r >= QX_ROWS || c < 0 || c >= QX_COLS) return;
  *(*(qxFillMark + r) + c) = val;
}

// Annule le tracé en cours si le joueur est touché pendant un découpage
void annulerTraceQx() {
  for (int r = 0; r < QX_ROWS; r++) {
    for (int c = 0; c < QX_COLS; c++) {
      if (getQxCell(r, c) == 3) setQxCell(r, c, 0);
    }
  }
  qxEnTrace = false;
  // Replace le marqueur sur la bordure la plus proche
  for (int r = 0; r < QX_ROWS; r++) {
    for (int c = 0; c < QX_COLS; c++) {
      if (getQxCell(r, c) == 1) {
        qxX = c;
        qxY = r;
        return;
      }
    }
  }
}

// Remplissage automatique du côté opposé au Qix dès qu'un tracé rejoint une bordure !
void fermerTerritoireQx() {
  // 1. Convertit le tracé (3) en bordure (1)
  for (int r = 0; r < QX_ROWS; r++) {
    for (int c = 0; c < QX_COLS; c++) {
      if (getQxCell(r, c) == 3) setQxCell(r, c, 1);
      setQxMark(r, c, 0);
    }
  }

  // 2. Propagation par file depuis la position du Qix pour marquer la zone qu'il occupe
  int qStartC = constrain((int)qxBossX, 1, QX_COLS - 2);
  int qStartR = constrain((int)qxBossY, 1, QX_ROWS - 2);

  // Si le Qix est pile sur une bordure, cherche une cellule vide voisine
  if (getQxCell(qStartR, qStartC) != 0) {
    for (int dr = -2; dr <= 2; dr++) {
      for (int dc = -2; dc <= 2; dc++) {
        if (getQxCell(qStartR + dr, qStartC + dc) == 0) {
          qStartR += dr;
          qStartC += dc;
          break;
        }
      }
    }
  }

  if (getQxCell(qStartR, qStartC) == 0) {
    setQxMark(qStartR, qStartC, 1);
    bool progres = true;
    while (progres) {
      progres = false;
      for (int r = 1; r < QX_ROWS - 1; r++) {
        for (int c = 1; c < QX_COLS - 1; c++) {
          if (getQxCell(r, c) == 0 && getQxMark(r, c) == 0) {
            if (getQxMark(r - 1, c) == 1 || getQxMark(r + 1, c) == 1 ||
                getQxMark(r, c - 1) == 1 || getQxMark(r, c + 1) == 1) {
              setQxMark(r, c, 1);
              progres = true;
            }
          }
        }
      }
    }
  }

  // 3. Toutes les cellules vides non atteintes par le Qix sont conquises !
  int cellulesGagnees = 0;
  int totalInterieur = (QX_COLS - 2) * (QX_ROWS - 2);
  int totalConquis = 0;

  for (int r = 1; r < QX_ROWS - 1; r++) {
    for (int c = 1; c < QX_COLS - 1; c++) {
      if (getQxCell(r, c) == 0 && getQxMark(r, c) == 0) {
        setQxCell(r, c, 2);
        cellulesGagnees++;
      }
      if (getQxCell(r, c) != 0) totalConquis++;
    }
  }

  // 4. Transforme en rempli (2) les anciennes bordures qui n'ont plus de case vide adjacente
  for (int r = 1; r < QX_ROWS - 1; r++) {
    for (int c = 1; c < QX_COLS - 1; c++) {
      if (getQxCell(r, c) == 1) {
        bool toucheVide = (getQxCell(r - 1, c) == 0 || getQxCell(r + 1, c) == 0 ||
                           getQxCell(r, c - 1) == 0 || getQxCell(r, c + 1) == 0 ||
                           getQxCell(r - 1, c - 1) == 0 || getQxCell(r - 1, c + 1) == 0 ||
                           getQxCell(r + 1, c - 1) == 0 || getQxCell(r + 1, c + 1) == 0);
        if (!toucheVide) setQxCell(r, c, 2);
      }
    }
  }

  qxPctConquis = (totalConquis * 100) / totalInterieur;
  score += cellulesGagnees * 4;
  qxEnTrace = false;
  jouerSon(880, 75, 45);
}

void initNiveauQix(int niv) {
  qxNiveau = niv;
  qxPctConquis = 0;
  qxEnTrace = false;

  for (int r = 0; r < QX_ROWS; r++) {
    for (int c = 0; c < QX_COLS; c++) {
      if (r == 0 || r == QX_ROWS - 1 || c == 0 || c == QX_COLS - 1) {
        setQxCell(r, c, 1); // Cadre extérieur
      } else {
        setQxCell(r, c, 0); // Territoire vierge
      }
    }
  }

  qxX = QX_COLS / 2;
  qxY = 0;
  qxDir = 0;

  qxBossX = QX_COLS / 2.0f;
  qxBossY = QX_ROWS / 2.0f;
  float vitQix = 0.55f + (qxNiveau * 0.08f);
  if (vitQix > 1.25f) vitQix = 1.25f;
  qxBossVX = vitQix;
  qxBossVY = vitQix * 0.85f;

  // Deux Sparx patrouillant sur les bords
  (qxSparx + 0)->x = 0;
  (qxSparx + 0)->y = QX_ROWS - 1;
  (qxSparx + 0)->dir = 0;
  (qxSparx + 0)->actif = true;

  (qxSparx + 1)->x = QX_COLS - 1;
  (qxSparx + 1)->y = QX_ROWS - 1;
  (qxSparx + 1)->dir = 2;
  (qxSparx + 1)->actif = true;

  qxLastMoveMs = millis();
  qxLastSparxMs = millis();
  qxFinInvincMs = millis() + 2500;
}

void resetQix() {
  score = 0;
  vies = 3;
  qxFinInvincMs = millis() + 2500;
  lastGQx = false;
  lastDQx = false;

  initNiveauQix(1);

  gameOver = false;
  recordBattu = false;
  chargerTop10("qixg", topQix);
}

void boucleQix() {
  if (gameOver) { gererEcranGameOver("qixg", topQix, resetQix); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();

  // HUD supérieur : Score, Pourcentage conquis / 75% et Vies
  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);

  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, TFT_BLACK);

  spr.setTextSize(1);
  spr.setTextColor(qxPctConquis >= 75 ? TFT_GREEN : TFT_CYAN);
  spr.setCursor(4, TOP_BAR_H + 3);
  spr.print(qxPctConquis); spr.print("% / 75%");

  for (int v = 0; v < vies; v++) {
    int vx = GAME_W - 10 - (v * 9);
    int vy = TOP_BAR_H + 6;
    spr.drawLine(vx - 3, vy, vx, vy - 3, TFT_YELLOW);
    spr.drawLine(vx, vy - 3, vx + 3, vy, TFT_YELLOW);
    spr.drawLine(vx + 3, vy, vx, vy + 3, TFT_YELLOW);
    spr.drawLine(vx, vy + 3, vx - 3, vy, TFT_YELLOW);
  }

  // --- 1. COMMANDES DU MARQUEUR ([G] = Pivot -90°, [D] = Pivot +90°) ---
  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);

  if (g && !lastGQx) {
    qxDir = (qxDir + 3) % 4; // Tourne à gauche de 90°
    jouerSon(620, 18, 10);
  } else if (d && !lastDQx) {
    qxDir = (qxDir + 1) % 4; // Tourne à droite de 90°
    jouerSon(740, 18, 10);
  }
  lastGQx = g;
  lastDQx = d;

  // Avance automatique du marqueur sur la grille
  if (maintenant - qxLastMoveMs > 42) {
    qxLastMoveMs = maintenant;

    int dx = (qxDir == 0) ? 1 : ((qxDir == 2) ? -1 : 0);
    int dy = (qxDir == 1) ? 1 : ((qxDir == 3) ? -1 : 0);
    int nx = qxX + dx;
    int ny = qxY + dy;

    if (nx >= 0 && nx < QX_COLS && ny >= 0 && ny < QX_ROWS) {
      uint8_t dest = getQxCell(ny, nx);

      if (!qxEnTrace) {
        if (dest == 1) {
          // Glisse librement le long d'une bordure acquise
          qxX = nx;
          qxY = ny;
        } else if (dest == 0) {
          // S'aventure dans la zone vierge : démarre un tracé Stix !
          qxEnTrace = true;
          qxX = nx;
          qxY = ny;
          setQxCell(qxY, qxX, 3);
          jouerSon(420, 15, 8);
        }
      } else {
        // En cours de tracé dans le vide
        if (dest == 0) {
          qxX = nx;
          qxY = ny;
          setQxCell(qxY, qxX, 3);
          if ((qxX + qxY) % 3 == 0) jouerSon(460, 12, 6);
        } else if (dest == 1) {
          // Rejoint une bordure acquise -> Ferme et remplit le territoire !
          qxX = nx;
          qxY = ny;
          fermerTerritoireQx();

          if (qxPctConquis >= 75) {
            int bonusPct = (qxPctConquis - 75) * 100;
            score += 500 + bonusPct;
            jouerMelodieVictoire();
            initNiveauQix(qxNiveau + 1);
            return;
          }
        } else if (dest == 3) {
          // Le marqueur a recoupé son propre tracé -> perte d'une vie
          annulerTraceQx();
          if (maintenant > qxFinInvincMs) {
            vies--;
            qxFinInvincMs = maintenant + 2000;
            jouerSon(150, 90, 150);
            if (vies <= 0) {
              gameOver = true;
              tempsGameOverMs = millis();
              jouerSonGameOver();
              return;
            }
          }
        }
      }
    }
  }

  // --- 2. MOUVEMENT DU QIX (FAISCEAU GÉOMÉTRIQUE NÉON) ---
  float nextBX = qxBossX + qxBossVX;
  float nextBY = qxBossY + qxBossVY;
  int cellBX = getQxCell((int)qxBossY, (int)nextBX);
  int cellBY = getQxCell((int)nextBY, (int)qxBossX);

  if (cellBX == 1 || cellBX == 2) qxBossVX = -qxBossVX;
  else qxBossX = nextBX;

  if (cellBY == 1 || cellBY == 2) qxBossVY = -qxBossVY;
  else qxBossY = nextBY;

  // Légère variation aléatoire de trajectoire comme le Qix original
  if (random(0, 25) == 0) {
    qxBossVX += (random(-15, 16) / 100.0f);
    qxBossVY += (random(-15, 16) / 100.0f);
    float spd = hypot(qxBossVX, qxBossVY);
    float maxSpd = 0.65f + (qxNiveau * 0.08f);
    if (spd > maxSpd) {
      qxBossVX = (qxBossVX / spd) * maxSpd;
qxBossVY = (qxBossVY / spd) * maxSpd;
}
}
qxBossAng += 0.14f;
// Vérifie si le Qix touche le tracé en cours (hitbox réduite à [-1, +1])
if (qxEnTrace) {
int br = (int)qxBossY;
int bc = (int)qxBossX;
bool toucheTrace = false;
for (int dr = -1; dr <= 1; dr++) {
for (int dc = -1; dc <= 1; dc++) {
if (getQxCell(br + dr, bc + dc) == 3) toucheTrace = true;
}
}
if (toucheTrace) {
annulerTraceQx();
if (maintenant > qxFinInvincMs) {
vies--;
qxFinInvincMs = maintenant + 2000;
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
// --- 3. MOUVEMENT DES SPARX SUR LES BORDURES ---
if (maintenant - qxLastSparxMs > 65) {
qxLastSparxMs = maintenant;
for (int s = 0; s < MAX_SPARX_QX; s++) {
SparxQx *sp = qxSparx + s;
if (!sp->actif) continue;
// Cherche à continuer tout droit sur une bordure (1), sinon tourne
int ordres[4] = { sp->dir, (sp->dir + 1) % 4, (sp->dir + 3) % 4, (sp->dir + 2) % 4 };
for (int k = 0; k < 4; k++) {
int nd = *(ordres + k);
int sdx = (nd == 0) ? 1 : ((nd == 2) ? -1 : 0);
int sdy = (nd == 1) ? 1 : ((nd == 3) ? -1 : 0);
if (getQxCell(sp->y + sdy, sp->x + sdx) == 1) {
sp->x += sdx;
sp->y += sdy;
sp->dir = nd;
break;
}
}
}
}
// Collision entre un Sparx et le marqueur sur la bordure (hitbox réduite à la même cellule)
for (int s = 0; s < MAX_SPARX_QX; s++) {
SparxQx *sp = qxSparx + s;
if (sp->actif && sp->x == qxX && sp->y == qxY) {
if (maintenant > qxFinInvincMs) {
annulerTraceQx();
vies--;
qxFinInvincMs = maintenant + 2000;
jouerSon(150, 95, 160);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
}
// --- 4. RENDU GRAPHIQUE VECTORIEL DU TERRITOIRE, DU QIX ET DES SPARX ---
uint16_t colZone = (qxNiveau % 3 == 1) ? 0x1A58 : ((qxNiveau % 3 == 2) ? 0x4908 : 0x1326);
for (int r = 0; r < QX_ROWS; r++) {
for (int c = 0; c < QX_COLS; c++) {
uint8_t cell = getQxCell(r, c);
if (cell == 0) continue;
int px = QX_OFF_X + c * QX_CELL;
int py = QX_OFF_Y + r * QX_CELL;
if (cell == 2) {
spr.fillRect(px, py, QX_CELL, QX_CELL, colZone);
} else if (cell == 1) {
spr.fillRect(px, py, QX_CELL, QX_CELL, TFT_CYAN);
} else if (cell == 3) {
spr.fillRect(px, py, QX_CELL, QX_CELL, TFT_YELLOW);
}
}
}
// Dessin du Qix (faisceau de 4 segments vectoriels rotatifs)
int qPx = QX_OFF_X + (int)(qxBossX * QX_CELL);
int qPy = QX_OFF_Y + (int)(qxBossY * QX_CELL);
for (int l = 0; l < 4; l++) {
float a1 = qxBossAng + (l * 0.45f);
float a2 = a1 + 2.3f;
int x1 = qPx + (int)(cos(a1) * 11.0f);
int y1 = qPy + (int)(sin(a1) * 11.0f);
int x2 = qPx + (int)(cos(a2) * 11.0f);
int y2 = qPy + (int)(sin(a2) * 11.0f);
uint16_t colQ = (l % 2 == 0) ? TFT_RED : ((l == 1) ? TFT_YELLOW : COL_PURPLE);
spr.drawLine(x1, y1, x2, y2, colQ);
}
// Dessin des Sparx (étincelles haute visibilité avec halo + étoile à 8 branches)
for (int s = 0; s < MAX_SPARX_QX; s++) {
SparxQx *sp = qxSparx + s;
if (!sp->actif) continue;
int spx = QX_OFF_X + sp->x * QX_CELL + 1;
int spy = QX_OFF_Y + sp->y * QX_CELL + 1;
bool phase = ((millis() / 55) % 2 == 0);
uint16_t colExt = phase ? TFT_RED : COL_ORANGE;
uint16_t colInt = phase ? TFT_YELLOW : TFT_WHITE;
spr.drawCircle(spx, spy, 5, colExt);
spr.drawLine(spx - 5, spy - 5, spx + 5, spy + 5, colExt);
spr.drawLine(spx - 5, spy + 5, spx + 5, spy - 5, colExt);
spr.drawFastHLine(spx - 6, spy, 13, colInt);
spr.drawFastVLine(spx, spy - 6, 13, colInt);
spr.fillCircle(spx, spy, 2, TFT_WHITE);
}
// Dessin du Marqueur du joueur (vaisseau-flèche directionnel haute visibilité)
bool enInvinc = (maintenant < qxFinInvincMs);
if (!enInvinc || ((maintenant / 80) % 2 == 0)) {
int mx = QX_OFF_X + qxX * QX_CELL + 1;
int my = QX_OFF_Y + qxY * QX_CELL + 1;
// Anneau protecteur visible uniquement pendant l'invincibilité d'apparition
if (enInvinc) {
spr.drawCircle(mx, my, 10, TFT_GREEN);
}
// Vecteur avant (dx, dy) et vecteur latéral (px, py) selon qxDir
// qxDir : 0 = Droite, 1 = Bas, 2 = Gauche, 3 = Haut
int dx = (qxDir == 0) ? 1 : ((qxDir == 2) ? -1 : 0);
int dy = (qxDir == 1) ? 1 : ((qxDir == 3) ? -1 : 0);
int px = -dy;
int py = dx;
// Sommets de la flèche externe (15x15 px, pointe devant, encoche à l'arrière)
int nezX  = mx + dx * 8;
int nezY  = my + dy * 8;
int aileGX = mx - dx * 6 + px * 7;
int aileGY = my - dy * 6 + py * 7;
int aileDX = mx - dx * 6 - px * 7;
int aileDY = my - dy * 6 - py * 7;
int culX  = mx - dx * 3;
int culY  = my - dy * 3;
// Corps rempli jaune pour un contraste maximal sur le fond noir/cyan
spr.fillTriangle(nezX, nezY, aileGX, aileGY, culX, culY, TFT_YELLOW);
spr.fillTriangle(nezX, nezY, aileDX, aileDY, culX, culY, TFT_YELLOW);
// Contour extérieur blanc bien net
spr.drawLine(nezX, nezY, aileGX, aileGY, TFT_WHITE);
spr.drawLine(aileGX, aileGY, culX, culY, TFT_WHITE);
spr.drawLine(culX, culY, aileDX, aileDY, TFT_WHITE);
spr.drawLine(aileDX, aileDY, nezX, nezY, TFT_WHITE);
// Réacteur / cœur rouge vers l'arrière et pointe rouge au nez
spr.fillCircle(mx - dx * 1, my - dy * 1, 2, TFT_RED);
spr.drawPixel(nezX, nezY, TFT_RED);
}
}
#endif