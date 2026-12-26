#ifndef ZEROVECTOR_COL_H
#define ZEROVECTOR_COL_H

// État du vaisseau joueur ZeroVector (TTGO 135x240)
float zvX = 67.0f, zvY = 130.0f;
float zvVX = 0.0f, zvVY = 0.0f;
float zvAngle = -M_PI / 2.0f;
int zvEmpCharges = 3;
unsigned long zvFinInvincMs = 0;
unsigned long zvLastTirMs = 0;
unsigned long zvLastFrameMs = 0;
bool zvEmpDejaFait = false;

// Effet visuel d'onde de choc EMP
bool zvOndeActif = false;
float zvOndeRayon = 0.0f;

// Défilement de la grille vectorielle de fond
float zvGridOffX = 0.0f;
float zvGridOffY = 0.0f;

// Lasers du joueur
#define MAX_TIRS_ZV 14
struct TirZv {
  float x, y, vx, vy;
  float vie;
  bool actif;
};
TirZv zvTirs[MAX_TIRS_ZV];

// Ennemis vectoriels géométriques
#define MAX_ENN_ZV 10
struct EnnemiZv {
  float x, y, vx, vy;
  float rot;
  int type; // 0 = Losange chasseur (vert), 1 = Étoile rapide (rouge), 2 = Noyau bouclier (violet)
  int hp;
  bool actif;
};
EnnemiZv zvEnn[MAX_ENN_ZV];

// Particules vectorielles d'explosion
#define MAX_PART_ZV 24
struct PartZv {
  float x, y, vx, vy;
  uint16_t col;
  float vie;
};
PartZv zvParts[MAX_PART_ZV];

int zvVague = 1;
int zvProchainBonusEmp = 5000;
unsigned long zvNextSpawnMs = 0;

EntreeScore topZeroVector[MAX_TOP_SCORES];

void ajouterExplosionZv(float x, float y, uint16_t col, int nb) {
  int crees = 0;
  for (int i = 0; i < MAX_PART_ZV && crees < nb; i++) {
    if (zvParts[i].vie <= 0.0f) {
      float ang = random(0, 628) / 100.0f;
      float vit = random(12, 42) / 10.0f;
      zvParts[i].x = x;
      zvParts[i].y = y;
      zvParts[i].vx = cos(ang) * vit;
      zvParts[i].vy = sin(ang) * vit;
      zvParts[i].col = col;
      zvParts[i].vie = (float)random(10, 18);
      crees++;
    }
  }
}

void spawnerEnnemiZv() {
  for (int i = 0; i < MAX_ENN_ZV; i++) {
    if (!zvEnn[i].actif) {
      int bord = random(0, 4);
      float sx = 10.0f, sy = TOP_BAR_H + 10.0f;
      if (bord == 0) { sx = random(10, GAME_W - 10); sy = TOP_BAR_H + 6; }
      else if (bord == 1) { sx = random(10, GAME_W - 10); sy = GAME_H - 6; }
      else if (bord == 2) { sx = 6; sy = random(TOP_BAR_H + 10, GAME_H - 10); }
      else { sx = GAME_W - 6; sy = random(TOP_BAR_H + 10, GAME_H - 10); }

      if (hypot(sx - zvX, sy - zvY) < 35.0f) {
        sx = (zvX < GAME_W / 2) ? (GAME_W - 10) : 10;
      }

      int tirage = random(0, 10);
      if (tirage < 5) {
        zvEnn[i].type = 0;
        zvEnn[i].hp = 1;
      } else if (tirage < 8) {
        zvEnn[i].type = 1;
        zvEnn[i].hp = 1;
      } else {
        zvEnn[i].type = 2;
        zvEnn[i].hp = 3;
      }

      float ang = atan2(zvY - sy, zvX - sx);
      float vit = (zvEnn[i].type == 1) ? (1.35f + zvVague * 0.08f) : (0.85f + zvVague * 0.06f);
      if (vit > 2.4f) vit = 2.4f;

      zvEnn[i].x = sx;
      zvEnn[i].y = sy;
      zvEnn[i].vx = cos(ang) * vit;
      zvEnn[i].vy = sin(ang) * vit;
      zvEnn[i].rot = 0.0f;
      zvEnn[i].actif = true;
      break;
    }
  }
}

