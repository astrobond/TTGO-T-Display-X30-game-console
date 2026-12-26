#ifndef TETRIS_COL_H
#define TETRIS_COL_H

#define TET_W 10
#define TET_H 16
#define TET_BLOC 13
#define TET_OX 2
#define TET_OY 28

uint8_t tetGrille[TET_H][TET_W];
const int NB_COLS_TET = 8;
const uint16_t TET_COULEURS[NB_COLS_TET] = {
  TFT_BLACK, TFT_CYAN, TFT_YELLOW, COL_PURPLE, TFT_GREEN, TFT_RED, TFT_BLUE, COL_ORANGE
};

const int NB_PIECES_TET = 7;
const int TAILLE_MAT_TET = 4;
const uint8_t TET_FORMES[NB_PIECES_TET][TAILLE_MAT_TET][TAILLE_MAT_TET] = {
  {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}}, // I
  {{0,0,0,0},{0,2,2,0},{0,2,2,0},{0,0,0,0}}, // O
  {{0,0,0,0},{0,3,0,0},{3,3,3,0},{0,0,0,0}}, // T
  {{0,0,0,0},{0,4,4,0},{4,4,0,0},{0,0,0,0}}, // S
  {{0,0,0,0},{5,5,0,0},{0,5,5,0},{0,0,0,0}}, // Z
  {{0,0,0,0},{6,0,0,0},{6,6,6,0},{0,0,0,0}}, // J
  {{0,0,0,0},{0,0,7,0},{7,7,7,0},{0,0,0,0}}  // L
};

uint8_t pieceActuelle[TAILLE_MAT_TET][TAILLE_MAT_TET];
uint8_t pieceSuivante[TAILLE_MAT_TET][TAILLE_MAT_TET];
int pieceX = 3, pieceY = 0;
unsigned long lastChuteTet = 0;
unsigned long vitChuteTet = 500;
EntreeScore topTetris[MAX_TOP_SCORES];

bool attenteDoubleTet = false;
unsigned long tPremierAppuiTet = 0;
bool boutonDejaTraiteTet = false;

// Variables pour le Lock Delay (glissement au sol)
bool tetAuSol = false;
unsigned long debutLockTetMs = 0;
int nbGlissementsSol = 0;
const unsigned long DELAI_LOCK_TET = 280;

bool tetCollision(int nx, int ny, uint8_t mat[TAILLE_MAT_TET][TAILLE_MAT_TET]) {
  for (int r = 0; r < TAILLE_MAT_TET; r++) {
    for (int c = 0; c < TAILLE_MAT_TET; c++) {
      if (mat[r][c] != 0) {
        int gx = nx + c;
        int gy = ny + r;
        if (gx < 0 || gx >= TET_W || gy >= TET_H) return true;
        if (gy >= 0 && tetGrille[gy][gx] != 0) return true;
      }
    }
  }
  return false;
}

void genererPieceSuivanteTet() {
  int idx = random(0, NB_PIECES_TET);
  for (int r = 0; r < TAILLE_MAT_TET; r++)
    for (int c = 0; c < TAILLE_MAT_TET; c++)
      pieceSuivante[r][c] = TET_FORMES[idx][r][c];
}

void nouvellePieceTet() {
  memcpy(pieceActuelle, pieceSuivante, sizeof(pieceSuivante));
  genererPieceSuivanteTet();

  pieceX = 3;
  pieceY = 0;
  tetAuSol = false;
  nbGlissementsSol = 0;
  if (tetCollision(pieceX, pieceY, pieceActuelle)) {
    gameOver = true;
    tempsGameOverMs = millis();
    jouerSonGameOver();
  }
}

