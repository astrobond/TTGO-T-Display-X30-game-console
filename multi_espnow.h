#pragma once
#include <esp_wifi.h>

// ============================================================================
// MODULE MULTIJOUEUR WI-FI ESP-NOW (ASTROBOND V 3.60 - SALON 10 CONSOLES)
// Compatible croisé 100% : TTGO Classique <-> T-Display-S3 <-> Freenove S3
// ============================================================================

enum TypePaquetMulti : uint8_t {
  PKT_BALISE_NOM     = 1,
  PKT_INVITATION     = 2,
  PKT_ACCEPTER       = 3,
  PKT_OCCUPE         = 4,
  PKT_CHOIX_JEU      = 5,
  PKT_LANCER_JEU     = 6,
  PKT_INPUT_CLIENT   = 7,
  PKT_ETAT_PONG      = 8,
  PKT_ETAT_ARKANOID  = 9,
  PKT_ETAT_SNAKE     = 10,
  PKT_REJOUER        = 11,
  PKT_QUITTER        = 12,
  PKT_ETAT_TETRIS    = 13,
  PKT_ETAT_SPRINT    = 14
};

struct __attribute__((packed)) PaquetMulti {
  uint8_t type;
  uint8_t jeuId;
  uint8_t btnG;
  uint8_t btnD;
  char nomExpediteur[11];
  float balleX;
  float balleY;
  float raquetteHoteX;
  float raquetteClientX;
  float angle0;
  float angle1;
  uint8_t scoreHote;
  uint8_t scoreClient;
  uint8_t finPartie;
  uint8_t sonEvent;
  uint32_t masqueBriques;
};

#define MAX_CONSOLES_SALON 10
struct ConsoleDetectee {
  uint8_t mac[6];
  char nom[11];
  unsigned long vuMs;
  bool actif;
};
ConsoleDetectee salonConsoles[MAX_CONSOLES_SALON];
int indexConsoleChoisie = 0;

uint8_t macBroadcast[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
uint8_t macAdversaire[6] = {0};
char nomAdversaire[11] = "JOUEUR 2";
bool multiConnecte = false;
bool estHote = false;

PaquetMulti dernierPaquetRecu;
volatile bool nouveauPaquetDisponible = false;
unsigned long dernierPingMultiMs = 0;
unsigned long dernierEnvoiJeuMs = 0;
unsigned long derniereReceptionMultiMs = 0;
uint32_t tvGrainePieces = 12345;

// --- SÉCURITÉ ÉCRAN DE FIN DE PARTIE MULTI ---
unsigned long debutFinMultiMs = 0;
bool verrouFinMulti = true;

inline void initVerrouFinMulti() {
  debutFinMultiMs = millis();
  verrouFinMulti = true;
}

inline bool verifierActionFinMulti(bool gLocal, bool dLocal) {
  if (verrouFinMulti) {
    if (!gLocal && !dLocal && (millis() - debutFinMultiMs > 600)) {
      verrouFinMulti = false;
    }
    return false;
  }
  return true;
}

// --- VARIABLES PONG & ARKANOID ---
const float RAQ_MULTI_W     = 30.0f;
const float RAQ_MULTI_W_MIN = 16.0f;
const float RAQ_MULTI_H     = 5.0f;
const float RAQ_Y_BAS       = 229.0f;
const float RAQ_Y_HAUT      = 30.0f;
const float VIT_RAQ_MULTI   = 3.3f;

float mRaqLargeur = RAQ_MULTI_W;
float mRaqHoteX = (GAME_W - RAQ_MULTI_W) / 2.0f;
float mRaqClientX = (GAME_W - RAQ_MULTI_W) / 2.0f;
float mBalleX = GAME_W / 2.0f;
float mBalleY = 130.0f;
float mBalleVX = 1.7f;
float mBalleVY = 2.2f;
uint8_t mScoreHote = 0;
uint8_t mScoreClient = 0;
uint8_t mFinPartie = 0;
uint32_t mMasqueBriques = 0x00FFFFFF;
unsigned long mPauseServiceMs = 0;

// --- VARIABLES SNAKE TRON ---
#define TRON_COLS 26
#define TRON_ROWS 42
#define TRON_CELL 5
#define TRON_OX   2
#define TRON_OY   26

uint8_t tronGrille[TRON_ROWS][TRON_COLS];
int tronHX, tronHY, tronHDir;
int tronCX, tronCY, tronCDir;
uint32_t tronMancheId = 1;
unsigned long dernierPasTronMs = 0;
unsigned long finPauseMancheTronMs = 0;
int tronResultatManche = 0;
bool tronHoteVirageG = false, tronHoteVirageD = false;
bool tronClientVirageG = false, tronClientVirageD = false;
bool tronClientBtnGPrec = false, tronClientBtnDPrec = false;

// Tronque proprement le prénom à 10 caractères + '\0' pour le réseau
inline void copierNomCourt10(char *dest, const String &src) {
  String s = src;
  s.trim();
  if (s.length() == 0) s = "Astrobond";
  if (s.length() > 10) s = s.substring(0, 10);
  memset(dest, 0, 11);
  memcpy(dest, s.c_str(), s.length());
}

// Normalisation de la position X des raquettes pour compatibilité croisée avec S3
inline float normWVersNet360(float xLocal, float wLocal) {
  float denom = (float)GAME_W - wLocal;
  if (denom <= 0.1f) return 0.0f;
  return (xLocal / denom) * (135.0f - wLocal);
}
inline float netVersLocalRaqX360(float xNet, float wNet) {
  float denom = 135.0f - wNet;
  if (denom <= 0.1f) return 0.0f;
  return (xNet / denom) * ((float)GAME_W - wNet);
}

void enregistrerOuMajConsoleSalon(const uint8_t *mac, const char *nom) {
  int slotLibre = -1;
  for (int i = 0; i < MAX_CONSOLES_SALON; i++) {
    if (salonConsoles[i].actif && memcmp(salonConsoles[i].mac, mac, 6) == 0) {
      strncpy(salonConsoles[i].nom, nom, 10);
      salonConsoles[i].nom[10] = '\0';
      salonConsoles[i].vuMs = millis();
      return;
    }
    if (!salonConsoles[i].actif && slotLibre == -1) slotLibre = i;
  }
  if (slotLibre != -1) {
    memcpy(salonConsoles[slotLibre].mac, mac, 6);
    strncpy(salonConsoles[slotLibre].nom, nom, 10);
    salonConsoles[slotLibre].nom[10] = '\0';
    salonConsoles[slotLibre].vuMs = millis();
    salonConsoles[slotLibre].actif = true;
  }
}

void retirerConsoleSalon(const uint8_t *mac) {
  for (int i = 0; i < MAX_CONSOLES_SALON; i++) {
    if (salonConsoles[i].actif && memcmp(salonConsoles[i].mac, mac, 6) == 0) {
      salonConsoles[i].actif = false;
      break;
    }
  }
}

void ajouterPeerEspNow(const uint8_t *mac) {
  if (esp_now_is_peer_exist(mac)) return;
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, mac, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
}

void onDataRecvMulti(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len != sizeof(PaquetMulti)) return;
  PaquetMulti pkt;
  memcpy(&pkt, data, sizeof(PaquetMulti));
  pkt.nomExpediteur[10] = '\0';

  if (!multiConnecte) {
    if (pkt.type == PKT_BALISE_NOM) {
      enregistrerOuMajConsoleSalon(info->src_addr, pkt.nomExpediteur);
      return;
    }
    if (pkt.type == PKT_OCCUPE) {
      retirerConsoleSalon(info->src_addr);
      return;
    }
    if (pkt.type == PKT_INVITATION) {
      memcpy(macAdversaire, info->src_addr, 6);
      strncpy(nomAdversaire, pkt.nomExpediteur, 10);
      nomAdversaire[10] = '\0';
      ajouterPeerEspNow(macAdversaire);
      multiConnecte = true;
      estHote = false;
      derniereReceptionMultiMs = millis();

      PaquetMulti rep = {};
      rep.type = PKT_ACCEPTER;
      copierNomCourt10(rep.nomExpediteur, nomConsole);
      esp_now_send(macAdversaire, (uint8_t*)&rep, sizeof(rep));

      PaquetMulti occ = {};
      occ.type = PKT_OCCUPE;
      esp_now_send(macBroadcast, (uint8_t*)&occ, sizeof(occ));
      return;
    }
    if (pkt.type == PKT_ACCEPTER && memcmp(info->src_addr, macAdversaire, 6) == 0) {
      strncpy(nomAdversaire, pkt.nomExpediteur, 10);
      nomAdversaire[10] = '\0';
      multiConnecte = true;
      estHote = true;
      derniereReceptionMultiMs = millis();

      PaquetMulti occ = {};
      occ.type = PKT_OCCUPE;
      esp_now_send(macBroadcast, (uint8_t*)&occ, sizeof(occ));
      return;
    }
  } else {
    if (memcmp(info->src_addr, macAdversaire, 6) != 0) return;
    derniereReceptionMultiMs = millis();
  }

  memcpy(&dernierPaquetRecu, &pkt, sizeof(PaquetMulti));
  nouveauPaquetDisponible = true;
}

void demarrerEspNow() {
  multiConnecte = false;
  estHote = false;
  nouveauPaquetDisponible = false;
  indexConsoleChoisie = 0;
  for (int i = 0; i < MAX_CONSOLES_SALON; i++) salonConsoles[i].actif = false;
  dernierPingMultiMs = millis() + random(40, 220);
  derniereReceptionMultiMs = millis();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  esp_wifi_set_ps(WIFI_PS_MIN_MODEM);

  if (esp_now_init() != ESP_OK) return;
  esp_now_register_recv_cb(onDataRecvMulti);
  ajouterPeerEspNow(macBroadcast);
}