void dessinerGrilleVectorielleZv() {
  uint16_t colGrille = 0x0924;
  int pas = 22;
  int ox = ((int)zvGridOffX) % pas;
  if (ox < 0) ox += pas;
  int oy = ((int)zvGridOffY) % pas;
  if (oy < 0) oy += pas;

  for (int x = ox; x < GAME_W; x += pas) {
    spr.drawFastVLine(x, TOP_BAR_H, GAME_H - TOP_BAR_H, colGrille);
  }
  for (int y = TOP_BAR_H + oy; y < GAME_H; y += pas) {
    spr.drawFastHLine(0, y, GAME_W, colGrille);
  }
}

void dessinerVaisseauZv(float x, float y, float ang, bool pousse) {
  float c = cos(ang);
  float s = sin(ang);

  int x0 = (int)(x + c * 9.0f);
  int y0 = (int)(y + s * 9.0f);

  int x1 = (int)(x + cos(ang + 2.45f) * 8.0f);
  int y1 = (int)(y + sin(ang + 2.45f) * 8.0f);

  int x2 = (int)(x - c * 3.5f);
  int y2 = (int)(y - s * 3.5f);

  int x3 = (int)(x + cos(ang - 2.45f) * 8.0f);
  int y3 = (int)(y + sin(ang - 2.45f) * 8.0f);

  spr.drawLine(x0, y0, x1, y1, TFT_CYAN);
  spr.drawLine(x1, y1, x2, y2, TFT_WHITE);
  spr.drawLine(x2, y2, x3, y3, TFT_WHITE);
  spr.drawLine(x3, y3, x0, y0, TFT_CYAN);

  if (pousse && ((millis() / 45) % 2 == 0)) {
    int fx = (int)(x - c * 11.0f);
    int fy = (int)(y - s * 11.0f);
    spr.drawLine(x1, y1, fx, fy, COL_ORANGE);
    spr.drawLine(x3, y3, fx, fy, TFT_YELLOW);
  }
}

void dessinerEnnemiZv(EnnemiZv &e) {
  int cx = (int)e.x;
  int cy = (int)e.y;

  if (e.type == 0) {
    float r = 7.5f;
    int x0 = cx + (int)(cos(e.rot) * r),            y0 = cy + (int)(sin(e.rot) * r);
    int x1 = cx + (int)(cos(e.rot + M_PI / 2) * r), y1 = cy + (int)(sin(e.rot + M_PI / 2) * r);
    int x2 = cx + (int)(cos(e.rot + M_PI) * r),     y2 = cy + (int)(sin(e.rot + M_PI) * r);
    int x3 = cx + (int)(cos(e.rot - M_PI / 2) * r), y3 = cy + (int)(sin(e.rot - M_PI / 2) * r);

    spr.drawLine(x0, y0, x1, y1, TFT_GREEN);
    spr.drawLine(x1, y1, x2, y2, TFT_GREEN);
    spr.drawLine(x2, y2, x3, y3, TFT_GREEN);
    spr.drawLine(x3, y3, x0, y0, TFT_GREEN);
    spr.drawPixel(cx, cy, TFT_WHITE);
  } else if (e.type == 1) {
    float r = 8.0f;
    for (int t = 0; t < 2; t++) {
      float off = e.rot + (t * M_PI / 3.0f);
      int ax = cx + (int)(cos(off) * r),          ay = cy + (int)(sin(off) * r);
      int bx = cx + (int)(cos(off + 2.094f) * r), by = cy + (int)(sin(off + 2.094f) * r);
      int dx = cx + (int)(cos(off + 4.188f) * r), dy = cy + (int)(sin(off + 4.188f) * r);
      uint16_t col = (t == 0) ? TFT_RED : COL_ORANGE;
      spr.drawLine(ax, ay, bx, by, col);
      spr.drawLine(bx, by, dx, dy, col);
      spr.drawLine(dx, dy, ax, ay, col);
    }
  } else {
    spr.fillCircle(cx, cy, 3, TFT_YELLOW);
    if (e.hp > 1) {
      float rBouclier = (e.hp == 3) ? 11.0f : 8.5f;
      uint16_t colB = (e.hp == 3) ? COL_PURPLE : TFT_CYAN;
      for (int s = 0; s < 6; s++) {
        float a1 = e.rot + s * (M_PI / 3.0f);
        float a2 = e.rot + (s + 1) * (M_PI / 3.0f);
        spr.drawLine(cx + (int)(cos(a1) * rBouclier), cy + (int)(sin(a1) * rBouclier),
                     cx + (int)(cos(a2) * rBouclier), cy + (int)(sin(a2) * rBouclier), colB);
      }
    }
  }
}