void tournerPieceTet() {
  uint8_t temp[TAILLE_MAT_TET][TAILLE_MAT_TET];
  for (int r = 0; r < TAILLE_MAT_TET; r++)
    for (int c = 0; c < TAILLE_MAT_TET; c++)
      temp[c][3 - r] = pieceActuelle[r][c];

  bool aTourne = false;
  if (!tetCollision(pieceX, pieceY, temp)) {
    memcpy(pieceActuelle, temp, sizeof(temp));
    aTourne = true;
  } else if (!tetCollision(pieceX - 1, pieceY, temp)) {
    pieceX--;
    memcpy(pieceActuelle, temp, sizeof(temp));
    aTourne = true;
  } else if (!tetCollision(pieceX + 1, pieceY, temp)) {
    pieceX++;
    memcpy(pieceActuelle, temp, sizeof(temp));
    aTourne = true;
  }

  if (aTourne) {
    jouerSon(720, 35, 20);
    // Réinitialise le délai de verrouillage si on pivote au sol (max 2 fois)
    if (tetAuSol && nbGlissementsSol < 2) {
      debutLockTetMs = millis();
      nbGlissementsSol++;
    }
  }
}

void dessinerBlocTetris(int colGrille, int rowGrille, uint8_t idCouleur) {
  int px = TET_OX + colGrille * TET_BLOC;
  int py = TET_OY + rowGrille * TET_BLOC;
  uint16_t couleur = TET_COULEURS[idCouleur];

  spr.fillRect(px, py, TET_BLOC - 1, TET_BLOC - 1, couleur);
  spr.drawFastHLine(px, py, TET_BLOC - 2, TFT_WHITE);
  spr.drawFastVLine(px, py, TET_BLOC - 2, TFT_WHITE);
}

void dessinerPieceSuivanteTet() {
  const int MINI_BLOC = 4;
  // Calcul de la boîte englobante pour centrer parfaitement la pièce
  int minC = 4, maxC = -1, minR = 4, maxR = -1;
  uint8_t idCouleur = 0;

  for (int r = 0; r < TAILLE_MAT_TET; r++) {
    for (int c = 0; c < TAILLE_MAT_TET; c++) {
      if (pieceSuivante[r][c] != 0) {
        if (c < minC) minC = c;
        if (c > maxC) maxC = c;
        if (r < minR) minR = r;
        if (r > maxR) maxR = r;
        idCouleur = pieceSuivante[r][c];
      }
    }
  }

  if (idCouleur == 0) return;

  int largPx = (maxC - minC + 1) * MINI_BLOC;
  int hautPx = (maxR - minR + 1) * MINI_BLOC;
  int startX = (GAME_W - largPx) / 2 + 8; // Légèrement décalé à droite pour laisser place au score
  int startY = (TOP_BAR_H - hautPx) / 2;

  uint16_t couleur = TET_COULEURS[idCouleur];
  for (int r = minR; r <= maxR; r++) {
    for (int c = minC; c <= maxC; c++) {
      if (pieceSuivante[r][c] != 0) {
        int px = startX + (c - minC) * MINI_BLOC;
        int py = startY + (r - minR) * MINI_BLOC;
        spr.fillRect(px, py, MINI_BLOC - 1, MINI_BLOC - 1, couleur);
      }
    }
  }
}

void resetTetris() {
  memset(tetGrille, 0, sizeof(tetGrille));
  score = 0;
  gameOver = false;
  recordBattu = false;
  vitChuteTet = 500;
  attenteDoubleTet = false;
  boutonDejaTraiteTet = false;
  tetAuSol = false;
  nbGlissementsSol = 0;

  chargerTop10("tet", topTetris);
  genererPieceSuivanteTet();
  nouvellePieceTet();
  lastChuteTet = millis();
}

