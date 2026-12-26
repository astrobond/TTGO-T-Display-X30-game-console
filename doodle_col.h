#ifndef DOODLE_COL_H
#define DOODLE_COL_H

#define MAX_PLAT_DDL 14
struct PlateformeDdl {
  float x, y;
  int w;
  int type; // 0=Verte fixe, 1=Bleue mobile, 2=Marron cassable, 3=Blanche 1-coup
  float vx;
  int bonus; // 0=Aucun, 1=Ressort, 2=Jetpack, 3=Bouclier, 4=Trampoline
  bool actif;
  bool cassee;
};
PlateformeDdl ddlPlats[MAX_PLAT_DDL];

struct MonstreDdl {
  float x, y, vx;
  bool actif;
};
MonstreDdl ddlMonstre;

struct TrouNoirDdl {
  float x, y;
  bool actif;
};
TrouNoirDdl ddlTrouNoir;

struct TirDdl {
  float x, y;
  bool actif;
};
TirDdl ddlTir;

float ddlX = 60.0f, ddlY = 180.0f;
float ddlVX = 0.0f, ddlVY = -4.5f;
int ddlDir = 1; // -1 = gauche, 1 = droite
unsigned long finJetpackDdlMs = 0;
unsigned long finBouclierDdlMs = 0;
unsigned long finSaltoDdlMs = 0;
unsigned long lastTirDdlMs = 0;
float ddlAltitudeTotale = 0.0f;
EntreeScore topDoodle[MAX_TOP_SCORES];

void initPlateformeDdl(int idx, float yPos, bool premiere, bool autoriserCassable = true) {
  ddlPlats[idx].w = 24;
  ddlPlats[idx].x = premiere ? (GAME_W / 2.0f - 12.0f) : random(4, GAME_W - 28);
  ddlPlats[idx].y = yPos;
  ddlPlats[idx].actif = true;
  ddlPlats[idx].cassee = false;
  ddlPlats[idx].vx = 0.0f;
  ddlPlats[idx].bonus = 0;

  if (premiere) {
    ddlPlats[idx].type = 0;
    return;
  }

  int difficulte = score / 150;
  if (difficulte > 40) difficulte = 40;
  int r = random(0, 100);

  if (!autoriserCassable) {
    if (r < 60 - difficulte) {
      ddlPlats[idx].type = 0;
    } else {
      ddlPlats[idx].type = 1;
      ddlPlats[idx].vx = (random(0, 2) == 0 ? 1.0f : -1.0f) * (0.9f + (difficulte * 0.02f));
    }
  } else {
    if (r < 55 - difficulte) {
      ddlPlats[idx].type = 0;
    } else if (r < 78) {
      ddlPlats[idx].type = 1;
      ddlPlats[idx].vx = (random(0, 2) == 0 ? 1.0f : -1.0f) * (0.9f + (difficulte * 0.02f));
    } else if (r < 91) {
      ddlPlats[idx].type = 2;
    } else {
      ddlPlats[idx].type = 3;
    }
  }

  if (ddlPlats[idx].type == 0 || ddlPlats[idx].type == 1) {
    int rb = random(0, 100);
    if (rb < 8) ddlPlats[idx].bonus = 1;       // Ressort
    else if (rb < 12) ddlPlats[idx].bonus = 4; // Trampoline
    else if (rb < 16) ddlPlats[idx].bonus = 3; // Bouclier
    else if (rb < 19) ddlPlats[idx].bonus = 2; // Jetpack
  }
}

void genererPaireSecoursDdl(int idxCassable, int idxSecours) {
  float ySecours = ddlPlats[idxCassable].y + random(-5, 6);
  initPlateformeDdl(idxSecours, ySecours, false, false);

  float xCassable = ddlPlats[idxCassable].x;
  float xSecours;
  if (xCassable < GAME_W / 2.0f) {
    xSecours = random((int)(xCassable + 30), GAME_W - 28);
  } else {
    xSecours = random(4, max(5, (int)(xCassable - 30)));
  }
  ddlPlats[idxSecours].x = xSecours;
}

