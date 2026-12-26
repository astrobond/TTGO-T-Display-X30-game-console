#ifndef ASTEROIDS_COL_H
#define ASTEROIDS_COL_H

float astJX = 67, astJY = 130, astJVX = 0, astJVY = 0, astAngle = -M_PI / 2.0;

#define MAX_AST_COL 8
const int NB_SOMMETS_AST = 8;

struct AsteroideCol {
  float x, y, vx, vy;
  float rot, vRot;
  int rayon;
  float forme[NB_SOMMETS_AST];
  bool actif;
};
AsteroideCol astListe[MAX_AST_COL];

#define MAX_TIR_AST 4
struct TirAstCol { float x, y, vx, vy; int vie; bool actif; };
TirAstCol astTirs[MAX_TIR_AST];

// Explosion du vaisseau et période d'invincibilité
struct ParticuleAst { float x, y, vx, vy; uint16_t col; bool actif; };
const int NB_PART_AST = 16;
ParticuleAst astEclats[NB_PART_AST];
bool astExplose = false;
unsigned long finExpAstMs = 0;
unsigned long finInvincibiliteAstMs = 0;

unsigned long lastAutoTirAst = 0;
EntreeScore topAsteroids[MAX_TOP_SCORES];

// coteSeparation : 0 = aléatoire 360°, -1 = gauche [-90°, -15°], +1 = droite [+15°, +90°]
void spawnAsteroideCol(int idx, float x, float y, int rayon, float angleBase = 0.0f, int coteSeparation = 0) {
  astListe[idx].x = x;
  astListe[idx].y = y;

  float ang;
  if (coteSeparation != 0) {
    // Écart garanti entre 15° (0.26 rad) et 90° (1.57 rad) du côté choisi
    float ecart = random(26, 158) / 100.0f;
    ang = angleBase + (coteSeparation * ecart);
  } else {
    ang = random(0, 628) / 100.0f;
  }

  float vit = (rayon > 10) ? 0.9f : 1.5f;
  astListe[idx].vx = cos(ang) * vit;
  astListe[idx].vy = sin(ang) * vit;
  astListe[idx].rot = random(0, 628) / 100.0f;
  astListe[idx].vRot = (random(-4, 5) / 100.0f);
  astListe[idx].rayon = rayon;
  astListe[idx].actif = true;

  for (int s = 0; s < NB_SOMMETS_AST; s++) {
    astListe[idx].forme[s] = random(65, 116) / 100.0f;
  }
}

void dessinerAsteroidePolygone(const AsteroideCol &a) {
  int px[NB_SOMMETS_AST];
  int py[NB_SOMMETS_AST];

  for (int s = 0; s < NB_SOMMETS_AST; s++) {
    float theta = a.rot + (s * (2.0 * M_PI / NB_SOMMETS_AST));
    float r = a.rayon * a.forme[s];
    px[s] = (int)(a.x + cos(theta) * r);
    py[s] = (int)(a.y + sin(theta) * r);
  }

  for (int s = 0; s < NB_SOMMETS_AST; s++) {
    int suiv = (s + 1) % NB_SOMMETS_AST;
    spr.drawLine(px[s], py[s], px[suiv], py[suiv], TFT_WHITE);
  }
}

void declencherExplosionVaisseauAst() {
  astExplose = true;
  finExpAstMs = millis() + 900;
  jouerSon(130, 110, 400);

  const int NB_COLS_EXP = 4;
  uint16_t colsExp[NB_COLS_EXP] = {TFT_WHITE, TFT_CYAN, TFT_YELLOW, COL_ORANGE};

  for (int i = 0; i < NB_PART_AST; i++) {
    astEclats[i].x = astJX;
    astEclats[i].y = astJY;
    float ang = random(0, 628) / 100.0;
    float vit = random(8, 28) / 10.0;
    astEclats[i].vx = cos(ang) * vit;
    astEclats[i].vy = sin(ang) * vit;
    astEclats[i].col = colsExp[random(0, NB_COLS_EXP)];
    astEclats[i].actif = true;
  }
}

