#ifndef STUNT_COL_H
#define STUNT_COL_H

#include "stunt_tracks_col.h"

// =========================================================================
// GABARITS GÉOMÉTRIQUES XZ AMIGA (Track.cpp - en PROGMEM)
// =========================================================================
const int16_t Scr_Piece0_XZ[] PROGMEM = {
  0x0340,0x0000, 0x04c0,0x0000, 0x0340,0x0100, 0x04c0,0x0100,
  0x0340,0x0200, 0x04c0,0x0200, 0x0340,0x0300, 0x04c0,0x0300,
  0x0340,0x0400, 0x04c0,0x0400, 0x0340,0x0500, 0x04c0,0x0500,
  0x0340,0x0600, 0x04c0,0x0600, 0x0340,0x0700, 0x04c0,0x0700,
  0x0340,0x0800, 0x04c0,0x0800
};
const int16_t Scr_Piece1_XZ[] PROGMEM = {
  0x0340,0x0000, 0x04c0,0x0000, 0x034c,0x0105, 0x04ca,0x00df,
  0x0373,0x0207, 0x04eb,0x01bc, 0x03b2,0x0305, 0x0522,0x0295,
  0x040a,0x03fb, 0x056d,0x0368, 0x047a,0x04e7, 0x05cd,0x0432,
  0x0500,0x05c8, 0x0640,0x04f2, 0x059c,0x069a, 0x06c5,0x05a6,
  0x064c,0x075b, 0x075b,0x064c
};
const int16_t Scr_Piece3_XZ[] PROGMEM = {
  0x033f,0x0000, 0x04bf,0x0000, 0x0335,0x00df, 0x04b3,0x0105,
  0x0314,0x01bc, 0x048c,0x0207, 0x02dd,0x0295, 0x044d,0x0305,
  0x0292,0x0368, 0x03f5,0x03fb, 0x0232,0x0432, 0x0385,0x04e7,
  0x01bf,0x04f2, 0x02ff,0x05c8, 0x013a,0x05a6, 0x0263,0x069a,
  0x00a4,0x064c, 0x01b3,0x075b
};
const int16_t Scr_Piece4_XZ[] PROGMEM = {
  -0x0088, 0x0087,  0x0087,-0x0088,  0x002c, 0x013c,  0x013c, 0x002c,
   0x00e1, 0x01f0,  0x01f0, 0x00e1,  0x0196, 0x02a5,  0x02a5, 0x0196,
   0x024a, 0x035a,  0x035a, 0x024a,  0x02ff, 0x040e,  0x040e, 0x02ff,
   0x03b3, 0x04c3,  0x04c3, 0x03b3,  0x0468, 0x0577,  0x0577, 0x0468,
   0x051d, 0x062c,  0x062c, 0x051d,  0x05d1, 0x06e1,  0x06e1, 0x05d1,
   0x0686, 0x0795,  0x0795, 0x0686,  0x073a, 0x084a,  0x084a, 0x073a,
   0x07ef, 0x08ff,  0x08ff, 0x07ef,  0x08a4, 0x09b3,  0x09b3, 0x08a4
};
const int16_t Scr_Piece6_XZ[] PROGMEM = {
  0x0340, 0x0000,  0x04c0, 0x0000,  0x034c, 0x011c,  0x04ca, 0x00fb,
  0x0371, 0x0236,  0x04eb, 0x01f4,  0x03af, 0x034c,  0x0522, 0x02e9,
  0x0404, 0x045c,  0x056d, 0x03d9,  0x0471, 0x0563,  0x05cd, 0x04c1,
  0x04f5, 0x0660,  0x0641, 0x05a0,  0x058e, 0x0750,  0x06c8, 0x0673,
  0x063b, 0x0832,  0x0761, 0x073b,  0x06fc, 0x0903,  0x080b, 0x07f4
};
const int16_t Scr_Piece7_XZ[] PROGMEM = {
  0x0340, 0x0000,  0x04c0, 0x0000,  0x0335, 0x00fb,  0x04b3, 0x011c,
  0x0314, 0x01f4,  0x048e, 0x0236,  0x02dd, 0x02e9,  0x0450, 0x034c,
  0x0292, 0x03d9,  0x03fb, 0x045c,  0x0232, 0x04c1,  0x038e, 0x0563,
  0x01be, 0x05a0,  0x030a, 0x0660,  0x0137, 0x0673,  0x0271, 0x0750,
  0x009e, 0x073b,  0x01c4, 0x0832, -0x000c, 0x07f4,  0x0103, 0x0903
};
const int16_t Scr_Piece10_XZ[] PROGMEM = {
  -0x0088, 0x0087,  0x0087,-0x0088,  0x0032, 0x0141,  0x0141, 0x0032,
   0x00ec, 0x01fc,  0x01fc, 0x00ec,  0x01a6, 0x02b6,  0x02b6, 0x01a6,
   0x0260, 0x0370,  0x0370, 0x0260,  0x031b, 0x042a,  0x042a, 0x031b,
   0x03d5, 0x04e4,  0x04e4, 0x03d5,  0x048f, 0x059f,  0x059f, 0x048f,
   0x0549, 0x0659,  0x0659, 0x0549,  0x0603, 0x0713,  0x0713, 0x0603,
   0x06be, 0x07cd,  0x07cd, 0x06be,  0x0778, 0x0887,  0x0887, 0x0778
};

struct ScrSegment {
  int16_t lx0, ly0, lz0;
  int16_t rx0, ry0, rz0;
  int16_t lx1, ly1, lz1;
  int16_t rx1, ry1, rz1;
  uint8_t flags; // bit 0: damier, bit 1: trou, bit 2: arrivée, bit 3: décollage
  uint8_t pieceIdx;
};

#define SCR_MAX_SEGMENTS 1100
ScrSegment scrSegs[SCR_MAX_SEGMENTS];
int scrTotalSegs = 0;
int scrNumPieces = 44;
int scrStartSeg = 0;
int scrCircuitIdx = 0;
int scrBoostMax = 100;

EntreeScore topStunt[MAX_TOP_SCORES];

const unsigned char* scrGetTrackBin(int idx) {
  switch (idx % 8) {
    case 0: return LittleRamp;
    case 1: return SteppingStones;
    case 2: return HumpBack;
    case 3: return BigRamp;
    case 4: return SkiJump;
    case 5: return DrawBridge;
    case 6: return HighJump;
    default: return RollerCoaster;
  }
}

const char* scrGetTrackTitle(int idx) {
  switch (idx % 8) {
    case 0: return "LITTLE RAMP";
    case 1: return "STEPPING STONES";
    case 2: return "HUMP BACK";
    case 3: return "BIG RAMP";
    case 4: return "SKI JUMP";
    case 5: return "DRAW BRIDGE";
    case 6: return "HIGH JUMP";
    default: return "ROLLER COASTER";
  }
}

void scrRotXZ(int16_t inX, int16_t inZ, uint8_t roughAngle, int32_t *outX, int32_t *outZ) {
  switch (roughAngle) {
    case 0x00: *outX = inX;          *outZ = inZ;          break;
    case 0x40: *outX = inZ;          *outZ = 0x800 - inX;  break;
    case 0x80: *outX = 0x800 - inX;  *outZ = 0x800 - inZ;  break;
    default:   *outX = 0x800 - inZ;  *outZ = inX;          break;
  }
}

int32_t scrLireHauteurAmiga(uint8_t yID, int coordIdx) {
  uint8_t id = yID & 0x7f;
  if (id >= 128) return 0;

  const uint8_t* ptr = (const uint8_t*)pgm_read_ptr(&Amiga_Piece_Y_Table[id].amigaY);
  bool isWords = pgm_read_byte(&Amiga_Piece_Y_Table[id].words) != 0;
  uint8_t sz = pgm_read_byte(&Amiga_Piece_Y_Table[id].size);

  if (!ptr || sz == 0 || coordIdx < 0) return 0;

  if (isWords) {
    int maxIdx = (sz / 2) - 1;
    int idx = (coordIdx > maxIdx) ? maxIdx : coordIdx;
    uint8_t hi = pgm_read_byte(ptr + idx * 2);
    uint8_t lo = pgm_read_byte(ptr + idx * 2 + 1);
    return (int32_t)(((hi & 0x7f) << 8) | lo);
  } else {
    int maxIdx = sz - 1;
    int idx = (coordIdx > maxIdx) ? maxIdx : coordIdx;
    uint8_t b = pgm_read_byte(ptr + idx);
    int32_t ya = ((b << 1) & 0xe0);
    int32_t yb = ((b & 0x0f) << 8);
    return (ya | yb);
  }
}