void arreterEspNow() {
  esp_now_deinit();
  WiFi.mode(WIFI_OFF);
  multiConnecte = false;
  estHote = false;
  nouveauPaquetDisponible = false;
}

bool verifierDeconnexionAdversaire() {
  if (multiConnecte && (millis() - derniereReceptionMultiMs > 2500)) {
    ledcWriteTone(BUZZER_PIN, 0);
    spr.fillRoundRect(8, 92, GAME_W - 16, 56, 6, COL_DARKBG);
    spr.drawRoundRect(8, 92, GAME_W - 16, 56, 6, TFT_RED);
    spr.setTextSize(1);
    spr.setTextColor(TFT_RED);
    spr.setCursor(16, 108);
    spr.print("ADVERSAIRE");
    spr.setCursor(16, 124);
    spr.print("DECONNECTE !");
    spr.pushSprite(0, 0);
    jouerSonGameOver();
    delay(1500);
    arreterEspNow();
    besoinRelacherGMenu = true;
    etatCourant = MENU_CATEGORIE;
    return true;
  }
  return false;
}

void envoyerPaquetMulti(PaquetMulti &pkt) {
  if (!multiConnecte) return;
  esp_now_send(macAdversaire, (uint8_t*)&pkt, sizeof(pkt));
}

void envoyerPaquetQuitter() {
  if (!multiConnecte) return;
  PaquetMulti pkt = {};
  pkt.type = PKT_QUITTER;
  esp_now_send(macAdversaire, (uint8_t*)&pkt, sizeof(pkt));
  delay(20);
}

void jouerSonEventMulti(uint8_t ev) {
  if (ev == 1) jouerSon(780, 60, 25);
  else if (ev == 2) jouerSon(520, 50, 20);
  else if (ev == 3) jouerSon(920, 70, 35);
  else if (ev == 4) jouerSon(260, 95, 160);
}

void lancerJeuMultiParId(int id) {
  if (id == 0) lancerJeuSelectionne(JEU_PONG_MULTI);
  else if (id == 1) lancerJeuSelectionne(JEU_ARKANOID_MULTI);
  else if (id == 2) lancerJeuSelectionne(JEU_SNAKE_MULTI);
  else if (id == 3) lancerJeuSelectionne(JEU_TETRIS_MULTI);
  else lancerJeuSelectionne(JEU_SPRINT_MULTI);
}

