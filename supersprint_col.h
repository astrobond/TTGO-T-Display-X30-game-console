#ifndef SUPERSPRINT_COL_H
#define SUPERSPRINT_COL_H

// Points de passage (waypoints) définissant le circuit fermé vu de dessus
#define MAX_WP_SS 16
int ssNbWp = 12;
float ssWpX[MAX_WP_SS];
float ssWpY[MAX_WP_SS];
const float SS_DEMI_LARG_PISTE = 16.0f;

// Structure d'une monoplace (indice 0 = Joueur rouge, indices 1..3 = Concurrents IA)
#define NB_CARS_SS 4
struct CarSprint {
  float x, y;
  float angle;
  float vitesse;
  float vitMax;
  float grip;
  int wpCible;
  int tour;
  int spinTimer;
  int huileImmunity;
  uint16_t couleur;
};
CarSprint ssCars[NB_CARS_SS];

// Bonus clé à molette (vitesse + adhérence) et flaque d'huile (tête-à-queue)
float ssCleX = 0.0f, ssCleY = 0.0f;
bool ssCleActive = false;
float ssHuileX = 0.0f, ssHuileY = 0.0f;
bool ssHuileActive = false;

int ssCircuitIdx = 0;
const int SS_MAX_TOURS = 4;
bool ssFinCourse = false;
bool ssJoueurGagne = false;
unsigned long ssFinCourseMs = 0;
unsigned long ssLastSonMoteurMs = 0;

EntreeScore topSuperSprint[MAX_TOP_SCORES];

void setWpSs(int idx, float x, float y) {
  *(ssWpX + idx) = x;
  *(ssWpY + idx) = y;
}

float getWpXSs(int idx) {
  int i = ((idx % ssNbWp) + ssNbWp) % ssNbWp;
  return *(ssWpX + i);
}

float getWpYSs(int idx) {
  int i = ((idx % ssNbWp) + ssNbWp) % ssNbWp;
  return *(ssWpY + i);
}

void placerBonusCircuitSs() {
  int wpCle = ssNbWp / 2;
  ssCleX = getWpXSs(wpCle);
  ssCleY = getWpYSs(wpCle);
  ssCleActive = true;

  int wpHuile = (ssNbWp * 3) / 4;
  ssHuileX = getWpXSs(wpHuile) + 4.0f;
  ssHuileY = getWpYSs(wpHuile);
  ssHuileActive = true;
}

void construireCircuitSs(int idx) {
  ssCircuitIdx = idx % 3;
  int topY = TOP_BAR_H + 22;
  int botY = GAME_H - 18;
  int midY = (topY + botY) / 2;

  if (ssCircuitIdx == 0) {
    // Circuit 1 : Grand Anneau rapide (ovale large)
    ssNbWp = 8;
    setWpSs(0, 67, topY);
    setWpSs(1, 114, topY + 6);
    setWpSs(2, 114, midY);
    setWpSs(3, 114, botY - 6);
    setWpSs(4, 67, botY);
    setWpSs(5, 20, botY - 6);
    setWpSs(6, 20, midY);
    setWpSs(7, 20, topY + 6);
  } else if (ssCircuitIdx == 1) {
    // Circuit 2 : Tracé en Escaliers / Chicane profonde à droite
    ssNbWp = 10;
    setWpSs(0, 67, topY);
    setWpSs(1, 115, topY + 4);
    setWpSs(2, 115, topY + 42);
    setWpSs(3, 86, topY + 42);
    setWpSs(4, 86, botY - 36);
    setWpSs(5, 115, botY - 36);
    setWpSs(6, 115, botY);
    setWpSs(7, 20, botY);
    setWpSs(8, 20, midY);
    setWpSs(9, 20, topY + 4);
  } else {
    // Circuit 3 : Fer à cheval / Double virage serré à gauche
    ssNbWp = 10;
    setWpSs(0, 67, topY);
    setWpSs(1, 115, topY + 4);
    setWpSs(2, 115, botY);
    setWpSs(3, 20, botY);
    setWpSs(4, 20, botY - 40);
    setWpSs(5, 50, botY - 40);
    setWpSs(6, 50, topY + 42);
    setWpSs(7, 20, topY + 42);
    setWpSs(8, 20, topY + 12);
    setWpSs(9, 32, topY + 4);
  }

  // Départ en P4 pour le joueur
  uint16_t cols[] = { TFT_RED, TFT_CYAN, TFT_YELLOW, TFT_GREEN };
  for (int i = 0; i < NB_CARS_SS; i++) {
    CarSprint *c = ssCars + i;
    int rangGrille = (i == 0) ? 3 : (i - 1);
    c->x = 58.0f - (rangGrille * 10.0f);
    c->y = topY + ((rangGrille % 2 == 0) ? -4.0f : 4.0f);
    c->angle = 0.0f;
    c->vitesse = 0.0f;
    c->vitMax = (i == 0) ? 2.45f : (2.05f + (i * 0.08f) + (ssCircuitIdx * 0.07f));
    c->grip = (i == 0) ? 0.115f : 0.105f;
    c->wpCible = 1;
    c->tour = 1;
    c->spinTimer = 0;
    c->huileImmunity = 0;
    c->couleur = cols[i];
  }

  placerBonusCircuitSs();
  ssFinCourse = false;
  ssJoueurGagne = false;
}


