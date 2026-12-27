/*
 * Astrobond 2026 - Console multi-jeux (30 jeux) pour T-Display ESP32
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://gnu.org>.
 */

//Version Astrobond 2026
//240x135 T-Display ESP32

//1. Ouvrez le dossier de votre bibliothèque Arduino libraries/TFT_eSPI/.
//2. Éditez le fichier User_Setup_Select.h.
//3. select #include <User_Setups/Setup25_TTGO_T_Display.h>    // Setup file for ESP32 and TTGO T-Display ST7789V SPI bus TFT

#include <SPI.h>
#include <TFT_eSPI.h>
#include <Preferences.h>
#include <nvs_flash.h>
#include <nvs.h>
#include <esp_sleep.h>
#include <WiFi.h>
#include <esp_now.h>

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);
Preferences preferences;

#define TFT_BL 4
#define ADC_PIN 34
#define POWER_PIN 14
#define BTN_G 0
#define BTN_D 35

// Configuration du buzzer passif sur GPIO 32 (API LEDC Core 3.x par broche)
#define BUZZER_PIN 32

#define COL_GREY    0x5AEB
#define COL_LBLUE   0x2D18
#define COL_ORANGE  0xFB60
#define COL_PURPLE  0xFB9B
#define COL_DARKBG  0x0841

const char* VERSION = "V 3.71";

const int GAME_W = 135;
const int GAME_H = 240;
const int TOP_BAR_H = 22;
float tensionBatGlobale = 4.0;
const float FACTEUR_CALIBRATION_DEFAUT = 1.00f;
float facteurCalibration = FACTEUR_CALIBRATION_DEFAUT;
String nomConsole = "Astrobond";

unsigned long debutFactoryResetMenuMs = 0;

enum EtatSysteme {
  MENU_CATEGORIE,
  MENU_ACCUEIL,
  ECRAN_PRE_JEU,
  MENU_MULTI_LOBBY,
  JEU_1943,
  JEU_ARKANOID,
  JEU_ASTEROIDS,
  JEU_BREAKOUT,
  JEU_DARTS,
  JEU_DONKEY,
  JEU_DOODLE,
  JEU_FLAPPY,
  JEU_FROGGER,
  JEU_GALAXIAN,
  JEU_LANDER,
  JEU_PACMAN,
  JEU_PONG,
  JEU_INVADERS,
  JEU_SNAKE,
  JEU_SUPERSPRINT,
  JEU_STUNT,
  JEU_BATTLEZONE,
  JEU_TETRIS,
  JEU_TEMPEST,
  JEU_MISSILECMD,
  JEU_CENTIPEDE,
  JEU_QIX,
  JEU_PINBALL,
  JEU_ZEROVECTOR,
  JEU_PONG_MULTI,
  JEU_ARKANOID_MULTI,
  JEU_SNAKE_MULTI,
  JEU_TETRIS_MULTI,
  JEU_SPRINT_MULTI
};
EtatSysteme etatCourant = MENU_CATEGORIE;
EtatSysteme jeuEnAttente = JEU_BREAKOUT;

int categorieChoisie = 0; // 0 = FACILE, 1 = PLUS DUR, 2 = MULTI 2J
int indexMenu = 0;
int indexJeuMulti = 0;

// --- LISTE 1 : FACILE (10 jeux) ---
const int NB_FACILES = 10;
const char* TITRES_FACILES[NB_FACILES] = {
  "BREAKOUT", "CENTIPEDE", "DARTS", "DOODLE", "FLAPPY",
  "PINBALL", "PONG", "SNAKE", "S.SPRINT", "TETRIS"
};
const EtatSysteme ETATS_FACILES[NB_FACILES] = {
  JEU_BREAKOUT, JEU_CENTIPEDE, JEU_DARTS, JEU_DOODLE, JEU_FLAPPY,
  JEU_PINBALL, JEU_PONG, JEU_SNAKE, JEU_SUPERSPRINT, JEU_TETRIS
};

// --- LISTE 2 : PLUS DUR (15 jeux) ---
const int NB_DIFFICILES = 15;
const char* TITRES_DIFFICILES[NB_DIFFICILES] = {
  "1943", "ARKANOID", "ASTEROIDS", "BATTLEZNE", "D.KONG",
  "FROGGER", "GALAXIAN", "L.LANDER", "MISSILE C", "PAC-MAN",
  "QIX", "S.INVADER", "STUNT 3D", "TEMPEST", "ZEROVECTR"
};
const EtatSysteme ETATS_DIFFICILES[NB_DIFFICILES] = {
  JEU_1943, JEU_ARKANOID, JEU_ASTEROIDS, JEU_BATTLEZONE, JEU_DONKEY,
  JEU_FROGGER, JEU_GALAXIAN, JEU_LANDER, JEU_MISSILECMD, JEU_PACMAN,
  JEU_QIX, JEU_INVADERS, JEU_STUNT, JEU_TEMPEST, JEU_ZEROVECTOR
};

// --- LISTE 3 : MULTI JOUEURS WIFI ESP-NOW (5 jeux) ---
const int NB_MULTI = 5;
const char* TITRES_MULTI[NB_MULTI] = {
  "PONG DUEL", "ARKANOID VS", "SNAKE TRON", "TETRIS VS", "S.SPRINT 2J"
};

int score = 0;
int vies = 3;
bool gameOver = false;
bool recordBattu = false;
unsigned long tempsGameOverMs = 0;
unsigned long tempsComboBoutonsMs = 0;

bool lastBtnG = HIGH;
bool lastBtnD = HIGH;

// Structure et 10 emplacements individuels garantis pour le Top 10 Arcade
const int MAX_TOP_SCORES = 10;
struct EntreeScore {
  char c1;
  char c2;
  char c3;
  int pts;
};
EntreeScore sc0, sc1, sc2, sc3, sc4, sc5, sc6, sc7, sc8, sc9;

EntreeScore getTopItem(int idx) {
  if (idx == 0) return sc0;
  if (idx == 1) return sc1;
  if (idx == 2) return sc2;
  if (idx == 3) return sc3;
  if (idx == 4) return sc4;
  if (idx == 5) return sc5;
  if (idx == 6) return sc6;
  if (idx == 7) return sc7;
  if (idx == 8) return sc8;
  return sc9;
}

void setTopItem(int idx, EntreeScore val) {
  if (idx == 0) sc0 = val;
  else if (idx == 1) sc1 = val;
  else if (idx == 2) sc2 = val;
  else if (idx == 3) sc3 = val;
  else if (idx == 4) sc4 = val;
  else if (idx == 5) sc5 = val;
  else if (idx == 6) sc6 = val;
  else if (idx == 7) sc7 = val;
  else if (idx == 8) sc8 = val;
  else if (idx == 9) sc9 = val;
}

bool initTop10Fait = false;
bool modeSaisieNom = false;
int rangNouveauScore = -1;
int indexLettreSaisie = 0;
int indexCarActuel = 0;
const String LISTE_CARACTERES = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789- ";
const int NB_CARACTERES = 38;

// Gestion de l'économiseur d'énergie
unsigned long dernierAppuiBoutonMs = 0;
int luminositeActuelle = 200;

// Gestion du son, du mode silencieux mémorisé et du verrou de retour au menu
bool modeSilencieux = false;
unsigned long finBruitageMs = 0;
unsigned long debutAppuiMuteMs = 0;
bool muteDejaBascule = false;
bool besoinRelacherGMenu = false;

#define NB_ETOILES_MENU 12
float etoilesX[NB_ETOILES_MENU];
float etoilesY[NB_ETOILES_MENU];
uint16_t etoilesCol[NB_ETOILES_MENU];

// Prototypes des fonctions audio, système et High Scores
void jouerSon(int frequence, int volume, int dureeMs);
void jouerMelodieVictoire();
void jouerSonGameOver();
const char* getPrefixeJeu(EtatSysteme cible);
void chargerTop10(const char* prefixe, EntreeScore* liste);
void sauvegarderTop10(const char* prefixe, EntreeScore* liste);
void effacerTop10(const char* prefixe, EntreeScore* liste);
bool gererEcranGameOver(const char* prefixeCle, EntreeScore* liste, void (*fonctionReset)());
bool verifierQuitterEnPartie();

// Prototypes des jeux solo
void resetArkanoid();    void boucleArkanoid();
void resetAsteroids();   void boucleAsteroids();
void resetBreakout();    void boucleBreakout();
void resetDarts();       void boucleDarts();
void resetDonkey();      void boucleDonkey();
void resetDoodle();      void boucleDoodle();
void resetFlappy();      void boucleFlappy();
void resetFrogger();     void boucleFrogger();
void resetGalaxian();    void boucleGalaxian();
void resetLander();      void boucleLander();
void resetPacman();      void bouclePacman();
void resetPong();        void bouclePong();
void resetInvaders();    void boucleInvaders();
void resetSnake();       void boucleSnake();
void resetTetris();      void boucleTetris();
void reset1943();        void boucle1943();
void resetStunt();       void boucleStunt();
void resetBattlezone();  void boucleBattlezone();
void resetZeroVector();  void boucleZeroVector();
void resetSuperSprint(); void boucleSuperSprint();
void resetTempest();     void boucleTempest();
void resetMissileCmd();  void boucleMissileCmd();
void resetCentipede();   void boucleCentipede();
void resetQix();         void boucleQix();
void resetPinball();     void bouclePinball();

// Prototypes du module Wi-Fi ESP-NOW et des jeux multijoueurs (définis dans multi_espnow.h)
void demarrerEspNow();
void arreterEspNow();
void envoyerPaquetQuitter();
void resetPongMulti();        void bouclePongMulti();
void resetArkanoidMulti();    void boucleArkanoidMulti();
void resetSnakeMulti();       void boucleSnakeMulti();
void resetTetrisMulti();      void boucleTetrisMulti();
void resetSuperSprintMulti(); void boucleSuperSprintMulti();

// Dessine jusqu'à 3 mini-vaisseaux en haut à droite (juste à gauche de la batterie)
void dessinerViesVaisseaux(int nbVies, uint16_t couleur = TFT_WHITE) {
  int maxAff = min(nbVies, 3);
  for (int v = 0; v < maxAff; v++) {
    int vx = 100 - (v * 10); // Positions X = 100, 90, 80
    spr.fillTriangle(vx, 5, vx - 3, 13, vx + 3, 13, couleur);
    spr.drawPixel(vx, 4, TFT_RED);
  }
}

