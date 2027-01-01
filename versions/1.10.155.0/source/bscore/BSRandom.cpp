
namespace { extern float Float0To1DistA[512]; }

namespace BSRandom {

float Float0To1Seed(unsigned int aSeed) {
    return Float0To1DistA[aSeed & 0x1FF];
}

}  // namespace BSRandom
