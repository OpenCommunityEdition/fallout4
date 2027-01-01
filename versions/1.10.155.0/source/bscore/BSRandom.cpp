#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "BSRandom.cpp"
namespace { extern bool bInitialized; }
namespace { extern float Float0To1DistA[512]; }

namespace BSRandom {

float Float0To1Seed(unsigned int aSeed) {
    BSASSERT(147, bInitialized, "BSRandom is not initialized.");
    return Float0To1DistA[aSeed & 0x1FF];
}

}  // namespace BSRandom
