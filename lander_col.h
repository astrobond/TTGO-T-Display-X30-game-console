#ifndef LANDER_COL_H
#define LANDER_COL_H

float lndX, lndY, lndVX, lndVY, lndAngle, lndFuel;
int lndNiv = 1;
EntreeScore topLander[MAX_TOP_SCORES];
bool lndGagne = false;
int lndMultiGagne = 1;
unsigned long tempsFinLanderMs = 0;
bool besoinRelacherDebutLnd = false;

// Relief lunaire sur 11 points (10 segments de 13.5px sur 135px de large)
const int NB_PTS_SOL_COL = 11;
int lndSolY[NB_PTS_SOL_COL];

// Deux pistes d'atterrissage : 0 = Piste large (x1), 1 = Piste étroite (x2)
struct PisteLander {
  int x, y, w;
  int multi;
};
const int NB_PISTES_LND = 2;
PisteLander lndPistes[NB_PISTES_LND];

// Explosion en cas de crash
struct ParticuleLnd { float x, y, vx, vy; uint16_t col; bool actif; };
const int NB_PART_LND = 18;
ParticuleLnd lndEclats[NB_PART_LND];
bool lndExplose = false;
unsigned long finExpLndMs = 0;

void declencherExplosionLanderCol(float x, float y) {
  lndExplose = true;
  finExpLndMs = millis() + 1000;
  jouerSon(380, 110, 450);

  const int NB_COLS_LND = 4;
  uint16_t colsLnd[NB_COLS_LND] = {TFT_WHITE, TFT_YELLOW, COL_ORANGE, TFT_RED};

  for (int i = 0; i < NB_PART_LND; i++) {
    lndEclats[i].x = x;
    lndEclats[i].y = y;
    lndEclats[i].vx = (random(-24, 25) / 10.0);
    lndEclats[i].vy = (random(-32, 4) / 10.0);
    lndEclats[i].col = colsLnd[random(0, NB_COLS_LND)];
    lndEclats[i].actif = true;
  }
}

void dessinerLemVectoriel(float x, float y, float angle, int niveauFlamme) {
  float cosA = cos(angle);
  float sinA = sin(angle);
  float cosOrth = cos(angle + M_PI / 2.0);
  float sinOrth = sin(angle + M_PI / 2.0);

  int topLX = (int)(x + cosA * 6 - cosOrth * 4);
  int topLY = (int)(y + sinA * 6 - sinOrth * 4);
  int topRX = (int)(x + cosA * 6 + cosOrth * 4);
  int topRY = (int)(y + sinA * 6 + sinOrth * 4);

  int botLX = (int)(x - cosA * 2 - cosOrth * 7);
  int botLY = (int)(y - sinA * 2 - sinOrth * 7);
  int botRX = (int)(x - cosA * 2 + cosOrth * 7);
  int botRY = (int)(y - sinA * 2 + sinOrth * 7);

  spr.drawLine(topLX, topLY, topRX, topRY, TFT_WHITE);
  spr.drawLine(topLX, topLY, botLX, botLY, TFT_WHITE);
  spr.drawLine(topRX, topRY, botRX, botRY, TFT_WHITE);
  spr.drawLine(botLX, botLY, botRX, botRY, TFT_YELLOW);
  spr.drawLine((topLX + botLX) / 2, (topLY + botLY) / 2, (topRX + botRX) / 2, (topRY + botRY) / 2, TFT_CYAN);

  int legLX = (int)(botLX - cosA * 5 - cosOrth * 2);
  int legLY = (int)(botLY - sinA * 5 - sinOrth * 2);
  int legRX = (int)(botRX - cosA * 5 + cosOrth * 2);
  int legRY = (int)(botRY - sinA * 5 + sinOrth * 2);

  spr.drawLine(botLX, botLY, legLX, legLY, TFT_YELLOW);
  spr.drawLine(botRX, botRY, legRX, legRY, TFT_YELLOW);

  spr.drawLine((int)(legLX - cosOrth * 2), (int)(legLY - sinOrth * 2), (int)(legLX + cosOrth * 2), (int)(legLY + sinOrth * 2), TFT_WHITE);
  spr.drawLine((int)(legRX - cosOrth * 2), (int)(legRY - sinOrth * 2), (int)(legRX + cosOrth * 2), (int)(legRY + sinOrth * 2), TFT_WHITE);

  if (niveauFlamme > 0) {
    int baseX = (int)(x - cosA * 3);
    int baseY = (int)(y - sinA * 3);
    int largeur = (niveauFlamme == 2) ? 3 : 2;
    int longueur = (niveauFlamme == 2) ? random(11, 17) : random(7, 10);

    int p1X = (int)(baseX - cosOrth * largeur);
    int p1Y = (int)(baseY - sinOrth * largeur);
    int p2X = (int)(baseX + cosOrth * largeur);
    int p2Y = (int)(baseY + sinOrth * largeur);
    int pointeX = (int)(x - cosA * longueur);
    int pointeY = (int)(y - sinA * longueur);

    spr.fillTriangle(p1X, p1Y, p2X, p2Y, pointeX, pointeY, COL_ORANGE);
    if (niveauFlamme == 2) {
      spr.drawLine(baseX, baseY, (baseX + pointeX) / 2, (baseY + pointeY) / 2, TFT_YELLOW);
    }
  }
}

