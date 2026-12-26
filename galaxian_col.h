#ifndef GALAXIAN_COL_H
#define GALAXIAN_COL_H

#define MAX_GAL 14
struct AlienGalCol {
  float x, y, hx, hy, vx, vy;
  float angle; // Angle d'orientation visuelle en radians (0 = nez vers le haut)
  bool actif, pique;
  int sens;
  float inertie;
  unsigned long t0;
  uint16_t col;
  int rang; // 0 = Base (Cyan), 1 = Escorte (Violet), 2 = Garde (Orange), 3 = Amiral (Jaune/Rouge)
};
AlienGalCol flGal[MAX_GAL];

#define MAX_TIRS_GAL_E 2
struct TirGalE { float x, y; bool actif; };
TirGalE galTirsE[MAX_TIRS_GAL_E];

struct ParticuleEffetGal { float x, y, vx, vy; uint16_t col; int vie; };
#define MAX_EFFETS_GAL 36
ParticuleEffetGal galEffets[MAX_EFFETS_GAL];

struct ParticuleGal { float x, y, vx, vy; uint16_t col; bool actif; };
const int NB_PART_GAL = 16;
ParticuleGal galEclats[NB_PART_GAL];
bool galExplose = false;
unsigned long finExpGalMs = 0;
unsigned long finInvincibiliteGalMs = 0;

bool galTransitionNiv = false;
unsigned long finTransGalMs = 0;

float galJX = 60, galLX = 0, galLY = 0;
bool galLActif = false;
unsigned long nextPique = 0, lastAutoTirGal = 0;
int dirFlGal = 1; float oscGalX = 0; int nivGal = 1;
EntreeScore topGalaxian[MAX_TOP_SCORES];

void initFlotteGalCol() {
  int idx = 0;
  for (int i = 0; i < 5; i++) {
    flGal[idx] = {0, 0, 18.0f + i * 21, (float)TOP_BAR_H + 54, 0, 0, 0.0f, true, false, i < 2 ? -1 : 1, 1.0, 0, TFT_CYAN, 0};
    idx++;
  }
  for (int i = 0; i < 4; i++) {
    flGal[idx] = {0, 0, 28.5f + i * 21, (float)TOP_BAR_H + 40, 0, 0, 0.0f, true, false, i < 2 ? -1 : 1, 1.0, 0, COL_PURPLE, 1};
    idx++;
  }
  for (int i = 0; i < 3; i++) {
    flGal[idx] = {0, 0, 39.0f + i * 21, (float)TOP_BAR_H + 26, 0, 0, 0.0f, true, false, i < 1 ? -1 : 1, 1.0, 0, COL_ORANGE, 2};
    idx++;
  }
  for (int i = 0; i < 2; i++) {
    flGal[idx] = {0, 0, 49.5f + i * 21, (float)TOP_BAR_H + 12, 0, 0, 0.0f, true, false, i == 0 ? -1 : 1, 1.0, 0, TFT_YELLOW, 3};
    idx++;
  }
  for (int e = 0; e < MAX_EFFETS_GAL; e++) galEffets[e].vie = 0;
  nextPique = millis() + 800;
}

void ajouterExplosionAlienGal(float cx, float cy, uint16_t colAile, bool enPique) {
  int nb = enPique ? 12 : 8;
  int crees = 0;
  for (int i = 0; i < MAX_EFFETS_GAL && crees < nb; i++) {
    if (galEffets[i].vie <= 0) {
      galEffets[i].x = cx;
      galEffets[i].y = cy;
      float ang = random(0, 628) / 100.0;
      float vit = random(6, 24) / 10.0;
      galEffets[i].vx = cos(ang) * vit;
      galEffets[i].vy = sin(ang) * vit;
      galEffets[i].col = (crees % 2 == 0) ? colAile : ((crees % 3 == 0) ? TFT_YELLOW : TFT_RED);
      galEffets[i].vie = random(10, 18);
      crees++;
    }
  }
}

void declencherExplosionGal() {
  galExplose = true;
  finExpGalMs = millis() + 900;
  jouerSon(140, 110, 400);

  const int NB_COLS_EXP = 5;
  uint16_t colsExp[NB_COLS_EXP] = {TFT_WHITE, TFT_CYAN, TFT_YELLOW, COL_ORANGE, TFT_RED};

  for (int i = 0; i < NB_PART_GAL; i++) {
    galEclats[i].x = galJX + 7;
    galEclats[i].y = GAME_H - 11;
    galEclats[i].vx = (random(-26, 27) / 10.0);
    galEclats[i].vy = (random(-34, -8) / 10.0);
    galEclats[i].col = colsExp[random(0, NB_COLS_EXP)];
    galEclats[i].actif = true;
  }
}