float calculerProgressionSs(CarSprint *c) {
  int wpIndex = (c->wpCible == 0) ? ssNbWp : c->wpCible;
  float wx = getWpXSs(c->wpCible);
  float wy = getWpYSs(c->wpCible);
  float distWp = hypot(c->x - wx, c->y - wy);
  return (c->tour * 10000.0f) + (wpIndex * 500.0f) - distWp;
}

int obtenirPositionJoueurSs() {
  float progJoueur = calculerProgressionSs(ssCars + 0);
  int position = 1;
  for (int i = 1; i < NB_CARS_SS; i++) {
    if (calculerProgressionSs(ssCars + i) > progJoueur) {
      position++;
    }
  }
  return position;
}

float distanceAuCentrePisteSs(float px, float py) {
  float minDist = 1e6f;
  for (int i = 0; i < ssNbWp; i++) {
    float x1 = getWpXSs(i);
    float y1 = getWpYSs(i);
    float x2 = getWpXSs(i + 1);
    float y2 = getWpYSs(i + 1);

    float dx = x2 - x1;
    float dy = y2 - y1;
    float lenSq = dx * dx + dy * dy;
    float t = (lenSq > 0.001f) ? (((px - x1) * dx + (py - y1) * dy) / lenSq) : 0.0f;
    t = constrain(t, 0.0f, 1.0f);

    float cx = x1 + t * dx;
    float cy = y1 + t * dy;
    float d = hypot(px - cx, py - cy);
    if (d < minDist) minDist = d;
  }
  return minDist;
}

