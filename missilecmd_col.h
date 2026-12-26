#ifndef MISSILECMD_COL_H
#define MISSILECMD_COL_H

// État du viseur et de la batterie de défense
float mcViseurX = 67.0f;
float mcViseurY = 128.0f;
int mcMunitions = 12;
int mcVague = 1;
unsigned long mcDebutPartieMs = 0;
bool mcTirDejaFait = false;

// 6 villes à défendre au bas de l'écran
#define NB_VILLES_MC 6
bool mcVilleAlive[NB_VILLES_MC];
const int MC_VILLE_X[NB_VILLES_MC] = { 13, 33, 51, 84, 102, 122 };
const int MC_SOL_Y = GAME_H - 12;

// Missiles ennemis tombant du ciel
#define MAX_ENN_MC 10
struct MissileEnnemiMc {
  float startX, startY;
  float x, y;
  float vx, vy;
  bool peutDiviser; // Tête MIRV qui se sépare en vol
  bool actif;
};
MissileEnnemiMc mcEnn[MAX_ENN_MC];

// Missiles intercepteurs du joueur
#define MAX_INT_MC 6
struct IntercepteurMc {
  float startX, startY;
  float x, y;
  float cibleX, cibleY;
  float vx, vy;
  bool actif;
};
IntercepteurMc mcInt[MAX_INT_MC];

// Boules de feu d'explosion en expansion
#define MAX_EXP_MC 10
struct ExplosionMc {
  float x, y;
  float rayon;
  float rayonMax;
  bool croissance;
  bool actif;
};
ExplosionMc mcExp[MAX_EXP_MC];

// Gestion des vagues et bilan inter-vagues
int mcMissilesRestantsASpawner = 0;
unsigned long mcNextSpawnMs = 0;
bool mcBilanVague = false;
unsigned long mcFinBilanMs = 0;
int mcBonusVagueTotal = 0;

EntreeScore topMissileCmd[MAX_TOP_SCORES];

void creerExplosionMc(float x, float y, float rMax) {
  for (int i = 0; i < MAX_EXP_MC; i++) {
    if (!mcExp[i].actif) {
      mcExp[i].x = x;
      mcExp[i].y = y;
      mcExp[i].rayon = 2.0f;
      mcExp[i].rayonMax = rMax;
      mcExp[i].croissance = true;
      mcExp[i].actif = true;
      jouerSon(180, 80, 65);
      break;
    }
  }
}

void spawnerMissileEnnemiMc(float origX, float origY, bool autoriserMirv) {
  for (int i = 0; i < MAX_ENN_MC; i++) {
    if (!mcEnn[i].actif) {
      // Choisit une cible (une ville vivante en priorité, ou la batterie centrale)
      int cibleX = GAME_W / 2;
      int vivantes[NB_VILLES_MC];
      int nbViv = 0;
      for (int v = 0; v < NB_VILLES_MC; v++) {
        if (mcVilleAlive[v]) vivantes[nbViv++] = MC_VILLE_X[v];
      }
      if (nbViv > 0 && random(0, 10) < 8) {
        cibleX = vivantes[random(0, nbViv)];
      } else {
        cibleX = random(12, GAME_W - 12);
      }

      float dx = cibleX - origX;
      float dy = MC_SOL_Y - origY;
      float dist = hypot(dx, dy);
      if (dist < 1.0f) dist = 1.0f;

      float vit = 0.42f + (mcVague * 0.055f);
      if (vit > 1.15f) vit = 1.15f;

      mcEnn[i].startX = origX;
      mcEnn[i].startY = origY;
      mcEnn[i].x = origX;
      mcEnn[i].y = origY;
      mcEnn[i].vx = (dx / dist) * vit;
      mcEnn[i].vy = (dy / dist) * vit;
      mcEnn[i].peutDiviser = (autoriserMirv && mcVague >= 2 && random(0, 10) < 3);
      mcEnn[i].actif = true;
      break;
    }
  }
}

