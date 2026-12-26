#ifndef PINBALL_COL_H
#define PINBALL_COL_H

// État de la bille
float pbX = 127.5f;
float pbY = GAME_H - 25.5f;
float pbVX = 0.0f;
float pbVY = 0.0f;
const float PB_RAYON = 3.5f;

bool pbDansCouloir = true;
bool pbLanceurPret = false; // Oblige à relâcher [D] avant de pouvoir lancer
float pbCompressionLanceur = 0.0f;
unsigned long pbBallSaveFinMs = 0;
unsigned long pbPretLanceurMs = 0;

// Batteurs gauche et droit
float pbAngleG = 0.42f;
float pbAngleD = 0.42f;
float pbPrevAngleG = 0.42f;
float pbPrevAngleD = 0.42f;

const float PB_PIVOT_GX = 36.0f;
const float PB_PIVOT_GY = GAME_H - 22.0f;
const float PB_PIVOT_DX = 86.0f;
const float PB_PIVOT_DY = GAME_H - 22.0f;
const float PB_BATTEUR_LEN = 21.0f;

// 3 Bumpers circulaires lumineux
#define NB_BUMPERS_PB 3
struct BumperPb {
  float x, y, r;
  unsigned long flashFinMs;
};
BumperPb pbBumpers[NB_BUMPERS_PB];

// 4 Cibles tombantes latérales (Drop Targets)
#define NB_CIBLES_PB 4
struct CiblePb {
  float x, y;
  bool active;
};
CiblePb pbCibles[NB_CIBLES_PB];

int pbMultiplicateur = 1;
unsigned long pbFlashTableMs = 0;

EntreeScore topPinball[MAX_TOP_SCORES];

void initCiblesPinball() {
  (pbCibles + 0)->x = 12.0f;  (pbCibles + 0)->y = TOP_BAR_H + 80.0f; (pbCibles + 0)->active = true;
  (pbCibles + 1)->x = 12.0f;  (pbCibles + 1)->y = TOP_BAR_H + 98.0f; (pbCibles + 1)->active = true;
  (pbCibles + 2)->x = 110.0f; (pbCibles + 2)->y = TOP_BAR_H + 80.0f; (pbCibles + 2)->active = true;
  (pbCibles + 3)->x = 110.0f; (pbCibles + 3)->y = TOP_BAR_H + 98.0f; (pbCibles + 3)->active = true;
}

void placerBilleAuLanceurPb() {
  pbDansCouloir = true;
  pbLanceurPret = false; // Verrouillé tant que [D] n'a pas été relâché
  pbCompressionLanceur = 0.0f;
  pbPretLanceurMs = millis() + 650;
  pbX = 127.5f;
  pbY = (GAME_H - 22.0f) - PB_RAYON;
  pbVX = 0.0f;
  pbVY = 0.0f;
}

void resetPinball() {
  score = 0;
  vies = 3;
  pbMultiplicateur = 1;
  pbFlashTableMs = 0;

  (pbBumpers + 0)->x = 61.0f; (pbBumpers + 0)->y = TOP_BAR_H + 44.0f; (pbBumpers + 0)->r = 9.0f; (pbBumpers + 0)->flashFinMs = 0;
  (pbBumpers + 1)->x = 41.0f; (pbBumpers + 1)->y = TOP_BAR_H + 66.0f; (pbBumpers + 1)->r = 9.0f; (pbBumpers + 1)->flashFinMs = 0;
  (pbBumpers + 2)->x = 81.0f; (pbBumpers + 2)->y = TOP_BAR_H + 66.0f; (pbBumpers + 2)->r = 9.0f; (pbBumpers + 2)->flashFinMs = 0;

  initCiblesPinball();
  placerBilleAuLanceurPb();

  gameOver = false;
  recordBattu = false;
  chargerTop10("pinb", topPinball);
}

