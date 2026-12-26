#ifndef SNAKE_COL_H
#define SNAKE_COL_H

#define SNK_BLOC 12
#define SNK_GW 11
#define SNK_GH 17
#define SNK_OX 1
#define SNK_OY 30
#define MAX_SNK 187

int snkX[MAX_SNK], snkY[MAX_SNK];
int snkLen = 3, snkDir = 0, snkNextDir = 0;
int pomX = 5, pomY = 8;
unsigned long lastStepSnk = 0, vitSnk = 175;
EntreeScore topSnake[MAX_TOP_SCORES];
bool lastGSnk = HIGH, lastDSnk = HIGH;

// Système d'explosion en chaîne (de la tête vers la queue)
struct ParticuleSnk { float x, y, vx, vy; uint16_t col; int vie; };
#define MAX_PART_SNK 45
ParticuleSnk snkEclats[MAX_PART_SNK];
bool snkExplose = false;
int snkIndexExplose = 0;
unsigned long lastBoomSnkMs = 0;

void ajouterEclatsAnneauSnk(int idxAnneau) {
  int cx = SNK_OX + snkX[idxAnneau] * SNK_BLOC + (SNK_BLOC / 2);
  int cy = SNK_OY + snkY[idxAnneau] * SNK_BLOC + (SNK_BLOC / 2);
  const int NB_COLS_SNK = 4;
  uint16_t colsSnk[NB_COLS_SNK] = {TFT_YELLOW, COL_ORANGE, TFT_RED, TFT_WHITE};

  // Gamme descendante audible sur buzzer passif (de 900 Hz vers 350 Hz)
  int freqExplosion = 900 - (idxAnneau * 45);
  if (freqExplosion < 350) freqExplosion = 350;
  jouerSon(freqExplosion, 85, 50);

  int crees = 0;
  for (int i = 0; i < MAX_PART_SNK && crees < 6; i++) {
    if (snkEclats[i].vie <= 0) {
      snkEclats[i].x = cx;
      snkEclats[i].y = cy;
      float ang = random(0, 628) / 100.0;
      float vit = random(8, 26) / 10.0;
      snkEclats[i].vx = cos(ang) * vit;
      snkEclats[i].vy = sin(ang) * vit;
      snkEclats[i].col = (idxAnneau == 0) ? TFT_YELLOW : colsSnk[random(0, NB_COLS_SNK)];
      snkEclats[i].vie = random(12, 20);
      crees++;
    }
  }
}

void declencherExplosionChaineSnk() {
  snkExplose = true;
  snkIndexExplose = 0;
  for (int i = 0; i < MAX_PART_SNK; i++) snkEclats[i].vie = 0;
  ajouterEclatsAnneauSnk(0);
  snkIndexExplose = 1;
  lastBoomSnkMs = millis();
}

void genPommeCol() {
  bool ok = false;
  while (!ok) {
    pomX = random(0, SNK_GW);
    pomY = random(0, SNK_GH);
    ok = true;
    for (int i = 0; i < snkLen; i++) {
      if (snkX[i] == pomX && snkY[i] == pomY) ok = false;
    }
  }
}

void resetSnake() {
  snkLen = 3;
  snkDir = 0;
  snkNextDir = 0;
  snkExplose = false;
  snkIndexExplose = 0;
  for (int i = 0; i < MAX_PART_SNK; i++) snkEclats[i].vie = 0;

  for (int i = 0; i < snkLen; i++) {
    snkX[i] = SNK_GW / 2;
    snkY[i] = (SNK_GH / 2) + i;
  }
  score = 0;
  gameOver = false;
  recordBattu = false;
  vitSnk = 175;
  lastGSnk = HIGH;
  lastDSnk = HIGH;

  chargerTop10("snk", topSnake);
  genPommeCol();
  lastStepSnk = millis();
}