#include "m1943_col.h"
#include "arkanoid_col.h"
#include "asteroids_col.h"
#include "breakout_col.h"
#include "darts_col.h"
#include "donkey_col.h"
#include "doodle_col.h"
#include "flappy_col.h"
#include "frogger_col.h"
#include "galaxian_col.h"
#include "lander_col.h"
#include "pacman_col.h"
#include "supersprint_col.h"
#include "pong_col.h"
#include "invaders_col.h"
#include "snake_col.h"
#include "stunt_col.h"
#include "tetris_col.h"
#include "battlezone_col.h"
#include "zerovector_col.h"
#include "tempest_col.h"
#include "missilecmd_col.h"
#include "centipede_col.h"
#include "qix_col.h"
#include "pinball_col.h"
#include "multi_espnow.h"

void afficherStatsNVS() {
  nvs_stats_t nvs_stats;
  if (nvs_get_stats(NULL, &nvs_stats) == ESP_OK) {
    Serial.printf("NVS -> Utilisees: %d | Libres: %d | Total: %d\n",
                  nvs_stats.used_entries,
                  nvs_stats.free_entries,
                  nvs_stats.total_entries);
  }
}

String construireCleTop10(const char* prefixe, int index) {
  String p = String(prefixe);
  if (p.length() > 12) {
    p = p.substring(0, 12);
  }
  return p + "s" + String(index);
}

void lireAncienTop10(const char* prefixe, EntreeScore* dest) {
  preferences.begin("astro_final", true);
  for (int i = 0; i < MAX_TOP_SCORES; i++) {
    dest[i] = {'-', '-', '-', 0};
    String cle = construireCleTop10(prefixe, i);
    String val = preferences.getString(cle.c_str(), "");
    if (val.length() >= 5 && val.charAt(3) == ':') {
      dest[i].c1 = val.charAt(0);
      dest[i].c2 = val.charAt(1);
      dest[i].c3 = val.charAt(2);
      dest[i].pts = val.substring(4).toInt();
    } else {
      String kp = String(prefixe) + "p" + String(i);
      String kn = String(prefixe) + "n" + String(i);
      dest[i].pts = preferences.getInt(kp.c_str(), 0);
      String nomLu = preferences.getString(kn.c_str(), "---");
      if (nomLu.length() >= 3) {
        dest[i].c1 = nomLu.charAt(0);
        dest[i].c2 = nomLu.charAt(1);
        dest[i].c3 = nomLu.charAt(2);
      }
    }
  }
  preferences.end();
}