void dessinerRectRote(float cx, float cy, float dx, float dy, int w, int h, float cosA, float sinA, uint16_t col) {
  for (int py = 0; py < h; py++) {
    for (int px = 0; px < w; px++) {
      float lx = dx + px;
      float ly = dy + py;
      int rx = (int)round(cx + lx * cosA - ly * sinA);
      int ry = (int)round(cy + lx * sinA + ly * cosA);
      spr.drawPixel(rx, ry, col);
    }
  }
}

void dessinerEnnemiGalaxian(int x, int y, int rang, uint16_t col, bool battement, float angle) {
  if (abs(angle) < 0.05f) {
    if (rang == 3) {
      spr.fillRect(x + 6, y, 2, 2, TFT_YELLOW);
      spr.fillRect(x + 4, y + 2, 6, 3, TFT_RED);
      spr.fillRect(x + 2, y + 4, 10, 3, TFT_YELLOW);
      spr.fillRect(x + 5, y + 3, 4, 2, TFT_CYAN);
      if (battement) {
        spr.fillRect(x, y + 3, 2, 5, TFT_YELLOW);
        spr.fillRect(x + 12, y + 3, 2, 5, TFT_YELLOW);
      } else {
        spr.fillRect(x + 1, y + 5, 2, 5, TFT_YELLOW);
        spr.fillRect(x + 11, y + 5, 2, 5, TFT_YELLOW);
      }
      spr.drawPixel(x + 4, y + 8, TFT_RED);
      spr.drawPixel(x + 9, y + 8, TFT_RED);
    } else {
      spr.drawPixel(x + 4, y, TFT_YELLOW);
      spr.drawPixel(x + 9, y, TFT_YELLOW);
      spr.drawPixel(x + 5, y + 1, col);
      spr.drawPixel(x + 8, y + 1, col);
      spr.fillRect(x + 4, y + 2, 6, 5, col);
      spr.fillRect(x + 5, y + 3, 4, 3, TFT_RED);
      spr.drawPixel(x + 5, y + 3, TFT_YELLOW);
      spr.drawPixel(x + 8, y + 3, TFT_YELLOW);
      if (battement) {
        spr.fillRect(x + 1, y + 2, 3, 4, col);
        spr.fillRect(x + 10, y + 2, 3, 4, col);
        spr.drawPixel(x, y + 3, col);
        spr.drawPixel(x + 13, y + 3, col);
      } else {
        spr.fillRect(x + 1, y + 4, 3, 4, col);
        spr.fillRect(x + 10, y + 4, 3, 4, col);
        spr.drawPixel(x, y + 6, col);
        spr.drawPixel(x + 13, y + 6, col);
      }
      spr.drawPixel(x + 4, y + 7, TFT_RED);
      spr.drawPixel(x + 9, y + 7, TFT_RED);
      spr.drawPixel(x + 3, y + 8, TFT_RED);
      spr.drawPixel(x + 10, y + 8, TFT_RED);
    }
    return;
  }

  float cx = x + 6.5f;
  float cy = y + 4.5f;
  float cosA = cos(angle);
  float sinA = sin(angle);

  if (rang == 3) {
    dessinerRectRote(cx, cy, -0.5f, -4.5f, 2, 2, cosA, sinA, TFT_YELLOW);
    dessinerRectRote(cx, cy, -2.5f, -2.5f, 6, 3, cosA, sinA, TFT_RED);
    dessinerRectRote(cx, cy, -4.5f, -0.5f, 10, 3, cosA, sinA, TFT_YELLOW);
    dessinerRectRote(cx, cy, -1.5f, -1.5f, 4, 2, cosA, sinA, TFT_CYAN);
    if (battement) {
      dessinerRectRote(cx, cy, -6.5f, -1.5f, 2, 5, cosA, sinA, TFT_YELLOW);
      dessinerRectRote(cx, cy, 5.5f, -1.5f, 2, 5, cosA, sinA, TFT_YELLOW);
    } else {
      dessinerRectRote(cx, cy, -5.5f, 0.5f, 2, 5, cosA, sinA, TFT_YELLOW);
      dessinerRectRote(cx, cy, 4.5f, 0.5f, 2, 5, cosA, sinA, TFT_YELLOW);
    }
    dessinerRectRote(cx, cy, -2.5f, 3.5f, 1, 1, cosA, sinA, TFT_RED);
    dessinerRectRote(cx, cy, 2.5f, 3.5f, 1, 1, cosA, sinA, TFT_RED);
  } else {
    dessinerRectRote(cx, cy, -2.5f, -4.5f, 1, 1, cosA, sinA, TFT_YELLOW);
    dessinerRectRote(cx, cy, 2.5f, -4.5f, 1, 1, cosA, sinA, TFT_YELLOW);
    dessinerRectRote(cx, cy, -1.5f, -3.5f, 1, 1, cosA, sinA, col);
    dessinerRectRote(cx, cy, 1.5f, -3.5f, 1, 1, cosA, sinA, col);
    dessinerRectRote(cx, cy, -2.5f, -2.5f, 6, 5, cosA, sinA, col);
    dessinerRectRote(cx, cy, -1.5f, -1.5f, 4, 3, cosA, sinA, TFT_RED);
    dessinerRectRote(cx, cy, -1.5f, -1.5f, 1, 1, cosA, sinA, TFT_YELLOW);
    dessinerRectRote(cx, cy, 1.5f, -1.5f, 1, 1, cosA, sinA, TFT_YELLOW);
    if (battement) {
      dessinerRectRote(cx, cy, -5.5f, -2.5f, 3, 4, cosA, sinA, col);
      dessinerRectRote(cx, cy, 3.5f, -2.5f, 3, 4, cosA, sinA, col);
      dessinerRectRote(cx, cy, -6.5f, -1.5f, 1, 1, cosA, sinA, col);
      dessinerRectRote(cx, cy, 6.5f, -1.5f, 1, 1, cosA, sinA, col);
    } else {
      dessinerRectRote(cx, cy, -5.5f, -0.5f, 3, 4, cosA, sinA, col);
      dessinerRectRote(cx, cy, 3.5f, -0.5f, 3, 4, cosA, sinA, col);
      dessinerRectRote(cx, cy, -6.5f, 1.5f, 1, 1, cosA, sinA, col);
      dessinerRectRote(cx, cy, 6.5f, 1.5f, 1, 1, cosA, sinA, col);
    }
    dessinerRectRote(cx, cy, -2.5f, 2.5f, 1, 1, cosA, sinA, TFT_RED);
    dessinerRectRote(cx, cy, 2.5f, 2.5f, 1, 1, cosA, sinA, TFT_RED);
    dessinerRectRote(cx, cy, -3.5f, 3.5f, 1, 1, cosA, sinA, TFT_RED);
    dessinerRectRote(cx, cy, 3.5f, 3.5f, 1, 1, cosA, sinA, TFT_RED);
  }
}