void dessinerReliefLunaire() {
  float segW = (float)GAME_W / (NB_PTS_SOL_COL - 1);

  for (int i = 0; i < NB_PTS_SOL_COL - 1; i++) {
    int x0 = (int)round(i * segW);
    int x1 = (int)round((i + 1) * segW);
    int y0 = lndSolY[i];
    int y1 = lndSolY[i + 1];

    spr.fillTriangle(x0, y0, x1, y1, x0, GAME_H, COL_DARKBG);
    spr.fillTriangle(x1, y1, x1, GAME_H, x0, GAME_H, COL_DARKBG);
    spr.drawLine(x0, y0, x1, y1, COL_GREY);
  }

  spr.setTextSize(1);
  for (int p = 0; p < NB_PISTES_LND; p++) {
    spr.drawFastHLine(lndPistes[p].x, lndPistes[p].y, lndPistes[p].w, TFT_WHITE);
    spr.drawFastHLine(lndPistes[p].x, lndPistes[p].y + 1, lndPistes[p].w, TFT_WHITE);

    int txtX = lndPistes[p].x + (lndPistes[p].w / 2) - 5;
    int txtY = lndPistes[p].y + 4;
    if (txtY > GAME_H - 9) txtY = GAME_H - 9;
    spr.setTextColor(lndPistes[p].multi == 2 ? TFT_YELLOW : TFT_WHITE);
    spr.setCursor(txtX, txtY);
    spr.print("x"); spr.print(lndPistes[p].multi);
  }
}