void dessinerSerpentCol(int indexDepart) {
  for (int i = indexDepart; i < snkLen; i++) {
    int px = SNK_OX + snkX[i] * SNK_BLOC;
    int py = SNK_OY + snkY[i] * SNK_BLOC;
    if (i == 0) {
      spr.fillRoundRect(px, py, SNK_BLOC - 1, SNK_BLOC - 1, 3, TFT_YELLOW);
      if (snkDir == 0) { spr.fillRect(px + 2, py + 2, 2, 2, TFT_BLACK); spr.fillRect(px + 7, py + 2, 2, 2, TFT_BLACK); }
      else if (snkDir == 1) { spr.fillRect(px + 7, py + 2, 2, 2, TFT_BLACK); spr.fillRect(px + 7, py + 7, 2, 2, TFT_BLACK); }
      else if (snkDir == 2) { spr.fillRect(px + 2, py + 7, 2, 2, TFT_BLACK); spr.fillRect(px + 7, py + 7, 2, 2, TFT_BLACK); }
      else { spr.fillRect(px + 2, py + 2, 2, 2, TFT_BLACK); spr.fillRect(px + 2, py + 7, 2, 2, TFT_BLACK); }
    } else {
      uint16_t colAnneau = (snkExplose && i == indexDepart) ? COL_ORANGE : TFT_GREEN;
      spr.fillRoundRect(px, py, SNK_BLOC - 1, SNK_BLOC - 1, 3, colAnneau);
    }
  }
}

void boucleSnake() {
  if (gameOver) { gererEcranGameOver("snk", topSnake, resetSnake); return; }
  if (verifierQuitterEnPartie()) return;

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);

  spr.drawRect(SNK_OX - 1, SNK_OY - 1, SNK_GW * SNK_BLOC + 2, SNK_GH * SNK_BLOC + 2, COL_GREY);

  int apx = SNK_OX + pomX * SNK_BLOC + 6;
  int apy = SNK_OY + pomY * SNK_BLOC + 6;
  spr.fillCircle(apx, apy, 4, TFT_RED);
  spr.drawPixel(apx - 1, apy - 1, TFT_WHITE);
  spr.drawFastHLine(apx, apy - 5, 2, TFT_GREEN);

  if (snkExplose) {
    if (snkIndexExplose < snkLen && millis() - lastBoomSnkMs > 55) {
      ajouterEclatsAnneauSnk(snkIndexExplose);
      snkIndexExplose++;
      lastBoomSnkMs = millis();
    }

    dessinerSerpentCol(snkIndexExplose);

    bool particulesActives = false;
    for (int i = 0; i < MAX_PART_SNK; i++) {
      if (snkEclats[i].vie > 0) {
        snkEclats[i].x += snkEclats[i].vx;
        snkEclats[i].y += snkEclats[i].vy;
        snkEclats[i].vx *= 0.95;
        snkEclats[i].vy *= 0.95;
        snkEclats[i].vie--;
        spr.fillRect((int)snkEclats[i].x, (int)snkEclats[i].y, 2, 2, snkEclats[i].col);
        particulesActives = true;
      }
    }

    if (snkIndexExplose >= snkLen && !particulesActives) {
      snkExplose = false;
      gameOver = true;
      tempsGameOverMs = millis();
      jouerSonGameOver();
    }
    return;
  }

  bool cg = digitalRead(BTN_G), cd = digitalRead(BTN_D);
  if (cg == LOW && lastGSnk == HIGH) {
    snkNextDir = (snkDir + 3) % 4;
    jouerSon(750, 45, 45);
  }
  if (cd == LOW && lastDSnk == HIGH) {
    snkNextDir = (snkDir + 1) % 4;
    jouerSon(850, 45, 45);
  }
  lastGSnk = cg;
  lastDSnk = cd;

  if (millis() - lastStepSnk > vitSnk) {
    snkDir = snkNextDir;
    const int TETE = 0;
    int tx = snkX[TETE], ty = snkY[TETE];
    if (snkDir == 0) ty--;
    else if (snkDir == 1) tx++;
    else if (snkDir == 2) ty++;
    else tx--;

    bool crash = (tx < 0 || tx >= SNK_GW || ty < 0 || ty >= SNK_GH);
    for (int i = 0; i < snkLen; i++) {
      if (snkX[i] == tx && snkY[i] == ty) crash = true;
    }

    if (crash) {
      declencherExplosionChaineSnk();
      return;
    } else {
      if (tx == pomX && ty == pomY) {
        if (snkLen < MAX_SNK) snkLen++;
        score += 10;
        jouerSon(1350, 80, 65);
        if (vitSnk > 95) vitSnk -= 4;
        genPommeCol();
      }
      for (int i = snkLen - 1; i > 0; i--) {
        snkX[i] = snkX[i - 1];
        snkY[i] = snkY[i - 1];
      }
      snkX[TETE] = tx;
      snkY[TETE] = ty;
    }
    lastStepSnk = millis();
  }

  dessinerSerpentCol(0);
}
#endif
