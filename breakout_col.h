#ifndef BREAKOUT_COL_H
#define BREAKOUT_COL_H

#define BRK_COLS 5
#define BRK_ROWS 4
struct BriqueBrk { int x, y; uint16_t col; bool actif; };
BriqueBrk brkMur[BRK_COLS * BRK_ROWS];

float brkRaqX = 52;
const int brkRaqL = 28;
float brkBX, brkBY, brkVX, brkVY;
float brkVitBase = -3.1;
int brkRestantes = 0;
int brkNiveau = 1;
EntreeScore topBreakout[MAX_TOP_SCORES];

bool brkTransitionNiv = false;
unsigned long finTransBrkMs = 0;

struct ParticuleBrk { float x, y, vx, vy; uint16_t col; bool actif; };
const int NB_PART_BRK = 16;
ParticuleBrk brkEclats[NB_PART_BRK];
bool brkExplose = false;
unsigned long finExpBrkMs = 0;

void initBriquesBrk() {
  uint16_t palette[BRK_ROWS] = {TFT_RED, COL_ORANGE, TFT_GREEN, COL_LBLUE};
  brkRestantes = 0;
  for (int r = 0; r < BRK_ROWS; r++) {
    for (int c = 0; c < BRK_COLS; c++) {
      int i = r * BRK_COLS + c;
      brkMur[i].x = 6 + c * 25;
      brkMur[i].y = TOP_BAR_H + 22 + r * 9;
      brkMur[i].col = palette[r];
      brkMur[i].actif = true;
      brkRestantes++;
    }
  }
}

void declencherExplosionRaquetteBrk() {
  brkExplose = true;
  finExpBrkMs = millis() + 850;
  jouerSon(150, 100, 350);

  const int NB_COLS_EXP = 4;
  uint16_t colsExp[NB_COLS_EXP] = {TFT_WHITE, TFT_YELLOW, COL_ORANGE, TFT_RED};

  for (int i = 0; i < NB_PART_BRK; i++) {
    brkEclats[i].x = brkRaqX + random(0, brkRaqL);
    brkEclats[i].y = GAME_H - 9;
    brkEclats[i].vx = (random(-25, 26) / 10.0);
    brkEclats[i].vy = (random(-32, -8) / 10.0);
    brkEclats[i].col = colsExp[random(0, NB_COLS_EXP)];
    brkEclats[i].actif = true;
  }
}

void resetBreakout() {
  brkRaqX = (GAME_W - brkRaqL) / 2;
  brkBX = GAME_W / 2; brkBY = GAME_H - 22;
  brkVX = random(0, 2) == 0 ? -2.0 : 2.0;
  brkVitBase = -3.1; brkVY = brkVitBase;
  brkNiveau = 1;
  brkExplose = false;
  brkTransitionNiv = false;
  score = 0; vies = 3; gameOver = false; recordBattu = false;
  chargerTop10("brk", topBreakout);
  initBriquesBrk();
}