void boucleTetris() {
  if (gameOver) { gererEcranGameOver("tet", topTetris, resetTetris); return; }
  if (verifierQuitterEnPartie()) return;

  unsigned long maintenant = millis();

  spr.setCursor(4, 7); spr.setTextColor(TFT_WHITE); spr.print("S:"); spr.print(score);
  dessinerPieceSuivanteTet();

  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);

  if (!g && !d) {
    attenteDoubleTet = false;
    boutonDejaTraiteTet = false;
  } else if (!boutonDejaTraiteTet) {
    if (g && d) {
      tournerPieceTet();
      boutonDejaTraiteTet = true;
      attenteDoubleTet = false;
    } else if (!attenteDoubleTet) {
      attenteDoubleTet = true;
      tPremierAppuiTet = maintenant;
    } else if (maintenant - tPremierAppuiTet > 55) {
      bool aBouge = false;
      if (g && !tetCollision(pieceX - 1, pieceY, pieceActuelle)) {
        pieceX--;
        jouerSon(500, 25, 12);
        aBouge = true;
      }
      if (d && !tetCollision(pieceX + 1, pieceY, pieceActuelle)) {
        pieceX++;
        jouerSon(540, 25, 12);
        aBouge = true;
      }
      // Si la pièce glisse latéralement au sol, on lui redonne un court sursis
      if (aBouge && tetAuSol && nbGlissementsSol < 2) {
        debutLockTetMs = maintenant;
        nbGlissementsSol++;
      }
      boutonDejaTraiteTet = true;
      attenteDoubleTet = false;
    }
  }

  // Vérifie en temps réel si la pièce touche le sol/un bloc ou si elle a été glissée au-dessus d'un vide !
  bool toucheDessous = tetCollision(pieceX, pieceY + 1, pieceActuelle);
  if (!toucheDessous) {
    // La pièce a glissé dans un espace libre : on annule le verrouillage et elle continue de descendre !
    tetAuSol = false;
    if (maintenant - lastChuteTet > vitChuteTet) {
      pieceY++;
      lastChuteTet = maintenant;
    }
  } else {
    // La pièce est en contact avec le sol : déclenche le chronomètre de grâce (Lock Delay)
    if (!tetAuSol) {
      tetAuSol = true;
      debutLockTetMs = maintenant;
    } else if (maintenant - debutLockTetMs >= DELAI_LOCK_TET) {
      // Verrouillage définitif de la pièce
      for (int r = 0; r < TAILLE_MAT_TET; r++) {
        for (int c = 0; c < TAILLE_MAT_TET; c++) {
          if (pieceActuelle[r][c] != 0 && pieceY + r >= 0) {
            tetGrille[pieceY + r][pieceX + c] = pieceActuelle[r][c];
          }
        }
      }
      score += 10; // +10 pts par pièce posée
      int lignes = 0;
      for (int r = TET_H - 1; r >= 0; r--) {
        bool pleine = true;
        for (int c = 0; c < TET_W; c++) if (tetGrille[r][c] == 0) pleine = false;
        if (pleine) {
          lignes++;
          for (int k = r; k > 0; k--)
            for (int c = 0; c < TET_W; c++) tetGrille[k][c] = tetGrille[k - 1][c];
          for (int c = 0; c < TET_W; c++) tetGrille[0][c] = 0;
          r++;
        }
      }
      if (lignes > 0) {
        const int BONUS_LIGNES[] = {0, 100, 300, 500, 800};
        score += BONUS_LIGNES[min(lignes, 4)];
        jouerMelodieVictoire();
        if (vitChuteTet > 140) vitChuteTet -= 15;
      } else {
        jouerSon(300, 35, 20);
      }
      nouvellePieceTet();
      lastChuteTet = maintenant;
    }
  }

  spr.drawRect(TET_OX - 1, TET_OY - 1, TET_W * TET_BLOC + 2, TET_H * TET_BLOC + 2, COL_GREY);

  for (int r = 0; r < TET_H; r++) {
    for (int c = 0; c < TET_W; c++) {
      if (tetGrille[r][c] != 0) {
        dessinerBlocTetris(c, r, tetGrille[r][c]);
      }
    }
  }

  for (int r = 0; r < TAILLE_MAT_TET; r++) {
    for (int c = 0; c < TAILLE_MAT_TET; c++) {
      if (pieceActuelle[r][c] != 0 && pieceY + r >= 0) {
        dessinerBlocTetris(pieceX + c, pieceY + r, pieceActuelle[r][c]);
      }
    }
  }
}
#endif
