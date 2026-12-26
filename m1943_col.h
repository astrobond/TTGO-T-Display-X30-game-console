#ifndef M1943_COL_H
#define M1943_COL_H

// État du joueur (P-38 Lightning)
float m43JX = 60.0f, m43JY = 200.0f;
int m43Energ = 100;       // Jauge d'énergie/carburant comme dans l'original (0 à 100)
int m43Arme = 0;          // 0=Simple, 1=Double, 2=Eventail 3-directions, 3=Laser lourd
int m43Loopings = 3;      // Nombre de loopings d'esquive disponibles
unsigned long finLooping43Ms = 0;
unsigned long finInvinc43Ms = 0;
unsigned long lastTir43Ms = 0;

// Tirs du joueur
#define MAX_TIRS_J43 18
struct TirJ43 {
  float x, y, vx, vy;
  int type;
  bool actif;
};
TirJ43 m43TirsJ[MAX_TIRS_J43];

// Avions ennemis
#define MAX_ENN_43 10
struct Ennemi43 {
  float x, y, vx, vy;
  int type; // 0=Chasseur vert, 1=Chasseur rouge (POW), 2=Bombardier moyen
  int hp;
  unsigned long t0;
  bool actif;
};
Ennemi43 m43Enn[MAX_ENN_43];

// Tirs ennemis
#define MAX_TIRS_E43 16
struct TirE43 {
  float x, y, vx, vy;
  bool actif;
};
TirE43 m43TirsE[MAX_TIRS_E43];

// Capsules POW
struct Bonus43 {
  float x, y;
  int type; // 0=Arme+, 1=Énergie +35, 2=Looping +1
  bool actif;
};
Bonus43 m43Bonus;

// Explosions
#define MAX_EXP_43 14
struct Exp43 {
  float x, y;
  int vie;
};
Exp43 m43Exp[MAX_EXP_43];

// Boss de fin de mission (Cuirassé géant)
struct Boss43 {
  bool actif;
  float x, y, vx;
  int hpTourelleG;
  int hpTourelleC;
  int hpTourelleD;
  int hpMax;
  unsigned long lastTirMs;
};
Boss43 m43Boss;

// Décor océanique et progression de mission
float scrollMer43 = 0.0f;
float ile1Y = 40.0f, ile1X = 18.0f;
float ile2Y = 160.0f, ile2X = 88.0f;
int m43Mission = 1;
unsigned long debutMission43Ms = 0;
unsigned long nextVague43Ms = 0;
bool m43Transition = false;
unsigned long finTrans43Ms = 0;
bool loopSimulDejaFait43 = false;

EntreeScore top1943[MAX_TOP_SCORES];

void ajouterExp43(float x, float y) {
  for (int i = 0; i < MAX_EXP_43; i++) {
    if (m43Exp[i].vie <= 0) {
      m43Exp[i].x = x;
      m43Exp[i].y = y;
      m43Exp[i].vie = 10;
      break;
    }
  }
}

void tirerJoueur43() {
  int cree = 0;
  float cx = m43JX + 7.0f;
  float cy = m43JY;

  if (m43Arme == 0) {
    // Tir simple rapide
    for (int i = 0; i < MAX_TIRS_J43; i++) {
      if (!m43TirsJ[i].actif) {
        m43TirsJ[i] = { cx - 1, cy - 4, 0.0f, -6.2f, 0, true };
        break;
      }
    }
  } else if (m43Arme == 1) {
    // Double mitrailleuse parallèle
    for (int i = 0; i < MAX_TIRS_J43 && cree < 2; i++) {
      if (!m43TirsJ[i].actif) {
        float offX = (cree == 0) ? -4.0f : 3.0f;
        m43TirsJ[i] = { cx + offX, cy - 2, 0.0f, -6.5f, 1, true };
        cree++;
      }
    }
  } else if (m43Arme == 2) {
    // Tir triple en éventail (Shotgun)
    for (int i = 0; i < MAX_TIRS_J43 && cree < 3; i++) {
      if (!m43TirsJ[i].actif) {
        float vx = (cree == 0) ? -1.4f : ((cree == 1) ? 0.0f : 1.4f);
        m43TirsJ[i] = { cx - 1, cy - 3, vx, -6.2f, 1, true };
        cree++;
      }
    }
  } else {
    // Super-Laser puissant
    for (int i = 0; i < MAX_TIRS_J43 && cree < 2; i++) {
      if (!m43TirsJ[i].actif) {
        float offX = (cree == 0) ? -3.0f : 2.0f;
        m43TirsJ[i] = { cx + offX, cy - 6, 0.0f, -7.2f, 2, true };
        cree++;
      }
    }
  }
  jouerSon(1180, 30, 15);
}

