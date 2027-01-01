#pragma once
#include "bscore/bscoretypes.h"

// The random numbers of the thread.
namespace BSRandom {

void Init(unsigned int auiSeed);

unsigned int UnsignedInt();
unsigned int UnsignedInt(unsigned int auiMax);
unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);
int Int();
int Int(int aiMin, int aiMax);

float Float(float afMin, float afMax);
float Float0To1();
float Float0To1Seed(unsigned int auiSeed);
float FloatNeg1To1();
float FloatTwoPi();
float FloatNegPiToPi();

inline bool Bool() { return UnsignedInt() < 0x7FFFFFFF; }

// True with a chance from 0 to 1.
inline bool Bool(float afChance) { return Float0To1() <= afChance; }

}  // namespace BSRandom

inline unsigned int Random() { return BSRandom::UnsignedInt(0xFFFFFFFF); }
inline unsigned int RandomUnsignedInt(unsigned int auiMin, unsigned int auiMax) { return BSRandom::UnsignedInt(auiMin, auiMax); }
inline unsigned int RandomUnsignedInt(unsigned int auiMax) { return BSRandom::UnsignedInt(auiMax); }
inline int RandomInt(int aiMin, int aiMax) { return BSRandom::Int(aiMin, aiMax + 1); }
inline float RandomFloat(float afMin, float afMax) { return BSRandom::Float(afMin, afMax); }
inline float RandomFloat0To1() { return BSRandom::Float0To1(); }
inline float RandomFloatNeg1To1() { return BSRandom::FloatNeg1To1(); }
inline float RandomFloatTwoPi() { return BSRandom::FloatTwoPi(); }
inline float RandomFloatNegPiToPi() { return BSRandom::FloatNegPiToPi(); }
inline bool RandomBool() { return BSRandom::Bool(); }
inline bool RandomBool(float afChance) { return BSRandom::Bool(afChance); }
inline bool RandomBoolChance(float afChance) { return BSRandom::Bool(afChance); }
