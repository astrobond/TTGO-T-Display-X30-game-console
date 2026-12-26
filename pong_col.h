#ifndef PONG_COL_H
#define PONG_COL_H

float pongJX = 52, pongCX = 52;
const int pongL = 30;
float pongBX, pongBY, pongVX, pongVY;
EntreeScore topPong[MAX_TOP_SCORES];

void resetPong() {
  pongJX = (GAME_W - pongL) / 2; pongCX = pongJX;
  pongBX = GAME_W / 2; pongBY = GAME_H / 2;
  pongVX = random(0, 2) == 0 ? -1.8 : 1.8; pongVY = 2.4;
  score = 0; vies = 3; gameOver = false; recordBattu = false;
  chargerTop10("pong", topPong);
}

void bouclePong() {
  if (gameOver) { gererEcranGameOver("pong", topPong, resetPong); return; }
  if (verifierQuitterEnPartie()) return;

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
  for (int v = 0; v < vies; v++) {
    int bx = 100 - (v * 9);
    spr.fillCircle(bx, 10, 3, TFT_WHITE);
  }

  spr.drawFastVLine(0, TOP_BAR_H, GAME_H - TOP_BAR_H, COL_GREY);
  spr.drawFastVLine(GAME_W - 1, TOP_BAR_H, GAME_H - TOP_BAR_H, COL_GREY);
  int midY = TOP_BAR_H + (GAME_H - TOP_BAR_H) / 2;
  for (int x = 4; x < GAME_W - 4; x += 8) spr.drawFastHLine(x, midY, 4, COL_GREY);

  if (digitalRead(BTN_G) == LOW && pongJX > 2) pongJX -= 3.2;
  if (digitalRead(BTN_D) == LOW && pongJX < GAME_W - pongL - 2) pongJX += 3.2;

  float vitCpu = 2.0 + score * 0.03;
  if (vitCpu > 3.1) vitCpu = 3.1;
  if (pongVY < 0) {
    float cCpu = pongCX + pongL / 2.0;
    if (cCpu < pongBX - 3 && pongCX < GAME_W - pongL - 2) pongCX += vitCpu;
    if (cCpu > pongBX + 3 && pongCX > 2) pongCX -= vitCpu;
  }

  pongBX += pongVX; pongBY += pongVY;
  if (pongBX < 3) { pongBX = 3; pongVX = -pongVX; jouerSon(480, 40, 20); }
  if (pongBX > GAME_W - 4) { pongBX = GAME_W - 4; pongVX = -pongVX; jouerSon(480, 40, 20); }

  if (pongBY >= GAME_H - 14 && pongBY <= GAME_H - 8 && pongVY > 0) {
    if (pongBX >= pongJX - 2 && pongBX <= pongJX + pongL + 2) {
      pongVY = -abs(pongVY) * 1.03;
      if (pongVY < -5.0) pongVY = -5.0;
      pongBY = GAME_H - 15;
      pongVX = (pongBX - (pongJX + pongL / 2.0)) * 0.22;
      score += 10;
      jouerSon(780, 55, 25);
    }
  }

  int cpuY = TOP_BAR_H + 8;
  if (pongBY <= cpuY + 6 && pongBY >= cpuY && pongVY < 0) {
    if (pongBX >= pongCX - 2 && pongBX <= pongCX + pongL + 2) {
      pongVY = abs(pongVY);
      pongBY = cpuY + 7;
      pongVX = (pongBX - (pongCX + pongL / 2.0)) * 0.20;
      jouerSon(600, 45, 25);
    }
  }

  if (pongBY < TOP_BAR_H) {
    score += 50;
    jouerMelodieVictoire();
    pongBX = GAME_W / 2; pongBY = GAME_H / 2; pongVY = 2.5;
  }

  if (pongBY > GAME_H) {
    vies--;
    if (vies <= 0) {
      gameOver = true;
      tempsGameOverMs = millis();
      jouerSonGameOver();
    } else {
      jouerSon(160, 90, 250);
      pongBX = GAME_W / 2; pongBY = GAME_H / 2; pongVY = 2.4;
      delay(400);
    }
  }

  spr.fillRoundRect((int)pongCX, cpuY, pongL, 5, 2, TFT_RED);
  spr.fillRoundRect((int)pongJX, GAME_H - 11, pongL, 5, 2, TFT_CYAN);
  spr.fillCircle((int)pongBX, (int)pongBY, 3, TFT_WHITE);
}

#endif