void dessinerJoueurGalaxip(int x, int y) {
  spr.fillRect(x + 6, y, 2, 3, TFT_YELLOW);
  spr.fillRect(x + 5, y + 3, 4, 9, TFT_WHITE);
  spr.fillRect(x + 3, y + 6, 8, 5, TFT_WHITE);
  spr.fillRect(x + 6, y + 5, 2, 3, TFT_CYAN);
  spr.fillRect(x + 1, y + 8, 2, 5, TFT_RED);
  spr.fillRect(x + 11, y + 8, 2, 5, TFT_RED);
  spr.drawFastVLine(x, y + 10, 4, TFT_WHITE);
  spr.drawFastVLine(x + 13, y + 10, 4, TFT_WHITE);
  spr.drawPixel(x + 4, y + 12, COL_ORANGE);
  spr.drawPixel(x + 9, y + 12, COL_ORANGE);
}

void dessinerEtAnimerEffetsGal() {
  for (int e = 0; e < MAX_EFFETS_GAL; e++) {
    if (galEffets[e].vie > 0) {
      galEffets[e].x += galEffets[e].vx;
      galEffets[e].y += galEffets[e].vy;
      galEffets[e].vie--;
      spr.fillRect((int)galEffets[e].x, (int)galEffets[e].y, 2, 2, galEffets[e].col);
    }
  }
}

void resetGalaxian() {
  galJX = GAME_W / 2; galLActif = false; galExplose = false;
  galTransitionNiv = false;
  finInvincibiliteGalMs = millis() + 2500; // 2,5s d'invincibilité au lancement
  for (int t = 0; t < MAX_TIRS_GAL_E; t++) galTirsE[t].actif = false;
  score = 0; vies = 3; gameOver = false; recordBattu = false; nivGal = 1;
  chargerTop10("gal", topGalaxian);
  initFlotteGalCol();
}