void resetZeroVector() {
  score = 0;
  vies = 3;
  zvVague = 1;
  zvProchainBonusEmp = 5000;
  zvEmpCharges = 3;
  zvOndeActif = false;
  zvEmpDejaFait = false;

  zvX = GAME_W / 2.0f;
  zvY = (GAME_H + TOP_BAR_H) / 2.0f;
  zvVX = 0.0f;
  zvVY = 0.0f;
  zvAngle = -M_PI / 2.0f;
  zvFinInvincMs = millis() + 2000;
  zvLastTirMs = 0;
  zvLastFrameMs = millis();

  for (int i = 0; i < MAX_TIRS_ZV; i++) zvTirs[i].actif = false;
  for (int i = 0; i < MAX_ENN_ZV; i++) zvEnn[i].actif = false;
  for (int i = 0; i < MAX_PART_ZV; i++) zvParts[i].vie = 0.0f;

  spawnerEnnemiZv();
  spawnerEnnemiZv();
  spawnerEnnemiZv();
  zvNextSpawnMs = millis() + 1800;

  gameOver = false;
  recordBattu = false;
  chargerTop10("zvec", topZeroVector);
}

void boucleZeroVector() {
  if (gameOver) { gererEcranGameOver("zvec", topZeroVector, resetZeroVector); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();
  float dt = (maintenant - zvLastFrameMs) / 1000.0f;
  if (dt <= 0.0f || dt > 0.1f) dt = 0.030f;
  zvLastFrameMs = maintenant;

  // Calibré sur 33 FPS (1.0 à 33 FPS, s'adapte automatiquement à 50-150 FPS)
  float ts = dt * 33.33f;

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);

  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, TFT_BLACK);
  dessinerGrilleVectorielleZv();

  for (int e = 0; e < zvEmpCharges; e++) {
    spr.drawRect(5 + (e * 9), TOP_BAR_H + 4, 6, 6, TFT_CYAN);
  }
  for (int v = 0; v < vies; v++) {
    int vx = GAME_W - 10 - (v * 10);
    int vy = TOP_BAR_H + 4;
    spr.drawTriangle(vx, vy, vx - 3, vy + 7, vx + 3, vy + 7, TFT_GREEN);
  }

  // --- 1. COMMANDES DU VAISSEAU ---
  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);
  bool pousse = false;

  if (g && d) {
    if (!zvEmpDejaFait && zvEmpCharges > 0 && !zvOndeActif) {
      zvEmpCharges--;
      zvOndeActif = true;
      zvOndeRayon = 8.0f;
      zvEmpDejaFait = true;
      jouerMelodieVictoire();
      tempsComboBoutonsMs = 0;
    }
  } else {
    zvEmpDejaFait = false;
    if (g) {
      zvAngle -= 0.085f * ts;
      pousse = true;
    }
    if (d) {
      zvAngle += 0.085f * ts;
      pousse = true;
    }
  }

  if (pousse) {
    zvVX += cos(zvAngle) * 0.16f * ts;
    zvVY += sin(zvAngle) * 0.16f * ts;
    float vitTot = hypot(zvVX, zvVY);
    if (vitTot > 3.2f) {
      zvVX = (zvVX / vitTot) * 3.2f;
      zvVY = (zvVY / vitTot) * 3.2f;
    }
  }

  float damp = powf(0.96f, ts);
  zvVX *= damp;
  zvVY *= damp;
  zvX += zvVX * ts;
  zvY += zvVY * ts;

  zvGridOffX -= zvVX * 0.8f * ts;
  zvGridOffY -= zvVY * 0.8f * ts;

  if (zvX < 8) { zvX = 8; zvVX = -zvVX * 0.6f; }
  if (zvX > GAME_W - 8) { zvX = GAME_W - 8; zvVX = -zvVX * 0.6f; }
  if (zvY < TOP_BAR_H + 12) { zvY = TOP_BAR_H + 12; zvVY = -zvVY * 0.6f; }
  if (zvY > GAME_H - 8) { zvY = GAME_H - 8; zvVY = -zvVY * 0.6f; }

  // --- 2. TIR LASER VECTORIEL AUTOMATIQUE ---
  if (maintenant - zvLastTirMs > 175) {
    for (int i = 0; i < MAX_TIRS_ZV; i++) {
      if (!zvTirs[i].actif) {
        zvTirs[i].x = zvX + cos(zvAngle) * 9.0f;
        zvTirs[i].y = zvY + sin(zvAngle) * 9.0f;
        zvTirs[i].vx = cos(zvAngle) * 5.8f + zvVX * 0.3f;
        zvTirs[i].vy = sin(zvAngle) * 5.8f + zvVY * 0.3f;
        zvTirs[i].vie = 42.0f;
        zvTirs[i].actif = true;
        jouerSon(1350, 20, 12);
        break;
      }
    }
    zvLastTirMs = maintenant;
  }

  for (int i = 0; i < MAX_TIRS_ZV; i++) {
    if (!zvTirs[i].actif) continue;
    float prevX = zvTirs[i].x;
    float prevY = zvTirs[i].y;
    zvTirs[i].x += zvTirs[i].vx * ts;
    zvTirs[i].y += zvTirs[i].vy * ts;
    zvTirs[i].vie -= ts;
    spr.drawLine((int)prevX, (int)prevY, (int)zvTirs[i].x, (int)zvTirs[i].y, TFT_YELLOW);
    if (zvTirs[i].vie <= 0.0f || zvTirs[i].x < 0 || zvTirs[i].x > GAME_W ||
        zvTirs[i].y < TOP_BAR_H || zvTirs[i].y > GAME_H) {
      zvTirs[i].actif = false;
}
}
// --- 3. ONDE DE CHOC EMP ---
if (zvOndeActif) {
zvOndeRayon += 7.5f * ts;
spr.drawCircle((int)zvX, (int)zvY, (int)zvOndeRayon, TFT_CYAN);
spr.drawCircle((int)zvX, (int)zvY, (int)(zvOndeRayon - 3.0f), TFT_WHITE);
if (zvOndeRayon > 160.0f) {
zvOndeActif = false;
}
}
// --- 4. GESTION DES ENNEMIS VECTORIELS ---
int actifs = 0;
for (int i = 0; i < MAX_ENN_ZV; i++) {
if (!zvEnn[i].actif) continue;
actifs++;
zvEnn[i].rot += ((zvEnn[i].type == 1) ? 0.14f : 0.06f) * ts;
if (zvEnn[i].type == 0) {
float angVersJ = atan2(zvY - zvEnn[i].y, zvX - zvEnn[i].x);
float vit = 1.05f + zvVague * 0.06f;
if (vit > 2.1f) vit = 2.1f;
float steer = min(1.0f, 0.05f * ts);
zvEnn[i].vx += (cos(angVersJ) * vit - zvEnn[i].vx) * steer;
zvEnn[i].vy += (sin(angVersJ) * vit - zvEnn[i].vy) * steer;
}
zvEnn[i].x += zvEnn[i].vx * ts;
zvEnn[i].y += zvEnn[i].vy * ts;
if (zvEnn[i].x < 8) { zvEnn[i].x = 8; zvEnn[i].vx = abs(zvEnn[i].vx); }
if (zvEnn[i].x > GAME_W - 8) { zvEnn[i].x = GAME_W - 8; zvEnn[i].vx = -abs(zvEnn[i].vx); }
if (zvEnn[i].y < TOP_BAR_H + 10) { zvEnn[i].y = TOP_BAR_H + 10; zvEnn[i].vy = abs(zvEnn[i].vy); }
if (zvEnn[i].y > GAME_H - 8) { zvEnn[i].y = GAME_H - 8; zvEnn[i].vy = -abs(zvEnn[i].vy); }
dessinerEnnemiZv(zvEnn[i]);
bool detruit = false;
if (zvOndeActif && hypot(zvEnn[i].x - zvX, zvEnn[i].y - zvY) <= zvOndeRayon + 8.0f) {
zvEnn[i].hp = 0;
detruit = true;
}
if (!detruit) {
float rayonHit = (zvEnn[i].type == 2) ? 11.0f : 8.5f;
for (int t = 0; t < MAX_TIRS_ZV; t++) {
if (!zvTirs[t].actif) continue;
if (hypot(zvTirs[t].x - zvEnn[i].x, zvTirs[t].y - zvEnn[i].y) < rayonHit) {
zvTirs[t].actif = false;
zvEnn[i].hp--;
if (zvEnn[i].hp <= 0) {
detruit = true;
} else {
jouerSon(780, 50, 25);
}
break;
}
}
}
if (detruit) {
uint16_t colExp = (zvEnn[i].type == 0) ? TFT_GREEN : ((zvEnn[i].type == 1) ? TFT_RED : COL_PURPLE);
ajouterExplosionZv(zvEnn[i].x, zvEnn[i].y, colExp, 10);
jouerSon(360, 75, 45);
score += (zvEnn[i].type == 2) ? 300 : ((zvEnn[i].type == 1) ? 150 : 100);
if (score >= zvProchainBonusEmp) {
zvProchainBonusEmp += 5000;
if (zvEmpCharges < 4) zvEmpCharges++;
jouerMelodieVictoire();
}
if (score / 1500 >= zvVague) zvVague++;
zvEnn[i].actif = false;
continue;
}
if (maintenant > zvFinInvincMs && hypot(zvEnn[i].x - zvX, zvEnn[i].y - zvY) < 11.0f) {
zvEnn[i].actif = false;
ajouterExplosionZv(zvX, zvY, TFT_CYAN, 16);
vies--;
zvFinInvincMs = maintenant + 2200;
zvVX = 0.0f;
zvVY = 0.0f;
jouerSon(150, 100, 180);
if (vies <= 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
int maxSimultanes = min(MAX_ENN_ZV, 3 + zvVague);
if (actifs < maxSimultanes && maintenant > zvNextSpawnMs) {
spawnerEnnemiZv();
unsigned long delai = 1900 - (zvVague * 110);
if (delai < 750) delai = 750;
zvNextSpawnMs = maintenant + delai;
}
// --- 5. PARTICULES VECTORIELLES D'EXPLOSION ---
float partDamp = powf(0.94f, ts);
for (int i = 0; i < MAX_PART_ZV; i++) {
if (zvParts[i].vie > 0.0f) {
float px = zvParts[i].x;
float py = zvParts[i].y;
zvParts[i].x += zvParts[i].vx * ts;
zvParts[i].y += zvParts[i].vy * ts;
zvParts[i].vx *= partDamp;
zvParts[i].vy *= partDamp;
spr.drawLine((int)px, (int)py, (int)zvParts[i].x, (int)zvParts[i].y, zvParts[i].col);
zvParts[i].vie -= ts;
}
}
// --- 6. VAISSEAU JOUEUR ---
if (maintenant > zvFinInvincMs || ((maintenant / 70) % 2 == 0)) {
dessinerVaisseauZv(zvX, zvY, zvAngle, pousse);
}
}
#endif