void reserverTableauxTop10() {
  EntreeScore vide[MAX_TOP_SCORES];
  for (int i = 0; i < MAX_TOP_SCORES; i++) {
    vide[i] = {'-', '-', '-', 0};
  }
  preferences.begin("astro_bin", false);
  for (int i = 0; i < NB_FACILES; i++) {
    const char* cle = getPrefixeJeu(ETATS_FACILES[i]);
    if (preferences.getBytesLength(cle) != sizeof(vide)) {
preferences.putBytes(cle, vide, sizeof(vide));
}
}
for (int i = 0; i < NB_DIFFICILES; i++) {
const char* cle = getPrefixeJeu(ETATS_DIFFICILES[i]);
if (preferences.getBytesLength(cle) != sizeof(vide)) {
preferences.putBytes(cle, vide, sizeof(vide));
}
}
preferences.end();
}
void migrerAnciensScoresSiBesoin() {
preferences.begin("astro_bin", true);
bool dejaMigre = (preferences.getBytesLength(getPrefixeJeu(ETATS_FACILES[0])) == sizeof(EntreeScore) * MAX_TOP_SCORES);
preferences.end();
if (dejaMigre) return;
EntreeScore sauvegardeFaciles[NB_FACILES][MAX_TOP_SCORES];
EntreeScore sauvegardeDifficiles[NB_DIFFICILES][MAX_TOP_SCORES];
for (int i = 0; i < NB_FACILES; i++) {
lireAncienTop10(getPrefixeJeu(ETATS_FACILES[i]), sauvegardeFaciles[i]);
}
for (int i = 0; i < NB_DIFFICILES; i++) {
lireAncienTop10(getPrefixeJeu(ETATS_DIFFICILES[i]), sauvegardeDifficiles[i]);
}
preferences.begin("astro_col", true);
float calSauv = preferences.getFloat("cal_bat", FACTEUR_CALIBRATION_DEFAUT);
String nomSauv = preferences.getString("nom_console", "Astrobond");
bool muteSauv = preferences.getBool("mute", false);
preferences.end();
nvs_flash_erase();
nvs_flash_init();
facteurCalibration = calSauv;
nomConsole = nomSauv;
modeSilencieux = muteSauv;
preferences.begin("astro_col", false);
preferences.putFloat("cal_bat", facteurCalibration);
preferences.putString("nom_console", nomConsole);
preferences.putBool("mute", modeSilencieux);
preferences.end();
preferences.begin("astro_bin", false);
for (int i = 0; i < NB_FACILES; i++) {
preferences.putBytes(getPrefixeJeu(ETATS_FACILES[i]), sauvegardeFaciles[i], sizeof(EntreeScore) * MAX_TOP_SCORES);
}
for (int i = 0; i < NB_DIFFICILES; i++) {
preferences.putBytes(getPrefixeJeu(ETATS_DIFFICILES[i]), sauvegardeDifficiles[i], sizeof(EntreeScore) * MAX_TOP_SCORES);
}
preferences.end();
Serial.println("Migration NVS terminee : anciens scores, prenom et batterie conserves !");
}
void executerFactoryReset() {
preferences.begin("astro_col", true);
float calSauvegardee = preferences.getFloat("cal_bat", FACTEUR_CALIBRATION_DEFAUT);
String nomSauvegarde = preferences.getString("nom_console", "Astrobond");
preferences.end();
nvs_flash_erase();
nvs_flash_init();
facteurCalibration = calSauvegardee;
nomConsole = nomSauvegarde;
modeSilencieux = false;
preferences.begin("astro_col", false);
preferences.putFloat("cal_bat", facteurCalibration);
preferences.putString("nom_console", nomConsole);
preferences.putBool("mute", false);
preferences.end();
reserverTableauxTop10();
Serial.printf("Factory Reset OK - Calibration conservee : %.4f | Nom : %s\n", facteurCalibration, nomConsole.c_str());
afficherStatsNVS();
}
void jouerSon(int frequence, int volume, int dureeMs) {
if (modeSilencieux || frequence <= 0) {
ledcWriteTone(BUZZER_PIN, 0);
return;
}
int freqAdaptee = frequence;
if (freqAdaptee < 650) {
freqAdaptee = map(freqAdaptee, 80, 650, 550, 1250);
} else {
freqAdaptee = (int)(freqAdaptee * 1.65f);
}
if (freqAdaptee > 4200) freqAdaptee = 4200;
ledcWriteTone(BUZZER_PIN, freqAdaptee);
finBruitageMs = millis() + dureeMs;
}
void gererBruitage() {
if (modeSilencieux || millis() > finBruitageMs) {
ledcWriteTone(BUZZER_PIN, 0);
}
}
void jouerMelodieVictoire() {
if (modeSilencieux) return;
jouerSon(784, 110, 90);  delay(100);
jouerSon(1047, 115, 90); delay(100);
jouerSon(1318, 120, 160); delay(170);
ledcWriteTone(BUZZER_PIN, 0);
}
void jouerSonGameOver() {
if (modeSilencieux) return;
jouerSon(300, 110, 120); delay(130);
jouerSon(220, 110, 120); delay(130);
jouerSon(140, 120, 260); delay(270);
ledcWriteTone(BUZZER_PIN, 0);
}
void chargerTop10(const char* prefixe, EntreeScore* liste) {
EntreeScore tableau[MAX_TOP_SCORES];
for (int i = 0; i < MAX_TOP_SCORES; i++) {
tableau[i] = {'-', '-', '-', 0};
}
preferences.begin("astro_bin", true);
if (preferences.getBytesLength(prefixe) == sizeof(tableau)) {
preferences.getBytes(prefixe, tableau, sizeof(tableau));
}
preferences.end();
for (int i = 0; i < MAX_TOP_SCORES; i++) {
setTopItem(i, tableau[i]);
}
}
void sauvegarderTop10(const char* prefixe, EntreeScore* liste) {
EntreeScore tableau[MAX_TOP_SCORES];
for (int i = 0; i < MAX_TOP_SCORES; i++) {
tableau[i] = getTopItem(i);
}
preferences.begin("astro_bin", false);
EntreeScore actuel[MAX_TOP_SCORES];
bool identique = false;
if (preferences.getBytesLength(prefixe) == sizeof(tableau)) {
preferences.getBytes(prefixe, actuel, sizeof(actuel));
if (memcmp(actuel, tableau, sizeof(tableau)) == 0) {
identique = true;
}
}
if (!identique) {
preferences.putBytes(prefixe, tableau, sizeof(tableau));
}
preferences.end();
}
void effacerTop10(const char* prefixe, EntreeScore* liste) {
EntreeScore vide = {'-', '-', '-', 0};
for (int i = 0; i < MAX_TOP_SCORES; i++) {
setTopItem(i, vide);
}
sauvegarderTop10(prefixe, liste);
}
float lireTensionBrute() {
digitalWrite(POWER_PIN, HIGH);
delay(5);
uint32_t sumMv = 0;
for (int i = 0; i < 32; i++) {
sumMv += analogReadMilliVolts(ADC_PIN);
}
digitalWrite(POWER_PIN, LOW);
return ((float)sumMv / 32.0f / 1000.0f) * 2.0f;
}
float lireTensionBatterie() {
return lireTensionBrute() * facteurCalibration;
}
void executerCalibrationBatterie() {
delay(150);
float vBrut = lireTensionBrute();
float ancienFacteur = facteurCalibration;
if (vBrut > 3.50f && vBrut < 4.60f) {
facteurCalibration = 4.15f / vBrut;
preferences.begin("astro_col", false);
preferences.putFloat("cal_bat", facteurCalibration);
preferences.end();
spr.fillSprite(TFT_BLACK);
spr.drawRect(4, 30, GAME_W - 8, 175, TFT_GREEN);
spr.setTextSize(1);
spr.setTextColor(TFT_GREEN);
spr.setCursor(16, 44);
spr.print("CALIBRATION OK !");
spr.setTextColor(TFT_WHITE);
spr.setCursor(12, 68);
spr.print("Brut lu : "); spr.print(vBrut, 3); spr.print("V");
spr.setCursor(12, 86);
spr.print("Cible   : 4.150V");
spr.setTextColor(COL_GREY);
spr.setCursor(12, 110);
spr.print("Ancien  : "); spr.print(ancienFacteur, 4);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(12, 128);
spr.print("Nouveau : "); spr.print(facteurCalibration, 4);
spr.setTextColor(TFT_CYAN);
spr.setCursor(16, 158);
spr.print("Sauvegarde NVS OK");
spr.pushSprite(0, 0);
jouerMelodieVictoire();
delay(3500);
} else {
spr.fillSprite(TFT_BLACK);
spr.setTextSize(1);
spr.setTextColor(TFT_RED);
spr.setCursor(14, 100);
spr.print("ERREUR TENSION!");
spr.setCursor(14, 118);
spr.print("Debranchez USB");
spr.pushSprite(0, 0);
jouerSonGameOver();
delay(2500);
}
}
void executerPersonnalisationNom() {
const int MAX_LEN_NOM = 10;
const String CHARS_MAJ = "ABCDEFGHIJKLMNOPQRSTUVWXYZ ";
const String CHARS_MIN = "abcdefghijklmnopqrstuvwxyz- ";
auto getJeuChars = [&](int p, const char* b) -> const String& {
if (p == 0 || b[p - 1] == '-' || b[p - 1] == ' ') return CHARS_MAJ;
return CHARS_MIN;
};
auto normaliserCasse = [&](char* b) {
for (int i = 0; i < MAX_LEN_NOM; i++) {
if (b[i] == ' ') continue;
bool doitEtreMaj = (i == 0 || b[i - 1] == '-' || b[i - 1] == ' ');
if (doitEtreMaj) {
if (b[i] >= 'a' && b[i] <= 'z') b[i] = b[i] - 'a' + 'A';
else if (b[i] < 'A' || b[i] > 'Z') b[i] = 'A';
} else {
if (b[i] >= 'A' && b[i] <= 'Z') b[i] = b[i] - 'A' + 'a';
else if (!((b[i] >= 'a' && b[i] <= 'z') || b[i] == '-')) b[i] = ' ';
}
}
};
char buf[MAX_LEN_NOM + 1];
memset(buf, ' ', MAX_LEN_NOM);
buf[MAX_LEN_NOM] = '\0';
for (int i = 0; i < (int)nomConsole.length() && i < MAX_LEN_NOM; i++) {
buf[i] = nomConsole.charAt(i);
}
normaliserCasse(buf);
int pos = 0;
const String& jeuInit = getJeuChars(0, buf);
int idxCar = jeuInit.indexOf(buf[0]);
if (idxCar < 0) idxCar = 0;
while (digitalRead(BTN_G) == LOW || digitalRead(BTN_D) == LOW) {
gererBruitage();
delay(10);
}
delay(100);
unsigned long debutMaintienG = 0;
unsigned long dernierPasG = 0;
unsigned long debutAppuiD = 0;
bool gPrec = HIGH, dPrec = HIGH;
while (true) {
gererBruitage();
unsigned long now = millis();
bool gNow = digitalRead(BTN_G);
bool dNow = digitalRead(BTN_D);
spr.fillSprite(TFT_BLACK);
spr.drawRect(4, 26, GAME_W - 8, 195, TFT_CYAN);
spr.setTextSize(1);
spr.setTextColor(TFT_CYAN);
spr.setCursor(18, 36);
spr.print("PERSONNALISATION");
spr.setTextColor(COL_GREY);
spr.setCursor(14, 54);
spr.print("Prenom (10 car max)");
spr.setTextSize(2);
int startX = (GAME_W - (MAX_LEN_NOM * 12)) / 2;
for (int i = 0; i < MAX_LEN_NOM; i++) {
int cx = startX + i * 12;
int cy = 84;
if (i == pos) {
spr.fillRect(cx - 1, cy - 3, 12, 20, COL_LBLUE);
spr.setTextColor(((now / 200) % 2 == 0) ? TFT_YELLOW : TFT_WHITE);
} else {
spr.setTextColor(TFT_WHITE);
}
spr.setCursor(cx, cy);
spr.print(buf[i]);
}
String apercu = String(buf);
apercu.trim();
if (apercu.length() == 0) apercu = "Astrobond";
spr.setTextSize(1);
spr.setTextColor(COL_ORANGE);
spr.setCursor(14, 118);
spr.print("Apercu: ");
spr.setTextColor(TFT_YELLOW);
spr.print(apercu);
spr.setTextColor(TFT_GREEN);
spr.setCursor(12, 146);
spr.print("[G] Changer lettre");
spr.setTextColor(COL_ORANGE);
spr.setCursor(12, 162);
spr.print("[D court] Suivant");
spr.setTextColor(TFT_CYAN);
spr.setCursor(12, 178);
spr.print("[D long]  Sauver");
spr.setTextColor(COL_GREY);
spr.setCursor(12, 194);
spr.print("[G+D]     Defaut");
spr.pushSprite(0, 0);
if (gNow == LOW && dNow == LOW) {
ledcWriteTone(BUZZER_PIN, 0);
nomConsole = "Astrobond";
preferences.begin("astro_col", false);
preferences.putString("nom_console", nomConsole);
preferences.end();
jouerMelodieVictoire();
delay(400);
return;
}
if (gNow == LOW && dNow == HIGH) {
const String& jeuCourant = getJeuChars(pos, buf);
int nbChars = jeuCourant.length();
if (gPrec == HIGH) {
idxCar = (idxCar + 1) % nbChars;
buf[pos] = jeuCourant.charAt(idxCar);
normaliserCasse(buf);
jouerSon(700, 50, 20);
debutMaintienG = now;
dernierPasG = now;
} else if ((now - debutMaintienG > 400) && (now - dernierPasG > 110)) {
idxCar = (idxCar + 1) % nbChars;
buf[pos] = jeuCourant.charAt(idxCar);
normaliserCasse(buf);
jouerSon(760, 40, 15);
dernierPasG = now;
}
} else {
debutMaintienG = 0;
}
if (dNow == LOW && gNow == HIGH) {
if (dPrec == HIGH) {
debutAppuiD = now;
} else if (debutAppuiD > 0 && (now - debutAppuiD > 700)) {
ledcWriteTone(BUZZER_PIN, 0);
String finalNom = String(buf);
finalNom.trim();
if (finalNom.length() == 0) finalNom = "Astrobond";
nomConsole = finalNom;
preferences.begin("astro_col", false);
preferences.putString("nom_console", nomConsole);
preferences.end();
spr.fillSprite(TFT_BLACK);
spr.drawRect(8, 70, GAME_W - 16, 85, TFT_GREEN);
spr.setTextSize(1);
spr.setTextColor(TFT_GREEN);
spr.setCursor(24, 86);
spr.print("NOM ENREGISTRE");
spr.setTextColor(TFT_YELLOW);
int xNom = max(10, (GAME_W - (int)nomConsole.length() * 6) / 2);
spr.setCursor(xNom, 110);
spr.print(nomConsole);
spr.pushSprite(0, 0);
jouerMelodieVictoire();
delay(1500);
return;
}
} else if (dNow == HIGH && dPrec == LOW && debutAppuiD > 0) {
if (now - debutAppuiD <= 700) {
pos = (pos + 1) % MAX_LEN_NOM;
normaliserCasse(buf);
const String& jeuSuiv = getJeuChars(pos, buf);
idxCar = jeuSuiv.indexOf(buf[pos]);
if (idxCar < 0) idxCar = 0;
jouerSon(950, 60, 35);
}
debutAppuiD = 0;
}
gPrec = gNow;
dPrec = dNow;
delay(15);
}
}
void executerMenuService() {
ledcWriteTone(BUZZER_PIN, 0);
while (digitalRead(BTN_D) == LOW) delay(10);
delay(100);
const int CODE_SECRET[4] = {0, 1, 0, 0}; // 0 = G, 1 = D
int etape = 0;
unsigned long debutCodeMs = millis();
bool gPrec = HIGH, dPrec = HIGH;
bool codeValide = false;
while (millis() - debutCodeMs < 6000) {
gererBruitage();
bool gNow = digitalRead(BTN_G);
bool dNow = digitalRead(BTN_D);
spr.fillSprite(TFT_BLACK);
spr.drawRect(6, 40, GAME_W - 12, 140, TFT_CYAN);
spr.setTextSize(1);
spr.setTextColor(TFT_CYAN);
spr.setCursor(22, 54);
spr.print("MODE SERVICE");
spr.setTextColor(COL_GREY);
spr.setCursor(28, 76);
spr.print("CODE SECRET :");
spr.setTextSize(2);
spr.setCursor(38, 96);
for (int i = 0; i < 4; i++) {
spr.setTextColor(i < etape ? TFT_GREEN : COL_GREY);
spr.print(i < etape ? "*" : "-");
}
spr.setTextSize(1);
spr.setTextColor(COL_ORANGE);
spr.setCursor(16, 132);
spr.print("Brut: ");
spr.print(lireTensionBrute(), 3);
spr.print("V");
spr.pushSprite(0, 0);
int touche = -1;
if (gNow == LOW && gPrec == HIGH) touche = 0;
else if (dNow == LOW && dPrec == HIGH) touche = 1;
gPrec = gNow;
dPrec = dNow;
if (touche != -1) {
if (touche == CODE_SECRET[etape]) {
etape++;
jouerSon(900 + etape * 150, 60, 40);
if (etape >= 4) {
delay(60);
ledcWriteTone(BUZZER_PIN, 0);
codeValide = true;
break;
}
} else {
jouerSon(250, 60, 80);
delay(90);
ledcWriteTone(BUZZER_PIN, 0);
return;
}
}
delay(15);
}
ledcWriteTone(BUZZER_PIN, 0);
if (!codeValide) return;
while (digitalRead(BTN_G) == LOW || digitalRead(BTN_D) == LOW) {
gererBruitage();
delay(10);
}
delay(100);
int choixService = 0;
gPrec = HIGH;
dPrec = HIGH;
unsigned long debutChoixMs = millis();
while (millis() - debutChoixMs < 15000) {
gererBruitage();
bool gNow = digitalRead(BTN_G);
bool dNow = digitalRead(BTN_D);
spr.fillSprite(TFT_BLACK);
spr.drawRect(4, 32, GAME_W - 8, 175, TFT_CYAN);
spr.setTextSize(1);
spr.setTextColor(TFT_CYAN);
spr.setCursor(22, 44);
spr.print("MODE SERVICE");
spr.drawFastHLine(12, 56, GAME_W - 24, COL_GREY);
if (choixService == 0) {
spr.fillRoundRect(10, 68, GAME_W - 20, 26, 4, COL_LBLUE);
spr.setTextColor(TFT_WHITE);
spr.setCursor(16, 77);
spr.print(">CALIB. BATTERIE");
} else {
spr.drawRoundRect(10, 68, GAME_W - 20, 26, 4, COL_GREY);
spr.setTextColor(COL_GREY);
spr.setCursor(20, 77);
spr.print("CALIB. BATTERIE");
}
if (choixService == 1) {
spr.fillRoundRect(10, 104, GAME_W - 20, 26, 4, COL_LBLUE);
spr.setTextColor(TFT_WHITE);
spr.setCursor(16, 113);
spr.print(">PRENOM CONSOLE");
} else {
spr.drawRoundRect(10, 104, GAME_W - 20, 26, 4, COL_GREY);
spr.setTextColor(COL_GREY);
spr.setCursor(20, 113);
spr.print("PRENOM CONSOLE");
}
spr.setTextColor(COL_ORANGE);
spr.setCursor(14, 146);
spr.print("Brut: "); spr.print(lireTensionBrute(), 3); spr.print("V");
spr.setTextColor(TFT_YELLOW);
spr.setCursor(10, 184);
spr.print("[G] Choix  [D] OK");
spr.pushSprite(0, 0);
if (gNow == LOW && gPrec == HIGH) {
choixService = 1 - choixService;
debutChoixMs = millis();
jouerSon(650, 50, 25);
}
if (dNow == LOW && dPrec == HIGH) {
jouerSon(900, 70, 50);
delay(60);
ledcWriteTone(BUZZER_PIN, 0);
if (choixService == 0) executerCalibrationBatterie();
else executerPersonnalisationNom();
return;
}
gPrec = gNow;
dPrec = dNow;
delay(15);
}
ledcWriteTone(BUZZER_PIN, 0);
}
void dessinerIconeSonMenu(int x, int y, bool mute) {
uint16_t col = mute ? TFT_RED : TFT_GREEN;
spr.fillRect(x, y + 3, 2, 4, col);
spr.drawLine(x + 2, y + 3, x + 5, y, col);
spr.drawLine(x + 2, y + 6, x + 5, y + 9, col);
spr.drawFastVLine(x + 5, y, 10, col);
if (mute) {
spr.drawLine(x + 8, y + 2, x + 12, y + 7, TFT_RED);
spr.drawLine(x + 12, y + 2, x + 8, y + 7, TFT_RED);
} else {
spr.drawFastVLine(x + 8, y + 3, 4, TFT_CYAN);
spr.drawFastVLine(x + 10, y + 1, 8, TFT_CYAN);
}
}
void dessinerBarreHaute(float tension) {
spr.fillRect(0, 0, GAME_W, TOP_BAR_H, COL_DARKBG);
spr.drawFastHLine(0, TOP_BAR_H - 1, GAME_W, COL_GREY);
bool enCharge = (tension > 4.23);
int pct = (int)((tension - 3.2) / (4.2 - 3.2) * 100.0);
if (pct > 100) pct = 100;
if (pct < 0) pct = 0;
if (!enCharge && tension > 2.50 && tension < 3.15) {
static unsigned long debutSousTensionMs = 0;
if (debutSousTensionMs == 0) {
debutSousTensionMs = millis();
} else if (millis() - debutSousTensionMs > 3000) {
ledcWriteTone(BUZZER_PIN, 0);
arreterEspNow();
spr.fillSprite(TFT_BLACK);
spr.drawRect(6, 65, GAME_W - 12, 100, TFT_RED);
spr.setTextSize(2);
spr.setTextColor(TFT_RED);
spr.setCursor(16, 78);
spr.print("BATTERIE");
spr.setCursor(32, 100);
spr.print("VIDE !");
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(14, 130);
spr.print("Mise en veille...");
spr.pushSprite(0, 0);
jouerSonGameOver();
delay(1500);
ledcWrite(TFT_BL, 0);
digitalWrite(TFT_BL, LOW);
tft.writecommand(0x10);
delay(50);
esp_deep_sleep_start();
}
}
uint16_t colBat = TFT_GREEN;
bool alerteCritique = false;
if (enCharge) {
colBat = TFT_CYAN;
} else if (pct < 15) {
colBat = TFT_RED;
alerteCritique = true;
} else if (pct < 30) {
colBat = TFT_YELLOW;
}
static unsigned long dernierBipBatMs = 0;
if (alerteCritique && !modeSilencieux) {
if (millis() - dernierBipBatMs > 20000 || dernierBipBatMs == 0) {
dernierBipBatMs = millis();
jouerSon(1200, 60, 45);
}
}
if (etatCourant == MENU_CATEGORIE || etatCourant == MENU_ACCUEIL || etatCourant == ECRAN_PRE_JEU || etatCourant == MENU_MULTI_LOBBY || gameOver) {
spr.setTextColor(alerteCritique ? TFT_RED : TFT_WHITE, COL_DARKBG);
spr.setTextSize(1);
spr.setCursor(74, 7);
spr.print(tension, 2); spr.print("V");
}
bool clignoteOn = ((millis() / 250) % 2 == 0);
uint16_t colContour = (alerteCritique && !clignoteOn) ? TFT_RED : TFT_WHITE;
spr.drawRect(110, 6, 20, 10, colContour);
spr.fillRect(130, 8, 2, 6, colContour);
int wBar = map(pct, 0, 100, 0, 16);
if (enCharge) {
wBar = ((millis() / 350) % 5) * 4;
}
if (alerteCritique) {
if (clignoteOn) {
spr.fillRect(112, 8, max(wBar, 2), 6, TFT_RED);
}
} else if (wBar > 0) {
spr.fillRect(112, 8, wBar, 6, colBat);
}
if (enCharge) {
spr.drawLine(121, 5, 118, 10, TFT_BLACK);
spr.drawFastHLine(118, 10, 5, TFT_BLACK);
spr.drawLine(121, 10, 118, 15, TFT_BLACK);
spr.drawLine(120, 6, 117, 10, TFT_YELLOW);
spr.drawFastHLine(117, 10, 5, TFT_YELLOW);
spr.drawLine(121, 10, 118, 14, TFT_YELLOW);
}
}
void dessinerFuseeMenu(int x, int y) {
int dy = (int)(sin(millis() / 350.0) * 3.0);
y += dy;
spr.fillTriangle(x + 28, y, x + 16, y - 6, x + 16, y + 6, TFT_RED);
spr.fillRect(x, y - 5, 16, 11, TFT_WHITE);
spr.fillCircle(x + 10, y, 2, COL_LBLUE);
spr.fillTriangle(x + 4, y - 5, x - 3, y - 10, x, y - 5, TFT_RED);
spr.fillTriangle(x + 4, y + 5, x - 3, y + 10, x, y + 5, TFT_RED);
if ((millis() / 70) % 2 == 0) {
spr.fillTriangle(x - 1, y - 3, x - 11, y, x - 1, y + 3, COL_ORANGE);
spr.fillTriangle(x - 1, y - 1, x - 6, y, x - 1, y + 1, TFT_YELLOW);
} else {
spr.fillTriangle(x - 1, y - 4, x - 14, y, x - 1, y + 4, TFT_RED);
}
}
struct PartFeuArtifice {
float x, y, vx, vy;
uint16_t col;
int vie;
};
#define MAX_PART_FEU 48
PartFeuArtifice feuParts[MAX_PART_FEU];
bool modeFeuArtifice = false;
bool besoinRelacherFeuArtifice = false;
unsigned long debutFeuArtificeMs = 0;
unsigned long prochainTirFeuMs = 0;
void lancerGerbeFeuArtifice() {
float cx = random(24, GAME_W - 24);
float cy = random(TOP_BAR_H + 22, 115);
const int NB_COLS_FEU = 7;
uint16_t colsFeu[NB_COLS_FEU] = {
TFT_YELLOW, TFT_CYAN, COL_ORANGE, TFT_RED, TFT_GREEN, COL_PURPLE, TFT_WHITE
};
uint16_t colPrincipale = colsFeu[random(0, NB_COLS_FEU)];
uint16_t colSecondaire = colsFeu[random(0, NB_COLS_FEU)];
int crees = 0;
for (int i = 0; i < MAX_PART_FEU && crees < 16; i++) {
if (feuParts[i].vie <= 0) {
float ang = (crees * 2.0f * M_PI / 16.0f) + (random(-15, 16) / 100.0f);
float vit = random(12, 34) / 10.0f;
feuParts[i].x = cx;
feuParts[i].y = cy;
feuParts[i].vx = cos(ang) * vit;
feuParts[i].vy = sin(ang) * vit;
feuParts[i].col = (crees % 2 == 0) ? colPrincipale : colSecondaire;
feuParts[i].vie = random(18, 28);
crees++;
}
}
jouerSon(random(950, 1450), 65, 35);
}
const char* getNomJeuCourant() {
EtatSysteme cible = (etatCourant == ECRAN_PRE_JEU) ? jeuEnAttente : etatCourant;
for (int i = 0; i < NB_FACILES; i++) {
if (ETATS_FACILES[i] == cible) return TITRES_FACILES[i];
}
for (int i = 0; i < NB_DIFFICILES; i++) {
if (ETATS_DIFFICILES[i] == cible) return TITRES_DIFFICILES[i];
}
if (cible == JEU_PONG_MULTI)     return "PONG DUEL";
if (cible == JEU_ARKANOID_MULTI) return "ARKANOID VS";
if (cible == JEU_SNAKE_MULTI)    return "SNAKE TRON";
if (cible == JEU_TETRIS_MULTI)   return "TETRIS VS";
if (cible == JEU_SPRINT_MULTI)   return "S.SPRINT 2J";
return "ARCADE";
}
const char* getPrefixeJeu(EtatSysteme cible) {
switch (cible) {
case JEU_1943:        return "1943";
case JEU_ARKANOID:    return "ark";
case JEU_ASTEROIDS:   return "ast";
case JEU_BATTLEZONE:  return "btlz";
case JEU_BREAKOUT:    return "brk";
case JEU_CENTIPEDE:   return "cent";
case JEU_DARTS:       return "dart";
case JEU_DONKEY:      return "dk";
case JEU_DOODLE:      return "ddl";
case JEU_FLAPPY:      return "flap";
case JEU_FROGGER:     return "frg";
case JEU_GALAXIAN:    return "gal";
case JEU_LANDER:      return "lnd";
case JEU_MISSILECMD:  return "mcmd";
case JEU_PACMAN:      return "pac";
case JEU_PINBALL:     return "pinb";
case JEU_PONG:        return "pong";
case JEU_QIX:         return "qixg";
case JEU_INVADERS:    return "inv";
case JEU_SUPERSPRINT: return "sspr";
case JEU_SNAKE:       return "snk";
case JEU_STUNT:       return "stunt";
case JEU_TEMPEST:     return "temp";
case JEU_TETRIS:      return "tet";
case JEU_ZEROVECTOR:  return "zvec";
default:              return "arcade";
}
}
void ouvrirEcranPreJeu(EtatSysteme cible) {
jeuEnAttente = cible;
chargerTop10(getPrefixeJeu(cible), NULL);
besoinRelacherGMenu = true;
jouerSon(750, 70, 50);
etatCourant = ECRAN_PRE_JEU;
}
void lancerJeuSelectionne(EtatSysteme cible) {
tempsComboBoutonsMs = 0;
initTop10Fait = false;
modeFeuArtifice = false;
modeSaisieNom = false;
jouerSon(900, 80, 80);
etatCourant = cible;
if (cible == JEU_1943)                reset1943();
else if (cible == JEU_ARKANOID)       resetArkanoid();
else if (cible == JEU_ASTEROIDS)      resetAsteroids();
else if (cible == JEU_BATTLEZONE)     resetBattlezone();
else if (cible == JEU_BREAKOUT)       resetBreakout();
else if (cible == JEU_CENTIPEDE)      resetCentipede();
else if (cible == JEU_DARTS)          resetDarts();
else if (cible == JEU_DONKEY)         resetDonkey();
else if (cible == JEU_DOODLE)         resetDoodle();
else if (cible == JEU_FLAPPY)         resetFlappy();
else if (cible == JEU_FROGGER)        resetFrogger();
else if (cible == JEU_GALAXIAN)       resetGalaxian();
else if (cible == JEU_LANDER)         resetLander();
else if (cible == JEU_MISSILECMD)     resetMissileCmd();
else if (cible == JEU_PACMAN)         resetPacman();
else if (cible == JEU_PINBALL)        resetPinball();
else if (cible == JEU_PONG)           resetPong();
else if (cible == JEU_QIX)            resetQix();
else if (cible == JEU_INVADERS)       resetInvaders();
else if (cible == JEU_SUPERSPRINT)    resetSuperSprint();
else if (cible == JEU_SNAKE)          resetSnake();
else if (cible == JEU_STUNT)          resetStunt();
else if (cible == JEU_TEMPEST)        resetTempest();
else if (cible == JEU_TETRIS)         resetTetris();
else if (cible == JEU_ZEROVECTOR)     resetZeroVector();
else if (cible == JEU_PONG_MULTI)     resetPongMulti();
else if (cible == JEU_ARKANOID_MULTI) resetArkanoidMulti();
else if (cible == JEU_SNAKE_MULTI)    resetSnakeMulti();
else if (cible == JEU_TETRIS_MULTI)   resetTetrisMulti();
else if (cible == JEU_SPRINT_MULTI)   resetSuperSprintMulti();
}
bool gererEcranGameOver(const char* prefixeCle, EntreeScore* liste, void (*fonctionReset)()) {
ledcWriteTone(BUZZER_PIN, 0);
static unsigned long dernierChangementLettreMs = 0;
static unsigned long debutMaintienGMs = 0;
static unsigned long derniereValidationMs = 0;
static bool besoinRelacherBoutons = false;
static char saisieC1 = 'A';
static char saisieC2 = 'A';
static char saisieC3 = 'A';
if (!initTop10Fait) {
initTop10Fait = true;
rangNouveauScore = -1;
modeSaisieNom = false;
modeFeuArtifice = false;
besoinRelacherFeuArtifice = false;
dernierChangementLettreMs = 0;
debutMaintienGMs = 0;
derniereValidationMs = 0;
besoinRelacherBoutons = true;
chargerTop10(prefixeCle, liste);
int posInsertion = -1;
for (int i = 0; i < MAX_TOP_SCORES; i++) {
if (score > 0 && score >= getTopItem(i).pts) {
posInsertion = i;
break;
}
}
if (posInsertion != -1) {
for (int k = MAX_TOP_SCORES - 1; k > posInsertion; k--) {
setTopItem(k, getTopItem(k - 1));
}
EntreeScore nouveau = { 'N', 'E', 'W', score };
setTopItem(posInsertion, nouveau);
rangNouveauScore = posInsertion;
sauvegarderTop10(prefixeCle, liste);
indexLettreSaisie = 0;
indexCarActuel = 0;
saisieC1 = 'A';
saisieC2 = 'A';
saisieC3 = 'A';
if (posInsertion == 0) {
modeFeuArtifice = true;
besoinRelacherFeuArtifice = true;
debutFeuArtificeMs = millis();
prochainTirFeuMs = millis() + 250;
for (int i = 0; i < MAX_PART_FEU; i++) feuParts[i].vie = 0;
lancerGerbeFeuArtifice();
} else {
modeSaisieNom = true;
}
jouerMelodieVictoire();
}
}
static bool gStable = false, dStable = false;
static bool gBrutPrev = false, dBrutPrev = false;
static unsigned long lastChG = 0, lastChD = 0;
unsigned long nowGO = millis();
bool gBrut = (digitalRead(BTN_G) == LOW);
bool dBrut = (digitalRead(BTN_D) == LOW);
if (gBrut != gBrutPrev) { lastChG = nowGO; gBrutPrev = gBrut; }
else if (nowGO - lastChG >= 35) gStable = gBrut;
if (dBrut != dBrutPrev) { lastChD = nowGO; dBrutPrev = dBrut; }
else if (nowGO - lastChD >= 35) dStable = dBrut;
bool g = gStable;
bool d = dStable;
bool verrou = (millis() - tempsGameOverMs < 200);
if (modeFeuArtifice) {
unsigned long maintenant = millis();
if (maintenant >= prochainTirFeuMs) {
lancerGerbeFeuArtifice();
prochainTirFeuMs = maintenant + random(420, 750);
}
for (int i = 0; i < MAX_PART_FEU; i++) {
if (feuParts[i].vie > 0) {
float prevX = feuParts[i].x;
float prevY = feuParts[i].y;
feuParts[i].x += feuParts[i].vx;
feuParts[i].y += feuParts[i].vy;
feuParts[i].vx *= 0.96f;
feuParts[i].vy = feuParts[i].vy * 0.96f + 0.06f;
feuParts[i].vie--;
spr.drawLine((int)prevX, (int)prevY, (int)feuParts[i].x, (int)feuParts[i].y, feuParts[i].col);
if (feuParts[i].vie > 8) {
spr.fillCircle((int)feuParts[i].x, (int)feuParts[i].y, 1, TFT_WHITE);
}
}
}
if ((maintenant / 180) % 2 == 0) {
spr.setTextSize(2);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(20, 118);
spr.print("NEW HIGH");
spr.setTextColor(TFT_CYAN);
spr.setCursor(32, 140);
spr.print("SCORE!");
} else {
spr.setTextSize(2);
spr.setTextColor(COL_ORANGE);
spr.setCursor(20, 118);
spr.print("NEW HIGH");
spr.setTextColor(TFT_WHITE);
spr.setCursor(32, 140);
spr.print("SCORE!");
}
spr.setTextSize(2);
spr.setTextColor(TFT_GREEN);
spr.setCursor(36, 170);
spr.print(score);
if (besoinRelacherFeuArtifice) {
if (!g && !d) besoinRelacherFeuArtifice = false;
} else {
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(16, 214);
spr.print("[G/D] Enregistrer");
if (g || d || (maintenant - debutFeuArtificeMs > 5500)) {
jouerSon(950, 70, 50);
modeFeuArtifice = false;
modeSaisieNom = true;
besoinRelacherBoutons = true;
tempsGameOverMs = millis();
}
}
return false;
}
if (modeSaisieNom) {
spr.setTextSize(2);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(10, 32);
spr.print("NEW TOP 10");
spr.setTextSize(1);
spr.setTextColor(TFT_CYAN);
spr.setCursor(28, 56);
spr.print("SCORE : "); spr.setTextColor(TFT_WHITE); spr.print(score);
spr.setTextColor(COL_GREY);
spr.setCursor(8, 76);
spr.print("ENTREZ VOS 3 LETTRES");
spr.setTextSize(3);
for (int i = 0; i < 3; i++) {
int lx = 28 + (i * 30);
int ly = 102;
if (i == indexLettreSaisie) {
spr.fillRoundRect(lx - 4, ly - 4, 24, 30, 4, COL_LBLUE);
spr.setTextColor(((millis() / 200) % 2 == 0) ? TFT_YELLOW : TFT_WHITE);
} else {
spr.setTextColor(TFT_WHITE);
}
spr.setCursor(lx, ly);
char lettreAff = (i == 0) ? saisieC1 : ((i == 1) ? saisieC2 : saisieC3);
spr.print(lettreAff);
}
spr.setTextSize(1);
spr.setTextColor(TFT_GREEN);
spr.setCursor(14, 152);
spr.print("[G] Changer lettre");
spr.setTextColor(COL_ORANGE);
spr.setCursor(14, 168);
spr.print("[D] Valider lettre");
if (indexLettreSaisie > 0) {
spr.setTextColor(TFT_CYAN);
spr.setCursor(14, 184);
spr.print("[G+D] Retour lettre");
}
if (!verrou) {
unsigned long maintenant = millis();
if (besoinRelacherBoutons) {
if (!g && !d) besoinRelacherBoutons = false;
} else if (g && d) {
if (indexLettreSaisie > 0) {
indexLettreSaisie--;
char lettreCible = (indexLettreSaisie == 0) ? saisieC1 : saisieC2;
int idxTrouve = LISTE_CARACTERES.indexOf(lettreCible);
indexCarActuel = (idxTrouve >= 0) ? idxTrouve : 0;
jouerSon(480, 60, 45);
}
besoinRelacherBoutons = true;
debutMaintienGMs = 0;
} else {
if (g) {
if (debutMaintienGMs == 0) {
indexCarActuel = (indexCarActuel + 1) % NB_CARACTERES;
char c = LISTE_CARACTERES.charAt(indexCarActuel);
if (indexLettreSaisie == 0) saisieC1 = c;
else if (indexLettreSaisie == 1) saisieC2 = c;
else saisieC3 = c;
jouerSon(700, 50, 25);
debutMaintienGMs = maintenant;
dernierChangementLettreMs = maintenant;
} else if ((maintenant - debutMaintienGMs > 400) && (maintenant - dernierChangementLettreMs > 150)) {
indexCarActuel = (indexCarActuel + 1) % NB_CARACTERES;
char c = LISTE_CARACTERES.charAt(indexCarActuel);
if (indexLettreSaisie == 0) saisieC1 = c;
else if (indexLettreSaisie == 1) saisieC2 = c;
else saisieC3 = c;
jouerSon(750, 40, 15);
dernierChangementLettreMs = maintenant;
}
} else {
debutMaintienGMs = 0;
}
if (d && (maintenant - derniereValidationMs > 280)) {
derniereValidationMs = maintenant;
jouerSon(950, 70, 50);
indexLettreSaisie++;
besoinRelacherBoutons = true;
if (indexLettreSaisie >= 3) {
if (rangNouveauScore >= 0 && rangNouveauScore < MAX_TOP_SCORES) {
EntreeScore maj = { saisieC1, saisieC2, saisieC3, score };
setTopItem(rangNouveauScore, maj);
sauvegarderTop10(prefixeCle, liste);
}
modeSaisieNom = false;
tempsGameOverMs = millis();
} else {
char lettreSuiv = (indexLettreSaisie == 1) ? saisieC2 : saisieC3;
int idxTrouve = LISTE_CARACTERES.indexOf(lettreSuiv);
indexCarActuel = (idxTrouve >= 0) ? idxTrouve : 0;
}
}
}
}
return false;
}
spr.setTextSize(1);
spr.setTextColor(TFT_RED);
spr.setCursor(10, 26);
spr.print("GAME OVER");
spr.setTextColor(TFT_WHITE);
spr.setCursor(74, 26);
spr.print("SCR:"); spr.print(score);
spr.drawFastHLine(4, 37, GAME_W - 8, COL_ORANGE);
String titreTop = "- TOP 10 " + String(getNomJeuCourant()) + " -";
int xTitreTop = max(2, (GAME_W - ((int)titreTop.length() * 6)) / 2);
spr.setTextColor(TFT_CYAN);
spr.setCursor(xTitreTop, 41);
spr.print(titreTop);
for (int i = 0; i < MAX_TOP_SCORES; i++) {
EntreeScore item = getTopItem(i);
int yRow = 54 + (i * 14);
bool estNouveau = (i == rangNouveauScore);
if (estNouveau) {
spr.fillRect(4, yRow - 1, GAME_W - 8, 11, COL_DARKBG);
spr.setTextColor(TFT_YELLOW);
} else if (i == 0) {
spr.setTextColor(TFT_GREEN);
} else {
spr.setTextColor(item.pts > 0 ? TFT_WHITE : COL_GREY);
}
spr.setCursor(8, yRow);
if (i + 1 < 10) spr.print(" ");
spr.print(i + 1);
spr.print(". ");
spr.print(item.c1);
spr.print(item.c2);
spr.print(item.c3);
spr.setCursor(68, yRow);
if (item.pts < 100000) spr.print(" ");
if (item.pts < 10000)  spr.print(" ");
if (item.pts < 1000)   spr.print(" ");
if (item.pts < 100)    spr.print(" ");
if (item.pts < 10)     spr.print(" ");
spr.print(item.pts);
}
spr.drawFastHLine(4, 196, GAME_W - 8, COL_GREY);
spr.setTextColor(COL_ORANGE);
spr.setCursor(6, 201);
spr.print("[G] Menu");
spr.setTextColor(TFT_GREEN);
spr.setCursor(62, 201);
spr.print("[D] Rejouer");
spr.setTextColor(COL_GREY);
spr.setCursor(14, 214);
spr.print("[G+D 3s] Reset Top10");
static bool resetTop10DejaFait = false;
static bool gEnfonceTop = false;
static bool dEnfonceTop = false;
if (!verrou) {
if (besoinRelacherBoutons) {
if (!g && !d) {
besoinRelacherBoutons = false;
resetTop10DejaFait = false;
gEnfonceTop = false;
dEnfonceTop = false;
}
} else if (g && d) {
gEnfonceTop = false;
dEnfonceTop = false;
if (!resetTop10DejaFait) {
if (tempsComboBoutonsMs == 0) {
tempsComboBoutonsMs = millis();
} else {
unsigned long dureeAppui = millis() - tempsComboBoutonsMs;
int largeurBarre = map((int)dureeAppui, 0, 3000, 0, 111);
if (largeurBarre > 111) largeurBarre = 111;
spr.drawRect(12, 226, 111, 5, COL_GREY);
spr.fillRect(12, 226, largeurBarre, 5, TFT_RED);
if (dureeAppui >= 3000) {
effacerTop10(prefixeCle, liste);
rangNouveauScore = -1;
recordBattu = false;
jouerSon(1500, 90, 120);
tempsComboBoutonsMs = 0;
resetTop10DejaFait = true;
besoinRelacherBoutons = true;
}
}
}
} else {
tempsComboBoutonsMs = 0;
if (resetTop10DejaFait) {
if (!g && !d) resetTop10DejaFait = false;
return false;
}
if (d && !g) dEnfonceTop = true;
if (g && !d) gEnfonceTop = true;
if (dEnfonceTop && !d) {
dEnfonceTop = false;
jouerSon(800, 70, 80);
initTop10Fait = false;
fonctionReset();
return true;
}
if (gEnfonceTop && !g) {
gEnfonceTop = false;
jouerSon(500, 60, 60);
initTop10Fait = false;
besoinRelacherGMenu = true;
etatCourant = MENU_ACCUEIL;
return true;
}
}
}
return false;
}
bool verifierQuitterEnPartie() {
unsigned long delaiQuitter = (etatCourant == JEU_STUNT) ? 5000 : 2500;
if (digitalRead(BTN_G) == LOW && digitalRead(BTN_D) == LOW) {
if (tempsComboBoutonsMs == 0) tempsComboBoutonsMs = millis();
else if (millis() - tempsComboBoutonsMs > delaiQuitter) {
ledcWriteTone(BUZZER_PIN, 0);
initTop10Fait = false;
modeFeuArtifice = false;
modeSaisieNom = false;
besoinRelacherGMenu = true;
if (etatCourant == JEU_PONG_MULTI || etatCourant == JEU_ARKANOID_MULTI ||
etatCourant == JEU_SNAKE_MULTI || etatCourant == JEU_TETRIS_MULTI ||
etatCourant == JEU_SPRINT_MULTI) {
envoyerPaquetQuitter();
arreterEspNow();
etatCourant = MENU_CATEGORIE;
} else {
etatCourant = MENU_ACCUEIL;
}
tempsComboBoutonsMs = 0;
delay(250);
return true;
}
} else {
tempsComboBoutonsMs = 0;
}
return false;
}
void setup() {
Serial.begin(115200);
pinMode(TFT_BL, OUTPUT);
digitalWrite(TFT_BL, LOW);
pinMode(BTN_G, INPUT_PULLUP);
pinMode(BTN_D, INPUT);
pinMode(POWER_PIN, OUTPUT);
analogSetAttenuation(ADC_11db);
ledcAttach(BUZZER_PIN, 1000, 8);
ledcWriteTone(BUZZER_PIN, 0);
tft.init();
digitalWrite(TFT_BL, LOW);
tft.setRotation(0);
tft.fillScreen(TFT_BLACK);
spr.createSprite(GAME_W, GAME_H);
spr.setSwapBytes(true);
spr.fillSprite(TFT_BLACK);
spr.pushSprite(0, 0);
const int NB_COLS_MENU = 4;
uint16_t cols[NB_COLS_MENU] = {TFT_WHITE, TFT_CYAN, TFT_YELLOW, COL_PURPLE};
for (int i = 0; i < NB_ETOILES_MENU; i++) {
etoilesX[i] = random(4, GAME_W - 4);
etoilesY[i] = random(TOP_BAR_H + 5, GAME_H - 5);
etoilesCol[i] = cols[random(0, NB_COLS_MENU)];
}
migrerAnciensScoresSiBesoin();
reserverTableauxTop10();
preferences.begin("astro_col", true);
modeSilencieux = preferences.getBool("mute", false);
facteurCalibration = preferences.getFloat("cal_bat", FACTEUR_CALIBRATION_DEFAUT);
nomConsole = preferences.getString("nom_console", "Astrobond");
preferences.end();
delay(80);
ledcAttach(TFT_BL, 5000, 8);
ledcWrite(TFT_BL, 200);
luminositeActuelle = 200;
dernierAppuiBoutonMs = millis();
jouerSon(1000, 80, 120);
if (digitalRead(BTN_G) == LOW && digitalRead(BTN_D) == LOW) {
unsigned long debutResetUsine = millis();
bool annule = false;
while (millis() - debutResetUsine < 5000) {
if (digitalRead(BTN_G) == HIGH || digitalRead(BTN_D) == HIGH) {
annule = true;
break;
}
unsigned long ecoule = millis() - debutResetUsine;
int wBarre = map((int)ecoule, 0, 5000, 0, 111);
if (wBarre > 111) wBarre = 111;
spr.fillSprite(TFT_BLACK);
spr.drawRect(4, 50, GAME_W - 8, 120, TFT_RED);
spr.setTextSize(2);
spr.setTextColor(TFT_RED);
spr.setCursor(18, 64);
spr.print("FACTORY");
spr.setCursor(28, 86);
spr.print("RESET");
spr.setTextSize(1);
spr.setTextColor(TFT_WHITE);
spr.setCursor(14, 116);
spr.print("Maintenir G+D...");
spr.drawRect(12, 134, 111, 8, COL_GREY);
spr.fillRect(12, 134, wBarre, 8, TFT_RED);
spr.pushSprite(0, 0);
delay(20);
}
if (!annule) {
executerFactoryReset();
spr.fillSprite(TFT_BLACK);
spr.setTextSize(2);
spr.setTextColor(TFT_GREEN);
spr.setCursor(16, 100);
spr.print("MEMOIRE");
spr.setCursor(28, 122);
spr.print("VIERGE!");
spr.pushSprite(0, 0);
jouerMelodieVictoire();
delay(800);
}
}
afficherStatsNVS();
}
void loop() {
gererBruitage();
static float tensionBat = 4.0;
static unsigned long lastBatMs = 0;
if (millis() - lastBatMs > 3000 || lastBatMs == 0) {
tensionBat = lireTensionBatterie();
tensionBatGlobale = tensionBat;
lastBatMs = millis();
}
static bool curG = HIGH, curD = HIGH;
static bool brutG_prev = HIGH, brutD_prev = HIGH;
static unsigned long lastChangeGMs = 0, lastChangeDMs = 0;
unsigned long nowLoop = millis();
bool brutG = digitalRead(BTN_G);
bool brutD = digitalRead(BTN_D);
if (brutG != brutG_prev) {
lastChangeGMs = nowLoop;
brutG_prev = brutG;
} else if (nowLoop - lastChangeGMs >= 35) {
curG = brutG;
}
if (brutD != brutD_prev) {
lastChangeDMs = nowLoop;
brutD_prev = brutD;
} else if (nowLoop - lastChangeDMs >= 35) {
curD = brutD;
}
if (curG == LOW || curD == LOW) {
dernierAppuiBoutonMs = millis();
if (luminositeActuelle != 200) {
luminositeActuelle = 200;
ledcWrite(TFT_BL, luminositeActuelle);
}
} else if ((etatCourant == MENU_CATEGORIE || etatCourant == MENU_ACCUEIL || etatCourant == ECRAN_PRE_JEU || gameOver) && (millis() - dernierAppuiBoutonMs > 10000)) {
if (luminositeActuelle != 30) {
luminositeActuelle = 30;
ledcWrite(TFT_BL, luminositeActuelle);
}
}
spr.fillSprite(TFT_BLACK);
dessinerBarreHaute(tensionBat);
if (etatCourant == MENU_CATEGORIE) {
dessinerIconeSonMenu(6, 6, modeSilencieux);
for (int i = 0; i < NB_ETOILES_MENU; i++) {
etoilesX[i] -= 0.6;
if (etoilesX[i] < 2) {
etoilesX[i] = GAME_W - 3;
etoilesY[i] = random(TOP_BAR_H + 5, GAME_H - 10);
}
spr.drawPixel((int)etoilesX[i], (int)etoilesY[i], etoilesCol[i]);
}
dessinerFuseeMenu(22, 44);
spr.setTextSize(2);
spr.setTextColor(COL_ORANGE);
spr.setCursor(62, 37);
spr.print("X");
spr.setTextColor(TFT_YELLOW);
spr.print(NB_FACILES + NB_DIFFICILES + NB_MULTI);
spr.setTextSize(1);
spr.setTextColor(COL_GREY);
spr.setCursor(99, 44);
spr.print(VERSION);
spr.setTextSize(2);
spr.setTextColor(TFT_CYAN);
int xTitre = max(2, (GAME_W - ((int)nomConsole.length() * 12)) / 2);
spr.setCursor(xTitre, 64);
spr.print(nomConsole);
spr.drawFastHLine(14, 83, 107, COL_ORANGE);
if (categorieChoisie == 0) {
spr.fillRoundRect(8, 95, 119, 26, 5, COL_LBLUE);
spr.setTextColor(TFT_WHITE);
spr.setTextSize(2);
spr.setCursor(18, 101);
spr.print(">FACILE");
} else {
spr.drawRoundRect(8, 95, 119, 26, 5, COL_GREY);
spr.setTextColor(COL_GREY);
spr.setTextSize(2);
spr.setCursor(30, 101);
spr.print("FACILE");
}
if (categorieChoisie == 1) {
spr.fillRoundRect(8, 129, 119, 26, 5, COL_LBLUE);
spr.setTextColor(TFT_WHITE);
spr.setTextSize(2);
spr.setCursor(12, 135);
spr.print(">PLUS DUR");
} else {
spr.drawRoundRect(8, 129, 119, 26, 5, COL_GREY);
spr.setTextColor(COL_GREY);
spr.setTextSize(2);
spr.setCursor(22, 135);
spr.print("PLUS DUR");
}
if (categorieChoisie == 2) {
spr.fillRoundRect(8, 163, 119, 26, 5, COL_ORANGE);
spr.setTextColor(TFT_WHITE);
spr.setTextSize(2);
spr.setCursor(12, 169);
spr.print(">MULTI 2J");
} else {
spr.drawRoundRect(8, 163, 119, 26, 5, COL_GREY);
spr.setTextColor(TFT_YELLOW);
spr.setTextSize(2);
spr.setCursor(22, 169);
spr.print("MULTI 2J");
}
if (curG == LOW && curD == LOW) {
if (debutFactoryResetMenuMs == 0) debutFactoryResetMenuMs = millis();
unsigned long dureeReset = millis() - debutFactoryResetMenuMs;
spr.setTextSize(1);
spr.setTextColor(TFT_RED);
spr.setCursor(14, 217);
spr.print("FACTORY RESET : ");
spr.print((10000 - (int)dureeReset) / 1000 + 1);
spr.print("s");
int wBar = constrain(map((int)dureeReset, 0, 10000, 0, 111), 0, 111);
spr.drawRect(12, 228, 111, 6, COL_GREY);
spr.fillRect(12, 228, wBar, 6, TFT_RED);
debutAppuiMuteMs = millis();
muteDejaBascule = true;
if (dureeReset >= 10000) {
executerFactoryReset();
spr.fillSprite(TFT_BLACK);
spr.setTextSize(2);
spr.setTextColor(TFT_GREEN);
spr.setCursor(16, 100); spr.print("MEMOIRE");
spr.setCursor(28, 122); spr.print("VIERGE!");
spr.pushSprite(0, 0);
jouerMelodieVictoire();
delay(1000);
while (digitalRead(BTN_G) == LOW || digitalRead(BTN_D) == LOW) delay(20);
debutFactoryResetMenuMs = 0;
besoinRelacherGMenu = true;
}
} else {
debutFactoryResetMenuMs = 0;
spr.setTextSize(1);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(7, 213);
spr.print("[G] Mode   [D] Entrer");
{
const char* sig = "by Astrobond";
int sigLen = 12;
int xSig = GAME_W - (sigLen * 6) - 6;
int ySig = 226;
spr.setTextColor(COL_GREY);
spr.setCursor(xSig, ySig);
spr.print(sig);
for (int row = 0; row < 8; row++) {
int shift = (7 - row) / 3;
if (shift > 0) {
for (int col = sigLen * 6; col >= 0; col--) {
uint16_t px = spr.readPixel(xSig + col, ySig + row);
spr.drawPixel(xSig + col + shift, ySig + row, px);
if (col < shift) spr.drawPixel(xSig + col, ySig + row, TFT_BLACK);
}
}
}
}
if (besoinRelacherGMenu) {
if (curG == HIGH && curD == HIGH) besoinRelacherGMenu = false;
} else if (curG == LOW) {
if (lastBtnG == HIGH) {
debutAppuiMuteMs = millis();
muteDejaBascule = false;
} else if (!muteDejaBascule && (millis() - debutAppuiMuteMs > 900)) {
modeSilencieux = !modeSilencieux;
muteDejaBascule = true;
preferences.begin("astro_col", false);
preferences.putBool("mute", modeSilencieux);
preferences.end();
if (!modeSilencieux) jouerSon(950, 80, 90);
else ledcWriteTone(BUZZER_PIN, 0);
}
} else if (lastBtnG == LOW) {
if (!muteDejaBascule) {
categorieChoisie = (categorieChoisie + 1) % 3;
jouerSon(650, 50, 25);
}
}
static unsigned long debutAppuiSecretDMs = 0;
if (!besoinRelacherGMenu && curD == LOW && curG == HIGH) {
if (lastBtnD == HIGH) {
debutAppuiSecretDMs = millis();
} else if (debutAppuiSecretDMs > 0 && (millis() - debutAppuiSecretDMs > 4000)) {
debutAppuiSecretDMs = 0;
executerMenuService();
tensionBat = lireTensionBatterie();
tensionBatGlobale = tensionBat;
besoinRelacherGMenu = true;
}
} else if (!besoinRelacherGMenu && curD == HIGH && lastBtnD == LOW) {
if (debutAppuiSecretDMs > 0 && (millis() - debutAppuiSecretDMs < 1000)) {
besoinRelacherGMenu = true;
jouerSon(900, 80, 60);
if (categorieChoisie == 2) {
indexJeuMulti = 0;
demarrerEspNow();
etatCourant = MENU_MULTI_LOBBY;
} else {
indexMenu = 0;
etatCourant = MENU_ACCUEIL;
}
}
debutAppuiSecretDMs = 0;
} else if (curD == HIGH) {
debutAppuiSecretDMs = 0;
}
}
} else if (etatCourant == MENU_MULTI_LOBBY) {
gererLobbyMulti(curG, curD);
} else if (etatCourant == MENU_ACCUEIL) {
int nbCourant = (categorieChoisie == 0) ? NB_FACILES : NB_DIFFICILES;
const char** titresCourants = (categorieChoisie == 0) ? TITRES_FACILES : TITRES_DIFFICILES;
const EtatSysteme* etatsCourants = (categorieChoisie == 0) ? ETATS_FACILES : ETATS_DIFFICILES;
dessinerIconeSonMenu(6, 6, modeSilencieux);
for (int i = 0; i < NB_ETOILES_MENU; i++) {
etoilesX[i] -= 0.6;
if (etoilesX[i] < 2) {
etoilesX[i] = GAME_W - 3;
etoilesY[i] = random(TOP_BAR_H + 5, GAME_H - 10);
}
spr.drawPixel((int)etoilesX[i], (int)etoilesY[i], etoilesCol[i]);
}
dessinerFuseeMenu(22, 46);
spr.setTextSize(2);
spr.setTextColor(COL_ORANGE);
spr.setCursor(62, 39);
spr.print("X");
spr.setTextColor(TFT_YELLOW);
spr.print(nbCourant);
spr.setTextSize(2);
spr.setTextColor(TFT_CYAN);
spr.setCursor(18, 68);
spr.print((categorieChoisie == 0) ? "FACILE" : "PLUS DUR");
spr.drawFastHLine(14, 87, 107, COL_ORANGE);
int debut = indexMenu - 2;
if (debut < 0) debut = 0;
if (debut > nbCourant - 5) debut = nbCourant - 5;
for (int r = 0; r < 5; r++) {
int idx = debut + r;
int yPos = 98 + (r * 22);
if (idx == indexMenu) {
spr.fillRoundRect(8, yPos - 3, 119, 19, 4, COL_LBLUE);
spr.setTextColor(TFT_WHITE);
spr.setTextSize(2);
spr.setCursor(14, yPos - 1);
spr.print(">"); spr.print(titresCourants[idx]);
} else {
spr.setTextColor(COL_GREY);
spr.setTextSize(2);
spr.setCursor(26, yPos - 1);
spr.print(titresCourants[idx]);
}
}
spr.setTextSize(1);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(7, 214);
spr.print("[G] Choix  [D] Jouer");
spr.setTextColor(COL_GREY);
spr.setCursor(16, 226);
spr.print("[G long] Retour");
if (besoinRelacherGMenu) {
if (curG == HIGH && curD == HIGH) besoinRelacherGMenu = false;
} else if (curG == LOW) {
if (lastBtnG == HIGH) {
debutAppuiMuteMs = millis();
muteDejaBascule = false;
} else if (!muteDejaBascule && (millis() - debutAppuiMuteMs > 800)) {
muteDejaBascule = true;
besoinRelacherGMenu = true;
jouerSon(500, 60, 50);
etatCourant = MENU_CATEGORIE;
}
} else if (lastBtnG == LOW) {
if (!muteDejaBascule) {
indexMenu = (indexMenu + 1) % nbCourant;
jouerSon(600, 50, 25);
}
}
if (!besoinRelacherGMenu && curD == LOW && lastBtnD == HIGH) {
ouvrirEcranPreJeu(etatsCourants[indexMenu]);
}
} else if (etatCourant == ECRAN_PRE_JEU) {
spr.setTextSize(2);
spr.setTextColor(TFT_YELLOW);
String nomJeu = String(getNomJeuCourant());
int xNom = max(2, (GAME_W - ((int)nomJeu.length() * 12)) / 2);
spr.setCursor(xNom, 25);
spr.print(nomJeu);
spr.drawFastHLine(4, 42, GAME_W - 8, COL_ORANGE);
spr.setTextSize(1);
spr.setTextColor(TFT_CYAN);
const char* sousTitre = "- TOP 10 SCORES -";
int xSousTitre = (GAME_W - ((int)strlen(sousTitre) * 6)) / 2;
spr.setCursor(xSousTitre, 46);
spr.print(sousTitre);
for (int i = 0; i < MAX_TOP_SCORES; i++) {
EntreeScore item = getTopItem(i);
int yRow = 58 + (i * 14);
if (i == 0 && item.pts > 0) {
spr.fillRect(4, yRow - 1, GAME_W - 8, 11, COL_DARKBG);
spr.setTextColor(TFT_GREEN);
} else {
spr.setTextColor(item.pts > 0 ? TFT_WHITE : COL_GREY);
}
spr.setCursor(8, yRow);
if (i + 1 < 10) spr.print(" ");
spr.print(i + 1);
spr.print(". ");
spr.print(item.c1);
spr.print(item.c2);
spr.print(item.c3);
spr.setCursor(68, yRow);
if (item.pts < 100000) spr.print(" ");
if (item.pts < 10000)  spr.print(" ");
if (item.pts < 1000)   spr.print(" ");
if (item.pts < 100)    spr.print(" ");
if (item.pts < 10)     spr.print(" ");
spr.print(item.pts);
}
spr.drawFastHLine(4, 198, GAME_W - 8, COL_GREY);
spr.setTextColor(COL_ORANGE);
spr.setCursor(6, 202);
spr.print("[G] Menu");
spr.setTextColor(TFT_GREEN);
spr.setCursor(68, 202);
spr.print("[D] Jouer");
spr.setTextColor(COL_GREY);
spr.setCursor(14, 214);
spr.print("[G+D 3s] Reset Top10");
static bool resetPreJeuDejaFait = false;
static bool gEnfoncePreJeu = false;
static bool dEnfoncePreJeu = false;
if (besoinRelacherGMenu) {
if (curG == HIGH && curD == HIGH) {
besoinRelacherGMenu = false;
resetPreJeuDejaFait = false;
gEnfoncePreJeu = false;
dEnfoncePreJeu = false;
}
} else if (curG == LOW && curD == LOW) {
gEnfoncePreJeu = false;
dEnfoncePreJeu = false;
if (!resetPreJeuDejaFait) {
if (tempsComboBoutonsMs == 0) {
tempsComboBoutonsMs = millis();
} else {
unsigned long dureeAppui = millis() - tempsComboBoutonsMs;
int largeurBarre = constrain(map((int)dureeAppui, 0, 3000, 0, 111), 0, 111);
spr.drawRect(12, 226, 111, 5, COL_GREY);
spr.fillRect(12, 226, largeurBarre, 5, TFT_RED);
if (dureeAppui >= 3000) {
effacerTop10(getPrefixeJeu(jeuEnAttente), NULL);
jouerSon(1500, 90, 120);
tempsComboBoutonsMs = 0;
resetPreJeuDejaFait = true;
besoinRelacherGMenu = true;
}
}
}
} else {
tempsComboBoutonsMs = 0;
if (resetPreJeuDejaFait) {
resetPreJeuDejaFait = false;
} else {
if (curD == LOW && curG == HIGH) dEnfoncePreJeu = true;
if (curG == LOW && curD == HIGH) gEnfoncePreJeu = true;
if (dEnfoncePreJeu && curD == HIGH) {
dEnfoncePreJeu = false;
lancerJeuSelectionne(jeuEnAttente);
} else if (gEnfoncePreJeu && curG == HIGH) {
gEnfoncePreJeu = false;
besoinRelacherGMenu = true;
jouerSon(500, 60, 50);
etatCourant = MENU_ACCUEIL;
}
}
}
} else {
if (etatCourant == JEU_1943)                boucle1943();
else if (etatCourant == JEU_ARKANOID)       boucleArkanoid();
else if (etatCourant == JEU_ASTEROIDS)      boucleAsteroids();
else if (etatCourant == JEU_BREAKOUT)       boucleBreakout();
else if (etatCourant == JEU_DARTS)          boucleDarts();
else if (etatCourant == JEU_DONKEY)         boucleDonkey();
else if (etatCourant == JEU_DOODLE)         boucleDoodle();
else if (etatCourant == JEU_FLAPPY)         boucleFlappy();
else if (etatCourant == JEU_FROGGER)        boucleFrogger();
else if (etatCourant == JEU_GALAXIAN)       boucleGalaxian();
else if (etatCourant == JEU_LANDER)         boucleLander();
else if (etatCourant == JEU_PACMAN)         bouclePacman();
else if (etatCourant == JEU_PONG)           bouclePong();
else if (etatCourant == JEU_INVADERS)       boucleInvaders();
else if (etatCourant == JEU_SUPERSPRINT)    boucleSuperSprint();
else if (etatCourant == JEU_TEMPEST)        boucleTempest();
else if (etatCourant == JEU_SNAKE)          boucleSnake();
else if (etatCourant == JEU_STUNT)          boucleStunt();
else if (etatCourant == JEU_BATTLEZONE)     boucleBattlezone();
else if (etatCourant == JEU_TETRIS)         boucleTetris();
else if (etatCourant == JEU_ZEROVECTOR)     boucleZeroVector();
else if (etatCourant == JEU_MISSILECMD)     boucleMissileCmd();
else if (etatCourant == JEU_CENTIPEDE)      boucleCentipede();
else if (etatCourant == JEU_QIX)            boucleQix();
else if (etatCourant == JEU_PINBALL)        bouclePinball();
else if (etatCourant == JEU_PONG_MULTI)     bouclePongMulti();
else if (etatCourant == JEU_ARKANOID_MULTI) boucleArkanoidMulti();
else if (etatCourant == JEU_SNAKE_MULTI)    boucleSnakeMulti();
else if (etatCourant == JEU_TETRIS_MULTI)   boucleTetrisMulti();
else if (etatCourant == JEU_SPRINT_MULTI)   boucleSuperSprintMulti();
}
lastBtnG = curG;
lastBtnD = curD;
spr.pushSprite(0, 0);
if (etatCourant == JEU_STUNT || etatCourant == JEU_BATTLEZONE || etatCourant == JEU_ZEROVECTOR) {
delay(1);
} else {
delay(15);
}
}