void boucleGalaxian() {
  if (gameOver) { gererEcranGameOver("gal", topGalaxian, resetGalaxian); return; }
  if (verifierQuitterEnPartie()) return;

  // HUD supérieur : Score à gauche et Galaxip (Vies) à droite
  spr.setTextSize(1);
  spr.setCursor(4, 7);
  spr.setTextColor(TFT_WHITE, COL_DARKBG);
  spr.print("S:"); spr.print(score);

  for (int v = 0; v < vies; v++) {
    int gx = 100 - (v * 10); // Positions X = 100, 90, 80 (juste à gauche de la batterie)
    spr.fillTriangle(gx, 4, gx - 3, 13, gx + 3, 13, TFT_WHITE); // Fuselage central
    spr.drawFastVLine(gx - 3, 9, 4, TFT_CYAN);                  // Aile gauche
    spr.drawFastVLine(gx + 3, 9, 4, TFT_CYAN);                  // Aile droite
    spr.drawPixel(gx, 4, TFT_RED);                              // Pointe laser rouge
  }

  if (galTransitionNiv) {
    spr.setTextSize(2);
    spr.setTextColor(TFT_CYAN);
    spr.setCursor(18, 105);
    spr.print("NIVEAU ");
    spr.setTextColor(TFT_YELLOW);
    spr.print(nivGal);
    spr.setTextSize(1);

    if (millis() > finTransGalMs) {
      galTransitionNiv = false;
      initFlotteGalCol();
      galLActif = false;
      for (int t = 0; t < MAX_TIRS_GAL_E; t++) galTirsE[t].actif = false;
    }
    return;
  }

  bool battementAiles = ((millis() / 240) % 2 == 0);

  if (galExplose) {
    for (int i = 0; i < MAX_GAL; i++) {
      if (!flGal[i].actif) continue;
      float ax = flGal[i].x, ay = flGal[i].y;
      if (ax >= -14 && ax < GAME_W) {
        dessinerEnnemiGalaxian((int)ax, (int)ay, flGal[i].rang, flGal[i].col, battementAiles, flGal[i].angle);
      }
    }
    for (int t = 0; t < MAX_TIRS_GAL_E; t++) {
if (galTirsE[t].actif) spr.fillRect((int)galTirsE[t].x, (int)galTirsE[t].y, 2, 6, TFT_RED);
}
dessinerEtAnimerEffetsGal();
for (int i = 0; i < NB_PART_GAL; i++) {
if (!galEclats[i].actif) continue;
galEclats[i].x += galEclats[i].vx;
galEclats[i].y += galEclats[i].vy;
galEclats[i].vy += 0.14;
spr.fillRect((int)galEclats[i].x, (int)galEclats[i].y, 2, 2, galEclats[i].col);
}
if (millis() > finExpGalMs) {
galExplose = false;
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
} else {
galJX = GAME_W / 2;
finInvincibiliteGalMs = millis() + 2500; // 2,5s d'invincibilité après réapparition
for (int t = 0; t < MAX_TIRS_GAL_E; t++) galTirsE[t].actif = false;
}
}
return;
}
bool estInvincible = (millis() < finInvincibiliteGalMs);
if (digitalRead(BTN_G) == LOW && galJX > 6) galJX -= 2.6;
if (digitalRead(BTN_D) == LOW && galJX < GAME_W - 20) galJX += 2.6;
if (!galLActif && millis() - lastAutoTirGal > 380) {
galLX = galJX + 6; galLY = GAME_H - 18; galLActif = true; lastAutoTirGal = millis();
jouerSon(1250, 25, 18);
}
if (galLActif) {
galLY -= 5.5;
spr.fillRect((int)galLX, (int)galLY, 2, 7, TFT_YELLOW);
if (galLY < TOP_BAR_H) galLActif = false;
}
oscGalX += dirFlGal * 0.25;
if (oscGalX > 10 || oscGalX < -10) dirFlGal = -dirFlGal;
int enAtt = 0, vivants = 0;
for (int i = 0; i < MAX_GAL; i++) if (flGal[i].actif) { vivants++; if (flGal[i].pique) enAtt++; }
if (millis() > nextPique && enAtt < 3 && vivants > 0) {
int c = random(0, MAX_GAL);
if (flGal[c].actif && !flGal[c].pique) {
flGal[c].pique = true; flGal[c].t0 = millis();
flGal[c].vx = (galJX - (flGal[c].hx + oscGalX)) / 95.0;
flGal[c].vy = 2.0 + nivGal * 0.1;
flGal[c].inertie = random(80, 115) / 100.0;
jouerSon(420, 35, 30);
}
nextPique = millis() + random(vivants <= 4 ? 150 : 350, vivants <= 4 ? 400 : 900);
}
for (int i = 0; i < MAX_GAL; i++) {
if (!flGal[i].actif) continue;
float ax, ay;
if (flGal[i].pique) {
unsigned long tv = millis() - flGal[i].t0;
if (tv < 800) {
float p = (tv / 800.0) * M_PI;
ay = flGal[i].hy - sin(p) * 14.0;
ax = (flGal[i].hx + oscGalX) + flGal[i].sens * (1.0 - cos(p)) * 18.0;
float dxBoucle = flGal[i].sens * sin(p) * 18.0;
float dyBoucle = -cos(p) * 14.0;
flGal[i].angle = atan2(dyBoucle, dxBoucle) + M_PI / 2.0;
flGal[i].x = ax; flGal[i].y = ay;
} else {
if (tv < 950) {
flGal[i].y += flGal[i].vy; ax = flGal[i].x; ay = flGal[i].y;
} else {
flGal[i].y += flGal[i].vy;
float td = tv - 950;
float am = td / 500.0; if (am > 1.0) am = 1.0;
float amp = 28.0 + nivGal * 3.0; if (amp > 55.0) amp = 55.0;
ax = flGal[i].x + flGal[i].vx + (-flGal[i].sens) * (1.0 - cos(td / (550.0 * flGal[i].inertie))) * amp * am;
ay = flGal[i].y;
}
float cibleX = galJX + 7.0f;
float cibleY = (float)(GAME_H - 10);
if (ay < cibleY - 12.0f) {
flGal[i].angle = atan2(cibleY - (ay + 4.5f), cibleX - (ax + 6.5f)) + M_PI / 2.0;
} else {
flGal[i].angle = M_PI;
}
}
if (ay > GAME_H) {
flGal[i].pique = false;
flGal[i].angle = 0.0f;
flGal[i].x = flGal[i].hx + oscGalX;
flGal[i].y = flGal[i].hy;
}
if (random(0, 100) < 5 && ay > TOP_BAR_H + 35 && ay < GAME_H - 35 && ax > 0 && ax < GAME_W - 14) {
for (int t = 0; t < MAX_TIRS_GAL_E; t++) {
if (!galTirsE[t].actif) {
galTirsE[t].x = ax + 7;
galTirsE[t].y = ay + 9;
galTirsE[t].actif = true;
break;
}
}
}
} else {
ax = flGal[i].hx + oscGalX;
ay = flGal[i].hy;
flGal[i].x = ax;
flGal[i].y = ay;
flGal[i].angle = 0.0f;
}
if (ax >= -14 && ax < GAME_W) {
dessinerEnnemiGalaxian((int)ax, (int)ay, flGal[i].rang, flGal[i].col, battementAiles, flGal[i].angle);
if (galLActif && galLX >= ax && galLX <= ax + 14 && galLY >= ay && galLY <= ay + 9) {
galLActif = false;
flGal[i].actif = false;
ajouterExplosionAlienGal(ax + 7, ay + 4, flGal[i].col, flGal[i].pique);
jouerSon(flGal[i].rang == 3 ? 1050 : 800, 65, 40);
int ptsBase = (flGal[i].rang == 3) ? 30 : 15;
score += flGal[i].pique ? (ptsBase * 2) : ptsBase;
}
// Collision avec un vaisseau ennemi uniquement hors période d'invincibilité
if (!estInvincible && ax + 14 >= galJX && ax <= galJX + 14 && ay + 9 >= GAME_H - 16) {
vies--; flGal[i].actif = false;
declencherExplosionGal();
return;
}
}
}
for (int t = 0; t < MAX_TIRS_GAL_E; t++) {
if (!galTirsE[t].actif) continue;
galTirsE[t].y += 3.6;
spr.fillRect((int)galTirsE[t].x, (int)galTirsE[t].y, 2, 6, TFT_RED);
if (galTirsE[t].y > GAME_H) galTirsE[t].actif = false;
// Collision avec un tir ennemi uniquement hors période d'invincibilité
if (!estInvincible && galTirsE[t].x >= galJX && galTirsE[t].x <= galJX + 14 && galTirsE[t].y >= GAME_H - 16) {
galTirsE[t].actif = false;
vies--;
declencherExplosionGal();
return;
}
}
dessinerEtAnimerEffetsGal();
if (vivants == 0) {
nivGal++;
galTransitionNiv = true;
finTransGalMs = millis() + 1000;
jouerMelodieVictoire();
return;
}
// Affichage du chasseur Galaxip avec clignotement pendant les 2,5s d'invincibilité
if (!estInvincible || ((millis() / 80) % 2 == 0)) {
dessinerJoueurGalaxip((int)galJX, GAME_H - 16);
}
}
#endif