// ============================================================================
// ÉCRAN LOBBY SALON (5 JEUX)
// ============================================================================
void gererLobbyMulti(bool curG, bool curD) {
  static bool gPrec = HIGH, dPrec = HIGH;
  static unsigned long debutAppuiGMs = 0;
  unsigned long now = millis();

  if (multiConnecte) {
    if (nouveauPaquetDisponible && dernierPaquetRecu.type == PKT_QUITTER) {
      nouveauPaquetDisponible = false;
      jouerSonGameOver();
      arreterEspNow();
      etatCourant = MENU_CATEGORIE;
      return;
    }
    if (verifierDeconnexionAdversaire()) return;

    if (now - dernierPingMultiMs > 400) {
      dernierPingMultiMs = now;
      PaquetMulti hb = {};
      hb.type = PKT_CHOIX_JEU;
hb.jeuId = indexJeuMulti;
envoyerPaquetMulti(hb);
}
}
if (!multiConnecte) {
int nbActives = 0;
for (int i = 0; i < MAX_CONSOLES_SALON; i++) {
if (salonConsoles[i].actif) {
if (now - salonConsoles[i].vuMs > 1200) salonConsoles[i].actif = false;
else nbActives++;
}
}
if (nbActives > 0 && indexConsoleChoisie >= nbActives) indexConsoleChoisie = 0;
if (now - dernierPingMultiMs > 350) {
dernierPingMultiMs = now;
PaquetMulti balise = {};
balise.type = PKT_BALISE_NOM;
copierNomCourt10(balise.nomExpediteur, nomConsole);
esp_now_send(macBroadcast, (uint8_t*)&balise, sizeof(balise));
}
spr.setTextSize(2);
spr.setTextColor(COL_ORANGE);
spr.setCursor(16, 26);
spr.print("MULTI 2J");
spr.drawFastHLine(8, 44, GAME_W - 16, TFT_CYAN);
if (nbActives == 0) {
int rPulse = 10 + ((now / 45) % 20);
spr.drawCircle(GAME_W / 2, 108, rPulse, TFT_CYAN);
spr.fillCircle(GAME_W / 2, 108, 4, TFT_YELLOW);
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(14, 148);
spr.print("Recherche joueurs..");
spr.setTextColor(COL_GREY);
spr.setCursor(18, 164);
spr.print("Moi : ");
spr.setTextColor(TFT_YELLOW);
spr.print(nomConsole);
} else {
spr.setTextSize(1);
spr.setTextColor(TFT_GREEN);
spr.setCursor(10, 49);
spr.print("CHOISIR ADVERSAIRE :");
int affIdx = 0;
int debutFenetre = max(0, indexConsoleChoisie - 4);
for (int i = 0; i < MAX_CONSOLES_SALON; i++) {
if (!salonConsoles[i].actif) continue;
if (affIdx >= debutFenetre && affIdx < debutFenetre + 6) {
int row = affIdx - debutFenetre;
int yRow = 64 + row * 21;
if (affIdx == indexConsoleChoisie) {
spr.fillRoundRect(6, yRow - 2, GAME_W - 12, 18, 4, COL_LBLUE);
spr.setTextColor(TFT_WHITE);
spr.setTextSize(1);
spr.setCursor(12, yRow + 3);
spr.print("> "); spr.print(salonConsoles[i].nom);
} else {
spr.drawRoundRect(6, yRow - 2, GAME_W - 12, 18, 4, COL_GREY);
spr.setTextColor(TFT_WHITE);
spr.setTextSize(1);
spr.setCursor(22, yRow + 3);
spr.print(salonConsoles[i].nom);
}
}
affIdx++;
}
spr.setTextSize(1);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(6, 198);
spr.print("[G] Suiv  [D] Inviter");
}
} else {
if (!estHote && nouveauPaquetDisponible) {
if (dernierPaquetRecu.type == PKT_CHOIX_JEU) {
indexJeuMulti = dernierPaquetRecu.jeuId % NB_MULTI;
} else if (dernierPaquetRecu.type == PKT_LANCER_JEU) {
nouveauPaquetDisponible = false;
indexJeuMulti = dernierPaquetRecu.jeuId % NB_MULTI;
if (dernierPaquetRecu.masqueBriques != 0) tvGrainePieces = dernierPaquetRecu.masqueBriques;
lancerJeuMultiParId(indexJeuMulti);
return;
}
nouveauPaquetDisponible = false;
}
spr.setTextSize(2);
spr.setTextColor(COL_ORANGE);
spr.setCursor(16, 25);
spr.print("DUEL PRET");
spr.drawFastHLine(8, 43, GAME_W - 16, TFT_CYAN);
spr.setTextSize(1);
spr.setTextColor(TFT_GREEN);
spr.setCursor(10, 48);
spr.print("VS : ");
spr.setTextColor(TFT_YELLOW);
spr.print(nomAdversaire);
spr.setTextColor(COL_GREY);
spr.setCursor(10, 60);
spr.print(estHote ? "Tu es l'Hote (J1)" : "Invite (J2)");
for (int i = 0; i < NB_MULTI; i++) {
int yBox = 74 + (i * 22);
if (i == indexJeuMulti) {
spr.fillRoundRect(8, yBox, GAME_W - 16, 19, 3, COL_LBLUE);
spr.setTextColor(TFT_WHITE);
spr.setTextSize(1);
spr.setCursor(14, yBox + 6);
spr.print("> "); spr.print(TITRES_MULTI[i]);
} else {
spr.drawRoundRect(8, yBox, GAME_W - 16, 19, 3, COL_GREY);
spr.setTextColor(COL_GREY);
spr.setTextSize(1);
spr.setCursor(24, yBox + 6);
spr.print(TITRES_MULTI[i]);
}
}
spr.setTextSize(1);
if (estHote) {
spr.setTextColor(TFT_YELLOW);
spr.setCursor(7, 190);
spr.print("[G] Jeu   [D] Lancer");
} else {
spr.setTextColor(TFT_CYAN);
spr.setCursor(10, 190);
spr.print("Attente de "); spr.print(nomAdversaire);
}
}
spr.setTextSize(1);
spr.setTextColor(COL_GREY);
spr.setCursor(14, 218);
spr.print("[G long] Quitter");
if (besoinRelacherGMenu) {
if (curG == HIGH && curD == HIGH) besoinRelacherGMenu = false;
} else {
if (curG == LOW) {
if (gPrec == HIGH) debutAppuiGMs = now;
else if (debutAppuiGMs > 0 && (now - debutAppuiGMs > 800)) {
debutAppuiGMs = 0;
envoyerPaquetQuitter();
arreterEspNow();
besoinRelacherGMenu = true;
jouerSon(500, 60, 50);
etatCourant = MENU_CATEGORIE;
return;
}
} else if (gPrec == LOW && debutAppuiGMs > 0) {
if (now - debutAppuiGMs <= 800) {
if (!multiConnecte) {
int nbActives = 0;
for (int i = 0; i < MAX_CONSOLES_SALON; i++) if (salonConsoles[i].actif) nbActives++;
if (nbActives > 0) {
indexConsoleChoisie = (indexConsoleChoisie + 1) % nbActives;
jouerSon(650, 50, 25);
}
} else if (estHote) {
indexJeuMulti = (indexJeuMulti + 1) % NB_MULTI;
jouerSon(650, 50, 25);
PaquetMulti pkt = {};
pkt.type = PKT_CHOIX_JEU;
pkt.jeuId = indexJeuMulti;
envoyerPaquetMulti(pkt);
}
}
debutAppuiGMs = 0;
}
if (curD == LOW && dPrec == HIGH) {
if (!multiConnecte) {
int affIdx = 0;
for (int i = 0; i < MAX_CONSOLES_SALON; i++) {
if (!salonConsoles[i].actif) continue;
if (affIdx == indexConsoleChoisie) {
memcpy(macAdversaire, salonConsoles[i].mac, 6);
strncpy(nomAdversaire, salonConsoles[i].nom, 10);
nomAdversaire[10] = '\0';
ajouterPeerEspNow(macAdversaire);
PaquetMulti inv = {};
inv.type = PKT_INVITATION;
copierNomCourt10(inv.nomExpediteur, nomConsole);
esp_now_send(macAdversaire, (uint8_t*)&inv, sizeof(inv));
jouerSon(950, 70, 50);
break;
}
affIdx++;
}
} else if (estHote) {
tvGrainePieces = (uint32_t)esp_random();
if (tvGrainePieces == 0) tvGrainePieces = 12345;
PaquetMulti pkt = {};
pkt.type = PKT_LANCER_JEU;
pkt.jeuId = indexJeuMulti;
pkt.masqueBriques = tvGrainePieces;
envoyerPaquetMulti(pkt);
delay(30);
lancerJeuMultiParId(indexJeuMulti);
return;
}
}
}
gPrec = curG;
dPrec = curD;
}
// ============================================================================
// JEUX 1 & 2 : PONG DUEL & ARKANOID VS
// ============================================================================
void engagerBalleMulti(int versCamp) {
float diffW = RAQ_MULTI_W - mRaqLargeur;
mRaqLargeur = RAQ_MULTI_W;
mRaqHoteX = constrain(mRaqHoteX - diffW / 2.0f, 2.0f, GAME_W - mRaqLargeur - 2.0f);
mRaqClientX = constrain(mRaqClientX - diffW / 2.0f, 2.0f, GAME_W - mRaqLargeur - 2.0f);
mBalleX = GAME_W / 2.0f;
mBalleY = TOP_BAR_H + (GAME_H - TOP_BAR_H) / 2.0f;
float angle = random(-35, 36) * 0.015f;
float vitesse = 2.4f;
mBalleVX = sin(angle) * vitesse;
mBalleVY = cos(angle) * vitesse * (versCamp > 0 ? 1.0f : -1.0f);
mPauseServiceMs = millis() + 700;
}
void resetPongMulti() {
mRaqLargeur = RAQ_MULTI_W;
mRaqHoteX = (GAME_W - mRaqLargeur) / 2.0f;
mRaqClientX = (GAME_W - mRaqLargeur) / 2.0f;
mScoreHote = 0;
mScoreClient = 0;
mFinPartie = 0;
dernierEnvoiJeuMs = 0;
engagerBalleMulti(1);
}
void resetArkanoidMulti() {
resetPongMulti();
mMasqueBriques = 0x00FFFFFF;
}
void executerBoucleJeuMulti(bool modeArkanoid) {
if (verifierQuitterEnPartie()) return;
if (verifierDeconnexionAdversaire()) return;
unsigned long now = millis();
bool gLocal = (digitalRead(BTN_G) == LOW);
bool dLocal = (digitalRead(BTN_D) == LOW);
static bool clientBtnG = false;
static bool clientBtnD = false;
static uint8_t sonBuffer = 0;
if (nouveauPaquetDisponible) {
nouveauPaquetDisponible = false;
if (dernierPaquetRecu.type == PKT_QUITTER) {
jouerSonGameOver();
arreterEspNow();
etatCourant = MENU_CATEGORIE;
return;
}
if (estHote) {
if (dernierPaquetRecu.type == PKT_INPUT_CLIENT) {
clientBtnG = (dernierPaquetRecu.btnG != 0);
clientBtnD = (dernierPaquetRecu.btnD != 0);
}
} else {
if (dernierPaquetRecu.type == PKT_REJOUER) {
if (modeArkanoid) resetArkanoidMulti();
else resetPongMulti();
} else if (dernierPaquetRecu.type == PKT_ETAT_PONG || dernierPaquetRecu.type == PKT_ETAT_ARKANOID) {
mRaqLargeur = (!modeArkanoid && dernierPaquetRecu.angle0 >= RAQ_MULTI_W_MIN && dernierPaquetRecu.angle0 <= RAQ_MULTI_W)
? dernierPaquetRecu.angle0 : RAQ_MULTI_W;
mBalleX = dernierPaquetRecu.balleX;
mBalleY = dernierPaquetRecu.balleY;
mRaqHoteX = netVersLocalRaqX360(dernierPaquetRecu.raquetteHoteX, mRaqLargeur);
mRaqClientX = netVersLocalRaqX360(dernierPaquetRecu.raquetteClientX, mRaqLargeur);
mScoreHote = dernierPaquetRecu.scoreHote;
mScoreClient = dernierPaquetRecu.scoreClient;
if (mFinPartie == 0 && dernierPaquetRecu.finPartie != 0) {
initVerrouFinMulti();
if (dernierPaquetRecu.finPartie == 2) jouerMelodieVictoire();
else jouerSonGameOver();
} else if (dernierPaquetRecu.sonEvent > 0) {
jouerSonEventMulti(dernierPaquetRecu.sonEvent);
}
mFinPartie = dernierPaquetRecu.finPartie;
mMasqueBriques = dernierPaquetRecu.masqueBriques;
}
}
}
if (estHote) {
if (mFinPartie == 0) {
if (gLocal && !dLocal && mRaqHoteX > 2.0f) mRaqHoteX -= VIT_RAQ_MULTI;
if (dLocal && !gLocal && mRaqHoteX < GAME_W - mRaqLargeur - 2.0f) mRaqHoteX += VIT_RAQ_MULTI;
if (clientBtnG && !clientBtnD && mRaqClientX < GAME_W - mRaqLargeur - 2.0f) mRaqClientX += VIT_RAQ_MULTI;
if (clientBtnD && !clientBtnG && mRaqClientX > 2.0f) mRaqClientX -= VIT_RAQ_MULTI;
if (now >= mPauseServiceMs) {
mBalleX += mBalleVX;
mBalleY += mBalleVY;
if (mBalleX <= 3.0f) { mBalleX = 3.0f; mBalleVX = fabs(mBalleVX); sonBuffer = 2; }
else if (mBalleX >= GAME_W - 4.0f) { mBalleX = GAME_W - 4.0f; mBalleVX = -fabs(mBalleVX); sonBuffer = 2; }
if (modeArkanoid && mMasqueBriques != 0) {
const int BR_COLS = 6;
const int BR_ROWS = 4;
const int BR_W = 20;
const int BR_H = 7;
const int START_X = 6;
const int START_Y = 112;
for (int r = 0; r < BR_ROWS; r++) {
for (int c = 0; c < BR_COLS; c++) {
int bitIdx = r * BR_COLS + c;
if (mMasqueBriques & (1UL << bitIdx)) {
int bx = START_X + c * (BR_W + 1);
int by = START_Y + r * (BR_H + 2);
if (mBalleX + 3 >= bx && mBalleX - 3 <= bx + BR_W &&
mBalleY + 3 >= by && mBalleY - 3 <= by + BR_H) {
mMasqueBriques &= ~(1UL << bitIdx);
mBalleVY = -mBalleVY;
sonBuffer = 3;
break;
}
}
}
}
if (mMasqueBriques == 0) mMasqueBriques = 0x00FFFFFF;
}
if (mBalleVY > 0 && mBalleY + 3 >= RAQ_Y_BAS && mBalleY - 3 <= RAQ_Y_BAS + RAQ_MULTI_H) {
if (mBalleX + 3 >= mRaqHoteX && mBalleX - 3 <= mRaqHoteX + mRaqLargeur) {
float vitAvant = hypot(mBalleVX, mBalleVY);
float impact = ((mBalleX - (mRaqHoteX + mRaqLargeur / 2.0f)) / (mRaqLargeur / 2.0f));
float vitTot = min(4.8f, vitAvant * 1.03f);
mBalleVX = impact * vitTot * 0.82f;
mBalleVY = -sqrt(max(1.5f, vitTot * vitTot - mBalleVX * mBalleVX));
mBalleY = RAQ_Y_BAS - 4.0f;
sonBuffer = 1;
if (!modeArkanoid && vitAvant >= 4.79f && mRaqLargeur > RAQ_MULTI_W_MIN) {
float nvLargeur = max(RAQ_MULTI_W_MIN, mRaqLargeur - 1.5f);
float delta = (mRaqLargeur - nvLargeur) * 0.5f;
mRaqLargeur = nvLargeur;
mRaqHoteX = constrain(mRaqHoteX + delta, 2.0f, GAME_W - mRaqLargeur - 2.0f);
mRaqClientX = constrain(mRaqClientX + delta, 2.0f, GAME_W - mRaqLargeur - 2.0f);
}
}
}
if (mBalleVY < 0 && mBalleY - 3 <= RAQ_Y_HAUT + RAQ_MULTI_H && mBalleY + 3 >= RAQ_Y_HAUT) {
if (mBalleX + 3 >= mRaqClientX && mBalleX - 3 <= mRaqClientX + mRaqLargeur) {
float vitAvant = hypot(mBalleVX, mBalleVY);
float impact = ((mBalleX - (mRaqClientX + mRaqLargeur / 2.0f)) / (mRaqLargeur / 2.0f));
float vitTot = min(4.8f, vitAvant * 1.03f);
mBalleVX = impact * vitTot * 0.82f;
mBalleVY = sqrt(max(1.5f, vitTot * vitTot - mBalleVX * mBalleVX));
mBalleY = RAQ_Y_HAUT + RAQ_MULTI_H + 4.0f;
sonBuffer = 1;
if (!modeArkanoid && vitAvant >= 4.79f && mRaqLargeur > RAQ_MULTI_W_MIN) {
float nvLargeur = max(RAQ_MULTI_W_MIN, mRaqLargeur - 1.5f);
float delta = (mRaqLargeur - nvLargeur) * 0.5f;
mRaqLargeur = nvLargeur;
mRaqHoteX = constrain(mRaqHoteX + delta, 2.0f, GAME_W - mRaqLargeur - 2.0f);
mRaqClientX = constrain(mRaqClientX + delta, 2.0f, GAME_W - mRaqLargeur - 2.0f);
}
}
}
uint8_t scoreCible = modeArkanoid ? 5 : 7;
if (mBalleY > GAME_H + 4) {
mScoreClient++;
sonBuffer = 4;
if (mScoreClient >= scoreCible) {
mFinPartie = 2;
initVerrouFinMulti();
jouerSonGameOver();
} else engagerBalleMulti(-1);
} else if (mBalleY < TOP_BAR_H - 4) {
mScoreHote++;
sonBuffer = 4;
if (mScoreHote >= scoreCible) {
mFinPartie = 1;
initVerrouFinMulti();
jouerMelodieVictoire();
} else engagerBalleMulti(1);
}
}
}
if (sonBuffer > 0 && mFinPartie == 0) jouerSonEventMulti(sonBuffer);
if (now - dernierEnvoiJeuMs >= 33) {
dernierEnvoiJeuMs = now;
PaquetMulti etat = {};
etat.type = modeArkanoid ? PKT_ETAT_ARKANOID : PKT_ETAT_PONG;
etat.balleX = mBalleX;
etat.balleY = mBalleY;
etat.raquetteHoteX = normWVersNet360(mRaqHoteX, mRaqLargeur);
etat.raquetteClientX = normWVersNet360(mRaqClientX, mRaqLargeur);
etat.angle0 = mRaqLargeur;
etat.scoreHote = mScoreHote;
etat.scoreClient = mScoreClient;
etat.finPartie = mFinPartie;
etat.sonEvent = sonBuffer;
etat.masqueBriques = mMasqueBriques;
envoyerPaquetMulti(etat);
sonBuffer = 0;
}
} else {
if (now - dernierEnvoiJeuMs >= 33) {
dernierEnvoiJeuMs = now;
PaquetMulti inp = {};
inp.type = PKT_INPUT_CLIENT;
inp.btnG = gLocal ? 1 : 0;
inp.btnD = dLocal ? 1 : 0;
envoyerPaquetMulti(inp);
}
}
int monScore = estHote ? mScoreHote : mScoreClient;
int scoreAdv = estHote ? mScoreClient : mScoreHote;
uint8_t cible = modeArkanoid ? 5 : 7;
spr.setTextSize(1);
spr.setCursor(4, 7);
spr.setTextColor(TFT_CYAN); spr.print(monScore);
spr.setTextColor(TFT_WHITE); spr.print("-");
spr.setTextColor(TFT_RED); spr.print(scoreAdv);
spr.setTextColor(COL_GREY); spr.print(" /"); spr.print(cible);
spr.drawFastVLine(0, TOP_BAR_H, GAME_H - TOP_BAR_H, COL_GREY);
spr.drawFastVLine(GAME_W - 1, TOP_BAR_H, GAME_H - TOP_BAR_H, COL_GREY);
if (!modeArkanoid) {
int midY = TOP_BAR_H + (GAME_H - TOP_BAR_H) / 2;
for (int x = 4; x < GAME_W - 4; x += 8) spr.drawFastHLine(x, midY, 4, COL_GREY);
} else {
const int BR_COLS = 6;
const int BR_ROWS = 4;
const int BR_W = 20;
const int BR_H = 7;
const int START_X = 6;
const int START_Y = 112;
uint16_t colsBriques[4] = {TFT_RED, COL_ORANGE, TFT_YELLOW, TFT_CYAN};
for (int r = 0; r < BR_ROWS; r++) {
for (int c = 0; c < BR_COLS; c++) {
int bitIdx = r * BR_COLS + c;
if (mMasqueBriques & (1UL << bitIdx)) {
int drawC = estHote ? c : (BR_COLS - 1 - c);
int drawR = estHote ? r : (BR_ROWS - 1 - r);
int bx = START_X + drawC * (BR_W + 1);
int by = START_Y + drawR * (BR_H + 2);
spr.fillRect(bx, by, BR_W, BR_H, colsBriques[r]);
spr.drawFastHLine(bx, by, BR_W - 1, TFT_WHITE);
}
}
}
}
int wRaqAff = (int)mRaqLargeur;
float maRaqX = estHote ? mRaqHoteX : (GAME_W - mRaqLargeur - mRaqClientX);
float advRaqX = estHote ? mRaqClientX : (GAME_W - mRaqLargeur - mRaqHoteX);
float affBalleX = estHote ? mBalleX : (GAME_W - mBalleX);
float affBalleY = estHote ? mBalleY : (TOP_BAR_H + GAME_H - mBalleY);
if (modeArkanoid) {
spr.fillRoundRect((int)advRaqX, (int)RAQ_Y_HAUT, wRaqAff, 5, 2, COL_ORANGE);
spr.fillRect((int)advRaqX, (int)RAQ_Y_HAUT + 1, 3, 3, TFT_RED);
spr.fillRect((int)advRaqX + wRaqAff - 3, (int)RAQ_Y_HAUT + 1, 3, 3, TFT_RED);
spr.fillRoundRect((int)maRaqX, (int)RAQ_Y_BAS, wRaqAff, 5, 2, TFT_WHITE);
spr.fillRect((int)maRaqX, (int)RAQ_Y_BAS + 1, 3, 3, TFT_RED);
spr.fillRect((int)maRaqX + wRaqAff - 3, (int)RAQ_Y_BAS + 1, 3, 3, TFT_RED);
spr.fillCircle((int)affBalleX, (int)affBalleY, 2, TFT_YELLOW);
} else {
spr.fillRoundRect((int)advRaqX, (int)RAQ_Y_HAUT, wRaqAff, 5, 2, TFT_RED);
spr.fillRoundRect((int)maRaqX, (int)RAQ_Y_BAS, wRaqAff, 5, 2, TFT_CYAN);
spr.fillCircle((int)affBalleX, (int)affBalleY, 3, TFT_WHITE);
}
if (mFinPartie != 0) {
bool jaiGagne = (estHote && mFinPartie == 1) || (!estHote && mFinPartie == 2);
spr.fillRoundRect(6, 82, GAME_W - 12, 88, 6, COL_DARKBG);
spr.drawRoundRect(6, 82, GAME_W - 12, 88, 6, jaiGagne ? TFT_GREEN : TFT_RED);
spr.setTextSize(2);
spr.setTextColor(jaiGagne ? TFT_GREEN : TFT_RED);
spr.setCursor(jaiGagne ? 20 : 24, 94);
spr.print(jaiGagne ? "VICTOIRE" : "DEFAITE");
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(44, 118);
spr.print(monScore); spr.print(" - "); spr.print(scoreAdv);
if (estHote) {
if (verifierActionFinMulti(gLocal, dLocal)) {
spr.setTextColor(COL_ORANGE);
spr.setCursor(10, 140);
spr.print("[G]Menu");
spr.setTextColor(TFT_GREEN);
spr.setCursor(60, 140);
spr.print("[D]Rejouer");
if (dLocal && !gLocal) {
PaquetMulti pkt = {};
pkt.type = PKT_REJOUER;
envoyerPaquetMulti(pkt);
if (modeArkanoid) resetArkanoidMulti();
else resetPongMulti();
} else if (gLocal && !dLocal) {
envoyerPaquetQuitter();
arreterEspNow();
besoinRelacherGMenu = true;
etatCourant = MENU_CATEGORIE;
}
}
} else {
spr.setTextColor(TFT_CYAN);
spr.setCursor(22, 140);
spr.print("Attente hote...");
}
}
}
void bouclePongMulti() {
executerBoucleJeuMulti(false);
}
void boucleArkanoidMulti() {
executerBoucleJeuMulti(true);
}
// ============================================================================
// JEU 3 : SNAKE TRON DUEL (Match en 5 points, [G] Gauche / [D] Droite)
// ============================================================================
void initMancheSnakeTron() {
memset(tronGrille, 0, sizeof(tronGrille));
tronHX = TRON_COLS / 2;
tronHY = TRON_ROWS - 6;
tronHDir = 0;
tronCX = TRON_COLS / 2;
tronCY = 5;
tronCDir = 2;
tronHoteVirageG = false;
tronHoteVirageD = false;
tronClientVirageG = false;
tronClientVirageD = false;
tronClientBtnGPrec = (digitalRead(BTN_G) == LOW);
tronClientBtnDPrec = (digitalRead(BTN_D) == LOW);
tronGrille[tronHY][tronHX] = 1;
tronGrille[tronCY][tronCX] = 2;
tronResultatManche = 0;
dernierPasTronMs = millis() + 500;
}
void resetSnakeMulti() {
mScoreHote = 0;
mScoreClient = 0;
mFinPartie = 0;
tronMancheId = 1;
dernierEnvoiJeuMs = 0;
initMancheSnakeTron();
}
void boucleSnakeMulti() {
if (verifierQuitterEnPartie()) return;
if (verifierDeconnexionAdversaire()) return;
unsigned long now = millis();
bool gLocal = (digitalRead(BTN_G) == LOW);
bool dLocal = (digitalRead(BTN_D) == LOW);
static bool gLocalPrec = false, dLocalPrec = false;
static uint32_t derniereMancheClient = 0;
static uint8_t sonTronBuffer = 0;
bool appuiG = (gLocal && !gLocalPrec);
bool appuiD = (dLocal && !dLocalPrec);
gLocalPrec = gLocal;
dLocalPrec = dLocal;
if (nouveauPaquetDisponible) {
nouveauPaquetDisponible = false;
if (dernierPaquetRecu.type == PKT_QUITTER) {
jouerSonGameOver();
arreterEspNow();
etatCourant = MENU_CATEGORIE;
return;
}
if (estHote) {
if (dernierPaquetRecu.type == PKT_INPUT_CLIENT) {
bool cG = (dernierPaquetRecu.btnG != 0);
bool cD = (dernierPaquetRecu.btnD != 0);
if (now >= dernierPasTronMs - 95) {
if (cG && !tronClientBtnGPrec) { tronClientVirageG = true; tronClientVirageD = false; }
if (cD && !tronClientBtnDPrec) { tronClientVirageD = true; tronClientVirageG = false; }
}
tronClientBtnGPrec = cG;
tronClientBtnDPrec = cD;
}
} else {
if (dernierPaquetRecu.type == PKT_REJOUER) {
resetSnakeMulti();
derniereMancheClient = 0;
} else if (dernierPaquetRecu.type == PKT_ETAT_SNAKE) {
if (dernierPaquetRecu.masqueBriques != derniereMancheClient) {
derniereMancheClient = dernierPaquetRecu.masqueBriques;
memset(tronGrille, 0, sizeof(tronGrille));
}
tronHX = (int)dernierPaquetRecu.balleX;
tronHY = (int)dernierPaquetRecu.balleY;
tronCX = (int)dernierPaquetRecu.raquetteHoteX;
tronCY = (int)dernierPaquetRecu.raquetteClientX;
mScoreHote = dernierPaquetRecu.scoreHote;
mScoreClient = dernierPaquetRecu.scoreClient;
if (mFinPartie == 0 && dernierPaquetRecu.finPartie != 0) {
initVerrouFinMulti();
if (dernierPaquetRecu.finPartie == 2) jouerMelodieVictoire();
else jouerSonGameOver();
} else if (dernierPaquetRecu.sonEvent > 0) {
jouerSonEventMulti(dernierPaquetRecu.sonEvent);
}
mFinPartie = dernierPaquetRecu.finPartie;
if (tronHX >= 0 && tronHX < TRON_COLS && tronHY >= 0 && tronHY < TRON_ROWS) {
tronGrille[tronHY][tronHX] = 1;
}
if (tronCX >= 0 && tronCX < TRON_COLS && tronCY >= 0 && tronCY < TRON_ROWS) {
tronGrille[tronCY][tronCX] = 2;
}
}
}
}
if (estHote) {
if (now >= dernierPasTronMs - 95) {
if (appuiG) { tronHoteVirageG = true; tronHoteVirageD = false; }
if (appuiD) { tronHoteVirageD = true; tronHoteVirageG = false; }
}
if (mFinPartie == 0) {
if (tronResultatManche != 0) {
if (now >= finPauseMancheTronMs) {
tronMancheId++;
initMancheSnakeTron();
}
} else if (now >= dernierPasTronMs) {
dernierPasTronMs = now + 95;
if (tronHoteVirageG) { tronHDir = (tronHDir + 3) % 4; sonTronBuffer = 1; }
else if (tronHoteVirageD) { tronHDir = (tronHDir + 1) % 4; sonTronBuffer = 1; }
tronHoteVirageG = false;
tronHoteVirageD = false;
if (tronClientVirageG) { tronCDir = (tronCDir + 3) % 4; sonTronBuffer = 1; }
else if (tronClientVirageD) { tronCDir = (tronCDir + 1) % 4; sonTronBuffer = 1; }
tronClientVirageG = false;
tronClientVirageD = false;
const int dx[4] = {0, 1, 0, -1};
const int dy[4] = {-1, 0, 1, 0};
int nextHX = tronHX + dx[tronHDir];
int nextHY = tronHY + dy[tronHDir];
int nextCX = tronCX + dx[tronCDir];
int nextCY = tronCY + dy[tronCDir];
bool crashH = (nextHX < 0 || nextHX >= TRON_COLS || nextHY < 0 || nextHY >= TRON_ROWS || tronGrille[nextHY][nextHX] != 0);
bool crashC = (nextCX < 0 || nextCX >= TRON_COLS || nextCY < 0 || nextCY >= TRON_ROWS || tronGrille[nextCY][nextCX] != 0);
if (!crashH && !crashC && nextHX == nextCX && nextHY == nextCY) {
crashH = true;
crashC = true;
}
if (crashH || crashC) {
sonTronBuffer = 4;
if (crashH && crashC) tronResultatManche = 3;
else if (crashH) { mScoreClient++; tronResultatManche = 2; }
else { mScoreHote++; tronResultatManche = 1; }
if (mScoreHote >= 5) {
mFinPartie = 1;
initVerrouFinMulti();
jouerMelodieVictoire();
} else if (mScoreClient >= 5) {
mFinPartie = 2;
initVerrouFinMulti();
jouerSonGameOver();
} else finPauseMancheTronMs = now + 1100;
} else {
tronHX = nextHX; tronHY = nextHY;
tronCX = nextCX; tronCY = nextCY;
tronGrille[tronHY][tronHX] = 1;
tronGrille[tronCY][tronCX] = 2;
}
}
}
if (sonTronBuffer > 0 && mFinPartie == 0) jouerSonEventMulti(sonTronBuffer);
if (now - dernierEnvoiJeuMs >= 33) {
dernierEnvoiJeuMs = now;
PaquetMulti etat = {};
etat.type = PKT_ETAT_SNAKE;
etat.balleX = (float)tronHX;
etat.balleY = (float)tronHY;
etat.raquetteHoteX = (float)tronCX;
etat.raquetteClientX = (float)tronCY;
etat.scoreHote = mScoreHote;
etat.scoreClient = mScoreClient;
etat.finPartie = mFinPartie;
etat.sonEvent = sonTronBuffer;
etat.masqueBriques = tronMancheId;
envoyerPaquetMulti(etat);
sonTronBuffer = 0;
}
} else {
if (now - dernierEnvoiJeuMs >= 33) {
dernierEnvoiJeuMs = now;
PaquetMulti inp = {};
inp.type = PKT_INPUT_CLIENT;
inp.btnG = gLocal ? 1 : 0;
inp.btnD = dLocal ? 1 : 0;
envoyerPaquetMulti(inp);
}
}
int monScore = estHote ? mScoreHote : mScoreClient;
int scoreAdv = estHote ? mScoreClient : mScoreHote;
spr.setTextSize(1);
spr.setCursor(4, 7);
spr.setTextColor(TFT_CYAN); spr.print(monScore);
spr.setTextColor(TFT_WHITE); spr.print("-");
spr.setTextColor(TFT_RED); spr.print(scoreAdv);
spr.setTextColor(COL_GREY); spr.print(" /5");
spr.drawRect(TRON_OX - 1, TRON_OY - 1, TRON_COLS * TRON_CELL + 2, TRON_ROWS * TRON_CELL + 2, COL_GREY);
uint8_t monId = estHote ? 1 : 2;
for (int r = 0; r < TRON_ROWS; r++) {
for (int c = 0; c < TRON_COLS; c++) {
uint8_t cell = tronGrille[r][c];
if (cell == 0) continue;
int drawC = estHote ? c : (TRON_COLS - 1 - c);
int drawR = estHote ? r : (TRON_ROWS - 1 - r);
int px = TRON_OX + drawC * TRON_CELL;
int py = TRON_OY + drawR * TRON_CELL;
uint16_t col = (cell == monId) ? TFT_CYAN : COL_ORANGE;
spr.fillRect(px, py, TRON_CELL - 1, TRON_CELL - 1, col);
}
}
int monTeteC = estHote ? tronHX : (TRON_COLS - 1 - tronCX);
int monTeteR = estHote ? tronHY : (TRON_ROWS - 1 - tronCY);
int advTeteC = estHote ? tronCX : (TRON_COLS - 1 - tronHX);
int advTeteR = estHote ? tronCY : (TRON_ROWS - 1 - tronHY);
spr.fillRect(TRON_OX + monTeteC * TRON_CELL, TRON_OY + monTeteR * TRON_CELL, TRON_CELL - 1, TRON_CELL - 1, TFT_WHITE);
spr.fillRect(TRON_OX + advTeteC * TRON_CELL, TRON_OY + advTeteR * TRON_CELL, TRON_CELL - 1, TRON_CELL - 1, TFT_YELLOW);
if (mFinPartie == 0 && tronResultatManche != 0) {
spr.fillRoundRect(16, 110, GAME_W - 32, 30, 4, COL_DARKBG);
spr.drawRoundRect(16, 110, GAME_W - 32, 30, 4, TFT_YELLOW);
spr.setTextSize(1);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(32, 121);
if (tronResultatManche == 3) spr.print("EGALITE !");
else {
bool ptPourMoi = (estHote && tronResultatManche == 1) || (!estHote && tronResultatManche == 2);
spr.setTextColor(ptPourMoi ? TFT_GREEN : TFT_RED);
spr.print(ptPourMoi ? "+1 POINT !" : "TOUCHE !");
}
}
if (mFinPartie != 0) {
bool jaiGagne = (estHote && mFinPartie == 1) || (!estHote && mFinPartie == 2);
spr.fillRoundRect(6, 82, GAME_W - 12, 88, 6, COL_DARKBG);
spr.drawRoundRect(6, 82, GAME_W - 12, 88, 6, jaiGagne ? TFT_GREEN : TFT_RED);
spr.setTextSize(2);
spr.setTextColor(jaiGagne ? TFT_GREEN : TFT_RED);
spr.setCursor(jaiGagne ? 20 : 24, 94);
spr.print(jaiGagne ? "VICTOIRE" : "DEFAITE");
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(44, 118);
spr.print(monScore); spr.print(" - "); spr.print(scoreAdv);
if (estHote) {
if (verifierActionFinMulti(gLocal, dLocal)) {
spr.setTextColor(COL_ORANGE);
spr.setCursor(10, 140);
spr.print("[G]Menu");
spr.setTextColor(TFT_GREEN);
spr.setCursor(60, 140);
spr.print("[D]Rejouer");
if (dLocal && !gLocal) {
PaquetMulti pkt = {};
pkt.type = PKT_REJOUER;
envoyerPaquetMulti(pkt);
resetSnakeMulti();
} else if (gLocal && !dLocal) {
envoyerPaquetQuitter();
arreterEspNow();
besoinRelacherGMenu = true;
etatCourant = MENU_CATEGORIE;
}
}
} else {
spr.setTextColor(TFT_CYAN);
spr.setCursor(22, 140);
spr.print("Attente hote...");
}
}
}
// ============================================================================
// JEU 4 : TETRIS VS (Pièces identiques synchronisées + envoi de lignes malus)
// ============================================================================
#define TV_W 10
#define TV_H 16
#define TV_BLOC 12
#define TV_OX 2
#define TV_OY 32
uint8_t tvGrille[TV_H][TV_W];
const uint16_t TV_COULEURS[9] = {
TFT_BLACK, TFT_CYAN, TFT_YELLOW, COL_PURPLE, TFT_GREEN, TFT_RED, TFT_BLUE, COL_ORANGE, COL_GREY
};
const uint8_t TV_FORMES[7][4][4] = {
{{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}},
{{0,0,0,0},{0,2,2,0},{0,2,2,0},{0,0,0,0}},
{{0,0,0,0},{0,3,0,0},{3,3,3,0},{0,0,0,0}},
{{0,0,0,0},{0,4,4,0},{4,4,0,0},{0,0,0,0}},
{{0,0,0,0},{5,5,0,0},{0,5,5,0},{0,0,0,0}},
{{0,0,0,0},{6,0,0,0},{6,6,6,0},{0,0,0,0}},
{{0,0,0,0},{0,0,7,0},{7,7,7,0},{0,0,0,0}}
};
uint8_t tvPieceAct[4][4];
uint8_t tvPieceSuiv[4][4];
int tvPieceX = 3, tvPieceY = 0;
unsigned long tvLastChuteMs = 0;
unsigned long tvVitChute = 480;
bool tvAuSol = false;
unsigned long tvDebutLockMs = 0;
int tvNbGlissements = 0;
uint8_t tvHauteurAdv = 0;
uint8_t tvMalusAEnvoyer = 0;
uint8_t tvMalusEnAttente = 0;
uint8_t tvEtatMatch = 0;
uint16_t tvLignesMoi = 0;
bool tvCollision(int nx, int ny, uint8_t mat[4][4]) {
for (int r = 0; r < 4; r++) {
for (int c = 0; c < 4; c++) {
if (mat[r][c] != 0) {
int gx = nx + c;
int gy = ny + r;
if (gx < 0 || gx >= TV_W || gy >= TV_H) return true;
if (gy >= 0 && tvGrille[gy][gx] != 0) return true;
}
}
}
return false;
}
void tvGenSuivante() {
tvGrainePieces = tvGrainePieces * 1664525UL + 1013904223UL;
int idx = (tvGrainePieces >> 16) % 7;
memcpy(tvPieceSuiv, TV_FORMES[idx], sizeof(tvPieceSuiv));
}
void tvNouvellePiece() {
memcpy(tvPieceAct, tvPieceSuiv, sizeof(tvPieceSuiv));
tvGenSuivante();
tvPieceX = 3;
tvPieceY = 0;
tvAuSol = false;
tvNbGlissements = 0;
if (tvCollision(tvPieceX, tvPieceY, tvPieceAct)) {
tvEtatMatch = 2;
initVerrouFinMulti();
jouerSonGameOver();
}
}
void tvAjouterLignesMalus(int nb) {
if (nb <= 0) return;
int trou = random(0, TV_W);
for (int n = 0; n < nb; n++) {
for (int c = 0; c < TV_W; c++) {
if (tvGrille[0][c] != 0) {
tvEtatMatch = 2;
initVerrouFinMulti();
jouerSonGameOver();
return;
}
}
for (int r = 0; r < TV_H - 1; r++) {
memcpy(tvGrille[r], tvGrille[r + 1], TV_W);
}
for (int c = 0; c < TV_W; c++) {
tvGrille[TV_H - 1][c] = (c == trou) ? 0 : 8;
}
}
while (tvPieceY > 0 && tvCollision(tvPieceX, tvPieceY, tvPieceAct)) {
tvPieceY--;
}
jouerSon(220, 80, 90);
}
uint8_t tvCalculerHauteurPile() {
for (int r = 0; r < TV_H; r++) {
for (int c = 0; c < TV_W; c++) {
if (tvGrille[r][c] != 0) return (uint8_t)(TV_H - r);
}
}
return 0;
}
void resetTetrisMulti() {
memset(tvGrille, 0, sizeof(tvGrille));
tvVitChute = 480;
tvAuSol = false;
tvNbGlissements = 0;
tvHauteurAdv = 0;
tvMalusAEnvoyer = 0;
tvMalusEnAttente = 0;
tvEtatMatch = 0;
tvLignesMoi = 0;
dernierEnvoiJeuMs = 0;
tvGenSuivante();
tvNouvellePiece();
tvLastChuteMs = millis();
}
void boucleTetrisMulti() {
if (verifierQuitterEnPartie()) return;
if (verifierDeconnexionAdversaire()) return;
unsigned long now = millis();
bool g = (digitalRead(BTN_G) == LOW);
bool d = (digitalRead(BTN_D) == LOW);
static bool attenteDoubleTV = false;
static unsigned long tPremierAppuiTV = 0;
static bool boutonTraiteTV = false;
if (nouveauPaquetDisponible) {
nouveauPaquetDisponible = false;
if (dernierPaquetRecu.type == PKT_QUITTER) {
jouerSonGameOver();
arreterEspNow();
etatCourant = MENU_CATEGORIE;
return;
}
if (dernierPaquetRecu.type == PKT_REJOUER) {
if (dernierPaquetRecu.masqueBriques != 0) tvGrainePieces = dernierPaquetRecu.masqueBriques;
resetTetrisMulti();
} else if (dernierPaquetRecu.type == PKT_ETAT_TETRIS) {
tvHauteurAdv = dernierPaquetRecu.scoreHote;
if (dernierPaquetRecu.btnG > 0 && tvEtatMatch == 0) {
tvMalusEnAttente += dernierPaquetRecu.btnG;
}
if (dernierPaquetRecu.finPartie == 2 && tvEtatMatch == 0) {
tvEtatMatch = 1;
initVerrouFinMulti();
jouerMelodieVictoire();
}
}
}
if (tvEtatMatch == 0) {
if (!g && !d) {
attenteDoubleTV = false;
boutonTraiteTV = false;
} else if (!boutonTraiteTV) {
if (g && d) {
uint8_t temp[4][4];
for (int r = 0; r < 4; r++)
for (int c = 0; c < 4; c++)
temp[c][3 - r] = tvPieceAct[r][c];
bool aTourne = false;
if (!tvCollision(tvPieceX, tvPieceY, temp)) { memcpy(tvPieceAct, temp, sizeof(temp)); aTourne = true; }
else if (!tvCollision(tvPieceX - 1, tvPieceY, temp)) { tvPieceX--; memcpy(tvPieceAct, temp, sizeof(temp)); aTourne = true; }
else if (!tvCollision(tvPieceX + 1, tvPieceY, temp)) { tvPieceX++; memcpy(tvPieceAct, temp, sizeof(temp)); aTourne = true; }
if (aTourne) {
jouerSon(720, 35, 20);
if (tvAuSol && tvNbGlissements < 2) { tvDebutLockMs = now; tvNbGlissements++; }
}
boutonTraiteTV = true;
attenteDoubleTV = false;
} else if (!attenteDoubleTV) {
attenteDoubleTV = true;
tPremierAppuiTV = now;
} else if (now - tPremierAppuiTV > 55) {
bool aBouge = false;
if (g && !tvCollision(tvPieceX - 1, tvPieceY, tvPieceAct)) { tvPieceX--; jouerSon(500, 25, 12); aBouge = true; }
if (d && !tvCollision(tvPieceX + 1, tvPieceY, tvPieceAct)) { tvPieceX++; jouerSon(540, 25, 12); aBouge = true; }
if (aBouge && tvAuSol && tvNbGlissements < 2) { tvDebutLockMs = now; tvNbGlissements++; }
boutonTraiteTV = true;
attenteDoubleTV = false;
}
}
bool toucheDessous = tvCollision(tvPieceX, tvPieceY + 1, tvPieceAct);
if (!toucheDessous) {
tvAuSol = false;
if (now - tvLastChuteMs > tvVitChute) {
tvPieceY++;
tvLastChuteMs = now;
}
} else {
if (!tvAuSol) {
tvAuSol = true;
tvDebutLockMs = now;
} else if (now - tvDebutLockMs >= 280) {
for (int r = 0; r < 4; r++) {
for (int c = 0; c < 4; c++) {
if (tvPieceAct[r][c] != 0 && tvPieceY + r >= 0) {
tvGrille[tvPieceY + r][tvPieceX + c] = tvPieceAct[r][c];
}
}
}
int lignes = 0;
for (int r = TV_H - 1; r >= 0; r--) {
bool pleine = true;
for (int c = 0; c < TV_W; c++) if (tvGrille[r][c] == 0) pleine = false;
if (pleine) {
lignes++;
for (int k = r; k > 0; k--)
for (int c = 0; c < TV_W; c++) tvGrille[k][c] = tvGrille[k - 1][c];
for (int c = 0; c < TV_W; c++) tvGrille[0][c] = 0;
r++;
}
}
if (lignes > 0) {
tvLignesMoi += lignes;
jouerMelodieVictoire();
if (tvVitChute > 170) tvVitChute -= 12;
uint8_t attaque = (lignes == 2) ? 1 : ((lignes == 3) ? 2 : ((lignes >= 4) ? 4 : 0));
if (tvMalusEnAttente >= attaque) {
tvMalusEnAttente -= attaque;
attaque = 0;
} else {
attaque -= tvMalusEnAttente;
tvMalusEnAttente = 0;
}
tvMalusAEnvoyer += attaque;
} else {
jouerSon(300, 35, 20);
}
if (tvMalusEnAttente > 0 && tvEtatMatch == 0) {
tvAjouterLignesMalus(tvMalusEnAttente);
tvMalusEnAttente = 0;
}
if (tvEtatMatch == 0) {
tvNouvellePiece();
tvLastChuteMs = now;
}
}
}
}
if (now - dernierEnvoiJeuMs >= 33) {
dernierEnvoiJeuMs = now;
PaquetMulti etat = {};
etat.type = PKT_ETAT_TETRIS;
etat.scoreHote = tvCalculerHauteurPile();
etat.btnG = tvMalusAEnvoyer;
etat.finPartie = tvEtatMatch;
envoyerPaquetMulti(etat);
tvMalusAEnvoyer = 0;
}
spr.setTextSize(1);
spr.setCursor(4, 7);
spr.setTextColor(TFT_CYAN); spr.print("L:"); spr.print(tvLignesMoi);
for (int r = 0; r < 4; r++) {
for (int c = 0; c < 4; c++) {
if (tvPieceSuiv[r][c] != 0) {
spr.fillRect(62 + c * 4, 3 + r * 4, 3, 3, TV_COULEURS[tvPieceSuiv[r][c]]);
}
}
}
spr.drawRect(TV_OX - 1, TV_OY - 1, TV_W * TV_BLOC + 2, TV_H * TV_BLOC + 2, COL_GREY);
for (int r = 0; r < TV_H; r++) {
for (int c = 0; c < TV_W; c++) {
if (tvGrille[r][c] != 0) {
int px = TV_OX + c * TV_BLOC;
int py = TV_OY + r * TV_BLOC;
spr.fillRect(px, py, TV_BLOC - 1, TV_BLOC - 1, TV_COULEURS[tvGrille[r][c]]);
spr.drawFastHLine(px, py, TV_BLOC - 2, TFT_WHITE);
}
}
}
if (tvEtatMatch == 0) {
for (int r = 0; r < 4; r++) {
for (int c = 0; c < 4; c++) {
if (tvPieceAct[r][c] != 0 && tvPieceY + r >= 0) {
int px = TV_OX + (tvPieceX + c) * TV_BLOC;
int py = TV_OY + (tvPieceY + r) * TV_BLOC;
spr.fillRect(px, py, TV_BLOC - 1, TV_BLOC - 1, TV_COULEURS[tvPieceAct[r][c]]);
spr.drawFastHLine(px, py, TV_BLOC - 2, TFT_WHITE);
}
}
}
}
int jaugeX = 125;
int jaugeH = TV_H * TV_BLOC;
spr.drawRect(jaugeX, TV_OY - 1, 8, jaugeH + 2, COL_GREY);
int hAdvPx = constrain(tvHauteurAdv * TV_BLOC, 0, jaugeH);
if (hAdvPx > 0) {
uint16_t colAdv = (tvHauteurAdv >= 12) ? TFT_RED : ((tvHauteurAdv >= 8) ? COL_ORANGE : TFT_GREEN);
spr.fillRect(jaugeX + 1, TV_OY + jaugeH - hAdvPx, 6, hAdvPx, colAdv);
}
if (tvEtatMatch != 0) {
bool jaiGagne = (tvEtatMatch == 1);
spr.fillRoundRect(6, 82, GAME_W - 12, 88, 6, COL_DARKBG);
spr.drawRoundRect(6, 82, GAME_W - 12, 88, 6, jaiGagne ? TFT_GREEN : TFT_RED);
spr.setTextSize(2);
spr.setTextColor(jaiGagne ? TFT_GREEN : TFT_RED);
spr.setCursor(jaiGagne ? 20 : 24, 94);
spr.print(jaiGagne ? "VICTOIRE" : "DEFAITE");
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(32, 118);
spr.print("Lignes : "); spr.print(tvLignesMoi);
if (estHote) {
if (verifierActionFinMulti(g, d)) {
spr.setTextColor(COL_ORANGE);
spr.setCursor(10, 140);
spr.print("[G]Menu");
spr.setTextColor(TFT_GREEN);
spr.setCursor(60, 140);
spr.print("[D]Rejouer");
if (d && !g) {
tvGrainePieces = (uint32_t)esp_random();
if (tvGrainePieces == 0) tvGrainePieces = 67890;
PaquetMulti pkt = {};
pkt.type = PKT_REJOUER;
pkt.masqueBriques = tvGrainePieces;
envoyerPaquetMulti(pkt);
resetTetrisMulti();
} else if (g && !d) {
envoyerPaquetQuitter();
arreterEspNow();
besoinRelacherGMenu = true;
etatCourant = MENU_CATEGORIE;
}
}
} else {
spr.setTextColor(TFT_CYAN);
spr.setCursor(22, 140);
spr.print("Attente hote...");
}
}
}
// ============================================================================
// JEU 5 : SUPER SPRINT DUEL (2 joueurs face-à-face + bruit moteur continu)
// ============================================================================
int ssMultiCircuit = 0;
uint8_t ssMultiEtatMatch = 0;
bool ssMultiClientBtnG = false;
bool ssMultiClientBtnD = false;