void initVagueAsteroids() {
  for (int i = 0; i < MAX_AST_COL; i++) astListe[i].actif = false;
  for (int i = 0; i < 4; i++) {
    float sx = (i % 2 == 0) ? random(10, 35) : random(100, 125);
    float sy = (i < 2) ? random(35, 65) : random(190, 225);
    spawnAsteroideCol(i, sx, sy, 13);
  }
}

void resetAsteroids() {
  astJX = GAME_W / 2.0; astJY = (GAME_H + TOP_BAR_H) / 2.0;
  astJVX = 0; astJVY = 0; astAngle = -M_PI / 2.0;
  astExplose = false;
  finInvincibiliteAstMs = millis() + 2500; // 2,5 secondes d'invincibilité au départ
  for (int i = 0; i < MAX_TIR_AST; i++) astTirs[i].actif = false;
  score = 0; vies = 3; gameOver = false; recordBattu = false;

  chargerTop10("ast", topAsteroids);
  initVagueAsteroids();
}

void boucleAsteroids() {
  if (gameOver) { gererEcranGameOver("ast", topAsteroids, resetAsteroids); return; }
  if (verifierQuitterEnPartie()) return;

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
  for (int v = 0; v < vies; v++) {
    int vx = 100 - (v * 10); // Positions X = 100, 90, 80 (juste à gauche de la batterie)
    spr.drawTriangle(vx, 5, vx - 3, 13, vx + 3, 13, TFT_CYAN);
  }

  if (astExplose) {
    for (int i = 0; i < MAX_AST_COL; i++) {
      if (astListe[i].actif) dessinerAsteroidePolygone(astListe[i]);
    }
    for (int i = 0; i < NB_PART_AST; i++) {
      if (!astEclats[i].actif) continue;
      astEclats[i].x += astEclats[i].vx;
      astEclats[i].y += astEclats[i].vy;
      astEclats[i].vx *= 0.96;
      astEclats[i].vy *= 0.96;
      spr.fillRect((int)astEclats[i].x, (int)astEclats[i].y, 2, 2, astEclats[i].col);
    }

    if (millis() > finExpAstMs) {
      astExplose = false;
      if (vies <= 0) {
        gameOver = true;
        tempsGameOverMs = millis();
        jouerSonGameOver();
      } else {
        astJX = GAME_W / 2.0; astJY = (GAME_H + TOP_BAR_H) / 2.0;
        astJVX = 0; astJVY = 0; astAngle = -M_PI / 2.0;
        finInvincibiliteAstMs = millis() + 2500; // 2,5 secondes d'invincibilité à la réapparition
      }
    }
    return;
  }

  bool estInvincible = (millis() < finInvincibiliteAstMs);

  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);

  bool poussee = (g && d);
  if (poussee) {
    astJVX += cos(astAngle) * 0.14;
    astJVY += sin(astAngle) * 0.14;
    if (millis() % 90 < 30) jouerSon(160, 30, 20);
  } else {
    if (g) astAngle -= 0.13;
    if (d) astAngle += 0.13;
  }

  if (millis() - lastAutoTirAst > 360) {
    for (int i = 0; i < MAX_TIR_AST; i++) {
      if (!astTirs[i].actif) {
        astTirs[i].x = astJX + cos(astAngle) * 8;
        astTirs[i].y = astJY + sin(astAngle) * 8;
        astTirs[i].vx = cos(astAngle) * 4.2 + astJVX * 0.3;
        astTirs[i].vy = sin(astAngle) * 4.2 + astJVY * 0.3;
        astTirs[i].vie = 45;
        astTirs[i].actif = true;
        lastAutoTirAst = millis();
        jouerSon(1200, 25, 18);
        break;
      }
    }
  }

  astJVX *= 0.985;
  astJVY *= 0.985;
  astJX += astJVX;
  astJY += astJVY;

  if (astJX < 0) astJX += GAME_W;
  if (astJX >= GAME_W) astJX -= GAME_W;
  if (astJY < TOP_BAR_H) astJY = GAME_H - 1;
  if (astJY >= GAME_H) astJY = TOP_BAR_H + 1;

  for (int i = 0; i < MAX_TIR_AST; i++) {
    if (!astTirs[i].actif) continue;
    astTirs[i].x += astTirs[i].vx;
    astTirs[i].y += astTirs[i].vy;
    astTirs[i].vie--;

    // Désactive le tir dès qu'il franchit les limites de la zone de jeu
    if (astTirs[i].x < 0 || astTirs[i].x >= GAME_W || 
        astTirs[i].y < TOP_BAR_H || astTirs[i].y >= GAME_H || 
        astTirs[i].vie <= 0) {
      astTirs[i].actif = false;
    } else {
      spr.fillCircle((int)astTirs[i].x, (int)astTirs[i].y, 1, TFT_YELLOW);
    }
  }

  bool aucunAsteroide = true;
  for (int i = 0; i < MAX_AST_COL; i++) {
    if (!astListe[i].actif) continue;
    aucunAsteroide = false;

    astListe[i].x += astListe[i].vx;
    astListe[i].y += astListe[i].vy;
    astListe[i].rot += astListe[i].vRot;

    if (astListe[i].x < 0) astListe[i].x += GAME_W;
    if (astListe[i].x >= GAME_W) astListe[i].x -= GAME_W;
    if (astListe[i].y < TOP_BAR_H) astListe[i].y = GAME_H - 1;
    if (astListe[i].y >= GAME_H) astListe[i].y = TOP_BAR_H + 1;

    dessinerAsteroidePolygone(astListe[i]);

    for (int t = 0; t < MAX_TIR_AST; t++) {
      if (!astTirs[t].actif) continue;
      float dist = hypot(astTirs[t].x - astListe[i].x, astTirs[t].y - astListe[i].y);
      if (dist < astListe[i].rayon + 1) {
        astTirs[t].actif = false;
        astListe[i].actif = false;
        bool grosRocher = (astListe[i].rayon > 10);
        score += grosRocher ? 20 : 50;
        jouerSon(grosRocher ? 260 : 420, 75, 55);

        if (grosRocher) {
          float angleOrigine = atan2(astListe[i].vy, astListe[i].vx);
          int crees = 0;
          for (int k = 0; k < MAX_AST_COL && crees < 2; k++) {
            if (!astListe[k].actif) {
              // Le 1er fragment part à gauche (-1), le 2e part à droite (+1)
              int cote = (crees == 0) ? -1 : 1;
              spawnAsteroideCol(k, astListe[i].x, astListe[i].y, 7, angleOrigine, cote);
              crees++;
            }
          }
        }
        break;
      }
    }

    // Collision uniquement si le vaisseau n'est plus invincible
    if (!estInvincible && astListe[i].actif && hypot(astJX - astListe[i].x, astJY - astListe[i].y) < astListe[i].rayon + 3) {
      vies--;
      astListe[i].actif = false;
      declencherExplosionVaisseauAst();
      return;
    }
  }

  // Bonus de score quand l'écran est vide
  if (aucunAsteroide) {
    score += 250;
    jouerMelodieVictoire();
    initVagueAsteroids();
  }

  // Affichage du vaisseau (avec clignotement pendant la période d'invincibilité)
  if (!estInvincible || ((millis() / 80) % 2 == 0)) {
    float x1 = astJX + cos(astAngle) * 8;
    float y1 = astJY + sin(astAngle) * 8;
    float x2 = astJX + cos(astAngle + 2.5) * 6;
    float y2 = astJY + sin(astAngle + 2.5) * 6;
    float x3 = astJX + cos(astAngle - 2.5) * 6;
    float y3 = astJY + sin(astAngle - 2.5) * 6;

    spr.drawTriangle((int)x1, (int)y1, (int)x2, (int)y2, (int)x3, (int)y3, estInvincible ? TFT_YELLOW : TFT_CYAN);

    if (poussee && ((millis() / 60) % 2 == 0)) {
      float fx = astJX - cos(astAngle) * 10;
      float fy = astJY - sin(astAngle) * 10;
      spr.fillCircle((int)fx, (int)fy, 2, COL_ORANGE);
    }
  }
}
#endif