void scrDecoderCircuit(int idx) {
  scrCircuitIdx = idx % 8;
  const unsigned char *bin = scrGetTrackBin(scrCircuitIdx);

  scrNumPieces = pgm_read_byte(bin + 0);
  if (scrNumPieces <= 0 || scrNumPieces > 100) scrNumPieces = 44;
  int startPiece = pgm_read_byte(bin + 1);
  if (startPiece >= scrNumPieces) startPiece = 0;

  scrTotalSegs = 0;
  scrStartSeg = 0;

  uint8_t stdBoost = pgm_read_byte(bin + 802);
  scrBoostMax = max(25, (int)stdBoost * 2);

  for (int p = 0; p < scrNumPieces; p++) {
    if (p == startPiece) scrStartSeg = scrTotalSegs;

    uint8_t posByte = pgm_read_byte(bin + 2 + p);
    int32_t cubeX = (int32_t)(posByte & 0x0f) * 0x800;
    int32_t cubeZ = (int32_t)((posByte >> 4) & 0x0f) * 0x800;

    uint8_t angTpl = pgm_read_byte(bin + 102 + p);
    uint8_t tpl = angTpl & 0x0f;
    uint8_t roughAngle = angTpl & 0xc0;
    bool reverseOrder = (angTpl & 0x10) != 0;

    int numSegs = 8;
    const int16_t *xzPtr = Scr_Piece0_XZ;
    if (tpl == 1)      { numSegs = 8;  xzPtr = Scr_Piece1_XZ; }
    else if (tpl == 3) { numSegs = 8;  xzPtr = Scr_Piece3_XZ; }
    else if (tpl == 4) { numSegs = 13; xzPtr = Scr_Piece4_XZ; }
    else if (tpl == 6) { numSegs = 9;  xzPtr = Scr_Piece6_XZ; }
    else if (tpl == 7) { numSegs = 9;  xzPtr = Scr_Piece7_XZ; }
    else if (tpl == 10){ numSegs = 11; xzPtr = Scr_Piece10_XZ; }

    int numCoords = numSegs + 1;
    uint8_t leftID = pgm_read_byte(bin + 202 + p);
    uint8_t rightID = pgm_read_byte(bin + 302 + p);
    int16_t leftShift = (int16_t)((pgm_read_byte(bin + 402 + p * 2) << 8) | pgm_read_byte(bin + 402 + p * 2 + 1));
    int16_t rightShift = (int16_t)((pgm_read_byte(bin + 602 + p * 2) << 8) | pgm_read_byte(bin + 602 + p * 2 + 1));

    #define SCR_TMP_SZ 16
    int16_t pxL[SCR_TMP_SZ], pyL[SCR_TMP_SZ], pzL[SCR_TMP_SZ];
    int16_t pxR[SCR_TMP_SZ], pyR[SCR_TMP_SZ], pzR[SCR_TMP_SZ];
    int32_t rawYL[SCR_TMP_SZ], rawYR[SCR_TMP_SZ];

    int j = reverseOrder ? ((numCoords * 2) - 1) : 0;
    int step = reverseOrder ? -1 : 1;

    for (int i = 0; i < numCoords; i++) {
      int16_t rawLX = (int16_t)pgm_read_word(xzPtr + j * 2);
      int16_t rawLZ = (int16_t)pgm_read_word(xzPtr + j * 2 + 1);
      j += step;

      int16_t rawRX = (int16_t)pgm_read_word(xzPtr + j * 2);
      int16_t rawRZ = (int16_t)pgm_read_word(xzPtr + j * 2 + 1);
      j += step;

      int32_t rxL, rzL, rxR, rzR;
      scrRotXZ(rawLX, rawLZ, roughAngle, &rxL, &rzL);
      scrRotXZ(rawRX, rawRZ, roughAngle, &rxR, &rzR);

      int32_t yL = scrLireHauteurAmiga(leftID, i) + leftShift;
      int32_t yR = scrLireHauteurAmiga(rightID, i) + rightShift;

      rawYL[i] = yL;
      rawYR[i] = yR;

      pxL[i] = (int16_t)((cubeX + rxL) >> 3);
      pzL[i] = (int16_t)((cubeZ + rzL) >> 3);
      pyL[i] = (int16_t)(yL >> 5);

      pxR[i] = (int16_t)((cubeX + rxR) >> 3);
      pzR[i] = (int16_t)((cubeZ + rzR) >> 3);
      pyR[i] = (int16_t)(yR >> 5);
    }

    for (int i = 0; i < numSegs; i++) {
      if (scrTotalSegs >= SCR_MAX_SEGMENTS) break;

      int32_t dy1 = rawYL[i] - rawYL[i + 1];
      int32_t dy2 = rawYR[i] - rawYR[i + 1];
      bool steepSegment = (abs(dy1) >= 640 || abs(dy2) >= 640);
      bool steepDrop = (dy1 >= 640 && dy2 >= 640);

      ScrSegment *seg = scrSegs + scrTotalSegs;
      seg->lx0 = pxL[i];     seg->ly0 = pyL[i];     seg->lz0 = pzL[i];
      seg->rx0 = pxR[i];     seg->ry0 = pyR[i];     seg->rz0 = pzR[i];
      seg->lx1 = pxL[i + 1]; seg->ly1 = pyL[i + 1]; seg->lz1 = pzL[i + 1];
      seg->rx1 = pxR[i + 1]; seg->ry1 = pyR[i + 1]; seg->rz1 = pzR[i + 1];

      seg->flags = ((i + ((rightID & 0x80) ? 1 : 0)) & 1);
      if (steepSegment) seg->flags |= 0x02;
      if (steepDrop) seg->flags |= 0x08;
      if (p == startPiece && i == numSegs - 1) seg->flags |= 0x04;
      seg->pieceIdx = (uint8_t)p;

      scrTotalSegs++;
    }
  }

  // Soudure officielle de Track.cpp
  int segStartCurr = 0;
  for (int p = 0; p < scrNumPieces; p++) {
    int prevSegEnd = (segStartCurr - 1 + scrTotalSegs) % scrTotalSegs;
    ScrSegment *lastSeg = scrSegs + prevSegEnd;
    ScrSegment *currFirstSeg = scrSegs + segStartCurr;

    lastSeg->lx1 = currFirstSeg->lx0;
    lastSeg->ly1 = currFirstSeg->ly0;
    lastSeg->lz1 = currFirstSeg->lz0;
    lastSeg->rx1 = currFirstSeg->rx0;
    lastSeg->ry1 = currFirstSeg->ry0;
    lastSeg->rz1 = currFirstSeg->rz0;

    uint8_t currPieceIdx = currFirstSeg->pieceIdx;
    while (segStartCurr < scrTotalSegs && scrSegs[segStartCurr].pieceIdx == currPieceIdx) {
      segStartCurr++;
    }
  }

// Tremplins doux sur le pont-levis, tremplin renforcé sur le saut après le 2e virage à gauche
const int16_t rampLiftBridge[] = {2, 4, 8, 12};
const int16_t rampLiftSecondJump[] = {4, 9, 16, 24};
for (int i = 0; i < scrTotalSegs; i++) {
int prev = (i - 1 + scrTotalSegs) % scrTotalSegs;
if ((scrSegs[i].flags & 0x02) && !(scrSegs[prev].flags & 0x02)) {
if (scrSegs[i].ly1 > scrSegs[i].ly0 + 10 || scrSegs[i].ry1 > scrSegs[i].ry0 + 10) {
continue;
}
int distFromStart = (i - scrStartSeg + scrTotalSegs) % scrTotalSegs;
int distToFinish = (scrStartSeg - i + scrTotalSegs) % scrTotalSegs;
if (distToFinish > 0 && distToFinish <= 80) {
scrSegs[i].flags &= ~0x02;
scrSegs[prev].flags |= 0x08;
continue;
}
const int16_t *activeLift = (distFromStart > 115) ? rampLiftSecondJump : rampLiftBridge;
for (int step = 0; step < 4; step++) {
int sIdx = (i - 4 + step + scrTotalSegs) % scrTotalSegs;
if (scrSegs[sIdx].flags & 0x02) continue;
int16_t lift0 = (step == 0) ? 0 : activeLift[step - 1];
int16_t lift1 = activeLift[step];
scrSegs[sIdx].ly0 += lift0;
scrSegs[sIdx].ry0 += lift0;
scrSegs[sIdx].ly1 += lift1;
scrSegs[sIdx].ry1 += lift1;
}
scrSegs[i].ly0 = scrSegs[prev].ly1;
scrSegs[i].ry0 = scrSegs[prev].ry1;
scrSegs[prev].flags |= 0x08;
}
}
}
// =========================================================================
// MOTEUR 3D, PHYSIQUE & COCKPIT (Stunt Car Racer - TTGO 135x240)
// =========================================================================
float scrDistSeg = 0.0f;
float scrLatPos = 0.0f;
float scrSpeed = 0.0f;
float scrCarY = 0.0f;
float scrVelY = 0.0f;
float scrPitch = 0.0f;
float scrRoll = 0.0f;
float scrYawErr = 0.0f;
float scrSteerAngle = 0.0f;
bool scrOnGround = true;
int scrBoost = 100;
bool scrBoostActif = false;
int scrDamage = 0;
int scrMaxDamage = 75;
int scrLap = 1;
int scrMaxLaps = 3;
unsigned long scrStartTimeMs = 0;
unsigned long scrLastFrameMs = 0;
int scrMenuPhase = 0;
bool scrWaitReleaseD = true;
unsigned long scrLastLandMs = 0;
float scrBankDelta = 0.0f;
float scrBankingGForce = 0.0f;
bool scrProject3D(float wx, float wy, float wz,
float camX, float camY, float camZ,
float sinY, float cosY,
float sinP, float cosP,
float sinR, float cosR,
int *sx, int *sy) {
float dx = wx - camX;
float dy = wy - camY;
float dz = wz - camZ;
float x1 = dx * cosY - dz * sinY;
float z1 = dx * sinY + dz * cosY;
float y1 = dy;
float y2 = y1 * cosP - z1 * sinP;
float z2 = y1 * sinP + z1 * cosP;
float x2 = x1;
float x3 = x2 * cosR - y2 * sinR;
float y3 = x2 * sinR + y2 * cosR;
if (z2 <= 4.0f) return false;
float fov = 145.0f;
*sx = (GAME_W / 2) + (int)((x3 * fov) / z2);
*sy = 118 - (int)((y3 * fov) / z2);
return true;
}
void scrSampleTrack(float distSeg, float lat,
float *wx, float *wy, float *wz,
float *bank) {
if (scrTotalSegs <= 0) {
*wx = *wy = *wz = *bank = 0.0f;
return;
}
while (distSeg < 0.0f) distSeg += scrTotalSegs;
int idx = ((int)distSeg) % scrTotalSegs;
float frac = distSeg - floorf(distSeg);
ScrSegment *s = &scrSegs[idx];
float lx = s->lx0 + (s->lx1 - s->lx0) * frac;
float ly = s->ly0 + (s->ly1 - s->ly0) * frac;
float lz = s->lz0 + (s->lz1 - s->lz0) * frac;
float rx = s->rx0 + (s->rx1 - s->rx0) * frac;
float ry = s->ry0 + (s->ry1 - s->ry0) * frac;
float rz = s->rz0 + (s->rz1 - s->rz0) * frac;
float tLat = (lat + 1.0f) * 0.5f;
*wx = lx + (rx - lx) * tLat;
*wy = ly + (ry - ly) * tLat;
*wz = lz + (rz - lz) * tLat;
float dx = rx - lx;
float dz = rz - lz;
float width = sqrtf(dx * dx + dz * dz);
*bank = (width > 1.0f) ? atan2f((ry - ly), width) : 0.0f;
}
bool scrFallingOffTrack = false;
unsigned long scrCraneStartMs = 0;
void scrInitCourse(int trackIdx) {
scrDecoderCircuit(trackIdx);
scrDistSeg = (float)scrStartSeg + 1.5f;
scrLatPos = 0.0f;
scrSpeed = 0.0f;
scrVelY = 0.0f;
scrPitch = 0.0f;
scrRoll = 0.0f;
scrYawErr = 0.0f;
scrSteerAngle = 0.0f;
scrOnGround = true;
scrFallingOffTrack = false;
scrCraneStartMs = 0;
scrBoost = (scrBoostMax * 3) / 2;
scrBoostActif = false;
scrDamage = 0;
scrLap = 1;
scrBankDelta = 0.0f;
scrBankingGForce = 0.0f;
float wx, wy, wz, bank;
scrSampleTrack(scrDistSeg, 0.0f, &wx, &wy, &wz, &bank);
scrRoll = bank;
float fwdX, fwdY, fwdZ;
scrSampleTrack(scrDistSeg + 1.0f, 0.0f, &fwdX, &fwdY, &fwdZ, &bank);
float startSegLen = sqrtf((fwdX - wx) * (fwdX - wx) + (fwdZ - wz) * (fwdZ - wz));
scrPitch = (startSegLen > 0.1f) ? atan2f(fwdY - wy, startSegLen) : 0.0f;
scrCarY = wy;
scrStartTimeMs = millis();
scrLastFrameMs = scrStartTimeMs;
}
void resetStunt() {
score = 0;
gameOver = false;
recordBattu = false;
scrMenuPhase = 0;
scrWaitReleaseD = true;
chargerTop10("stunt", topStunt);
scrInitCourse(5);
}
void dessinerCockpitStunt(unsigned long maintenant) {
int yDash = 178;
static int airFrames = 0;
static int wasInAirFrames = 0;
if (!scrOnGround && scrCraneStartMs == 0) {
airFrames++;
wasInAirFrames = airFrames;
} else {
airFrames = 0;
}
static float suspOffset = 0.0f;
float targetSusp = 0.0f;
if (scrCraneStartMs > 0 || airFrames >= 3) {
targetSusp = 12.0f;
} else if (wasInAirFrames >= 5 && (maintenant - scrLastLandMs < 220)) {
targetSusp = -7.0f;
} else {
if (maintenant - scrLastLandMs >= 220) wasInAirFrames = 0;
targetSusp = -scrBankingGForce;
if (scrBoostActif) targetSusp -= 1.5f;
}
suspOffset += (targetSusp - suspOffset) * 0.25f;
static float smoothBankDelta = 0.0f;
smoothBankDelta += (scrBankDelta - smoothBankDelta) * 0.20f;
static float asymL = 0.0f, asymR = 0.0f;
float targetAsymL = 0.0f, targetAsymR = 0.0f;
if (scrOnGround && scrCraneStartMs == 0 && airFrames == 0) {
if (smoothBankDelta > 0.018f) {
targetAsymR = -constrain((smoothBankDelta - 0.018f) * 60.0f, 0.0f, 7.0f);
} else if (smoothBankDelta < -0.018f) {
targetAsymL = -constrain((-smoothBankDelta - 0.018f) * 60.0f, 0.0f, 7.0f);
}
}
asymL += (targetAsymL - asymL) * 0.22f;
asymR += (targetAsymR - asymR) * 0.22f;
spr.drawLine(0, TOP_BAR_H + 14, 24, TOP_BAR_H, COL_GREY);
spr.drawLine(GAME_W - 1, TOP_BAR_H + 14, GAME_W - 25, TOP_BAR_H, COL_GREY);
spr.drawFastHLine(24, TOP_BAR_H, GAME_W - 48, COL_GREY);
int noseX = (GAME_W / 2) - (int)(scrSteerAngle * 5.5f);
int wheelOffset = 0;
int yWheelL = yDash - 13 + (int)(suspOffset + asymL);
int yWheelR = yDash - 13 + (int)(suspOffset + asymR);
int wL_x = 19 + wheelOffset;
int wR_x = GAME_W - 34 + wheelOffset;
int wW = 15;
int wH = 24;
spr.fillRoundRect(wL_x, yWheelL - 6, wW, wH, 3, TFT_BLACK);
spr.drawRoundRect(wL_x, yWheelL - 6, wW, wH, 3, TFT_DARKGREY);
int treadY = ((int)(scrDistSeg * 8.0f)) % 6;
for (int ty = treadY; ty < wH - 3; ty += 6) {
spr.drawFastHLine(wL_x + 2, yWheelL - 4 + ty, wW - 4, 0x4208);
}
spr.fillRoundRect(wR_x, yWheelR - 6, wW, wH, 3, TFT_BLACK);
spr.drawRoundRect(wR_x, yWheelR - 6, wW, wH, 3, TFT_DARKGREY);
for (int ty = treadY; ty < wH - 3; ty += 6) {
spr.drawFastHLine(wR_x + 2, yWheelR - 4 + ty, wW - 4, 0x4208);
}
spr.fillTriangle(noseX - 24, yDash, noseX - 15, yDash - 11, noseX - 15, yDash, 0x8410);
spr.fillTriangle(noseX + 24, yDash, noseX + 15, yDash - 11, noseX + 15, yDash, 0x8410);
spr.fillRect(noseX - 16, yDash - 11, 32, 11, 0xBDF7);
spr.drawLine(noseX - 24, yDash, noseX - 15, yDash - 11, TFT_WHITE);
spr.drawLine(noseX + 24, yDash, noseX + 15, yDash - 11, TFT_WHITE);
spr.fillRect(noseX - 11, yDash - 9, 6, 6, 0x6B4D);
spr.fillRect(noseX + 5, yDash - 9, 6, 6, 0x6B4D);
int attachL = noseX - 20;
int attachR = noseX + 20;
int hubL = wL_x + wW;
int hubR = wR_x;
spr.drawLine(attachL, yDash - 2, hubL, yWheelL + 7, TFT_WHITE);
spr.drawLine(attachL + 4, yDash - 9, hubL, yWheelL + 1, TFT_LIGHTGREY);
spr.drawLine(attachR, yDash - 2, hubR, yWheelR + 7, TFT_WHITE);
spr.drawLine(attachR - 4, yDash - 9, hubR, yWheelR + 1, TFT_LIGHTGREY);
spr.drawLine(attachL + 3, yDash - 11, hubL - 2, yWheelL + 6, TFT_YELLOW);
spr.drawLine(attachR - 3, yDash - 11, hubR + 2, yWheelR + 6, TFT_YELLOW);
spr.fillTriangle(noseX - 16, yDash, noseX + 16, yDash, noseX, yDash - 17, 0xCE79);
spr.fillTriangle(noseX, yDash, noseX + 16, yDash, noseX, yDash - 17, 0x9CD3);
spr.drawLine(noseX - 16, yDash, noseX, yDash - 17, TFT_WHITE);
spr.drawLine(noseX + 16, yDash, noseX, yDash - 17, 0x6B4D);
spr.drawFastVLine(noseX, yDash - 16, 16, TFT_WHITE);
if (scrBoostActif && scrBoost > 0 && scrCraneStartMs == 0) {
int fLen = 8 + (maintenant % 7);
uint16_t fCol = ((maintenant / 40) & 1) ? TFT_YELLOW : TFT_ORANGE;
spr.fillTriangle(noseX - 22, yDash - 2, noseX - 16, yDash - 6, noseX - 26, yDash - fLen, fCol);
spr.fillTriangle(noseX + 22, yDash - 2, noseX + 16, yDash - 6, noseX + 26, yDash - fLen, fCol);
}
spr.fillRect(0, yDash, GAME_W, GAME_H - yDash, 0x18E3);
spr.drawFastHLine(0, yDash, GAME_W, TFT_LIGHTGREY);
int wCx = GAME_W / 2;
int wCy = yDash + 34;
spr.drawCircle(wCx, wCy, 22, TFT_DARKGREY);
spr.drawCircle(wCx, wCy, 21, TFT_LIGHTGREY);
float wAng = scrSteerAngle * 1.3f;
int wx1 = wCx + (int)(cosf(wAng) * 20.0f);
int wy1 = wCy + (int)(sinf(wAng) * 20.0f);
int wx2 = wCx - (int)(cosf(wAng) * 20.0f);
int wy2 = wCy - (int)(sinf(wAng) * 20.0f);
spr.drawLine(wx1, wy1, wx2, wy2, TFT_LIGHTGREY);
spr.fillCircle(wCx, wCy, 5, TFT_RED);
spr.setTextSize(1);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(4, yDash + 5);
spr.print("BST");
spr.drawRect(4, yDash + 15, 32, 8, TFT_WHITE);
int bFill = (scrBoost * 30) / max(1, (scrBoostMax * 3) / 2);
spr.fillRect(5, yDash + 16, constrain(bFill, 0, 30), 6, scrBoostActif ? TFT_RED : TFT_YELLOW);
spr.setTextColor(TFT_ORANGE);
spr.setCursor(GAME_W - 34, yDash + 5);
spr.print("DMG");
spr.drawRect(GAME_W - 36, yDash + 15, 32, 8, TFT_WHITE);
int dFill = (scrDamage * 30) / scrMaxDamage;
spr.fillRect(GAME_W - 35, yDash + 16, constrain(dFill, 0, 30), 6, (scrDamage > 50) ? TFT_RED : TFT_GREEN);
int mph = (int)(scrSpeed * 260.0f);
spr.setTextColor(TFT_CYAN);
spr.setCursor(4, yDash + 30);
spr.print(mph); spr.print("MPH");
spr.setTextColor(TFT_WHITE);
spr.setCursor(GAME_W - 36, yDash + 30);
spr.print("L:"); spr.print(scrLap); spr.print("/"); spr.print(scrMaxLaps);
}