void initVagueMissileCmd(int vague) {
  mcVague = vague;
  mcMunitions = 12 + min(6, vague);
  mcBilanVague = false;

  for (int i = 0; i < MAX_ENN_MC; i++) mcEnn[i].actif = false;
  for (int i = 0; i < MAX_INT_MC; i++) mcInt[i].actif = false;
  for (int i = 0; i < MAX_EXP_MC; i++) mcExp[i].actif = false;

  mcMissilesRestantsASpawner = 7 + (mcVague * 3);
  if (mcMissilesRestantsASpawner > 28) mcMissilesRestantsASpawner = 28;

  // Salve initiale de 2 missiles
  for (int k = 0; k < 2 && mcMissilesRestantsASpawner > 0; k++) {
    spawnerMissileEnnemiMc(random(10, GAME_W - 10), TOP_BAR_H + 2, true);
    mcMissilesRestantsASpawner--;
  }
  mcNextSpawnMs = millis() + 1600;
}

void dessinerTerrainEtVillesMc() {
  // Relief du sol jaune/ocre emblématique d'Atari Missile Command
  spr.fillRect(0, MC_SOL_Y, GAME_W, GAME_H - MC_SOL_Y, 0xCA00);
  // Monticule central de la batterie antimissiles
  spr.fillTriangle(GAME_W / 2 - 14, MC_SOL_Y, GAME_W / 2, MC_SOL_Y - 10, GAME_W / 2 + 14, MC_SOL_Y, 0xCA00);
  spr.fillRect(GAME_W / 2 - 3, MC_SOL_Y - 12, 6, 4, TFT_WHITE);

  // Dessin des 6 villes
  for (int v = 0; v < NB_VILLES_MC; v++) {
    int vx = MC_VILLE_X[v];
    if (mcVilleAlive[v]) {
      // Immeubles cyan/bleu sous un dôme protecteur
      spr.fillRect(vx - 6, MC_SOL_Y - 5, 3, 5, TFT_CYAN);
      spr.fillRect(vx - 2, MC_SOL_Y - 8, 4, 8, TFT_BLUE);
      spr.fillRect(vx + 3, MC_SOL_Y - 6, 3, 6, TFT_CYAN);
      spr.drawPixel(vx - 1, MC_SOL_Y - 6, TFT_YELLOW);
      spr.drawPixel(vx + 4, MC_SOL_Y - 4, TFT_YELLOW);
    } else {
      // Cratère fumant
      spr.drawFastHLine(vx - 5, MC_SOL_Y - 1, 10, TFT_RED);
      spr.drawPixel(vx - 2, MC_SOL_Y - 2, COL_ORANGE);
      spr.drawPixel(vx + 2, MC_SOL_Y - 2, COL_ORANGE);
    }
  }
}

void resetMissileCmd() {
  score = 0;
  mcViseurX = GAME_W / 2.0f;
  mcViseurY = TOP_BAR_H + 92.0f;
  mcDebutPartieMs = millis();
  mcTirDejaFait = false;

  for (int v = 0; v < NB_VILLES_MC; v++) mcVilleAlive[v] = true;

  initVagueMissileCmd(1);

  gameOver = false;
  recordBattu = false;
  chargerTop10("mcmd", topMissileCmd);
}