void gererCollisionSegmentPb(float x1, float y1, float x2, float y2, float restitution, float boostAngulaire, bool estBatteurG) {
  float dx = x2 - x1;
  float dy = y2 - y1;
  float lenSq = dx * dx + dy * dy;
  if (lenSq < 0.001f) return;

  float t = ((pbX - x1) * dx + (pbY - y1) * dy) / lenSq;
  t = constrain(t, 0.0f, 1.0f);

  float closeX = x1 + t * dx;
  float closeY = y1 + t * dy;

  float distX = pbX - closeX;
  float distY = pbY - closeY;
  float dist = hypot(distX, distY);

  if (dist < PB_RAYON && dist > 0.0001f) {
    float nx = distX / dist;
    float ny = distY / dist;

    pbX = closeX + nx * (PB_RAYON + 0.15f);
    pbY = closeY + ny * (PB_RAYON + 0.15f);

    float vn = pbVX * nx + pbVY * ny;
    if (vn < 0.0f) {
      pbVX -= (1.0f + restitution) * vn * nx;
      pbVY -= (1.0f + restitution) * vn * ny;
    }

    if (boostAngulaire > 0.05f) {
      float forceFrappe = (3.8f + t * 3.4f);
      pbVY = -forceFrappe;
      pbVX += (estBatteurG ? 1.0f : -1.0f) * (1.2f + (0.5f - t) * 2.6f);
      jouerSon(680, 35, 20);
    }
  }
}

void dessinerDecorTablePb(unsigned long maintenant) {
  uint16_t colBord = (maintenant < pbFlashTableMs && ((maintenant / 50) % 2 == 0)) ? TFT_YELLOW : TFT_CYAN;

  // Cadre extérieur et dôme supérieur du flipper
  spr.drawFastVLine(4, TOP_BAR_H + 18, GAME_H - TOP_BAR_H - 18, colBord);
  spr.drawFastVLine(GAME_W - 2, TOP_BAR_H + 18, GAME_H - TOP_BAR_H - 18, colBord);
  spr.drawLine(4, TOP_BAR_H + 18, 28, TOP_BAR_H + 3, colBord);
  spr.drawLine(28, TOP_BAR_H + 3, 108, TOP_BAR_H + 3, colBord);
  spr.drawLine(108, TOP_BAR_H + 3, GAME_W - 2, TOP_BAR_H + 18, colBord);

  // Paroi séparant le plateau principal du couloir de lancement à droite (x = 121)
  spr.drawFastVLine(121, TOP_BAR_H + 34, GAME_H - TOP_BAR_H - 34, COL_PURPLE);
  spr.drawLine(121, TOP_BAR_H + 34, 114, TOP_BAR_H + 26, TFT_YELLOW);

  // Entonnoirs latéraux vers les batteurs
  spr.drawLine(4, GAME_H - 52, PB_PIVOT_GX, PB_PIVOT_GY, colBord);
  spr.drawLine(121, GAME_H - 52, PB_PIVOT_DX, PB_PIVOT_DY, colBord);

  // Slingshots triangulaires abaissés (passage libre dessous vers les batteurs)
  spr.drawTriangle(19, GAME_H - 71, 19, GAME_H - 51, 33, GAME_H - 45, COL_ORANGE);
  spr.drawTriangle(105, GAME_H - 71, 105, GAME_H - 51, 91, GAME_H - 45, COL_ORANGE);

  // Badge central multiplicateur sur le plateau
  spr.drawCircle(61, TOP_BAR_H + 114, 11, 0x2104);
  spr.setTextSize(1);
  spr.setTextColor(pbMultiplicateur > 1 ? TFT_YELLOW : COL_GREY);
  spr.setCursor(56, TOP_BAR_H + 111);
  spr.print("x"); spr.print(pbMultiplicateur);

  // Bouclier vert BALL SAVE en bas entre les batteurs pendant les 6 premières secondes
  if (!pbDansCouloir && maintenant < pbBallSaveFinMs) {
    if ((maintenant / 90) % 2 == 0) {
      spr.drawFastHLine(44, GAME_H - 8, 36, TFT_GREEN);
      spr.drawFastHLine(44, GAME_H - 7, 36, TFT_WHITE);
    }
  }
}