void initNivLanderCol() {
  const int P_LARGE = 0;
  const int P_ETROITE = 1;

  lndX = GAME_W / 2.0;
  lndY = TOP_BAR_H + 22;
  lndVX = 0;
  lndVY = 0;
  lndAngle = -M_PI / 2.0;

  lndFuel = 50.0 - ((lndNiv - 1) * 5.0);
  if (lndFuel < 20.0) lndFuel = 20.0;

  lndGagne = false;
  lndExplose = false;
  besoinRelacherDebutLnd = true;

  float segW = (float)GAME_W / (NB_PTS_SOL_COL - 1);

  bool largeAGauche = (random(0, 2) == 0);
  int segLarge = largeAGauche ? random(1, 3) : random(6, 8);
  int segEtroit = largeAGauche ? random(7, 9) : random(1, 3);

  int yLarge = random(GAME_H - 35, GAME_H - 14);
  int yEtroit = random(GAME_H - 55, GAME_H - 16);

  for (int i = 0; i < NB_PTS_SOL_COL; i++) {
    if (i == 0 || i == NB_PTS_SOL_COL - 1) {
      lndSolY[i] = random(GAME_H - 85, GAME_H - 55);
    } else {
      lndSolY[i] = random(GAME_H - 65, GAME_H - 18);
    }
  }

  lndSolY[segLarge] = yLarge;
  lndSolY[segLarge + 1] = yLarge;
  lndSolY[segLarge + 2] = yLarge;

  lndSolY[segEtroit] = yEtroit;
  lndSolY[segEtroit + 1] = yEtroit;

  lndPistes[P_LARGE].x = (int)round(segLarge * segW);
  lndPistes[P_LARGE].w = (int)round(2 * segW);
  lndPistes[P_LARGE].y = yLarge;
  lndPistes[P_LARGE].multi = 1;

  lndPistes[P_ETROITE].x = (int)round(segEtroit * segW);
  lndPistes[P_ETROITE].w = (int)round(segW);
  lndPistes[P_ETROITE].y = yEtroit;
  lndPistes[P_ETROITE].multi = 2;
}

void resetLander() {
  lndNiv = 1;
  score = 0;
  gameOver = false;
  recordBattu = false;
  lndExplose = false;

  chargerTop10("lnd", topLander);
  initNivLanderCol();
}