void tirerEnnemi43(float x, float y, float vit) {
  float dx = (m43JX + 7.0f) - x;
  float dy = (m43JY + 7.0f) - y;
  float dist = hypot(dx, dy);
  if (dist < 1.0f) dist = 1.0f;

  for (int i = 0; i < MAX_TIRS_E43; i++) {
    if (!m43TirsE[i].actif) {
      m43TirsE[i].x = x;
      m43TirsE[i].y = y;
      m43TirsE[i].vx = (dx / dist) * vit;
      m43TirsE[i].vy = (dy / dist) * vit;
      m43TirsE[i].actif = true;
      break;
    }
  }
}

void lancerVague43() {
  int motif = random(0, 3);
  if (motif == 0) {
    // Escadrille de 3 chasseurs rouges (donne un bonus POW)
    float startX = random(20, GAME_W - 55);
    int crees = 0;
    for (int i = 0; i < MAX_ENN_43 && crees < 3; i++) {
      if (!m43Enn[i].actif) {
        m43Enn[i] = { startX + crees * 16.0f, (float)(TOP_BAR_H - 12 - crees * 14), 0.0f, 1.9f + m43Mission * 0.1f, 1, 1, millis(), true };
        crees++;
      }
    }
  } else if (motif == 1) {
    // 2 chasseurs verts rapides en zigzag
    int crees = 0;
    for (int i = 0; i < MAX_ENN_43 && crees < 2; i++) {
      if (!m43Enn[i].actif) {
        float sx = (crees == 0) ? 25.0f : (GAME_W - 38.0f);
        m43Enn[i] = { sx, (float)(TOP_BAR_H - 12), (crees == 0) ? 0.9f : -0.9f, 2.2f, 0, 1, millis(), true };
        crees++;
      }
    }
  } else {
    // 1 Bombardier moyen blindé
    for (int i = 0; i < MAX_ENN_43; i++) {
      if (!m43Enn[i].actif) {
        m43Enn[i] = { (float)random(20, GAME_W - 40), (float)(TOP_BAR_H - 18), 0.0f, 1.15f, 2, 4 + m43Mission, millis(), true };
        break;
      }
    }
  }
}

void initBoss43() {
  m43Boss.actif = true;
  m43Boss.x = 22.0f;
  m43Boss.y = TOP_BAR_H - 42.0f;
  m43Boss.vx = 0.45f;
  int hpBase = 14 + (m43Mission * 5);
  m43Boss.hpTourelleG = hpBase;
  m43Boss.hpTourelleC = hpBase + 6;
  m43Boss.hpTourelleD = hpBase;
  m43Boss.hpMax = m43Boss.hpTourelleG + m43Boss.hpTourelleC + m43Boss.hpTourelleD;
  m43Boss.lastTirMs = millis() + 1200;
}

void dessinerOceanEtIles43() {
  // Fond mer bleue Pacifique
  uint16_t bleuMer = 0x0256;
  uint16_t bleuVague = 0x1B9C;
  spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, bleuMer);

  // Vagues animées
  int offMer = (int)scrollMer43 % 24;
  for (int y = TOP_BAR_H + offMer; y < GAME_H; y += 24) {
    for (int x = 8; x < GAME_W - 10; x += 28) {
      int dec = ((y / 24) % 2 == 0) ? 0 : 14;
      spr.drawFastHLine(x + dec, y, 7, bleuVague);
    }
  }

  // Île tropicale 1 (plage dorée + forêt verte)
  int i1x = (int)ile1X, i1y = (int)ile1Y;
  spr.fillRoundRect(i1x, i1y, 34, 24, 10, 0xE68B); // Sable
  spr.fillRoundRect(i1x + 4, i1y + 4, 26, 16, 7, 0x1C84); // Végétation

  // Île tropicale 2
  int i2x = (int)ile2X, i2y = (int)ile2Y;
  spr.fillRoundRect(i2x, i2y, 28, 36, 11, 0xE68B);
  spr.fillRoundRect(i2x + 4, i2y + 4, 20, 28, 8, 0x2525);
}