void boucleMissileCmd() {
  if (gameOver) { gererEcranGameOver("mcmd", topMissileCmd, resetMissileCmd); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();

  // HUD supérieur : Score + Munitions restantes + Vague
  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);

  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, TFT_BLACK);

  // Indicateur de munitions (petits traits blancs en haut à gauche de l'arène)
  for (int m = 0; m < mcMunitions; m++) {
    spr.drawFastVLine(5 + (m * 4), TOP_BAR_H + 3, 6, TFT_CYAN);
  }
  spr.setTextSize(1);
  spr.setTextColor(COL_ORANGE);
  spr.setCursor(GAME_W - 28, TOP_BAR_H + 3);
  spr.print("W:"); spr.print(mcVague);

  dessinerTerrainEtVillesMc();

  // --- ÉCRAN DE BILAN ENTRE DEUX VAGUES ---
  if (mcBilanVague) {
    spr.fillRoundRect(12, 62, GAME_W - 24, 72, 5, COL_DARKBG);
    spr.drawRoundRect(12, 62, GAME_W - 24, 72, 5, TFT_YELLOW);
    spr.setTextColor(TFT_CYAN);
    spr.setCursor(26, 70);
    spr.print("VAGUE "); spr.print(mcVague); spr.print(" FINIE!");
    spr.setTextColor(TFT_GREEN);
    spr.setCursor(26, 90);
    spr.print("BONUS: +"); spr.print(mcBonusVagueTotal);
    spr.setTextColor(TFT_WHITE);
    spr.setCursor(26, 110);
    spr.print("RECHARGEMENT...");

    if (maintenant > mcFinBilanMs) {
      initVagueMissileCmd(mcVague + 1);
    }
    return;
  }

  // --- 1. DÉPLACEMENT DU VISEUR & TIR D'INTERCEPTION [G + D] ---
  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);

  if (g && d && (maintenant - mcDebutPartieMs > 300)) {
    if (!mcTirDejaFait && mcMunitions > 0) {
      for (int i = 0; i < MAX_INT_MC; i++) {
        if (!mcInt[i].actif) {
          mcMunitions--;
          mcTirDejaFait = true;
          mcInt[i].startX = GAME_W / 2.0f;
          mcInt[i].startY = MC_SOL_Y - 12.0f;
          mcInt[i].x = mcInt[i].startX;
          mcInt[i].y = mcInt[i].startY;
          mcInt[i].cibleX = mcViseurX;
          mcInt[i].cibleY = mcViseurY;

          float dx = mcViseurX - mcInt[i].startX;
          float dy = mcViseurY - mcInt[i].startY;
          float dist = hypot(dx, dy);
          if (dist < 1.0f) dist = 1.0f;
          mcInt[i].vx = (dx / dist) * 4.6f;
          mcInt[i].vy = (dy / dist) * 4.6f;
          mcInt[i].actif = true;
          jouerSon(950, 45, 25);
          break;
        }
      }
    }
  } else if (!g || !d) {
    mcTirDejaFait = false;
    float vitViseur = 2.6f;
    if (g) mcViseurX -= vitViseur;
    if (d) mcViseurX += vitViseur;
    if (mcViseurX < 8.0f) mcViseurX = 8.0f;
    if (mcViseurX > GAME_W - 8.0f) mcViseurX = GAME_W - 8.0f;
  }

  // Hauteur du viseur oscille légèrement ou reste à mi-hauteur optimale (y = 115)
  mcViseurY = TOP_BAR_H + 88.0f + sin(mcViseurX * 0.04f) * 14.0f;

  // --- 2. MISSILES INTERCEPTEURS DU JOUEUR ---
  for (int i = 0; i < MAX_INT_MC; i++) {
    if (!mcInt[i].actif) continue;
    mcInt[i].x += mcInt[i].vx;
    mcInt[i].y += mcInt[i].vy;

    // Traînée bleue/blanche du missile intercepteur + croix cible
    spr.drawLine((int)mcInt[i].startX, (int)mcInt[i].startY, (int)mcInt[i].x, (int)mcInt[i].y, TFT_CYAN);
    spr.fillCircle((int)mcInt[i].x, (int)mcInt[i].y, 2, TFT_WHITE);
    spr.drawLine((int)mcInt[i].cibleX - 2, (int)mcInt[i].cibleY - 2, (int)mcInt[i].cibleX + 2, (int)mcInt[i].cibleY + 2, TFT_YELLOW);
    spr.drawLine((int)mcInt[i].cibleX + 2, (int)mcInt[i].cibleY - 2, (int)mcInt[i].cibleX - 2, (int)mcInt[i].cibleY + 2, TFT_YELLOW);

    // Arrivé à destination -> déclenche la boule de feu !
    if (mcInt[i].y <= mcInt[i].cibleY || hypot(mcInt[i].cibleX - mcInt[i].x, mcInt[i].cibleY - mcInt[i].y) < 5.0f) {
      mcInt[i].actif = false;
      creerExplosionMc(mcInt[i].cibleX, mcInt[i].cibleY, 22.0f);
    }
  }

  // --- 3. BOULES DE FEU EN EXPANSION ---
  int expActives = 0;
  for (int i = 0; i < MAX_EXP_MC; i++) {
    if (!mcExp[i].actif) continue;
    expActives++;

    if (mcExp[i].croissance) {
      mcExp[i].rayon += 0.85f;
      if (mcExp[i].rayon >= mcExp[i].rayonMax) {
        mcExp[i].croissance = false;
      }
    } else {
      mcExp[i].rayon -= 0.65f;
      if (mcExp[i].rayon <= 1.0f) {
        mcExp[i].actif = false;
        continue;
      }
    }

    uint16_t colFire = ((millis() / 45) % 3 == 0) ? TFT_WHITE : (((millis() / 45) % 3 == 1) ? TFT_YELLOW : TFT_RED);
    spr.fillCircle((int)mcExp[i].x, (int)mcExp[i].y, (int)mcExp[i].rayon, colFire);
    spr.drawCircle((int)mcExp[i].x, (int)mcExp[i].y, (int)mcExp[i].rayon, TFT_WHITE);
  }

  // --- 4. MISSILES ENNEMIS & TÊTES MIRV ---
  int ennemisActifs = 0;
  for (int i = 0; i < MAX_ENN_MC; i++) {
    if (!mcEnn[i].actif) continue;
    ennemisActifs++;

    mcEnn[i].x += mcEnn[i].vx;
    mcEnn[i].y += mcEnn[i].vy;

    // Séparation MIRV en 2 ogives à mi-parcours !
    if (mcEnn[i].peutDiviser && mcEnn[i].y > TOP_BAR_H + 55.0f) {
      mcEnn[i].peutDiviser = false;
      spawnerMissileEnnemiMc(mcEnn[i].x, mcEnn[i].y, false);
      jouerSon(680, 40, 25);
    }

// Traînée rouge balistique + tête blanche clignotante
spr.drawLine((int)mcEnn[i].startX, (int)mcEnn[i].startY, (int)mcEnn[i].x, (int)mcEnn[i].y, TFT_RED);
spr.fillCircle((int)mcEnn[i].x, (int)mcEnn[i].y, 2, TFT_WHITE);
// Destruction dans le rayon d'une boule de feu !
bool intercepte = false;
for (int e = 0; e < MAX_EXP_MC; e++) {
if (!mcExp[e].actif) continue;
if (hypot(mcEnn[i].x - mcExp[e].x, mcEnn[i].y - mcExp[e].y) <= mcExp[e].rayon + 2.0f) {
intercepte = true;
break;
}
}
if (intercepte) {
mcEnn[i].actif = false;
score += 50 * mcVague;
creerExplosionMc(mcEnn[i].x, mcEnn[i].y, 16.0f); // Réaction en chaîne !
continue;
}
// Impact au sol sur une ville ou le terrain
if (mcEnn[i].y >= MC_SOL_Y - 2) {
mcEnn[i].actif = false;
creerExplosionMc(mcEnn[i].x, MC_SOL_Y - 2, 14.0f);
jouerSon(110, 100, 140);
for (int v = 0; v < NB_VILLES_MC; v++) {
if (mcVilleAlive[v] && abs(mcEnn[i].x - MC_VILLE_X[v]) < 11.0f) {
mcVilleAlive[v] = false;
}
}
}
}
// Apparition continue des missiles ennemis de la vague
if (mcMissilesRestantsASpawner > 0 && ennemisActifs < 5 && maintenant > mcNextSpawnMs) {
spawnerMissileEnnemiMc(random(10, GAME_W - 10), TOP_BAR_H + 2, true);
mcMissilesRestantsASpawner--;
unsigned long delai = 1400 - (mcVague * 85);
if (delai < 550) delai = 550;
mcNextSpawnMs = maintenant + delai;
}
// --- 5. VISEUR DU JOUEUR ---
int vx = (int)mcViseurX;
int vy = (int)mcViseurY;
uint16_t colVis = (mcMunitions > 0) ? TFT_GREEN : TFT_RED;
spr.drawFastHLine(vx - 6, vy, 13, colVis);
spr.drawFastVLine(vx, vy - 6, 13, colVis);
spr.drawRect(vx - 3, vy - 3, 7, 7, TFT_WHITE);
// --- 6. VÉRIFICATION FIN DE PARTIE OU FIN DE VAGUE ---
int villesVivantes = 0;
for (int v = 0; v < NB_VILLES_MC; v++) {
if (mcVilleAlive[v]) villesVivantes++;
}
if (villesVivantes == 0) {
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
return;
}
if (mcMissilesRestantsASpawner == 0 && ennemisActifs == 0 && expActives == 0) {
mcBonusVagueTotal = (villesVivantes * 200) + (mcMunitions * 25);
score += mcBonusVagueTotal;
mcBilanVague = true;
mcFinBilanMs = maintenant + 2000;
jouerMelodieVictoire();
}
}
#endif