void initCourseSuperSprintMulti(int circuit) {
  ssMultiCircuit = circuit % 3;
  construireCircuitSs(ssMultiCircuit);
  float centreY = getWpYSs(0);
  ssCars[0].y = centreY - 5.0f;
  ssCars[1].x = ssCars[0].x;
  ssCars[1].y = centreY + 5.0f;
  ssCars[1].angle = ssCars[0].angle;
  ssCars[0].couleur = TFT_CYAN;
  ssCars[1].couleur = TFT_YELLOW;
  ssCars[0].vitMax = 2.40f;
  ssCars[1].vitMax = 2.40f;
  ssCars[0].grip = 0.115f;
  ssCars[1].grip = 0.115f;
  ssMultiEtatMatch = 0;
  ssMultiClientBtnG = false;
  ssMultiClientBtnD = false;
}

void resetSuperSprintMulti() {
ssMultiCircuit = 0;
dernierEnvoiJeuMs = 0;
initCourseSuperSprintMulti(0);
}
void boucleSuperSprintMulti() {
if (verifierQuitterEnPartie()) return;
if (verifierDeconnexionAdversaire()) return;
unsigned long now = millis();
bool gLocal = (digitalRead(BTN_G) == LOW);
bool dLocal = (digitalRead(BTN_D) == LOW);
uint8_t sonBuffer = 0;
if (nouveauPaquetDisponible) {
nouveauPaquetDisponible = false;
if (dernierPaquetRecu.type == PKT_QUITTER) {
jouerSonGameOver();
arreterEspNow();
etatCourant = MENU_CATEGORIE;
return;
}
if (estHote) {
if (dernierPaquetRecu.type == PKT_INPUT_CLIENT) {
ssMultiClientBtnG = (dernierPaquetRecu.btnG != 0);
ssMultiClientBtnD = (dernierPaquetRecu.btnD != 0);
}
} else {
if (dernierPaquetRecu.type == PKT_REJOUER) {
initCourseSuperSprintMulti(dernierPaquetRecu.jeuId);
} else if (dernierPaquetRecu.type == PKT_ETAT_SPRINT) {
int circRecu = dernierPaquetRecu.masqueBriques & 0x03;
if (circRecu != ssMultiCircuit) {
initCourseSuperSprintMulti(circRecu);
}
float oldX = ssCars[1].x;
float oldY = ssCars[1].y;
ssCars[0].x = dernierPaquetRecu.balleX;
ssCars[0].y = dernierPaquetRecu.balleY;
ssCars[0].angle = dernierPaquetRecu.angle0;
ssCars[1].x = dernierPaquetRecu.raquetteHoteX;
ssCars[1].y = dernierPaquetRecu.raquetteClientX;
ssCars[1].angle = dernierPaquetRecu.angle1;
ssCars[1].vitesse = hypot(ssCars[1].x - oldX, ssCars[1].y - oldY) * 0.5f;
ssCars[0].tour = dernierPaquetRecu.scoreHote;
ssCars[1].tour = dernierPaquetRecu.scoreClient;
if (ssMultiEtatMatch == 0 && dernierPaquetRecu.finPartie != 0) {
initVerrouFinMulti();
if (dernierPaquetRecu.finPartie == 2) jouerMelodieVictoire();
else jouerSonGameOver();
} else if (dernierPaquetRecu.sonEvent > 0) {
jouerSonEventMulti(dernierPaquetRecu.sonEvent);
}
ssMultiEtatMatch = dernierPaquetRecu.finPartie;
ssCleActive = ((dernierPaquetRecu.masqueBriques & 0x04) != 0);
ssHuileActive = ((dernierPaquetRecu.masqueBriques & 0x08) != 0);
}
}
}
if (estHote) {
if (ssMultiEtatMatch == 0) {
for (int i = 0; i < 2; i++) {
CarSprint *c = &ssCars[i];
bool bg = (i == 0) ? gLocal : ssMultiClientBtnG;
bool bd = (i == 0) ? dLocal : ssMultiClientBtnD;
if (c->spinTimer > 0) {
c->spinTimer--;
c->angle += 0.35f;
c->vitesse *= 0.985f;
} else {
if (bg && !bd) c->angle -= c->grip;
if (bd && !bg) c->angle += c->grip;
float vitCible = (bg || bd) ? (c->vitMax * 0.90f) : c->vitMax;
c->vitesse += (vitCible - c->vitesse) * 0.08f;
}
float prevX = c->x;
float nextX = c->x + cos(c->angle) * c->vitesse;
float nextY = c->y + sin(c->angle) * c->vitesse;
if (distanceAuCentrePisteSs(nextX, nextY) > SS_DEMI_LARG_PISTE) {
c->vitesse *= 0.80f;
float tx = getWpXSs(c->wpCible);
float ty = getWpYSs(c->wpCible);
float angRetour = atan2(ty - c->y, tx - c->x);
c->x += cos(angRetour) * 1.1f;
c->y += sin(angRetour) * 1.1f;
if (i == 0) sonBuffer = 2;
} else {
c->x = nextX;
c->y = nextY;
}
float wx = getWpXSs(c->wpCible);
float wy = getWpYSs(c->wpCible);
bool wpValide = false;
if (c->wpCible == 0) {
if (((prevX < wx && c->x >= wx) || (c->x >= wx && c->x <= wx + 24.0f)) && abs(c->y - wy) <= SS_DEMI_LARG_PISTE + 2.0f) {
wpValide = true;
}
} else if (hypot(c->x - wx, c->y - wy) < 24.0f) {
wpValide = true;
}
if (wpValide) {
c->wpCible = (c->wpCible + 1) % ssNbWp;
if (c->wpCible == 1) {
c->tour++;
sonBuffer = 1;
if (!ssCleActive) ssCleActive = true;
if (c->tour > SS_MAX_TOURS && ssMultiEtatMatch == 0) {
ssMultiEtatMatch = (i == 0) ? 1 : 2;
initVerrouFinMulti();
if (ssMultiEtatMatch == 1) jouerMelodieVictoire();
else jouerSonGameOver();
}
}
}
if (ssCleActive && hypot(c->x - ssCleX, c->y - ssCleY) < 10.0f) {
ssCleActive = false;
c->vitMax += 0.14f;
c->grip += 0.012f;
sonBuffer = 3;
}
if (c->huileImmunity > 0) c->huileImmunity--;
if (ssHuileActive && c->spinTimer == 0 && c->huileImmunity == 0 && hypot(c->x - ssHuileX, c->y - ssHuileY) < 7.0f) {
c->spinTimer = 16;
c->huileImmunity = 45;
if (c->vitesse < 1.3f) c->vitesse = 1.3f;
sonBuffer = 4;
}
}
float dx = ssCars[1].x - ssCars[0].x;
float dy = ssCars[1].y - ssCars[0].y;
float dist = hypot(dx, dy);
if (dist < 9.5f && dist > 0.01f) {
float push = (9.5f - dist) * 0.5f;
ssCars[0].x -= (dx / dist) * push;
ssCars[0].y -= (dy / dist) * push;
ssCars[1].x += (dx / dist) * push;
ssCars[1].y += (dy / dist) * push;
}
}
if (sonBuffer > 0 && ssMultiEtatMatch == 0) jouerSonEventMulti(sonBuffer);
if (now - dernierEnvoiJeuMs >= 33) {
dernierEnvoiJeuMs = now;
PaquetMulti etat = {};
etat.type = PKT_ETAT_SPRINT;
etat.balleX = ssCars[0].x;
etat.balleY = ssCars[0].y;
etat.raquetteHoteX = ssCars[1].x;
etat.raquetteClientX = ssCars[1].y;
etat.angle0 = ssCars[0].angle;
etat.angle1 = ssCars[1].angle;
etat.scoreHote = (uint8_t)ssCars[0].tour;
etat.scoreClient = (uint8_t)ssCars[1].tour;
etat.finPartie = ssMultiEtatMatch;
etat.sonEvent = sonBuffer;
etat.masqueBriques = (ssMultiCircuit & 0x03) | (ssCleActive ? 0x04 : 0) | (ssHuileActive ? 0x08 : 0);
envoyerPaquetMulti(etat);
}
} else {
if (now - dernierEnvoiJeuMs >= 33) {
dernierEnvoiJeuMs = now;
PaquetMulti inp = {};
inp.type = PKT_INPUT_CLIENT;
inp.btnG = gLocal ? 1 : 0;
inp.btnD = dLocal ? 1 : 0;
envoyerPaquetMulti(inp);
}
}
int monIdx = estHote ? 0 : 1;
int advIdx = estHote ? 1 : 0;
if (ssMultiEtatMatch == 0 && (now - ssLastSonMoteurMs > 85) && (now > finBruitageMs)) {
float vitMoteur = constrain(ssCars[monIdx].vitesse, 1.2f, 3.5f);
jouerSon(95 + (int)(vitMoteur * 45.0f), 15, 18);
ssLastSonMoteurMs = now;
}
int maPos = (ssCars[monIdx].tour > ssCars[advIdx].tour) ? 1 :
((ssCars[monIdx].tour < ssCars[advIdx].tour) ? 2 :
((ssCars[monIdx].wpCible >= ssCars[advIdx].wpCible) ? 1 : 2));
spr.setTextSize(1);
spr.setCursor(4, 7);
spr.setTextColor(estHote ? TFT_CYAN : TFT_YELLOW);
spr.print(estHote ? "F1 CYAN" : "F1 JAUNE");
dessinerCircuitEtPanneauSs(maPos, ssCars[monIdx].tour);
if (ssHuileActive) {
spr.fillCircle((int)ssHuileX, (int)ssHuileY, 5, TFT_BLACK);
spr.drawCircle((int)ssHuileX, (int)ssHuileY, 5, COL_PURPLE);
}
if (ssCleActive) {
dessinerCleAMoletteSs((int)ssCleX, (int)ssCleY, now);
}
dessinerMonoplaceSs(&ssCars[0]);
dessinerMonoplaceSs(&ssCars[1]);
if (ssMultiEtatMatch != 0) {
bool jaiGagne = (estHote && ssMultiEtatMatch == 1) || (!estHote && ssMultiEtatMatch == 2);
spr.fillRoundRect(6, 82, GAME_W - 12, 88, 6, COL_DARKBG);
spr.drawRoundRect(6, 82, GAME_W - 12, 88, 6, jaiGagne ? TFT_GREEN : TFT_RED);
spr.setTextSize(2);
spr.setTextColor(jaiGagne ? TFT_GREEN : TFT_RED);
spr.setCursor(jaiGagne ? 20 : 24, 94);
spr.print(jaiGagne ? "VICTOIRE" : "DEFAITE");
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(32, 118);
spr.print("Circuit "); spr.print(ssMultiCircuit + 1); spr.print("/3");
if (estHote) {
if (verifierActionFinMulti(gLocal, dLocal)) {
spr.setTextColor(COL_ORANGE);
spr.setCursor(10, 140);
spr.print("[G]Menu");
spr.setTextColor(TFT_GREEN);
spr.setCursor(60, 140);
spr.print("[D]Rejouer");
if (dLocal && !gLocal) {
int nextCirc = (ssMultiCircuit + 1) % 3;
PaquetMulti pkt = {};
pkt.type = PKT_REJOUER;
pkt.jeuId = nextCirc;
envoyerPaquetMulti(pkt);
initCourseSuperSprintMulti(nextCirc);
} else if (gLocal && !dLocal) {
envoyerPaquetQuitter();
arreterEspNow();
besoinRelacherGMenu = true;
etatCourant = MENU_CATEGORIE;
}
}
} else {
spr.setTextColor(TFT_CYAN);
spr.setCursor(22, 140);
spr.print("Attente hote...");
}
}
}