void dessinerTraineeFumee43(int xG, int xD, int yBase, int sensY) {
  uint16_t fumeeClair = TFT_WHITE;
  uint16_t fumeeGris  = 0xCE79;
  int osc = ((millis() / 45) % 2 == 0) ? 1 : -1;

  for (int k = 1; k <= 4; k++) {
    int py = yBase + (k * 3 * sensY);
    if (py <= TOP_BAR_H + 2 || py >= GAME_H - 10) continue;

    int dx = (k % 2 == 0) ? osc : -osc;
    uint16_t col = (k <= 2) ? fumeeClair : fumeeGris;

    if (k <= 2) {
      spr.fillCircle(xG + dx, py, 1, col);
      spr.fillCircle(xD - dx, py, 1, col);
    } else {
      spr.drawPixel(xG + dx, py, col);
      spr.drawPixel(xD - dx, py, col);
    }
  }
}

void dessinerP38Joueur43(int x, int y, bool enLooping) {
  uint16_t grisAvion = 0xDEFB;
  uint16_t grisFonce = 0x7BEF;
  bool heliceOn = ((millis() / 40) % 2 == 0);

  if (enLooping) {
    unsigned long reste = finLooping43Ms - millis();
    unsigned long ecoule = (reste <= 1100) ? (1100 - reste) : 0;

    // Décalage vertical sinusoïdal adapté au 240px (monte de 18px max puis redescend)
    float prog = constrain((float)ecoule / 1100.0f, 0.0f, 1.0f);
    int offsetY = (int)(sin(prog * M_PI) * 18.0f);
    y = max(TOP_BAR_H + 12, y - offsetY);

    if (ecoule < 275) {
      // PHASE 1 : Début de cabré (nez vers le haut, légère prise d'altitude)
      dessinerTraineeFumee43(x - 1, x + 15, y + 8, 1);

      spr.fillRect(x - 1, y + 5, 17, 4, grisAvion);
      spr.drawFastHLine(x - 1, y + 5, 17, TFT_WHITE);
      spr.fillRect(x + 3, y + 1, 2, 10, grisAvion);
      spr.fillRect(x + 10, y + 1, 2, 10, grisAvion);
      spr.fillRect(x + 6, y, 3, 9, TFT_WHITE);
      spr.fillRect(x + 7, y + 2, 1, 3, TFT_CYAN);
      spr.fillRect(x + 3, y + 11, 9, 2, TFT_RED);
      if (heliceOn) {
        spr.drawFastHLine(x + 2, y, 4, TFT_YELLOW);
        spr.drawFastHLine(x + 9, y, 4, TFT_YELLOW);
      }
    } 
    else if (ecoule < 550) {
      // PHASE 2 : Montée verticale - Avion vu de face (nez vers nous, 2 dérives vers le bas)
      dessinerTraineeFumee43(x - 3, x + 17, y + 8, 1);

      // Grande aile horizontale (zoom altitude)
      spr.fillRect(x - 3, y + 5, 21, 3, TFT_WHITE);
      spr.drawFastHLine(x - 3, y + 8, 21, grisFonce);
      // 2 poutres + 2 dérives pointant vers le bas
      spr.fillRect(x + 3, y + 4, 2, 9, grisAvion);
      spr.fillRect(x + 10, y + 4, 2, 9, grisAvion);
      spr.drawFastVLine(x + 3, y + 9, 4, TFT_RED);
      spr.drawFastVLine(x + 11, y + 9, 4, TFT_RED);
      // Plan horizontal arrière entre les 2 dérives
      spr.drawFastHLine(x + 4, y + 10, 7, grisFonce);
      // Nacelle centrale et verrière de face
      spr.fillRect(x + 6, y + 3, 3, 6, TFT_WHITE);
      spr.fillRect(x + 7, y + 3, 1, 3, TFT_CYAN);
      spr.drawPixel(x + 7, y + 6, TFT_RED); // Casserole de nez
      // Disques d'hélices vus de face
      if (heliceOn) {
        spr.drawCircle(x + 3, y + 6, 2, TFT_YELLOW);
        spr.drawCircle(x + 11, y + 6, 2, TFT_YELLOW);
      }
    } 
    else if (ecoule < 825) {
      // PHASE 3 : Sommet du looping - Avion vu de dessous, nez vers le bas
      dessinerTraineeFumee43(x - 2, x + 16, y + 3, -1);

      // Empennage arrière en haut
      spr.fillRect(x + 2, y - 1, 11, 2, TFT_RED);
      // Double poutre fuselée
      spr.fillRect(x + 3, y, 2, 12, grisFonce);
      spr.fillRect(x + 10, y, 2, 12, grisFonce);
      // Grande aile vue de dessous
      spr.fillRect(x - 2, y + 4, 19, 4, grisAvion);
      spr.drawFastHLine(x - 2, y + 7, 19, grisFonce);
      // Nacelle centrale pointant vers le bas
      spr.fillRect(x + 6, y + 3, 3, 10, TFT_WHITE);
      spr.drawPixel(x + 7, y + 13, TFT_RED); // Pointe du nez en bas
      // Hélices en bas
      if (heliceOn) {
        spr.drawFastHLine(x + 1, y + 13, 5, TFT_YELLOW);
        spr.drawFastHLine(x + 9, y + 13, 5, TFT_YELLOW);
      }
    } 
    else {
      // PHASE 4 : Piqué final - Avion vu de derrière (2 dérives vers le haut)
      dessinerTraineeFumee43(x - 2, x + 16, y + 4, -1);

// 2 dérives pointant vers le haut
spr.fillRect(x + 3, y, 2, 9, grisAvion);
spr.fillRect(x + 10, y, 2, 9, grisAvion);
spr.drawFastVLine(x + 3, y, 4, TFT_RED);
spr.drawFastVLine(x + 11, y, 4, TFT_RED);
// Stabilisateur horizontal arrière au sommet
spr.drawFastHLine(x + 3, y + 2, 9, TFT_RED);
// Aile principale
spr.fillRect(x - 2, y + 5, 19, 3, grisAvion);
spr.drawFastHLine(x - 2, y + 5, 19, TFT_WHITE);
// Arrière de la nacelle centrale
spr.fillRect(x + 6, y + 4, 3, 6, grisFonce);
spr.drawPixel(x + 7, y + 6, COL_ORANGE);
}
return;
}
// Silhouette bimoteur P-38 Lightning en vol normal
spr.fillRect(x, y + 6, 15, 4, grisAvion);
spr.drawFastHLine(x, y + 6, 15, TFT_WHITE);
spr.fillRect(x + 3, y + 2, 2, 11, grisAvion);
spr.fillRect(x + 10, y + 2, 2, 11, grisAvion);
spr.fillRect(x + 6, y + 3, 3, 8, TFT_WHITE);
spr.fillRect(x + 7, y + 4, 1, 3, TFT_CYAN); // Cockpit
spr.fillRect(x + 3, y + 12, 9, 2, TFT_RED);
if ((millis() / 50) % 2 == 0) {
spr.drawFastHLine(x + 2, y + 1, 4, TFT_YELLOW);
spr.drawFastHLine(x + 9, y + 1, 4, TFT_YELLOW);
}
}
void dessinerEnnemi43(int x, int y, int type) {
if (type == 2) {
// Bombardier lourd bimoteur en gris métallisé clair avec détails contrastés
uint16_t carlingueClair = 0xCE79; // Gris argenté lumineux
uint16_t ombreAile      = 0x7BEF; // Gris moyen pour le relief
// Grande aile transversale + bord d'attaque clair
spr.fillRect(x, y + 6, 22, 5, carlingueClair);
spr.drawFastHLine(x, y + 10, 22, ombreAile);
// Fuselage central et empennage arrière
spr.fillRect(x + 9, y + 1, 4, 15, carlingueClair);
spr.fillRect(x + 6, y + 1, 10, 2, ombreAile);
spr.fillRect(x + 10, y + 11, 2, 3, TFT_CYAN); // Verrière du cockpit
// Les deux nacelles moteurs et hélices animées
spr.fillRect(x + 5, y + 4, 2, 9, ombreAile);
spr.fillRect(x + 15, y + 4, 2, 9, ombreAile);
if ((millis() / 50) % 2 == 0) {
spr.drawFastHLine(x + 4, y + 13, 4, TFT_YELLOW);
spr.drawFastHLine(x + 14, y + 13, 4, TFT_YELLOW);
}
// Les deux cocardes rouges sur les ailes
spr.fillCircle(x + 3, y + 8, 2, TFT_RED);
spr.fillCircle(x + 18, y + 8, 2, TFT_RED);
} else {
// Chasseur Zéro (Vert clair ou Rouge)
uint16_t col = (type == 1) ? TFT_RED : 0x3EE6;
spr.fillRect(x, y + 4, 13, 3, col);
spr.fillRect(x + 5, y, 3, 11, col);
spr.drawPixel(x + 2, y + 5, TFT_WHITE);
spr.drawPixel(x + 10, y + 5, TFT_WHITE);
spr.drawPixel(x + 6, y + 10, TFT_YELLOW);
}
}
void dessinerCuirasseBoss43() {
int bx = (int)m43Boss.x;
int by = (int)m43Boss.y;
uint16_t carlingueClair = 0xCE79; // Gris argenté métallisé
uint16_t carlingueFonce = 0x7BEF; // Gris moyen pour le relief
uint16_t aileSombre     = 0x5AEB; // Ombre sous les ailes et arête de dérive
// 1. Grand stabilisateur arrière (remonte jusqu'en haut sous la jauge, même couleur que les ailes)
spr.fillRoundRect(bx + 24, by - 4, 42, 6, 2, carlingueClair);
spr.drawFastHLine(bx + 25, by - 4, 40, TFT_WHITE);
spr.drawFastHLine(bx + 25, by + 2, 40, aileSombre);
// 2. Grande aile principale (envergure 90px) avec bouts d'ailes arrondis
spr.fillRoundRect(bx, by + 13, 90, 12, 5, carlingueClair);
spr.fillRoundRect(bx + 3, by + 21, 84, 5, 3, carlingueFonce);
spr.drawFastHLine(bx + 4, by + 13, 82, TFT_WHITE);
spr.drawFastHLine(bx + 5, by + 26, 80, aileSombre);
// 3. Cocardes rouges aux extrémités arrondies des ailes
spr.fillCircle(bx + 7, by + 18, 3, TFT_RED);
spr.fillCircle(bx + 82, by + 18, 3, TFT_RED);
// 4. Les 4 nacelles moteurs et leurs hélices animées
bool helicePhase = ((millis() / 45) % 2 == 0);
for (int m = 0; m < 4; m++) {
int mx = (m == 0) ? (bx + 13) : ((m == 1) ? (bx + 27) : ((m == 2) ? (bx + 60) : (bx + 74)));
spr.fillRect(mx, by + 12, 4, 15, carlingueFonce);
spr.drawFastVLine(mx + 1, by + 12, 15, TFT_WHITE);
if (helicePhase) {
spr.drawFastHLine(mx - 2, by + 27, 8, TFT_YELLOW);
} else {
spr.drawFastHLine(mx, by + 27, 4, COL_ORANGE);
}
}
// 5. Fuselage central allongé jusqu'au stabilisateur arrière et nez vitré
spr.fillRoundRect(bx + 39, by - 5, 12, 41, 4, carlingueClair);
spr.drawRoundRect(bx + 39, by - 5, 12, 41, 4, carlingueFonce);
// Dérive verticale vue d'en haut (trait vertical sombre central sur la queue)
spr.drawFastVLine(bx + 44, by - 6, 12, aileSombre);
spr.drawFastVLine(bx + 45, by - 6, 12, aileSombre);
spr.drawFastVLine(bx + 46, by - 5, 10, TFT_WHITE);
// Verrière du cockpit avant
spr.fillRoundRect(bx + 41, by + 29, 8, 6, 2, TFT_CYAN);
spr.drawFastHLine(bx + 42, by + 31, 6, TFT_WHITE);
// 6. Les 3 tourelles destructibles (Gauche, Centrale, Droite)
if (m43Boss.hpTourelleG > 0) {
spr.fillCircle(bx + 18, by + 19, 5, TFT_RED);
spr.drawCircle(bx + 18, by + 19, 5, TFT_WHITE);
spr.fillRect(bx + 17, by + 23, 3, 6, TFT_YELLOW);
} else {
spr.fillCircle(bx + 18, by + 19, 4, TFT_BLACK);
spr.drawPixel(bx + 18, by + 19, COL_ORANGE);
}
if (m43Boss.hpTourelleC > 0) {
spr.fillCircle(bx + 45, by + 19, 6, COL_ORANGE);
spr.drawCircle(bx + 45, by + 19, 6, TFT_WHITE);
spr.fillRect(bx + 43, by + 24, 5, 6, TFT_YELLOW);
} else {
spr.fillCircle(bx + 45, by + 19, 5, TFT_BLACK);
spr.drawPixel(bx + 45, by + 19, TFT_RED);
}
if (m43Boss.hpTourelleD > 0) {
spr.fillCircle(bx + 72, by + 19, 5, TFT_RED);
spr.drawCircle(bx + 72, by + 19, 5, TFT_WHITE);
spr.fillRect(bx + 71, by + 23, 3, 6, TFT_YELLOW);
} else {
spr.fillCircle(bx + 72, by + 19, 4, TFT_BLACK);
spr.drawPixel(bx + 72, by + 19, COL_ORANGE);
}
// Barre de blindage du Boss en haut de la zone de jeu
int hpActuel = max(0, m43Boss.hpTourelleG) + max(0, m43Boss.hpTourelleC) + max(0, m43Boss.hpTourelleD);
int wHp = map(hpActuel, 0, m43Boss.hpMax, 0, 90);
spr.drawRect(22, TOP_BAR_H + 3, 92, 6, TFT_WHITE);
if (wHp > 0) spr.fillRect(23, TOP_BAR_H + 4, wHp, 4, TFT_RED);
}
void reset1943() {
score = 0;
m43Mission = 1;
m43JX = 60.0f;
m43JY = 198.0f;
m43Energ = 100;
m43Arme = 0;
m43Loopings = 3;
finLooping43Ms = 0;
finInvinc43Ms = millis() + 2000;
m43Bonus.actif = false;
m43Boss.actif = false;
m43Transition = false;
loopSimulDejaFait43 = false;
for (int i = 0; i < MAX_TIRS_J43; i++) m43TirsJ[i].actif = false;
for (int i = 0; i < MAX_ENN_43; i++) m43Enn[i].actif = false;
for (int i = 0; i < MAX_TIRS_E43; i++) m43TirsE[i].actif = false;
for (int i = 0; i < MAX_EXP_43; i++) m43Exp[i].vie = 0;
debutMission43Ms = millis();
nextVague43Ms = millis() + 900;
gameOver = false;
recordBattu = false;
chargerTop10("1943", top1943);
}
void boucle1943() {
if (gameOver) { gererEcranGameOver("1943", top1943, reset1943); return; }
if (verifierQuitterEnPartie()) return;
unsigned long maintenant = millis();
// HUD supérieur : Score + Jauge d'énergie du P-38
spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
// Défilement océan et îles
float vitFond = m43Boss.actif ? 0.45f : 1.1f;
scrollMer43 += vitFond;
ile1Y += vitFond * 0.75f;
if (ile1Y > GAME_H + 10) { ile1Y = TOP_BAR_H - 30; ile1X = random(6, 50); }
ile2Y += vitFond * 0.75f;
if (ile2Y > GAME_H + 10) { ile2Y = TOP_BAR_H - 40; ile2X = random(65, GAME_W - 35); }
dessinerOceanEtIles43();
// Jauge d'énergie (blindage/carburant) et icônes de Looping en bas de l'écran
int wEn = map(m43Energ, 0, 100, 0, 54);
spr.fillRect(2, GAME_H - 9, 58, 7, COL_DARKBG);
spr.drawRect(2, GAME_H - 9, 58, 7, COL_GREY);
if (wEn > 0) spr.fillRect(3, GAME_H - 8, wEn, 5, m43Energ < 30 ? TFT_RED : TFT_GREEN);
for (int l = 0; l < m43Loopings; l++) {
spr.fillCircle(GAME_W - 10 - (l * 10), GAME_H - 6, 3, TFT_CYAN);
}
// Transition de fin de mission
if (m43Transition) {
spr.fillRoundRect(14, 96, 107, 42, 5, COL_DARKBG);
spr.drawRoundRect(14, 96, 107, 42, 5, TFT_YELLOW);
spr.setTextSize(1);
spr.setTextColor(TFT_CYAN);
spr.setCursor(26, 104);
spr.print("MISSION "); spr.print(m43Mission - 1); spr.print(" OK!");
spr.setTextColor(TFT_YELLOW);
spr.setCursor(24, 120);
spr.print("VERS MISSION "); spr.print(m43Mission);
if (maintenant > finTrans43Ms) {
m43Transition = false;
debutMission43Ms = maintenant;
nextVague43Ms = maintenant + 800;
}
return;
}
bool g = (digitalRead(BTN_G) == LOW);
bool d = (digitalRead(BTN_D) == LOW);
bool enLooping = (maintenant < finLooping43Ms);
bool invincible = enLooping || (maintenant < finInvinc43Ms);
// Déclenchement du Looping d'esquive avec [G + D] simultanés
if (g && d) {
if (!loopSimulDejaFait43 && !enLooping && m43Loopings > 0) {
m43Loopings--;
finLooping43Ms = maintenant + 1100;
loopSimulDejaFait43 = true;
jouerMelodieVictoire();
}
} else {
loopSimulDejaFait43 = false;
if (g && m43JX > 4) m43JX -= 2.6f;
if (d && m43JX < GAME_W - 19) m43JX += 2.6f;
}
// Tir automatique du P-38 (hors looping)
unsigned long cadenceTir = (m43Arme == 3) ? 210 : 250;
if (!enLooping && maintenant - lastTir43Ms > cadenceTir) {
tirerJoueur43();
lastTir43Ms = maintenant;
}
// Apparition du Boss après 24 secondes de mission
if (!m43Boss.actif && (maintenant - debutMission43Ms > 24000)) {
initBoss43();
}
// Apparition des vagues d'avions ennemis
if (!m43Boss.actif && maintenant > nextVague43Ms) {
lancerVague43();
unsigned long delaiVague = 2200 - (m43Mission * 150);
if (delaiVague < 1100) delaiVague = 1100;
nextVague43Ms = maintenant + delaiVague;
}
// --- GESTION DU BOSS CUIRASSÉ ---
if (m43Boss.actif) {
if (m43Boss.y < TOP_BAR_H + 14) {
m43Boss.y += 0.4f;
} else {
m43Boss.x += m43Boss.vx;
if (m43Boss.x < 4 || m43Boss.x > GAME_W - 94) m43Boss.vx = -m43Boss.vx;
}
dessinerCuirasseBoss43();
// Tirs des tourelles actives du Boss
if (maintenant > m43Boss.lastTirMs) {
if (m43Boss.hpTourelleG > 0) tirerEnnemi43(m43Boss.x + 18, m43Boss.y + 30, 2.3f);
if (m43Boss.hpTourelleC > 0) tirerEnnemi43(m43Boss.x + 45, m43Boss.y + 33, 2.5f);
if (m43Boss.hpTourelleD > 0) tirerEnnemi43(m43Boss.x + 72, m43Boss.y + 30, 2.3f);
m43Boss.lastTirMs = maintenant + 1400;
}
// Destruction complète du Boss -> Fin de mission !
if (m43Boss.hpTourelleG <= 0 && m43Boss.hpTourelleC <= 0 && m43Boss.hpTourelleD <= 0) {
m43Boss.actif = false;
score += 1000 * m43Mission;
m43Energ = min(100, m43Energ + 30);
m43Mission++;
m43Transition = true;
finTrans43Ms = maintenant + 1500;
for (int t = 0; t < MAX_TIRS_E43; t++) m43TirsE[t].actif = false;
jouerMelodieVictoire();
return;
}
}
// --- TIRS DU JOUEUR ---
for (int i = 0; i < MAX_TIRS_J43; i++) {
if (!m43TirsJ[i].actif) continue;
m43TirsJ[i].x += m43TirsJ[i].vx;
m43TirsJ[i].y += m43TirsJ[i].vy;
int tx = (int)m43TirsJ[i].x;
int ty = (int)m43TirsJ[i].y;
if (m43TirsJ[i].type == 2) {
spr.fillRect(tx, ty, 3, 9, TFT_CYAN);
} else {
spr.fillRect(tx, ty, 2, 6, TFT_YELLOW);
}
if (ty < TOP_BAR_H || tx < 0 || tx > GAME_W) {
m43TirsJ[i].actif = false;
continue;
}
// Impact sur les tourelles du Boss
if (m43Boss.actif && ty <= m43Boss.y + 36 && ty >= m43Boss.y + 4) {
int degats = (m43TirsJ[i].type == 2) ? 2 : 1;
if (m43Boss.hpTourelleG > 0 && abs(tx - (m43Boss.x + 18)) < 12) {
m43Boss.hpTourelleG -= degats;
m43TirsJ[i].actif = false;
ajouterExp43(tx, ty);
jouerSon(450, 40, 20);
} else if (m43Boss.hpTourelleC > 0 && abs(tx - (m43Boss.x + 45)) < 14) {
m43Boss.hpTourelleC -= degats;
m43TirsJ[i].actif = false;
ajouterExp43(tx, ty);
jouerSon(450, 40, 20);
} else if (m43Boss.hpTourelleD > 0 && abs(tx - (m43Boss.x + 72)) < 12) {
m43Boss.hpTourelleD -= degats;
m43TirsJ[i].actif = false;
ajouterExp43(tx, ty);
jouerSon(450, 40, 20);
}
}
}
// --- AVIONS ENNEMIS ---
for (int i = 0; i < MAX_ENN_43; i++) {
if (!m43Enn[i].actif) continue;
if (m43Enn[i].type == 0) {
m43Enn[i].x += sin((maintenant - m43Enn[i].t0) / 280.0f) * 1.4f;
}
m43Enn[i].y += m43Enn[i].vy;
int ex = (int)m43Enn[i].x;
int ey = (int)m43Enn[i].y;
int ew = (m43Enn[i].type == 2) ? 22 : 13;
int eh = (m43Enn[i].type == 2) ? 16 : 11;
if (ey > GAME_H) {
m43Enn[i].actif = false;
continue;
}
if (ey > TOP_BAR_H) {
dessinerEnnemi43(ex, ey, m43Enn[i].type);
// Tir ennemi occasionnel
if (random(0, 100) < 2 && ey < GAME_H - 55) {
tirerEnnemi43(ex + ew / 2, ey + eh, 2.6f);
}
// Collision avec les tirs du joueur
for (int t = 0; t < MAX_TIRS_J43; t++) {
if (!m43TirsJ[t].actif) continue;
if (m43TirsJ[t].x >= ex - 2 && m43TirsJ[t].x <= ex + ew &&
m43TirsJ[t].y >= ey && m43TirsJ[t].y <= ey + eh) {
m43TirsJ[t].actif = false;
m43Enn[i].hp -= (m43TirsJ[t].type == 2) ? 2 : 1;
if (m43Enn[i].hp <= 0) {
m43Enn[i].actif = false;
ajouterExp43(ex + ew / 2, ey + eh / 2);
jouerSon(320, 65, 45);
score += (m43Enn[i].type == 2) ? 150 : 50;
// Un chasseur rouge détruit libère une capsule POW
if (m43Enn[i].type == 1 && !m43Bonus.actif) {
m43Bonus.x = ex;
m43Bonus.y = ey;
m43Bonus.type = random(0, 3);
m43Bonus.actif = true;
}
}
break;
}
}
// Collision directe avion contre avion
if (m43Enn[i].actif && !invincible &&
ex + ew >= m43JX + 2 && ex <= m43JX + 13 &&
ey + eh >= m43JY + 2 && ey <= m43JY + 12) {
m43Enn[i].actif = false;
ajouterExp43(ex + ew / 2, ey + eh / 2);
m43Energ -= 25;
finInvinc43Ms = maintenant + 1200;
jouerSon(180, 95, 120);
}
}
}
// --- CAPSULES BONUS POW ---
if (m43Bonus.actif) {
m43Bonus.y += 1.2f;
int bx = (int)m43Bonus.x;
int by = (int)m43Bonus.y;
uint16_t colPow = ((maintenant / 120) % 2 == 0) ? TFT_YELLOW : COL_ORANGE;
spr.fillRoundRect(bx, by, 16, 10, 2, colPow);
spr.setTextSize(1);
spr.setTextColor(TFT_BLACK);
spr.setCursor(bx + 2, by + 1);
spr.print("POW");
if (by > GAME_H) {
m43Bonus.actif = false;
} else if (bx + 16 >= m43JX && bx <= m43JX + 15 && by + 10 >= m43JY && by <= m43JY + 14) {
m43Bonus.actif = false;
score += 200;
jouerMelodieVictoire();
if (m43Bonus.type == 0 && m43Arme < 3) m43Arme++;
else if (m43Bonus.type == 1) m43Energ = min(100, m43Energ + 35);
else if (m43Loopings < 5) m43Loopings++;
}
}
// --- TIRS ENNEMIS ---
for (int i = 0; i < MAX_TIRS_E43; i++) {
if (!m43TirsE[i].actif) continue;
m43TirsE[i].x += m43TirsE[i].vx;
m43TirsE[i].y += m43TirsE[i].vy;
int tx = (int)m43TirsE[i].x;
int ty = (int)m43TirsE[i].y;
spr.fillCircle(tx, ty, 2, TFT_RED);
spr.drawPixel(tx, ty, TFT_YELLOW);
if (ty < TOP_BAR_H || ty > GAME_H || tx < 0 || tx > GAME_W) {
m43TirsE[i].actif = false;
} else if (!invincible && tx >= m43JX + 3 && tx <= m43JX + 12 && ty >= m43JY + 3 && ty <= m43JY + 11) {
m43TirsE[i].actif = false;
m43Energ -= 18;
if (m43Arme > 0) m43Arme--;
finInvinc43Ms = maintenant + 1000;
ajouterExp43(m43JX + 7, m43JY + 7);
jouerSon(200, 90, 90);
}
}
// --- EXPLOSIONS ---
for (int i = 0; i < MAX_EXP_43; i++) {
if (m43Exp[i].vie > 0) {
int r = (11 - m43Exp[i].vie);
spr.drawCircle((int)m43Exp[i].x, (int)m43Exp[i].y, r, COL_ORANGE);
spr.fillCircle((int)m43Exp[i].x, (int)m43Exp[i].y, r / 2, TFT_YELLOW);
m43Exp[i].vie--;
}
}
// Affichage du P-38 Lightning (clignotant si invincible hors looping)
if (!invincible || enLooping || ((maintenant / 70) % 2 == 0)) {
dessinerP38Joueur43((int)m43JX, (int)m43JY, enLooping);
}
// Vérification de fin d'énergie -> Game Over
if (m43Energ <= 0) {
m43Energ = 0;
gameOver = true;
tempsGameOverMs = millis();
jouerSonGameOver();
}
}
#endif