void boucleLander() {
  if (gameOver) {
    gererEcranGameOver("lnd", topLander, resetLander);
    return;
  }
  if (verifierQuitterEnPartie()) return;

  // HUD supérieur : Carburant, Niveau et Score (à la place des volts)
  spr.setTextSize(1);
  spr.setCursor(4, 7);
  spr.setTextColor(lndFuel < 15 ? TFT_RED : TFT_YELLOW);
  spr.print("F:"); spr.print((int)lndFuel);

  spr.setCursor(36, 7);
  spr.setTextColor(TFT_CYAN);
  spr.print("L:"); spr.print(lndNiv);

  spr.setCursor(64, 7);
  spr.setTextColor(TFT_WHITE);
  spr.print("S:"); spr.print(score);

  dessinerReliefLunaire();

  if (lndExplose) {
    for (int i = 0; i < NB_PART_LND; i++) {
      if (!lndEclats[i].actif) continue;
      lndEclats[i].x += lndEclats[i].vx;
      lndEclats[i].y += lndEclats[i].vy;
      lndEclats[i].vy += 0.08;
      spr.fillRect((int)lndEclats[i].x, (int)lndEclats[i].y, 2, 2, lndEclats[i].col);
    }
    if (millis() > finExpLndMs) {
      lndExplose = false;
      gameOver = true;
      tempsGameOverMs = millis();
      jouerSonGameOver();
    }
    return;
  }

  if (lndGagne) {
    dessinerLemVectoriel(lndX, lndY, -M_PI / 2.0, 0);
    spr.setTextSize(2);
    spr.setTextColor(TFT_GREEN);
    spr.setCursor(24, 65);
    spr.print("LANDED!");

    spr.setTextSize(1);
    spr.setTextColor(TFT_YELLOW);
    spr.setCursor(34, 88);
    spr.print("Bonus x"); spr.print(lndMultiGagne);
    spr.print(" (+"); spr.print(100 * lndMultiGagne); spr.print(")");

    bool verrouFin = (millis() - tempsFinLanderMs < 1200);
    if (!verrouFin) {
      spr.setTextColor(TFT_WHITE);
      spr.setCursor(16, 112);
      spr.print("[D] Niveau suivant");
      spr.setTextColor(COL_ORANGE);
      spr.setCursor(16, 128);
      spr.print("[G] Menu Principal");

      if (digitalRead(BTN_D) == LOW && lastBtnD == HIGH) {
        jouerSon(800, 70, 80);
        lndNiv++;
        initNivLanderCol();
      } else if (digitalRead(BTN_G) == LOW && lastBtnG == HIGH) {
        jouerSon(500, 60, 60);
        besoinRelacherGMenu = true;
        etatCourant = MENU_ACCUEIL;
      }
    }
    return;
  }

  lndVY += 0.018;

  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);

  if (besoinRelacherDebutLnd) {
    if (!g && !d) {
      besoinRelacherDebutLnd = false;
    } else {
      g = false;
      d = false;
    }
  }

  int niveauFlamme = 0;
  static unsigned long lastSonPropLnd = 0;

  if (g && d) {
    if (lndFuel > 0) {
      lndVX += cos(lndAngle) * 0.075;
      lndVY += sin(lndAngle) * 0.075;
      lndFuel -= 0.25;
      niveauFlamme = 2;
      if (millis() - lastSonPropLnd > 75) {
        jouerSon(480, 60, 45);
        lastSonPropLnd = millis();
      }
    }
  } else if (g || d) {
    if (g) lndAngle -= 0.035;
    if (d) lndAngle += 0.035;
  }

  if (lndFuel < 0) lndFuel = 0;

  lndX += lndVX;
  lndY += lndVY;

  if (lndX < 0) lndX += GAME_W;
  if (lndX >= GAME_W) lndX -= GAME_W;

  const float PLAFOND_MAX = -(float)GAME_H;
  bool enButeeHaute = false;
  if (lndY <= PLAFOND_MAX) {
    lndY = PLAFOND_MAX;
    if (lndVY < 0) lndVY = 0;
    enButeeHaute = true;
  }

  if (lndY < TOP_BAR_H + 6) {
    int rx = (int)lndX;
    spr.fillTriangle(rx, TOP_BAR_H + 2, rx - 3, TOP_BAR_H + 7, rx + 3, TOP_BAR_H + 7, TFT_CYAN);

    if (enButeeHaute && ((millis() / 150) % 2 == 0)) {
      spr.setTextSize(2);
      spr.setTextColor(TFT_RED);
      spr.setCursor(20, TOP_BAR_H + 14);
      spr.print("TOO HIGH");
      spr.setTextSize(1);
    }
  }

  int pisteTrouvee = -1;
  for (int p = 0; p < NB_PISTES_LND; p++) {
    if (lndX - 4 >= lndPistes[p].x && lndX + 4 <= lndPistes[p].x + lndPistes[p].w) {
      pisteTrouvee = p;
      break;
    }
  }

  float segW = (float)GAME_W / (NB_PTS_SOL_COL - 1);
  int segIdx = (int)(lndX / segW);
  if (segIdx < 0) segIdx = 0;
if (segIdx > NB_PTS_SOL_COL - 2) segIdx = NB_PTS_SOL_COL - 2;
float x0 = segIdx * segW;
float t = (lndX - x0) / segW;
float hauteurSol = lndSolY[segIdx] * (1.0 - t) + lndSolY[segIdx + 1] * t;
float seuilCollision = (pisteTrouvee != -1) ? (lndPistes[pisteTrouvee].y - 7) : (hauteurSol - 6);
if (lndY >= seuilCollision) {
lndY = seuilCollision;
float diffAngle = abs(sin(lndAngle) - (-1.0));
if (pisteTrouvee != -1 && lndVY < 1.15 && abs(lndVX) < 0.65 && diffAngle < 0.08) {
lndGagne = true;
lndAngle = -M_PI / 2.0;
lndMultiGagne = lndPistes[pisteTrouvee].multi;
tempsFinLanderMs = millis();
jouerMelodieVictoire();
score += (100 * lndMultiGagne) + (int)(lndFuel * 2);
} else {
declencherExplosionLanderCol(lndX, lndY);
return;
}
}
if (lndY > TOP_BAR_H - 6) {
dessinerLemVectoriel(lndX, lndY, lndAngle, niveauFlamme);
}
}
#endif