void bouclePinball() {
  if (gameOver) { gererEcranGameOver("pinb", topPinball, resetPinball); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();

  // HUD supérieur : Score et Billes restantes
  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);

  for (int b = 0; b < vies; b++) {
    int bx = 100 - (b * 9); // Place les billes en X = 100, 91, 82 (à la place des volts)
    spr.fillCircle(bx, 10, 3, TFT_WHITE);
    spr.drawPixel(bx - 1, 9, TFT_CYAN);
  }

  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, TFT_BLACK);
  dessinerDecorTablePb(maintenant);

  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);

  // --- 1. MOUVEMENT DES BATTEURS ---
  pbPrevAngleG = pbAngleG;
  pbPrevAngleD = pbAngleD;

  float cibleG = g ? -0.52f : 0.42f;
  float cibleD = d ? -0.52f : 0.42f;
  pbAngleG += (cibleG - pbAngleG) * 0.48f;
  pbAngleD += (cibleD - pbAngleD) * 0.48f;

  float boostG = max(0.0f, pbPrevAngleG - pbAngleG);
  float boostD = max(0.0f, pbPrevAngleD - pbAngleD);

  float tipGX = PB_PIVOT_GX + cos(pbAngleG) * PB_BATTEUR_LEN;
  float tipGY = PB_PIVOT_GY + sin(pbAngleG) * PB_BATTEUR_LEN;
  float tipDX = PB_PIVOT_DX - cos(pbAngleD) * PB_BATTEUR_LEN;
  float tipDY = PB_PIVOT_DY + sin(pbAngleD) * PB_BATTEUR_LEN;

  // --- 2. GESTION DU COULOIR DE LANCEMENT (RESSORT TOUJOURS PRÉSENT EN BAS) ---
  if (pbDansCouloir) {
    if (!pbLanceurPret) {
      if (!d && maintenant >= pbPretLanceurMs) {
        pbLanceurPret = true;
      }
    } else {
      if (d) {
        pbCompressionLanceur += 0.75f;
        if (pbCompressionLanceur > 14.0f) pbCompressionLanceur = 14.0f;
      } else if (pbCompressionLanceur > 1.0f) {
        pbDansCouloir = false;
        pbVY = -(5.4f + pbCompressionLanceur * 0.45f);
        pbVX = -0.35f;
        pbCompressionLanceur = 0.0f;
        if (maintenant > pbBallSaveFinMs) {
          pbBallSaveFinMs = maintenant + 6000;
        }
        jouerSon(780, 75, 45);
      }
    }
  }

  // Dessine en permanence le piston et le ressort au bas du couloir droit
  int pistonY = (int)(GAME_H - 22 + (pbDansCouloir ? pbCompressionLanceur : 0.0f));
  spr.fillRect(123, pistonY, 9, 4, TFT_RED);
  for (int ry = pistonY + 4; ry < GAME_H - 3; ry += 3) {
    spr.drawFastHLine(124, ry, 7, COL_GREY);
  }

  if (pbDansCouloir) {
    pbX = 127.5f;
    pbY = pistonY - PB_RAYON;

    if (pbLanceurPret && pbCompressionLanceur < 0.5f && ((maintenant / 350) % 2 == 0)) {
      spr.setTextSize(1);
      spr.setTextColor(TFT_YELLOW);
      spr.setCursor(30, TOP_BAR_H + 132);
      spr.print("[D] LANCER");
    }
  }

  // --- 3. PHYSIQUE SOUS-ÉCHANTILLONNÉE DE LA BILLE ---
  if (!pbDansCouloir) {
    const int SUB_STEPS = 4;
    for (int step = 0; step < SUB_STEPS; step++) {
      pbVY += 0.085f / SUB_STEPS;
      pbVX *= 0.9985f;
      pbVY *= 0.9985f;

      float spd = hypot(pbVX, pbVY);
      if (spd > 12.0f) {
        pbVX = (pbVX / spd) * 12.0f;
        pbVY = (pbVY / spd) * 12.0f;
      }

      pbX += pbVX / SUB_STEPS;
      pbY += pbVY / SUB_STEPS;

      // Murs verticaux et dôme supérieur
      gererCollisionSegmentPb(4.0f, TOP_BAR_H + 18.0f, 4.0f, GAME_H, 0.75f, 0.0f, false);
      gererCollisionSegmentPb(GAME_W - 2.0f, TOP_BAR_H + 18.0f, GAME_W - 2.0f, GAME_H, 0.75f, 0.0f, false);
      gererCollisionSegmentPb(4.0f, TOP_BAR_H + 18.0f, 28.0f, TOP_BAR_H + 3.0f, 0.80f, 0.0f, false);
      gererCollisionSegmentPb(28.0f, TOP_BAR_H + 3.0f, 108.0f, TOP_BAR_H + 3.0f, 0.80f, 0.0f, false);
      gererCollisionSegmentPb(108.0f, TOP_BAR_H + 3.0f, GAME_W - 2.0f, TOP_BAR_H + 18.0f, 0.80f, 0.0f, false);

      // Séparateur du couloir droit
      gererCollisionSegmentPb(121.0f, TOP_BAR_H + 26.0f, 121.0f, GAME_H, 0.75f, 0.0f, false);

      // Entonnoirs latéraux vers les batteurs
      gererCollisionSegmentPb(4.0f, GAME_H - 52.0f, PB_PIVOT_GX, PB_PIVOT_GY, 0.72f, 0.0f, false);
      gererCollisionSegmentPb(121.0f, GAME_H - 52.0f, PB_PIVOT_DX, PB_PIVOT_DY, 0.72f, 0.0f, false);

      // Slingshots triangulaires alignés (passage libre dessous vers les batteurs)
      float prevVX = pbVX, prevVY = pbVY;
      gererCollisionSegmentPb(19.0f, GAME_H - 71.0f, 33.0f, GAME_H - 45.0f, 1.30f, 0.0f, false);
      gererCollisionSegmentPb(19.0f, GAME_H - 71.0f, 19.0f, GAME_H - 51.0f, 0.85f, 0.0f, false);
      gererCollisionSegmentPb(19.0f, GAME_H - 51.0f, 33.0f, GAME_H - 45.0f, 0.85f, 0.0f, false);

      gererCollisionSegmentPb(105.0f, GAME_H - 71.0f, 91.0f, GAME_H - 45.0f, 1.30f, 0.0f, false);
      gererCollisionSegmentPb(105.0f, GAME_H - 71.0f, 105.0f, GAME_H - 51.0f, 0.85f, 0.0f, false);
gererCollisionSegmentPb(105.0f, GAME_H - 51.0f, 91.0f, GAME_H - 45.0f, 0.85f, 0.0f, false);
if (hypot(pbVX - prevVX, pbVY - prevVY) > 1.2f && step == 0) {
score += 25 * pbMultiplicateur;
jouerSon(920, 25, 12);
}
// Batteurs gauche et droit
gererCollisionSegmentPb(PB_PIVOT_GX, PB_PIVOT_GY, tipGX, tipGY, 0.75f, boostG, true);
gererCollisionSegmentPb(PB_PIVOT_DX, PB_PIVOT_DY, tipDX, tipDY, 0.75f, boostD, false);
}
// Si un tir trop faible retombe dans le couloir droit, la bille se repose sur le ressort
if (pbX > 121.0f && pbVY > 0.0f && pbY >= (GAME_H - 22.0f) - PB_RAYON) {
pbDansCouloir = true;
pbLanceurPret = true;
pbCompressionLanceur = 0.0f;
pbX = 127.5f;
pbY = (GAME_H - 22.0f) - PB_RAYON;
pbVX = 0.0f;
pbVY = 0.0f;
jouerSon(300, 30, 15);
}
// Collisions avec les 3 Bumpers circulaires
for (int i = 0; i < NB_BUMPERS_PB; i++) {
BumperPb *bmp = pbBumpers + i;
float dx = pbX - bmp->x;
float dy = pbY - bmp->y;
float dist = hypot(dx, dy);
float minDist = PB_RAYON + bmp->r;
if (dist < minDist && dist > 0.001f) {
float nx = dx / dist;
float ny = dy / dist;
pbX = bmp->x + nx * (minDist + 0.5f);
pbY = bmp->y + ny * (minDist + 0.5f);
pbVX = nx * 4.4f;
pbVY = ny * 4.4f;
bmp->flashFinMs = maintenant + 160;
score += 100 * pbMultiplicateur;
jouerSon(1150, 45, 25);
}
}
// Collisions avec les 4 cibles tombantes
int ciblesRestantes = 0;
for (int i = 0; i < NB_CIBLES_PB; i++) {
CiblePb *cib = pbCibles + i;
if (!cib->active) continue;
ciblesRestantes++;
if (abs(pbX - cib->x) < (PB_RAYON + 3.0f) && abs(pbY - cib->y) < (PB_RAYON + 6.0f)) {
cib->active = false;
ciblesRestantes--;
pbVX = -pbVX * 0.9f;
score += 150 * pbMultiplicateur;
jouerSon(840, 50, 30);
}
}
// Son bonus non-bloquant
if (ciblesRestantes == 0) {
if (pbMultiplicateur < 5) pbMultiplicateur++;
score += 500 * pbMultiplicateur;
pbFlashTableMs = maintenant + 600;
initCiblesPinball();
jouerSon(1320, 90, 65);
}
// Vérification perte de bille en bas de l'écran (uniquement hors du couloir droit)
if (!pbDansCouloir && pbX <= 121.0f && pbY > GAME_H + 4) {
if (maintenant < pbBallSaveFinMs) {
pbX = 61.0f;
pbY = TOP_BAR_H + 30.0f;
pbVX = 0.4f;
pbVY = 1.0f;
jouerSon(600, 60, 40);
} else {
vies--;
pbMultiplicateur = 1;
jouerSon(140, 100, 180);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
initCiblesPinball();
placerBilleAuLanceurPb();
}
}
}
// --- 4. RENDU DES BUMPERS, CIBLES, BATTEURS ET BILLE ---
for (int i = 0; i < NB_BUMPERS_PB; i++) {
BumperPb *bmp = pbBumpers + i;
bool flash = (maintenant < bmp->flashFinMs);
uint16_t colExt = flash ? TFT_WHITE : TFT_RED;
uint16_t colInt = flash ? TFT_YELLOW : COL_ORANGE;
spr.fillCircle((int)bmp->x, (int)bmp->y, (int)bmp->r, colExt);
spr.fillCircle((int)bmp->x, (int)bmp->y, (int)(bmp->r - 3), colInt);
spr.drawCircle((int)bmp->x, (int)bmp->y, (int)(bmp->r + (flash ? 2 : 0)), TFT_WHITE);
}
for (int i = 0; i < NB_CIBLES_PB; i++) {
CiblePb *cib = pbCibles + i;
if (cib->active) {
spr.fillRect((int)(cib->x - 2), (int)(cib->y - 5), 4, 10, TFT_YELLOW);
spr.drawRect((int)(cib->x - 2), (int)(cib->y - 5), 4, 10, TFT_RED);
}
}
for (int ep = -1; ep <= 1; ep++) {
spr.drawLine((int)PB_PIVOT_GX, (int)PB_PIVOT_GY + ep, (int)tipGX, (int)tipGY + ep, TFT_RED);
spr.drawLine((int)PB_PIVOT_DX, (int)PB_PIVOT_DY + ep, (int)tipDX, (int)tipDY + ep, TFT_RED);
}
spr.drawLine((int)PB_PIVOT_GX, (int)PB_PIVOT_GY, (int)tipGX, (int)tipGY, TFT_WHITE);
spr.drawLine((int)PB_PIVOT_DX, (int)PB_PIVOT_DY, (int)tipDX, (int)tipDY, TFT_WHITE);
spr.fillCircle((int)PB_PIVOT_GX, (int)PB_PIVOT_GY, 3, TFT_YELLOW);
spr.fillCircle((int)PB_PIVOT_DX, (int)PB_PIVOT_DY, 3, TFT_YELLOW);
spr.fillCircle((int)pbX, (int)pbY, (int)PB_RAYON, TFT_WHITE);
spr.drawPixel((int)pbX - 1, (int)pbY - 1, TFT_CYAN);
}
#endif