void dessinerFondCahierDdl() {
  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, 0xF7BE);
  for (int y = TOP_BAR_H + 12; y < GAME_H; y += 14) {
    spr.drawFastHLine(0, y, GAME_W, 0xCE7F);
  }
  for (int x = 14; x < GAME_W; x += 14) {
    spr.drawFastVLine(x, TOP_BAR_H, GAME_H - TOP_BAR_H, 0xCE7F);
  }
  spr.drawFastVLine(12, TOP_BAR_H, GAME_H - TOP_BAR_H, 0xFBAE);
}

void dessinerDoodler(int x, int y, int dir, bool jetpackActif, bool bouclierActif, int phaseSalto) {
  uint16_t vertDoodle = 0x56A0;
  uint16_t vertBas = 0x34C0;

  if (phaseSalto == 0) {
    // 0° : Position normale debout
    if (jetpackActif) {
      int jx = (dir == 1) ? (x - 4) : (x + 12);
      spr.fillRoundRect(jx, y + 3, 4, 9, 1, COL_GREY);
      spr.drawFastVLine(jx + 1, y + 3, 9, TFT_RED);
      if ((millis() / 50) % 2 == 0) {
        spr.fillTriangle(jx, y + 12, jx + 4, y + 12, jx + 2, y + 19, COL_ORANGE);
        spr.drawFastVLine(jx + 2, y + 12, 5, TFT_YELLOW);
      }
    }

    spr.fillRoundRect(x + 1, y, 10, 12, 4, vertDoodle);
    spr.fillRect(x + 1, y + 8, 10, 4, vertBas);
    spr.drawFastHLine(x + 1, y + 8, 10, TFT_BLACK);

    if (dir == 1) {
      spr.fillRect(x + 10, y + 3, 5, 3, vertDoodle);
      spr.drawFastVLine(x + 14, y + 3, 3, TFT_BLACK);
      spr.drawPixel(x + 8, y + 3, TFT_BLACK);
      spr.drawPixel(x + 10, y + 3, TFT_BLACK);
    } else {
      spr.fillRect(x - 3, y + 3, 5, 3, vertDoodle);
      spr.drawFastVLine(x - 3, y + 3, 3, TFT_BLACK);
      spr.drawPixel(x + 3, y + 3, TFT_BLACK);
      spr.drawPixel(x + 1, y + 3, TFT_BLACK);
    }

    spr.drawFastVLine(x + 2, y + 12, 3, TFT_BLACK);
    spr.drawFastVLine(x + 5, y + 12, 3, TFT_BLACK);
    spr.drawFastVLine(x + 7, y + 12, 3, TFT_BLACK);
    spr.drawFastVLine(x + 10, y + 12, 3, TFT_BLACK);
  } else if (phaseSalto == 1) {
    // 90° : Couché à l'horizontale (trompe vers le haut)
    spr.fillRoundRect(x, y + 2, 12, 10, 4, vertDoodle);
    spr.fillRect(x, y + 2, 4, 10, vertBas);
    spr.drawFastVLine(x + 4, y + 2, 10, TFT_BLACK);
    spr.fillRect(x + 6, y - 3, 3, 5, vertDoodle);
    spr.drawFastHLine(x + 6, y - 3, 3, TFT_BLACK);
    spr.drawPixel(x + 8, y + 4, TFT_BLACK);
    spr.drawFastHLine(x - 3, y + 3, 3, TFT_BLACK);
    spr.drawFastHLine(x - 3, y + 6, 3, TFT_BLACK);
    spr.drawFastHLine(x - 3, y + 9, 3, TFT_BLACK);
  } else if (phaseSalto == 2) {
    // 180° : Tête en bas
    spr.fillRoundRect(x + 1, y + 3, 10, 12, 4, vertDoodle);
    spr.fillRect(x + 1, y + 3, 10, 4, vertBas);
    spr.drawFastHLine(x + 1, y + 7, 10, TFT_BLACK);
    if (dir == 1) {
      spr.fillRect(x - 3, y + 9, 5, 3, vertDoodle);
      spr.drawFastVLine(x - 3, y + 9, 3, TFT_BLACK);
      spr.drawPixel(x + 3, y + 10, TFT_BLACK);
    } else {
      spr.fillRect(x + 10, y + 9, 5, 3, vertDoodle);
      spr.drawFastVLine(x + 14, y + 9, 3, TFT_BLACK);
      spr.drawPixel(x + 8, y + 10, TFT_BLACK);
    }
    spr.drawFastVLine(x + 2, y, 3, TFT_BLACK);
    spr.drawFastVLine(x + 5, y, 3, TFT_BLACK);
    spr.drawFastVLine(x + 7, y, 3, TFT_BLACK);
    spr.drawFastVLine(x + 10, y, 3, TFT_BLACK);
  } else {
    // 270° : Couché à l'horizontale (trompe vers le bas)
    spr.fillRoundRect(x, y + 2, 12, 10, 4, vertDoodle);
    spr.fillRect(x + 8, y + 2, 4, 10, vertBas);
    spr.drawFastVLine(x + 8, y + 2, 10, TFT_BLACK);
    spr.fillRect(x + 3, y + 12, 3, 5, vertDoodle);
    spr.drawFastHLine(x + 3, y + 16, 3, TFT_BLACK);
    spr.drawPixel(x + 3, y + 9, TFT_BLACK);
    spr.drawFastHLine(x + 12, y + 3, 3, TFT_BLACK);
    spr.drawFastHLine(x + 12, y + 6, 3, TFT_BLACK);
    spr.drawFastHLine(x + 12, y + 9, 3, TFT_BLACK);
  }

  if (bouclierActif) {
    unsigned long reste = finBouclierDdlMs - millis();
    if (reste > 2000 || (millis() / 100) % 2 == 0) {
      spr.drawCircle(x + 6, y + 7, 11, TFT_CYAN);
      spr.drawCircle(x + 6, y + 7, 12, COL_LBLUE);
    }
  }
}