void dessinerCircuitEtPanneauSs(int posJoueur, int tourJoueur) {
  uint16_t colTerre = (ssCircuitIdx == 0) ? 0x6240 : ((ssCircuitIdx == 1) ? 0x1A42 : 0x4186);
  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, colTerre);

  // 1. Bordures extérieures rouge et blanc (vibreurs)
  int rExt = (int)(SS_DEMI_LARG_PISTE + 2.0f);
  for (int i = 0; i < ssNbWp; i++) {
    float x1 = getWpXSs(i), y1 = getWpYSs(i);
    float x2 = getWpXSs(i + 1), y2 = getWpYSs(i + 1);
    int steps = max(4, (int)(hypot(x2 - x1, y2 - y1) / 3.0f));
    for (int s = 0; s <= steps; s++) {
      float u = (float)s / (float)steps;
      int px = (int)(x1 + (x2 - x1) * u);
      int py = (int)(y1 + (y2 - y1) * u);
      uint16_t colVib = ((i + s) % 2 == 0) ? TFT_RED : TFT_WHITE;
      spr.fillCircle(px, py, rExt, colVib);
    }
  }

  // 2. Ruban d'asphalte
  int rPiste = (int)(SS_DEMI_LARG_PISTE - 1.0f);
  for (int i = 0; i < ssNbWp; i++) {
    float x1 = getWpXSs(i), y1 = getWpYSs(i);
    float x2 = getWpXSs(i + 1), y2 = getWpYSs(i + 1);
    int steps = max(4, (int)(hypot(x2 - x1, y2 - y1) / 3.0f));
    for (int s = 0; s <= steps; s++) {
      float u = (float)s / (float)steps;
      int px = (int)(x1 + (x2 - x1) * u);
      int py = (int)(y1 + (y2 - y1) * u);
      spr.fillCircle(px, py, rPiste, 0x3186);
    }
  }

  // 3. Ligne de départ / arrivée en damier blanc sur le point 0
  int startX = (int)getWpXSs(0);
  int startY = (int)getWpYSs(0);
  for (int dy = -rPiste; dy <= rPiste; dy += 3) {
    spr.drawFastHLine(startX - 2, startY + dy, 4, ((dy / 3) % 2 == 0) ? TFT_WHITE : TFT_BLACK);
  }

  // 4. Panneau d'affichage électronique compact et haute lisibilité
  int panW = 46;
  int panH = 38;
  int panX = (GAME_W - panW) / 2 + (ssCircuitIdx == 2 ? 14 : (ssCircuitIdx == 1 ? -12 : 0));
  int panY = TOP_BAR_H + ((GAME_H - TOP_BAR_H - panH) / 2);

  spr.fillRoundRect(panX, panY, panW, panH, 4, COL_DARKBG);
  spr.drawRoundRect(panX, panY, panW, panH, 4, TFT_WHITE);

  // Rang en gros caractères (P 1 .. P 4)
  spr.setTextSize(2);
  spr.setTextColor(posJoueur == 1 ? TFT_GREEN : TFT_YELLOW);
  spr.setCursor(panX + 7, panY + 3);
  spr.print("P "); spr.print(posJoueur);

  // Compteur de tours (TR 1/4)
  spr.setTextSize(1);
  spr.setTextColor(TFT_CYAN);
  spr.setCursor(panX + 5, panY + 20);
  spr.print("TR "); spr.print(min(SS_MAX_TOURS, tourJoueur)); spr.print("/"); spr.print(SS_MAX_TOURS);

  // Numéro de circuit en blanc pur bien lisible (CIR 1..3)
  spr.setTextColor(TFT_WHITE);
  spr.setCursor(panX + 5, panY + 29);
  spr.print("CIRC "); spr.print(ssCircuitIdx + 1);

}

void dessinerMonoplaceSs(CarSprint *c) {
  int cx = (int)c->x;
  int cy = (int)c->y;
  float ca = cos(c->angle);
  float sa = sin(c->angle);
  float na = -sa;
  float nb = ca;

  int fx = cx + (int)(ca * 8.0f);
  int fy = cy + (int)(sa * 8.0f);
  int bx = cx - (int)(ca * 7.0f);
  int by = cy - (int)(sa * 7.0f);

  spr.fillCircle(cx + (int)(ca * 4.5f + na * 4.5f), cy + (int)(sa * 4.5f + nb * 4.5f), 2, TFT_BLACK);
  spr.fillCircle(cx + (int)(ca * 4.5f - na * 4.5f), cy + (int)(sa * 4.5f - nb * 4.5f), 2, TFT_BLACK);
  spr.fillCircle(cx - (int)(ca * 4.5f + na * 5.0f), cy - (int)(sa * 4.5f + nb * 5.0f), 2, TFT_BLACK);
  spr.fillCircle(cx - (int)(ca * 4.5f - na * 5.0f), cy - (int)(sa * 4.5f - nb * 5.0f), 2, TFT_BLACK);

  spr.drawLine(bx - (int)(na * 4.5f), by - (int)(nb * 4.5f), bx + (int)(na * 4.5f), by + (int)(nb * 4.5f), c->couleur);
  spr.drawLine(bx, by, fx, fy, c->couleur);
  spr.drawLine(bx + (int)na, by + (int)nb, fx, fy, c->couleur);
  spr.drawLine(bx - (int)na, by - (int)nb, fx, fy, c->couleur);
  spr.fillCircle(cx, cy, 4, c->couleur);
  spr.drawCircle(cx, cy, 4, TFT_BLACK);
  spr.fillCircle(cx, cy, 1, TFT_WHITE);
}

