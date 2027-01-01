#include <random>
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "BSRandom.cpp"
namespace { extern bool bInitialized; }
namespace { extern float Float0To1DistA[512]; }

namespace {

std::mersenne_twister_engine<unsigned int, 32, 624, 397, 31, 2567483615, 11, 4294967295, 7, 2636928640, 15, 4022730752, 18,
    1812433253> Generator;

}  // namespace

namespace BSRandom {

float Float0To1Seed(unsigned int aSeed) {
    BSASSERT(147, bInitialized, "BSRandom is not initialized.");
    return Float0To1DistA[aSeed & 0x1FF];
}

}  // namespace BSRandom