void resetDoodle() {
  ddlX = GAME_W / 2.0f - 6.0f;
  ddlY = GAME_H - 45.0f;
  ddlVX = 0.0f;
  ddlVY = -5.2f;
  ddlDir = 1;
  finJetpackDdlMs = 0;
  finBouclierDdlMs = 0;
  finSaltoDdlMs = 0;
  ddlAltitudeTotale = 0.0f;
  ddlMonstre.actif = false;
  ddlTrouNoir.actif = false;
  ddlTir.actif = false;

  score = 0;
  gameOver = false;
  recordBattu = false;
  chargerTop10("ddl", topDoodle);

  for (int i = 0; i < MAX_PLAT_DDL; i++) {
    ddlPlats[i].actif = false;
  }

  int nbNiveauxInit = 10;
  float espacement = (float)(GAME_H - TOP_BAR_H) / nbNiveauxInit;
  int idx = 0;

  for (int n = 0; n < nbNiveauxInit && idx < MAX_PLAT_DDL; n++) {
    float py = (GAME_H - 18.0f) - (n * espacement);
    initPlateformeDdl(idx, py, n == 0, true);
    int idxCourant = idx;
    idx++;

    if (ddlPlats[idxCourant].type == 2 && idx < MAX_PLAT_DDL) {
      genererPaireSecoursDdl(idxCourant, idx);
      idx++;
    }
  }
}

