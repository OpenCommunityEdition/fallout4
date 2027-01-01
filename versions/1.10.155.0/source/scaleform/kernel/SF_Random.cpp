#include "scaleform/kernel/sf_random.h"
#include "scaleform/kernel/sf_timer.h"

extern Scaleform::Alg::Random::Generator Generator_1;

namespace Scaleform { namespace Alg {

Scaleform::Alg::Random::Generator Generator_1;

void Random::SeedRandom(unsigned long aiValue) {
    Generator_1.SeedRandom(aiValue);
}

Random::Generator::Generator() : C(0x587C4), I(7) {
    SeedRandom(Timer::GetTicksMs());
}

}}  // namespace Scaleform::Alg