void boucleBreakout() {
  if (gameOver) { gererEcranGameOver("brk", topBreakout, resetBreakout); return; }
  if (verifierQuitterEnPartie()) return;

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
  for (int v = 0; v < vies; v++) {
    int rx = 95 - (v * 11); // Positions X = 95, 84, 73
    spr.fillRoundRect(rx, 8, 9, 3, 1, TFT_WHITE);
  }

  spr.drawFastVLine(0, TOP_BAR_H, GAME_H - TOP_BAR_H, COL_GREY);
  spr.drawFastVLine(GAME_W - 1, TOP_BAR_H, GAME_H - TOP_BAR_H, COL_GREY);

  if (brkTransitionNiv) {
    spr.setTextSize(2);
    spr.setTextColor(TFT_CYAN);
    spr.setCursor(18, 105);
    spr.print("NIVEAU ");
    spr.setTextColor(TFT_YELLOW);
    spr.print(brkNiveau);
    spr.setTextSize(1);

    if (millis() > finTransBrkMs) {
      brkTransitionNiv = false;
      initBriquesBrk();
      brkRaqX = (GAME_W - brkRaqL) / 2;
      brkBX = GAME_W / 2;
      brkBY = GAME_H - 22;
      brkVX = random(0, 2) == 0 ? -2.0 : 2.0;
      brkVY = brkVitBase;
    }
    return;
  }

  for (int i = 0; i < BRK_COLS * BRK_ROWS; i++) {
    if (brkMur[i].actif) spr.fillRoundRect(brkMur[i].x, brkMur[i].y, 22, 6, 2, brkMur[i].col);
  }

  if (brkExplose) {
    for (int i = 0; i < NB_PART_BRK; i++) {
      if (!brkEclats[i].actif) continue;
      brkEclats[i].x += brkEclats[i].vx;
      brkEclats[i].y += brkEclats[i].vy;
      brkEclats[i].vy += 0.14;
      spr.fillRect((int)brkEclats[i].x, (int)brkEclats[i].y, 2, 2, brkEclats[i].col);
      if (brkEclats[i].y > GAME_H || brkEclats[i].x < 0 || brkEclats[i].x > GAME_W) {
        brkEclats[i].actif = false;
      }
    }

    if (millis() > finExpBrkMs) {
      brkExplose = false;
      if (vies <= 0) {
        gameOver = true;
        tempsGameOverMs = millis();
        jouerSonGameOver();
      } else {
        brkRaqX = (GAME_W - brkRaqL) / 2;
        brkBX = brkRaqX + brkRaqL / 2;
        brkBY = GAME_H - 22;
        brkVX = random(0, 2) == 0 ? -2.0 : 2.0;
        brkVY = brkVitBase;
      }
    }
    return;
  }

  if (digitalRead(BTN_G) == LOW && brkRaqX > 2) brkRaqX -= 3.0;
  if (digitalRead(BTN_D) == LOW && brkRaqX < GAME_W - brkRaqL - 2) brkRaqX += 3.0;

  brkBX += brkVX; brkBY += brkVY;
  if (brkBX < 3) { brkBX = 3; brkVX = -brkVX; jouerSon(520, 40, 20); }
  if (brkBX > GAME_W - 4) { brkBX = GAME_W - 4; brkVX = -brkVX; jouerSon(520, 40, 20); }
  if (brkBY < TOP_BAR_H + 3) { brkBY = TOP_BAR_H + 3; brkVY = -brkVY; jouerSon(580, 40, 20); }

  if (brkBY >= GAME_H - 14 && brkBY <= GAME_H - 8 && brkVY > 0) {
    if (brkBX >= brkRaqX - 2 && brkBX <= brkRaqX + brkRaqL + 2) {
      brkVY = -abs(brkVY);
      brkBY = GAME_H - 15;
      brkVX = (brkBX - (brkRaqX + brkRaqL / 2.0)) * 0.22;
      jouerSon(680, 50, 25);
    }
  }

  if (brkBY > GAME_H) {
    vies--;
    declencherExplosionRaquetteBrk();
    return;
  }

  for (int i = 0; i < BRK_COLS * BRK_ROWS; i++) {
    if (!brkMur[i].actif) continue;
    if (brkBX >= brkMur[i].x - 2 && brkBX <= brkMur[i].x + 24 &&
        brkBY >= brkMur[i].y - 2 && brkBY <= brkMur[i].y + 8) {
      brkMur[i].actif = false;
      brkVY = -brkVY;
      score += 10; brkRestantes--;
      jouerSon(900, 60, 35);
      break;
    }
  }

  if (brkRestantes <= 0) {
    brkNiveau++;
    brkVitBase *= 1.12;
    if (brkVitBase < -5.2) brkVitBase = -5.2;
    brkTransitionNiv = true;
    finTransBrkMs = millis() + 1000;
    jouerMelodieVictoire();
    return;
  }

  spr.fillRoundRect((int)brkRaqX, GAME_H - 11, brkRaqL, 5, 2, TFT_WHITE);
  spr.fillCircle((int)brkBX, (int)brkBY, 3, TFT_YELLOW);
}
#endif