void boucleDoodle() {
  if (gameOver) { gererEcranGameOver("ddl", topDoodle, resetDoodle); return; }
  if (verifierQuitterEnPartie()) return;

  dessinerFondCahierDdl();

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);

  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);
  bool jetpackActif = (millis() < finJetpackDdlMs);
  bool bouclierActif = (millis() < finBouclierDdlMs);

  // Calcul de la phase du salto (4 étapes de 90° toutes les 85 ms)
  int phaseSalto = 0;
  if (!jetpackActif && millis() < finSaltoDdlMs) {
    int step = ((finSaltoDdlMs - millis()) / 85) % 4;
    phaseSalto = (ddlDir == 1) ? ((4 - step) % 4) : step;
  }

  if (ddlMonstre.actif && !ddlTir.actif && millis() - lastTirDdlMs > 550) {
    ddlTir.x = ddlX + 5;
    ddlTir.y = ddlY - 4;
    ddlTir.actif = true;
    lastTirDdlMs = millis();
    jouerSon(1100, 30, 20);
  }

  if (g && !d) {
    ddlVX -= 0.42f;
    if (ddlVX < -3.4f) ddlVX = -3.4f;
    ddlDir = -1;
  } else if (d && !g) {
    ddlVX += 0.42f;
    if (ddlVX > 3.4f) ddlVX = 3.4f;
    ddlDir = 1;
  } else {
    ddlVX *= 0.82f;
    if (abs(ddlVX) < 0.1f) ddlVX = 0.0f;
  }

  ddlX += ddlVX;

  if (ddlX < -10.0f) ddlX += GAME_W;
  if (ddlX >= GAME_W - 2.0f) ddlX -= GAME_W;

  if (jetpackActif) {
    ddlVY = -6.8f;
    if (millis() % 80 < 30) jouerSon(240, 45, 25);
  } else {
    ddlVY += 0.21f;
    if (ddlVY > 5.8f) ddlVY = 5.8f;
  }

  ddlY += ddlVY;

  float seuilCamera = TOP_BAR_H + 85.0f;
  if (ddlY < seuilCamera) {
    float decalage = seuilCamera - ddlY;
    ddlY = seuilCamera;
    ddlAltitudeTotale += decalage;
    score = (int)(ddlAltitudeTotale / 4.0f);

    for (int i = 0; i < MAX_PLAT_DDL; i++) {
      if (!ddlPlats[i].actif) continue;
      ddlPlats[i].y += decalage;
      if (ddlPlats[i].y > GAME_H) {
        ddlPlats[i].actif = false;
      }
    }

    while (true) {
      float minY = GAME_H;
      for (int k = 0; k < MAX_PLAT_DDL; k++) {
        if (ddlPlats[k].actif && ddlPlats[k].y < minY) {
          minY = ddlPlats[k].y;
        }
      }

      if (minY < TOP_BAR_H - 12.0f) break;

      int slot1 = -1;
      for (int k = 0; k < MAX_PLAT_DDL; k++) {
        if (!ddlPlats[k].actif) { slot1 = k; break; }
      }
      if (slot1 == -1) break;

      float ecart = random(18, 26);
      float newY = minY - ecart;

      int slot2 = -1;
      for (int k = 0; k < MAX_PLAT_DDL; k++) {
if (!ddlPlats[k].actif && k != slot1) { slot2 = k; break; }
}
initPlateformeDdl(slot1, newY, false, slot2 != -1);
if (ddlPlats[slot1].type == 2 && slot2 != -1) {
genererPaireSecoursDdl(slot1, slot2);
}
if (!ddlMonstre.actif && !ddlTrouNoir.actif && score > 120 && random(0, 100) < 11) {
ddlMonstre.x = random(15, GAME_W - 30);
ddlMonstre.y = newY - 14;
ddlMonstre.vx = 0.8f;
ddlMonstre.actif = true;
} else if (!ddlTrouNoir.actif && !ddlMonstre.actif && score > 350 && random(0, 100) < 6) {
ddlTrouNoir.x = random(20, GAME_W - 20);
ddlTrouNoir.y = newY - 12;
ddlTrouNoir.actif = true;
}
}
if (ddlMonstre.actif) {
ddlMonstre.y += decalage;
if (ddlMonstre.y > GAME_H) ddlMonstre.actif = false;
}
if (ddlTrouNoir.actif) {
ddlTrouNoir.y += decalage;
if (ddlTrouNoir.y > GAME_H + 12) ddlTrouNoir.actif = false;
}
}
// Gestion du trou noir
if (ddlTrouNoir.actif) {
int tx = (int)ddlTrouNoir.x;
int ty = (int)ddlTrouNoir.y;
int rHalo = 9 + ((millis() / 120) % 3);
spr.drawCircle(tx, ty, rHalo, COL_PURPLE);
spr.drawCircle(tx, ty, 7, COL_GREY);
spr.fillCircle(tx, ty, 5, TFT_BLACK);
float dx = tx - (ddlX + 5.0f);
float dy = ty - (ddlY + 7.0f);
float distSq = dx * dx + dy * dy;
if (!jetpackActif && !bouclierActif && distSq < 784.0f && distSq > 1.0f) {
ddlX += dx * 0.035f;
ddlY += dy * 0.035f;
}
if (distSq < 81.0f) {
if (jetpackActif) {
// Traversée sans danger
} else if (bouclierActif) {
finBouclierDdlMs = 0;
bouclierActif = false;
ddlTrouNoir.actif = false;
jouerSon(400, 90, 50);
} else {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
// Mise à jour, collisions et dessin des plateformes
for (int i = 0; i < MAX_PLAT_DDL; i++) {
if (!ddlPlats[i].actif) continue;
if (ddlPlats[i].type == 1) {
ddlPlats[i].x += ddlPlats[i].vx;
if (ddlPlats[i].x <= 2 || ddlPlats[i].x + ddlPlats[i].w >= GAME_W - 2) {
ddlPlats[i].vx = -ddlPlats[i].vx;
}
}
if (ddlPlats[i].cassee) {
ddlPlats[i].y += 2.8f;
if (ddlPlats[i].y > GAME_H) {
ddlPlats[i].actif = false;
continue;
}
}
int px = (int)ddlPlats[i].x;
int py = (int)ddlPlats[i].y;
int pw = ddlPlats[i].w;
// Ramassage du bouclier
if (!ddlPlats[i].cassee && ddlPlats[i].bonus == 3) {
int bx = px + pw / 2;
int by = py - 5;
if (abs((ddlX + 5) - bx) < 11 && abs((ddlY + 7) - by) < 11) {
finBouclierDdlMs = millis() + 8000;
bouclierActif = true;
ddlPlats[i].bonus = 0;
jouerSon(1250, 80, 60);
}
}
if (!jetpackActif && !ddlPlats[i].cassee && ddlVY > 0) {
if (ddlX + 10 >= px && ddlX + 2 <= px + pw &&
ddlY + 15 >= py && ddlY + 15 - ddlVY <= py + 6) {
if (ddlPlats[i].type == 2) {
ddlPlats[i].cassee = true;
jouerSon(220, 70, 45);
} else {
if (ddlPlats[i].bonus == 1) {
ddlVY = -8.6f; // Ressort + 1 salto (340 ms)
finSaltoDdlMs = millis() + 340;
jouerSon(980, 75, 70);
} else if (ddlPlats[i].bonus == 4) {
ddlVY = -11.5f; // Trampoline + double salto (680 ms)
finSaltoDdlMs = millis() + 680;
jouerSon(1150, 110, 80);
} else if (ddlPlats[i].bonus == 2) {
finJetpackDdlMs = millis() + 2400;
ddlPlats[i].bonus = 0;
jouerMelodieVictoire();
} else {
ddlVY = -5.3f;
jouerSon(620, 45, 25);
}
if (ddlPlats[i].type == 3) {
ddlPlats[i].actif = false;
}
}
}
}
if (ddlPlats[i].type == 0) {
spr.fillRoundRect(px, py, pw, 5, 2, 0x05E0);
spr.drawRoundRect(px, py, pw, 5, 2, TFT_BLACK);
} else if (ddlPlats[i].type == 1) {
spr.fillRoundRect(px, py, pw, 5, 2, COL_LBLUE);
spr.drawRoundRect(px, py, pw, 5, 2, TFT_BLACK);
} else if (ddlPlats[i].type == 2) {
uint16_t marron = 0x8A22;
if (!ddlPlats[i].cassee) {
spr.fillRoundRect(px, py, pw, 5, 2, marron);
spr.drawLine(px + pw / 2 - 1, py, px + pw / 2 + 1, py + 4, TFT_BLACK);
} else {
spr.fillRect(px, py, pw / 2 - 2, 4, marron);
spr.fillRect(px + pw / 2 + 2, py + 2, pw / 2 - 2, 4, marron);
}
} else if (ddlPlats[i].type == 3) {
spr.fillRoundRect(px, py, pw, 5, 2, TFT_WHITE);
spr.drawRoundRect(px, py, pw, 5, 2, COL_GREY);
}
if (!ddlPlats[i].cassee) {
if (ddlPlats[i].bonus == 1) {
int rx = px + pw / 2 - 3;
spr.drawFastHLine(rx, py - 4, 6, COL_GREY);
spr.drawLine(rx, py - 4, rx + 5, py - 2, TFT_BLACK);
spr.drawFastHLine(rx, py - 1, 6, COL_GREY);
} else if (ddlPlats[i].bonus == 2) {
int jx = px + pw / 2 - 3;
spr.fillRect(jx, py - 7, 6, 7, TFT_RED);
spr.drawFastVLine(jx + 2, py - 7, 7, TFT_YELLOW);
} else if (ddlPlats[i].bonus == 3) {
int bx = px + pw / 2;
spr.drawCircle(bx, py - 5, 4, TFT_CYAN);
spr.drawPixel(bx - 1, py - 6, TFT_WHITE);
} else if (ddlPlats[i].bonus == 4) {
int tx = px + pw / 2 - 5;
spr.drawFastVLine(tx + 1, py - 3, 3, COL_GREY);
spr.drawFastVLine(tx + 8, py - 3, 3, COL_GREY);
spr.fillRect(tx, py - 5, 10, 2, TFT_RED);
}
}
}
// Gestion du monstre violet
if (ddlMonstre.actif) {
ddlMonstre.x += ddlMonstre.vx;
if (ddlMonstre.x < 6 || ddlMonstre.x > GAME_W - 20) ddlMonstre.vx = -ddlMonstre.vx;
int mx = (int)ddlMonstre.x;
int my = (int)ddlMonstre.y;
spr.fillRoundRect(mx, my, 14, 11, 4, COL_PURPLE);
spr.drawRoundRect(mx, my, 14, 11, 4, TFT_BLACK);
spr.fillRect(mx + 3, my + 3, 2, 2, TFT_YELLOW);
spr.fillRect(mx + 9, my + 3, 2, 2, TFT_YELLOW);
spr.drawFastHLine(mx + 4, my + 8, 6, TFT_BLACK);
if (ddlX + 10 >= mx && ddlX + 2 <= mx + 14 && ddlY + 14 >= my && ddlY <= my + 11) {
if (jetpackActif) {
ddlMonstre.actif = false;
score += 50;
jouerSon(850, 60, 40);
} else if (ddlVY > 0 && ddlY + 12 < my + 6) {
ddlMonstre.actif = false;
ddlVY = -6.2f;
score += 50;
jouerSon(900, 70, 50);
} else if (bouclierActif) {
ddlMonstre.actif = false;
finBouclierDdlMs = 0;
bouclierActif = false;
score += 50;
jouerSon(500, 80, 50);
} else {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
}
}
// Tir vertical automatique contre le monstre
if (ddlTir.actif) {
ddlTir.y -= 6.5f;
spr.fillCircle((int)ddlTir.x, (int)ddlTir.y, 2, TFT_RED);
if (ddlTir.y < TOP_BAR_H) {
ddlTir.actif = false;
} else if (ddlMonstre.actif && ddlTir.x >= ddlMonstre.x && ddlTir.x <= ddlMonstre.x + 14 &&
ddlTir.y >= ddlMonstre.y && ddlTir.y <= ddlMonstre.y + 11) {
ddlTir.actif = false;
ddlMonstre.actif = false;
score += 50;
jouerSon(850, 60, 40);
}
}
dessinerDoodler((int)ddlX, (int)ddlY, ddlDir, jetpackActif, bouclierActif, phaseSalto);
if (ddlY > GAME_H) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
}
}
#endif