void dessinerCleAMoletteSs(int kx, int ky, unsigned long maintenant) {
  uint16_t colCle = ((maintenant / 140) % 2 == 0) ? TFT_YELLOW : TFT_WHITE;

  spr.drawLine(kx - 5, ky + 4, kx + 4, ky - 5, TFT_BLACK);
  spr.drawLine(kx - 4, ky + 5, kx + 5, ky - 4, TFT_BLACK);
  spr.drawLine(kx - 4, ky + 4, kx + 4, ky - 4, colCle);
  spr.drawLine(kx - 4, ky + 3, kx + 3, ky - 4, colCle);

  spr.fillCircle(kx + 5, ky - 5, 3, colCle);
  spr.fillCircle(kx + 6, ky - 6, 1, 0x3186);

  spr.fillCircle(kx - 5, ky + 5, 3, colCle);
  spr.fillCircle(kx - 6, ky + 6, 1, 0x3186);
}

void resetSuperSprint() {
  score = 0;
  construireCircuitSs(0);
  gameOver = false;
  recordBattu = false;
  chargerTop10("sspr", topSuperSprint);
}

void boucleSuperSprint() {
  if (gameOver) { gererEcranGameOver("sspr", topSuperSprint, resetSuperSprint); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();

  CarSprint *joueur = ssCars + 0;
  int posActuelle = obtenirPositionJoueurSs();

  // HUD supérieur : Score uniquement (les infos de course sont sur le panneau central)
  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);

  dessinerCircuitEtPanneauSs(posActuelle, joueur->tour);

  // --- 1. AFFICHAGE DE LA CLÉ À MOLETTE & FLAQUE D'HUILE ---
  if (ssHuileActive) {
    spr.fillCircle((int)ssHuileX, (int)ssHuileY, 5, TFT_BLACK);
    spr.drawCircle((int)ssHuileX, (int)ssHuileY, 5, COL_PURPLE);
  }
  if (ssCleActive) {
    dessinerCleAMoletteSs((int)ssCleX, (int)ssCleY, maintenant);
  }

  // --- 2. ÉCRAN DE FIN DE COURSE ---
  if (ssFinCourse) {
for (int i = 0; i < NB_CARS_SS; i++) dessinerMonoplaceSs(ssCars + i);
spr.fillRoundRect(12, 74, GAME_W - 24, 68, 5, COL_DARKBG);
spr.drawRoundRect(12, 74, GAME_W - 24, 68, 5, ssJoueurGagne ? TFT_GREEN : TFT_RED);
spr.setTextSize(2);
spr.setTextColor(ssJoueurGagne ? TFT_YELLOW : TFT_RED);
spr.setCursor(20, 84);
spr.print(ssJoueurGagne ? "1er PLACE!" : "PERDU!");
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(22, 112);
spr.print(ssJoueurGagne ? "CIRCUIT SUIVANT" : "CLASSEMENT TOP10");
if (maintenant > ssFinCourseMs) {
if (ssJoueurGagne) {
construireCircuitSs(ssCircuitIdx + 1);
} else {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
}
}
return;
}
// --- 3. PILOTAGE DU JOUEUR ---
bool g = (digitalRead(BTN_G) == LOW);
bool d = (digitalRead(BTN_D) == LOW);
if (joueur->spinTimer > 0) {
joueur->spinTimer--;
joueur->angle += 0.35f;
joueur->vitesse *= 0.985f;
} else {
if (g && !d) joueur->angle -= joueur->grip;
if (d && !g) joueur->angle += joueur->grip;
float vitCible = (g || d) ? (joueur->vitMax * 0.90f) : joueur->vitMax;
joueur->vitesse += (vitCible - joueur->vitesse) * 0.08f;
}
if (maintenant - ssLastSonMoteurMs > 85) {
jouerSon(95 + (int)(joueur->vitesse * 45.0f), 15, 18);
ssLastSonMoteurMs = maintenant;
}
// --- 4. MISE À JOUR DES 4 MONOPLACES ---
for (int i = 0; i < NB_CARS_SS; i++) {
CarSprint *c = ssCars + i;
if (i > 0) {
if (c->spinTimer > 0) {
c->spinTimer--;
c->angle += 0.32f;
c->vitesse *= 0.985f;
} else {
float tx = getWpXSs(c->wpCible) + ((i - 2) * 3.5f);
float ty = getWpYSs(c->wpCible) + ((i == 1) ? -3.0f : 3.0f);
float angCible = atan2(ty - c->y, tx - c->x);
float diff = angCible - c->angle;
while (diff > M_PI) diff -= 2.0f * M_PI;
while (diff < -M_PI) diff += 2.0f * M_PI;
if (diff > c->grip) c->angle += c->grip;
else if (diff < -c->grip) c->angle -= c->grip;
else c->angle = angCible;
c->vitesse += (c->vitMax - c->vitesse) * 0.07f;
}
}
float prevX = c->x;
float nextX = c->x + cos(c->angle) * c->vitesse;
float nextY = c->y + sin(c->angle) * c->vitesse;
if (distanceAuCentrePisteSs(nextX, nextY) > SS_DEMI_LARG_PISTE) {
c->vitesse *= 0.80f;
float tx = getWpXSs(c->wpCible);
float ty = getWpYSs(c->wpCible);
float angRetour = atan2(ty - c->y, tx - c->x);
c->x += cos(angRetour) * 1.1f;
c->y += sin(angRetour) * 1.1f;
if (i == 0) jouerSon(160, 25, 15);
} else {
c->x = nextX;
c->y = nextY;
}
// Validation fiable de tous les waypoints et du franchissement exact de la ligne d'arrivée
float wx = getWpXSs(c->wpCible);
float wy = getWpYSs(c->wpCible);
bool wpValide = false;
if (c->wpCible == 0) {
// Franchissement exact de l'abscisse de la ligne d'arrivée (prevX < wx -> c->x >= wx)
if (((prevX < wx && c->x >= wx) || (c->x >= wx && c->x <= wx + 24.0f)) && abs(c->y - wy) <= SS_DEMI_LARG_PISTE + 2.0f) {
wpValide = true;
}
} else {
// Rayon généreux de 24 pixels sur tous les points du circuit pour qu'aucun virage coupé ne rate un point
if (hypot(c->x - wx, c->y - wy) < 24.0f) {
wpValide = true;
}
}
if (wpValide) {
c->wpCible = (c->wpCible + 1) % ssNbWp;
if (c->wpCible == 1) {
c->tour++;
if (i == 0) {
score += 250;
jouerSon(880, 50, 35);
if (!ssCleActive) ssCleActive = true;
}
if (c->tour > SS_MAX_TOURS && !ssFinCourse) {
ssFinCourse = true;
ssJoueurGagne = (i == 0);
ssFinCourseMs = maintenant + 2200;
if (ssJoueurGagne) {
score += 1000;
jouerMelodieVictoire();
}
}
}
}

    // Ramassage de la clé à molette (une IA en tête ne peut pas la prendre tant que le joueur n'est pas P1)
    bool iaBloqueeSurCle = (i > 0 && posActuelle > 1);
    if (ssCleActive && !iaBloqueeSurCle && hypot(c->x - ssCleX, c->y - ssCleY) < 10.0f) {
      ssCleActive = false;
      c->vitMax += 0.14f;
      c->grip += 0.012f;
      if (i == 0) {
        score += 300;
        jouerSon(1150, 60, 40);
      }
    }

// Glissade sur la flaque d'huile
if (c->huileImmunity > 0) c->huileImmunity--;
if (ssHuileActive && c->spinTimer == 0 && c->huileImmunity == 0 && hypot(c->x - ssHuileX, c->y - ssHuileY) < 7.0f) {
c->spinTimer = 16;
c->huileImmunity = 45;
if (c->vitesse < 1.3f) c->vitesse = 1.3f;
if (i == 0) jouerSon(210, 70, 50);
}
}
// Collisions élastiques entre les monoplaces
for (int i = 0; i < NB_CARS_SS; i++) {
for (int j = i + 1; j < NB_CARS_SS; j++) {
CarSprint *c1 = ssCars + i;
CarSprint *c2 = ssCars + j;
float dx = c2->x - c1->x;
float dy = c2->y - c1->y;
float dist = hypot(dx, dy);
if (dist < 9.5f && dist > 0.01f) {
float push = (9.5f - dist) * 0.5f;
c1->x -= (dx / dist) * push;
c1->y -= (dy / dist) * push;
c2->x += (dx / dist) * push;
c2->y += (dy / dist) * push;
}
}
}
score += (int)(joueur->vitesse * 0.5f);
// --- 5. DESSIN DES 4 MONOPLACES ---
for (int i = 0; i < NB_CARS_SS; i++) {
dessinerMonoplaceSs(ssCars + i);
}
}
#endif