void boucleStunt() {
  if (gameOver) { gererEcranGameOver("stunt", topStunt, resetStunt); return; }
  if (verifierQuitterEnPartie()) return;

  static bool btnG_prev = false, btnD_prev = false;
  static unsigned long lastWallHitMs = 0;
  static unsigned long lastEngineSoundMs = 0;
  static bool scrLapArmed = false;
  static float scrLastSolidY = 0.0f;

  static float aiDistSeg = 0.0f;
  static float aiLatPos = 0.35f;
  static int aiLap = 1;
  static bool aiLapArmed = false;
  static float aiCarY = 0.0f;
  static float aiVelY = 0.0f;
  static bool aiOnGround = true;

  unsigned long maintenant = millis();
  float dt = (maintenant - scrLastFrameMs) / 1000.0f;
  if (dt <= 0.0f || dt > 0.1f) dt = 0.033f;
  scrLastFrameMs = maintenant;

  // Facteur d'échelle temporelle calibré sur 25 FPS (1.0 à 25 FPS, 0.5 à 50 FPS)
  float timeScale = dt * 25.0f;

  bool g = (digitalRead(BTN_G) == LOW);
  bool d = (digitalRead(BTN_D) == LOW);

  // --- PHASE 0 : APERÇU 3D ROTATIF DU CIRCUIT ---
  if (scrMenuPhase == 0) {
    spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, 0xBC2B);

    float minX = 1e9f, maxX = -1e9f, minZ = 1e9f, maxZ = -1e9f;
    for (int i = 0; i < scrTotalSegs; i += 4) {
      if (scrSegs[i].lx0 < minX) minX = scrSegs[i].lx0;
      if (scrSegs[i].lx0 > maxX) maxX = scrSegs[i].lx0;
      if (scrSegs[i].lz0 < minZ) minZ = scrSegs[i].lz0;
      if (scrSegs[i].lz0 > maxZ) maxZ = scrSegs[i].lz0;
    }
    float cx = (minX + maxX) * 0.5f;
    float cz = (minZ + maxZ) * 0.5f;
    float span = max(maxX - minX, maxZ - minZ);
    if (span < 100.0f) span = 1000.0f;

    float rotAng = maintenant * 0.00045f;
    float cosA = cosf(rotAng), sinA = sinf(rotAng);
    float tiltPitch = 0.62f;
    float sinP = sinf(tiltPitch), cosP = cosf(tiltPitch);
    float scale = 215.0f / span;

    for (int i = 0; i < scrTotalSegs; i += 4) {
      int nextIdx = (i + 4) % scrTotalSegs;
      ScrSegment *s0 = &scrSegs[i];
      ScrSegment *s1 = &scrSegs[nextIdx];

      float xL0 = (s0->lx0 - cx) * scale, zL0 = (s0->lz0 - cz) * scale, yL0 = s0->ly0 * scale * 1.15f;
      float xR0 = (s0->rx0 - cx) * scale, zR0 = (s0->rz0 - cz) * scale, yR0 = s0->ry0 * scale * 1.15f;
      float xL1 = (s1->lx0 - cx) * scale, zL1 = (s1->lz0 - cz) * scale, yL1 = s1->ly0 * scale * 1.15f;
      float xR1 = (s1->rx0 - cx) * scale, zR1 = (s1->rz0 - cz) * scale, yR1 = s1->ry0 * scale * 1.15f;

      auto projPrev = [&](float px, float py, float pz, int *sx, int *sy) {
        float rx = px * cosA - pz * sinA;
        float rz = px * sinA + pz * cosA;
        float persp = 180.0f / (180.0f + rz * 0.55f);
        *sx = (GAME_W / 2) + (int)(rx * persp);
        *sy = 124 - (int)((py * cosP - rz * sinP) * persp);
      };

      int sxL0, syL0, sxR0, syR0, sxL1, syL1, sxR1, syR1;
      int gxL0, gyL0, gxR0, gyR0, gxL1, gyL1, gxR1, gyR1;

      projPrev(xL0, yL0, zL0, &sxL0, &syL0);
      projPrev(xR0, yR0, zR0, &sxR0, &syR0);
      projPrev(xL1, yL1, zL1, &sxL1, &syL1);
      projPrev(xR1, yR1, zR1, &sxR1, &syR1);

      projPrev(xL0, 0.0f, zL0, &gxL0, &gyL0);
      projPrev(xR0, 0.0f, zR0, &gxR0, &gyR0);
      projPrev(xL1, 0.0f, zL1, &gxL1, &gyL1);
      projPrev(xR1, 0.0f, zR1, &gxR1, &gyR1);

      uint16_t sidePrevCol = ((s0->pieceIdx & 1) == 0) ? 0xEF5C : 0x9122;
      spr.drawLine(sxL0, syL0, gxL0, gyL0, sidePrevCol);
      spr.drawLine(sxR0, syR0, gxR0, gyR0, sidePrevCol);
      spr.drawLine(gxL0, gyL0, gxL1, gyL1, sidePrevCol);
      spr.drawLine(gxR0, gyR0, gxR1, gyR1, sidePrevCol);

      uint16_t roadCol = ((s0->pieceIdx & 1) == 0) ? 0xDF3B : 0xCE98;
      if (s0->flags & 0x02) roadCol = TFT_BLACK;
      if (abs(i - scrStartSeg) <= 4) roadCol = TFT_RED;

      spr.fillTriangle(sxL0, syL0, sxR0, syR0, sxL1, syL1, roadCol);
      spr.fillTriangle(sxR0, syR0, sxR1, syR1, sxL1, syL1, roadCol);
      spr.drawLine(sxL0, syL0, sxL1, syL1, TFT_WHITE);
      spr.drawLine(sxR0, syR0, sxR1, syR1, TFT_RED);
    }

    dessinerBarreHaute(tensionBatGlobale);
    spr.setTextSize(1);
    spr.setTextColor(TFT_YELLOW);
    spr.setCursor(6, 7);
    spr.print("STUNT CAR RACER");

    spr.setTextColor(TFT_CYAN);
    spr.setCursor(28, 30);
    spr.print(scrGetTrackTitle(scrCircuitIdx));

    if (scrWaitReleaseD) {
      if (!d) scrWaitReleaseD = false;
    } else {
      if ((maintenant / 400) & 1) {
        spr.setTextColor(TFT_WHITE);
        spr.setCursor(14, GAME_H - 18);
        spr.print("[D] LANCER COURSE");
      }
      if (d && !btnD_prev) {
        scrInitCourse(5);
        scrDistSeg = (float)scrStartSeg + 1.5f;
        aiDistSeg = (float)scrStartSeg + 4.0f;
        aiLatPos = 0.35f;
        aiLap = 1;
        aiLapArmed = false;
        aiCarY = 0.0f;
        aiVelY = 0.0f;
        aiOnGround = true;
        scrLapArmed = false;
        scrLastSolidY = 0.0f;
        scrMenuPhase = 1;
        jouerSon(900, 80, 0);
      }
    }
    btnG_prev = g;
    btnD_prev = d;
    return;
  }

  // --- PHASE 2 : RÉCAPITULATIF COURSE AVANT TABLEAU DES SCORES ---
  if (scrMenuPhase == 2) {
    spr.fillRect(8, 58, GAME_W - 16, 108, 0x1082);
    spr.drawRect(8, 58, GAME_W - 16, 108, (scrDamage >= scrMaxDamage) ? TFT_RED : TFT_GREEN);
    spr.setTextSize(1);
    spr.setTextColor((scrDamage >= scrMaxDamage) ? TFT_RED : TFT_GREEN);
    spr.setCursor(18, 68);
    spr.print((scrDamage >= scrMaxDamage) ? "CHASSIS DETRUIT!" : "COURSE TERMINEE!");
    spr.setTextColor(TFT_YELLOW);
    spr.setCursor(18, 86);
    if (scrDamage < scrMaxDamage) {
      bool joueurGagne = (scrLap > aiLap) || (scrLap == aiLap && scrDistSeg >= aiDistSeg);
      spr.print(joueurGagne ? "PLACE: 1er / 2 !" : "PLACE: 2eme / 2");
    } else {
      spr.print("ABANDON");
    }
    spr.setTextColor(TFT_WHITE);
    spr.setCursor(18, 104); spr.print("Score: "); spr.print(score);
    spr.setCursor(14, 128); spr.print("[D] Tableau Scores");
    spr.setCursor(14, 144); spr.print("[G] Rejouer");
    if (d && !btnD_prev) {
      gameOver = true;
      tempsGameOverMs = millis();
      scrMenuPhase = 1;
    } else if (g && !btnG_prev) {
      resetStunt();
    }
    btnG_prev = g;
    btnD_prev = d;
    return;
  }

  // --- PHASE 1 : EN COURSE ---
  float wx, wy, wz, bank;
  scrSampleTrack(scrDistSeg, scrLatPos, &wx, &wy, &wz, &bank);
  float fwdX, fwdY, fwdZ, fwdBank;
  scrSampleTrack(scrDistSeg + 1.0f, scrLatPos, &fwdX, &fwdY, &fwdZ, &fwdBank);

  // --- SÉQUENCE DE BALANCEMENT SOUS LA GRUE (GAUCHE -> DROITE -> CENTRE EN 2s) ---
  if (scrCraneStartMs > 0) {
    unsigned long craneElapsed = maintenant - scrCraneStartMs;
    scrSpeed = 0.0f;
    scrVelY = 0.0f;
    scrBoostActif = false;
    scrOnGround = false;
    if (craneElapsed < 2000) {
      float t = craneElapsed / 2000.0f;
      float swing = -sinf(t * 6.28318f) * (1.0f - t);
      scrLatPos = swing * 0.36f;
      scrSampleTrack(scrDistSeg, scrLatPos, &wx, &wy, &wz, &bank);
      scrCarY = wy + 22.0f;
      scrRoll = bank + swing * 0.30f;
      scrPitch = 0.0f;
      scrSteerAngle = 0.0f;
    } else {
      scrCraneStartMs = 0;
      scrVelY = -2.0f;
      jouerSon(280, 45, 0);
    }
  } else {
    // --- PILOTAGE NORMAL ---
    scrBoostActif = (g && d && scrBoost > 0);
    if (scrBoostActif) {
      static float boostAccum = 0.0f;
      boostAccum += timeScale;
      while (boostAccum >= 1.0f && scrBoost > 0) {
        scrBoost--;
        boostAccum -= 1.0f;
      }
    }
    unsigned long engineInterval = scrBoostActif ? 45 : 75;
    if (maintenant - lastEngineSoundMs >= engineInterval) {
      lastEngineSoundMs = maintenant;
      int baseFreq = scrBoostActif ? 140 : 65;
      int engineFreq = baseFreq + (int)(scrSpeed * 220.0f);
      jouerSon(engineFreq, 25, 0);
    }

    float targetSteer = 0.0f;
    if (scrOnGround) {
      if (g && !d) targetSteer = -1.0f;
      else if (d && !g) targetSteer = 1.0f;
    }
    scrSteerAngle += (targetSteer - scrSteerAngle) * min(1.0f, 0.35f * timeScale);

    // Gestion physique de la vitesse selon la pente
    float baseMaxSpd = scrBoostActif ? 0.56f : 0.44f;
    float slopeMaxSpd = baseMaxSpd;
    if (scrPitch > 0.0f) {
      slopeMaxSpd -= sinf(scrPitch) * 0.24f;
    } else {
      slopeMaxSpd -= sinf(scrPitch) * 0.09f;
    }
    slopeMaxSpd = constrain(slopeMaxSpd, 0.31f, 0.58f);
    float accel = scrBoostActif ? 0.46f : 0.26f;

    if (scrOnGround) {
      float slopeForce = (scrPitch > 0.0f) ? (-sinf(scrPitch) * 0.38f) : (-sinf(scrPitch) * 0.16f);
      scrSpeed += (accel + slopeForce) * dt;
      if (scrSpeed > slopeMaxSpd) {
        scrSpeed -= 0.42f * dt;
      }
      scrSpeed = constrain(scrSpeed, 0.14f, 0.58f);
    }
    scrDistSeg += scrSpeed * timeScale;

    // --- AVANCEMENT & PHYSIQUE DE SAUT DU CONCURRENT IA (Synchronisé avec timeScale) ---
    if (scrTotalSegs > 0) {
      static float aiLastSolidY = 0.0f;
      float aiSpeed = 0.42f + 0.020f * sinf(maintenant * 0.0015f);
      aiDistSeg += aiSpeed * timeScale;
      aiLatPos = 0.35f * sinf(maintenant * 0.0008f);

      int aiCurrIdx = ((int)aiDistSeg) % scrTotalSegs;
      int aiDistFromStart = (aiCurrIdx - scrStartSeg + scrTotalSegs) % scrTotalSegs;
      if (aiDistFromStart > scrTotalSegs / 2) aiLapArmed = true;
      if (aiLapArmed && aiDistFromStart >= 7 && aiDistFromStart <= 45) {
        aiLapArmed = false;
        aiLap++;
      }

      float aiTrackX, aiTrackY, aiTrackZ, aiTrackBank;
      scrSampleTrack(aiDistSeg, aiLatPos, &aiTrackX, &aiTrackY, &aiTrackZ, &aiTrackBank);
      if (aiOnGround && !(scrSegs[aiCurrIdx].flags & 0x02)) {
        aiLastSolidY = aiTrackY;
      }

      float aiNextX, aiNextY, aiNextZ, aiNextBank;
      scrSampleTrack(aiDistSeg + 1.2f, aiLatPos, &aiNextX, &aiNextY, &aiNextZ, &aiNextBank);
      float aiSegLen = sqrtf((aiNextX - aiTrackX) * (aiNextX - aiTrackX) + (aiNextZ - aiTrackZ) * (aiNextZ - aiTrackZ));
      float aiPitch = (aiSegLen > 0.1f) ? atan2f(aiNextY - aiTrackY, aiSegLen) : 0.0f;

      if (aiOnGround) {
        bool aiTakeoff = false;
        for (int k = 0; k <= 3; k++) {
int sCheck = (aiCurrIdx + k) % scrTotalSegs;
if ((scrSegs[sCheck].flags & 0x08) != 0 || (scrSegs[sCheck].flags & 0x02) != 0) aiTakeoff = true;
}
int aiDistToFinish = (scrStartSeg - aiCurrIdx + scrTotalSegs) % scrTotalSegs;
if (aiTakeoff && !(aiDistToFinish > 0 && aiDistToFinish <= 80)) {
float launchAng = constrain(max(aiPitch, 0.26f), 0.26f, 0.38f);
float takeoffY = (aiLastSolidY > 1.0f) ? max(aiTrackY, aiLastSolidY) : aiTrackY;
aiVelY = sinf(launchAng) * aiSpeed * 42.0f;
aiCarY = takeoffY + 0.5f;
aiOnGround = false;
} else {
aiCarY = aiTrackY;
aiVelY = 0.0f;
}
} else {
aiVelY -= 46.0f * dt;
aiCarY += aiVelY * dt;
bool aiOverHole = (scrSegs[aiCurrIdx].flags & 0x02) != 0;
bool aiBlackWallUp = aiOverHole && (scrSegs[aiCurrIdx].ly1 > scrSegs[aiCurrIdx].ly0 + 12);
if ((!aiOverHole || aiBlackWallUp) && aiCarY <= aiTrackY) {
aiCarY = aiTrackY;
aiLastSolidY = aiTrackY;
aiVelY = 0.0f;
aiOnGround = true;
}
}
}
// --- COMPTAGE DES TOURS DU JOUEUR ---
if (scrTotalSegs > 0) {
int currIdx = ((int)scrDistSeg) % scrTotalSegs;
int distFromStart = (currIdx - scrStartSeg + scrTotalSegs) % scrTotalSegs;
if (distFromStart > scrTotalSegs / 2) {
scrLapArmed = true;
}
if (scrLapArmed && scrOnGround && distFromStart >= 7 && distFromStart <= 45) {
scrLapArmed = false;
scrLap++;
jouerSon(880, 100, 0);
if (scrLap > scrMaxLaps) {
unsigned long tempsSec = (maintenant - scrStartTimeMs) / 1000;
bool joueurGagne = (scrLap > aiLap) || (scrLap == aiLap && scrDistSeg >= aiDistSeg);
int bonusVictoire = joueurGagne ? 1000 : 0;
score = max(100, 5000 + bonusVictoire - (int)tempsSec * 20 - scrDamage * 15);
scrMenuPhase = 2;
if (joueurGagne) jouerMelodieVictoire();
}
}
}
// Rééchantillonnage après avancement
scrSampleTrack(scrDistSeg, scrLatPos, &wx, &wy, &wz, &bank);
scrSampleTrack(scrDistSeg + 1.0f, scrLatPos, &fwdX, &fwdY, &fwdZ, &fwdBank);
int currCheckSeg = (scrTotalSegs > 0) ? (((int)scrDistSeg) % scrTotalSegs) : 0;
if (scrOnGround && scrTotalSegs > 0 && !(scrSegs[currCheckSeg].flags & 0x02)) {
scrLastSolidY = wy;
}
float segLen = sqrtf((fwdX - wx) * (fwdX - wx) + (fwdZ - wz) * (fwdZ - wz));
float targetPitch = (segLen > 0.1f) ? atan2f(fwdY - wy, segLen) : 0.0f;
float prevX, prevY, prevZ, prevBank;
scrSampleTrack(scrDistSeg - 1.0f, scrLatPos, &prevX, &prevY, &prevZ, &prevBank);
float prevSegLen = sqrtf((wx - prevX) * (wx - prevX) + (wz - prevZ) * (wz - prevZ));
float previousPitch = (prevSegLen > 0.1f) ? atan2f(wy - prevY, prevSegLen) : 0.0f;
// Dérive centrifuge en virage
float prevYaw = atan2f(wx - prevX, wz - prevZ);
float currYaw = atan2f(fwdX - wx, fwdZ - wz);
float trackTurn = currYaw - prevYaw;
while (trackTurn > 3.14159f) trackTurn -= 6.28318f;
while (trackTurn < -3.14159f) trackTurn += 6.28318f;
// Suivi du banking
static float prevFrameBank = 0.0f;
static int bankHoldFrames = 0;
scrBankDelta = bank - prevFrameBank;
if (scrOnGround && fabsf(bank) > 0.14f && ((bank > 0 && prevFrameBank > 0) || (bank < 0 && prevFrameBank < 0))) {
bankHoldFrames = min(45, bankHoldFrames + 1);
} else {
bankHoldFrames = max(0, bankHoldFrames - 2);
}
scrBankingGForce = (bankHoldFrames / 45.0f) * 5.5f;
prevFrameBank = bank;
// Déport latéral (synchronisé avec timeScale)
if (scrOnGround) {
scrLatPos += scrSteerAngle * 0.075f * timeScale;
scrLatPos -= trackTurn * scrSpeed * 1.45f * timeScale;
scrLatPos -= sinf(bank) * 0.015f * timeScale;
if (scrLatPos < -1.06f || scrLatPos > 1.06f) {
scrOnGround = false;
scrFallingOffTrack = true;
scrVelY = -4.0f;
jouerSon(180, 90, 0);
}
} else if (!scrFallingOffTrack) {
scrLatPos -= trackTurn * scrSpeed * 1.65f * timeScale;
}
// Physique verticale, sauts et chute hors du circuit
if (scrOnGround) {
int currentSeg = 0;
bool dropTakeoff = false;
bool overHole = false;
if (scrTotalSegs > 0) {
currentSeg = ((int)scrDistSeg) % scrTotalSegs;
for (int k = 0; k <= 3; k++) {
int sCheck = (currentSeg + k) % scrTotalSegs;
if ((scrSegs[sCheck].flags & 0x08) != 0 && scrSpeed > 0.18f) dropTakeoff = true;
if ((scrSegs[sCheck].flags & 0x02) != 0) overHole = true;
}
}
int distToFinish = (scrTotalSegs > 0) ? ((scrStartSeg - currentSeg + scrTotalSegs) % scrTotalSegs) : 999;
bool nearFinish = (distToFinish > 0 && distToFinish <= 80);
bool inBanking = (fabsf(bank) > 0.18f);
float aheadX, aheadY, aheadZ, aheadBank;
scrSampleTrack(scrDistSeg + 2.0f, scrLatPos, &aheadX, &aheadY, &aheadZ, &aheadBank);
float aheadLen = sqrtf((aheadX - fwdX) * (aheadX - fwdX) + (aheadZ - fwdZ) * (aheadZ - fwdZ));
float aheadPitch = (aheadLen > 0.1f) ? atan2f(aheadY - fwdY, aheadLen) : targetPitch;
float minAheadPitch = min(targetPitch, aheadPitch);
bool crestTakeoff = !nearFinish && !inBanking &&
previousPitch > 0.08f &&
minAheadPitch < previousPitch - 0.10f &&
scrSpeed > 0.34f;
float breakDropThresh = scrBoostActif ? -0.13f : -0.16f;
bool sharpDropBreak = !nearFinish && !inBanking &&
minAheadPitch < breakDropThresh &&
minAheadPitch < previousPitch - 0.12f &&
scrSpeed > 0.26f;
if (dropTakeoff || crestTakeoff || sharpDropBreak || overHole) {
if (nearFinish) {
scrVelY = -4.0f;
scrCarY = wy;
scrOnGround = false;
} else {
float launchPitch = scrPitch;
int mphNow = (int)(scrSpeed * 260.0f);
if (dropTakeoff || overHole) {
if (mphNow < 100) {
launchPitch = 0.08f;
} else {
float minAng = scrBoostActif ? 0.25f : 0.20f;
launchPitch = constrain(max(scrPitch, previousPitch), minAng, 0.38f);
}
} else {
launchPitch = constrain(max(scrPitch, previousPitch), 0.15f, 0.28f);
}
float takeoffY = (scrLastSolidY > 1.0f) ? max(wy, scrLastSolidY) : wy;
scrVelY = sinf(launchPitch) * scrSpeed * 40.0f;
scrCarY = takeoffY;
scrOnGround = false;
jouerSon(320, 40, 0);
}
} else {
scrCarY = wy;
scrVelY = 0.0f;
scrPitch += (targetPitch - scrPitch) * min(1.0f, 0.45f * timeScale);
scrRoll += (bank - scrRoll) * min(1.0f, 0.65f * timeScale);
}
} else {
// --- EN VOL OU EN CHUTE HORS PISTE ---
scrVelY -= 46.0f * dt;
scrCarY += scrVelY * dt;
if (scrFallingOffTrack) {
scrLatPos += (scrLatPos > 0.0f) ? (0.45f * dt) : (-0.45f * dt);
scrPitch -= 0.35f * dt;
if (scrPitch < -1.15f) scrPitch = -1.15f;
scrRoll += ((scrLatPos > 0.0f ? 0.55f : -0.55f) - scrRoll) * min(1.0f, 0.08f * timeScale);
if (scrCarY <= 2.0f) {
scrDamage += 10;
scrSpeed = 0.0f;
scrVelY = 0.0f;
scrLatPos = 0.0f;
scrFallingOffTrack = false;
jouerSon(95, 160, 0);
int safeGuard = 0;
while (scrTotalSegs > 0 && (scrSegs[((int)scrDistSeg) % scrTotalSegs].flags & 0x02) != 0 && safeGuard < 30) {
scrDistSeg += 1.0f;
safeGuard++;
}
scrCraneStartMs = maintenant;
scrSampleTrack(scrDistSeg, 0.0f, &wx, &wy, &wz, &bank);
scrLastSolidY = wy;
scrCarY = wy + 22.0f;
scrPitch = 0.0f;
scrRoll = bank;
}
} else {
scrPitch -= 0.34f * dt;
if (scrPitch < -1.15f) scrPitch = -1.15f;
if (scrLatPos < -1.08f || scrLatPos > 1.08f) {
scrFallingOffTrack = true;
} else {
int currentSeg = (scrTotalSegs > 0) ? (((int)scrDistSeg) % scrTotalSegs) : 0;
bool overHole = (scrTotalSegs > 0) && ((scrSegs[currentSeg].flags & 0x02) != 0);
bool isBlackWallUp = overHole && (scrSegs[currentSeg].ly1 > scrSegs[currentSeg].ly0 + 12);
int distToFinishAir = (scrTotalSegs > 0) ? ((scrStartSeg - currentSeg + scrTotalSegs) % scrTotalSegs) : 999;
bool nearFinishAir = (distToFinishAir > 0 && distToFinishAir <= 80);
if (!overHole || isBlackWallUp) {
if (scrCarY <= wy) {
float deckTop = isBlackWallUp ? max(wy, (float)scrSegs[currentSeg].ly1) : wy;
if (scrCarY >= deckTop - 22.0f || nearFinishAir) {
float impact = -scrVelY;
if (!nearFinishAir && impact > 68.0f) {
scrDamage += (int)((impact - 68.0f) * 0.15f);
jouerSon(110, 70, 0);
} else {
jouerSon(220, 30, 0);
}
scrCarY = wy;
scrLastSolidY = wy;
scrVelY = 0.0f;
scrOnGround = true;
scrLastLandMs = maintenant;
} else {
scrDamage += 8;
scrSpeed = 0.0f;
scrVelY = 0.0f;
scrLatPos = 0.0f;
jouerSon(95, 140, 0);
int safeGuard = 0;
while (scrTotalSegs > 0 && (scrSegs[((int)scrDistSeg) % scrTotalSegs].flags & 0x02) != 0 && safeGuard < 30) {
scrDistSeg += 1.0f;
safeGuard++;
}
scrDistSeg += 1.5f;
scrCraneStartMs = maintenant;
scrSampleTrack(scrDistSeg, 0.0f, &wx, &wy, &wz, &bank);
scrLastSolidY = wy;
scrCarY = wy + 22.0f;
scrPitch = 0.0f;
scrRoll = bank;
}
}
} else if (scrCarY < -15.0f) {
scrDamage += 8;
scrSpeed = 0.0f;
scrVelY = 0.0f;
scrLatPos = 0.0f;
jouerSon(95, 140, 0);
int safeGuard = 0;
while (scrTotalSegs > 0 && (scrSegs[((int)scrDistSeg) % scrTotalSegs].flags & 0x02) != 0 && safeGuard < 30) {
scrDistSeg += 1.0f;
safeGuard++;
}
scrDistSeg += 1.5f;
scrCraneStartMs = maintenant;
scrSampleTrack(scrDistSeg, 0.0f, &wx, &wy, &wz, &bank);
scrLastSolidY = wy;
scrCarY = wy + 22.0f;
scrPitch = 0.0f;
scrRoll = bank;
}
}
}
}
}
if (scrDamage >= scrMaxDamage) {
scrDamage = scrMaxDamage;
score = 0;
scrMenuPhase = 2;
jouerSonGameOver();
}
// --- RENDU 3D (PALETTE AMIGA SUBTILE PAR BLOC) ---
float camX = wx;
float camY = scrCarY + 12.0f;
float camZ = wz;
float yaw = atan2f(fwdX - camX, fwdZ - camZ);
float sinY = sinf(yaw), cosY = cosf(yaw);
float sinP = sinf(scrPitch), cosP = cosf(scrPitch);
float camRoll = scrRoll;
float sinR = sinf(-camRoll), cosR = cosf(-camRoll);
float clampedPitch = constrain(scrPitch, -1.15f, 0.65f);
int horizonY = 118 + (int)(tanf(clampedPitch) * 145.0f);
int rollDy = (int)(tanf(constrain(scrRoll, -0.6f, 0.6f)) * (GAME_W / 2));
spr.fillRect(0, TOP_BAR_H, GAME_W, GAME_H - TOP_BAR_H, 0x24BE);
// Sol marron clair (0xBC2B)
int yL_hor = constrain(horizonY - rollDy, TOP_BAR_H, GAME_H - 1);
int yR_hor = constrain(horizonY + rollDy, TOP_BAR_H, GAME_H - 1);
spr.fillTriangle(0, yL_hor, GAME_W - 1, yR_hor, 0, GAME_H - 1, 0xBC2B);
spr.fillTriangle(GAME_W - 1, yR_hor, GAME_W - 1, GAME_H - 1, 0, GAME_H - 1, 0xBC2B);
const int HORIZON_SEGS = 34;
int baseSeg = ((int)scrDistSeg) % max(1, scrTotalSegs);
int nearL_X = 0, nearL_Y = GAME_H, nearR_X = GAME_W - 1, nearR_Y = GAME_H;
bool hasNearEdge = false;
uint16_t nearRoadCol = 0xCE98;
for (int step = HORIZON_SEGS; step >= 0; step--) {
int sIdx = (baseSeg + step) % scrTotalSegs;
ScrSegment *s = &scrSegs[sIdx];
int sxL0, syL0, sxR0, syR0, sxL1, syL1, sxR1, syR1;
bool v0 = scrProject3D(s->lx0, s->ly0, s->lz0, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &sxL0, &syL0);
bool v1 = scrProject3D(s->rx0, s->ry0, s->rz0, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &sxR0, &syR0);
bool v2 = scrProject3D(s->lx1, s->ly1, s->lz1, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &sxL1, &syL1);
bool v3 = scrProject3D(s->rx1, s->ry1, s->rz1, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &sxR1, &syR1);
uint16_t roadCol = ((s->pieceIdx & 1) == 0) ? 0xDF3B : 0xCE98;
if (s->flags & 0x02) roadCol = TFT_BLACK;
if (s->flags & 0x04) roadCol = TFT_RED;
if (!v0 || !v1) {
if (v2 && v3 && step <= 1 && !(s->flags & 0x02) && !scrFallingOffTrack) {
spr.fillTriangle(sxL1, syL1, sxR1, syR1, -20, GAME_H, roadCol);
spr.fillTriangle(sxR1, syR1, GAME_W + 20, GAME_H, -20, GAME_H, roadCol);
spr.drawLine(sxL1, syL1, -20, GAME_H, TFT_WHITE);
spr.drawLine(sxR1, syR1, GAME_W + 20, GAME_H, TFT_WHITE);
}
continue;
}
if (!v2 || !v3) continue;
int gxL0, gyL0, gxR0, gyR0, gxL1, gyL1, gxR1, gyR1;
bool g0 = scrProject3D(s->lx0, 0.0f, s->lz0, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &gxL0, &gyL0);
bool g1 = scrProject3D(s->rx0, 0.0f, s->rz0, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &gxR0, &gyR0);
bool g2 = scrProject3D(s->lx1, 0.0f, s->lz1, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &gxL1, &gyL1);
bool g3 = scrProject3D(s->rx1, 0.0f, s->rz1, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &gxR1, &gyR1);
if (!g0) { gxL0 = sxL0; gyL0 = GAME_H; }
if (!g1) { gxR0 = sxR0; gyR0 = GAME_H; }
if (!g2) { gxL1 = sxL1; gyL1 = GAME_H; }
if (!g3) { gxR1 = sxR1; gyR1 = GAME_H; }
uint16_t sideCol = ((s->pieceIdx & 1) == 0) ? 0xEF5C : 0x9122;
spr.fillTriangle(sxL0, syL0, sxL1, syL1, gxL0, gyL0, sideCol);
spr.fillTriangle(sxL1, syL1, gxL1, gyL1, gxL0, gyL0, sideCol);
spr.fillTriangle(sxR0, syR0, sxR1, syR1, gxR0, gyR0, sideCol);
spr.fillTriangle(sxR1, syR1, gxR1, gyR1, gxR0, gyR0, sideCol);
spr.fillTriangle(sxL0, syL0, sxR0, syR0, sxL1, syL1, roadCol);
spr.fillTriangle(sxR0, syR0, sxR1, syR1, sxL1, syL1, roadCol);
uint16_t edgeCol = ((s->flags & 1) == 0) ? TFT_WHITE : TFT_RED;
spr.drawLine(sxL0, syL0, sxL1, syL1, edgeCol);
spr.drawLine(sxR0, syR0, sxR1, syR1, edgeCol);
if (step <= 1) {
nearL_X = sxL0; nearL_Y = syL0;
nearR_X = sxR0; nearR_Y = syR0;
nearRoadCol = (s->flags & 0x04) ? TFT_RED : roadCol;
hasNearEdge = true;
}
}
if (hasNearEdge && scrOnGround && nearL_Y < 180) {
spr.fillTriangle(nearL_X, nearL_Y, nearR_X, nearR_Y, -20, 180, nearRoadCol);
spr.fillTriangle(nearR_X, nearR_Y, GAME_W + 20, 180, -20, 180, nearRoadCol);
}
// --- RENDU 3D POLYGONAL DU CONCURRENT IA ---
float aiX, aiY, aiZ, aiBank;
scrSampleTrack(aiDistSeg, aiLatPos, &aiX, &aiY, &aiZ, &aiBank);
float aiGroundY = aiY;
if (!aiOnGround && aiCarY > aiGroundY) aiY = aiCarY;
float aiFwdX, aiFwdY, aiFwdZ, aiFwdBank;
scrSampleTrack(aiDistSeg + 1.2f, aiLatPos, &aiFwdX, &aiFwdY, &aiFwdZ, &aiFwdBank);
if (!aiOnGround) aiFwdY = aiY + (aiVelY * 0.03f);
float dist3D = sqrtf((aiX - camX) * (aiX - camX) + (aiZ - camZ) * (aiZ - camZ));
if (dist3D > 8.0f && dist3D < 540.0f) {
float fx = aiFwdX - aiX, fy = aiFwdY - aiY, fz = aiFwdZ - aiZ;
float fLen = sqrtf(fx * fx + fy * fy + fz * fz);
if (fLen > 0.01f) { fx /= fLen; fy /= fLen; fz /= fLen; }
else { fx = 0.0f; fy = 0.0f; fz = 1.0f; }
float rx0 = fz, ry0 = 0.0f, rz0 = -fx;
float rLen0 = sqrtf(rx0 * rx0 + rz0 * rz0);
if (rLen0 > 0.01f) { rx0 /= rLen0; rz0 /= rLen0; }
float ux0 = fy * rz0 - fz * ry0;
float uy0 = fz * rx0 - fx * rz0;
float uz0 = fx * ry0 - fy * rx0;
float cosB = cosf(aiBank), sinB = sinf(aiBank);
float rx = rx0 * cosB + ux0 * sinB;
float ry = ry0 * cosB + uy0 * sinB;
float rz = rz0 * cosB + uz0 * sinB;
float ux = ux0 * cosB - rx0 * sinB;
float uy = uy0 * cosB - ry0 * sinB;
float uz = uz0 * cosB - rz0 * sinB;
auto projAI = [&](float r, float u, float f, int *sx, int *sy) -> bool {
float wxP = aiX + rx * r + ux * u + fx * f;
float wyP = aiY + ry * r + uy * u + fy * f;
float wzP = aiZ + rz * r + uz * u + fz * f;
return scrProject3D(wxP, wyP, wzP, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, sx, sy);
};
float halfW = 4.2f;
float wheelW = 6.2f;
float lenF = 7.5f;
float lenR = -7.0f;
float bodyH = 4.8f;
float cageH = 8.1f;
float wingH = 9.6f;
int pNoseX, pNoseY;
int pFrontLX, pFrontLY, pFrontRX, pFrontRY;
int pRearBotLX, pRearBotLY, pRearBotRX, pRearBotRY;
int pRearTopLX, pRearTopLY, pRearTopRX, pRearTopRY;
int pCageX, pCageY;
int pWingLX, pWingLY, pWingRX, pWingRY;
int wRL_x, wRL_y, wRR_x, wRR_y, wFL_x, wFL_y, wFR_x, wFR_y;
bool ok = projAI(0.0f, 2.1f, lenF, &pNoseX, &pNoseY);
ok &= projAI(-halfW, bodyH, 1.5f, &pFrontLX, &pFrontLY);
ok &= projAI( halfW, bodyH, 1.5f, &pFrontRX, &pFrontRY);
ok &= projAI(-halfW, 1.2f, lenR, &pRearBotLX, &pRearBotLY);
ok &= projAI( halfW, 1.2f, lenR, &pRearBotRX, &pRearBotRY);
ok &= projAI(-halfW, bodyH, lenR, &pRearTopLX, &pRearTopLY);
ok &= projAI( halfW, bodyH, lenR, &pRearTopRX, &pRearTopRY);
ok &= projAI(0.0f, cageH, -1.0f, &pCageX, &pCageY);
ok &= projAI(-halfW - 1.2f, wingH, lenR - 0.5f, &pWingLX, &pWingLY);
ok &= projAI( halfW + 1.2f, wingH, lenR - 0.5f, &pWingRX, &pWingRY);
ok &= projAI(-wheelW, 3.0f, lenR + 1.0f, &wRL_x, &wRL_y);
ok &= projAI( wheelW, 3.0f, lenR + 1.0f, &wRR_x, &wRR_y);
ok &= projAI(-wheelW + 0.5f, 2.25f, lenF - 2.0f, &wFL_x, &wFL_y);
ok &= projAI( wheelW - 0.5f, 2.25f, lenF - 2.0f, &wFR_x, &wFR_y);
if (ok && pNoseX > -40 && pNoseX < GAME_W + 40) {
int rWheel = constrain((int)(340.0f / dist3D), 2, 11);
int fWheel = max(2, (rWheel * 2) / 3);
int shLX, shLY, shRX, shRY, shNX, shNY;
if (scrProject3D(aiX - rx * halfW - fx * 5.0f, aiGroundY + 0.5f, aiZ - rz * halfW - fz * 5.0f, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &shLX, &shLY) &&
scrProject3D(aiX + rx * halfW - fx * 5.0f, aiGroundY + 0.5f, aiZ + rz * halfW - fz * 5.0f, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &shRX, &shRY) &&
scrProject3D(aiX + fx * lenF, aiGroundY + 0.5f, aiZ + fz * lenF, camX, camY, camZ, sinY, cosY, sinP, cosP, sinR, cosR, &shNX, &shNY)) {
spr.fillTriangle(shLX, shLY, shRX, shRY, shNX, shNY, TFT_BLACK);
}
spr.drawLine(wFL_x, wFL_y, wFR_x, wFR_y, TFT_BLACK);
spr.fillCircle(wFL_x, wFL_y, fWheel, TFT_BLACK);
spr.fillCircle(wFR_x, wFR_y, fWheel, TFT_BLACK);
spr.fillTriangle(pNoseX, pNoseY, pFrontLX, pFrontLY, pFrontRX, pFrontRY, 0xF800);
spr.drawLine(pNoseX, pNoseY, pFrontLX, pFrontLY, TFT_YELLOW);
spr.drawLine(pNoseX, pNoseY, pFrontRX, pFrontRY, TFT_YELLOW);
spr.fillTriangle(pFrontLX, pFrontLY, pFrontRX, pFrontRY, pRearTopLX, pRearTopLY, 0xD800);
spr.fillTriangle(pFrontRX, pFrontRY, pRearTopRX, pRearTopRY, pRearTopLX, pRearTopLY, 0xD800);
spr.fillTriangle(pRearTopLX, pRearTopLY, pRearTopRX, pRearTopRY, pRearBotLX, pRearBotLY, 0x9000);
spr.fillTriangle(pRearTopRX, pRearTopRY, pRearBotRX, pRearBotRY, pRearBotLX, pRearBotLY, 0x9000);
spr.drawLine(pRearTopLX, pRearTopLY, pRearTopRX, pRearTopRY, TFT_WHITE);
spr.drawLine(pFrontLX, pFrontLY, pCageX, pCageY, TFT_LIGHTGREY);
spr.drawLine(pFrontRX, pFrontRY, pCageX, pCageY, TFT_LIGHTGREY);
spr.drawLine(pRearTopLX, pRearTopLY, pCageX, pCageY, TFT_LIGHTGREY);
spr.drawLine(pRearTopRX, pRearTopRY, pCageX, pCageY, TFT_LIGHTGREY);
if (rWheel >= 4) {
spr.fillCircle(pCageX, pCageY + max(1, rWheel / 3), max(2, rWheel / 2), TFT_YELLOW);
}
spr.drawLine(wRL_x, wRL_y, wRR_x, wRR_y, TFT_BLACK);
spr.fillCircle(wRL_x, wRL_y, rWheel, TFT_BLACK);
spr.drawCircle(wRL_x, wRL_y, rWheel, TFT_DARKGREY);
spr.fillCircle(wRR_x, wRR_y, rWheel, TFT_BLACK);
spr.drawCircle(wRR_x, wRR_y, rWheel, TFT_DARKGREY);
spr.drawLine(pRearTopLX, pRearTopLY, pWingLX, pWingLY, TFT_LIGHTGREY);
spr.drawLine(pRearTopRX, pRearTopRY, pWingRX, pWingRY, TFT_LIGHTGREY);
spr.drawLine(pWingLX, pWingLY, pWingRX, pWingRY, TFT_WHITE);
spr.drawLine(pWingLX, pWingLY - 1, pWingRX, pWingRY - 1, TFT_WHITE);
spr.drawLine(pWingLX, pWingLY + 1, pWingRX, pWingRY + 1, TFT_RED);
}
}
// --- BARRE SUPÉRIEURE (TTGO 135x240 avec compteur FPS) ---
static uint16_t scrFpsFrames = 0;
static unsigned long scrFpsLastMs = 0;
static int scrFpsVal = 30;
scrFpsFrames++;
if (maintenant - scrFpsLastMs >= 500) {
scrFpsVal = (scrFpsFrames * 1000) / (maintenant - scrFpsLastMs);
scrFpsFrames = 0;
scrFpsLastMs = maintenant;
}
dessinerBarreHaute(tensionBatGlobale);
spr.setTextSize(1);
spr.setTextColor(TFT_YELLOW);
spr.setCursor(4, 7);
bool joueurEnTete = (scrLap > aiLap) || (scrLap == aiLap && scrDistSeg >= aiDistSeg);
spr.print(joueurEnTete ? "1er/2" : "2e/2");
// Affichage des FPS au centre du bandeau (entre 1er/2 et le chrono)
spr.setTextColor(TFT_CYAN);
spr.setCursor(40, 7);
spr.print(scrFpsVal); spr.print("fps");
unsigned long elapsedSec = (maintenant - scrStartTimeMs) / 1000;
spr.setTextColor(TFT_WHITE);
spr.setCursor(74, 7);
spr.print(elapsedSec); spr.print("s");
dessinerCockpitStunt(maintenant);
btnG_prev = g;
btnD_prev = d;
}
#endif