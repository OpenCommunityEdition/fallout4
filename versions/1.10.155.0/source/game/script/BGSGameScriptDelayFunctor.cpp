#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/script/bgsgamescriptdelayfunctor.h"

namespace GameScript { namespace { extern bool bDelayFunctorFactoriesInitialized; } }
namespace GameScript { namespace { extern DelayFunctorFactory **pDelayFunctorFactoriesA; } }

namespace GameScript { namespace {

void InitializeFactories() {
    if (!bDelayFunctorFactoriesInitialized) {
        memset(&pDelayFunctorFactoriesA, 0, 248);
        bDelayFunctorFactoriesInitialized = true;
    }
}

}}  // namespace GameScript

namespace GameScript {

DelayFunctor::~DelayFunctor() {}

bool DelayFunctor::WantsRequeue() const {
    return false;
}

DelayFunctorFactory::~DelayFunctorFactory() {}

}  // namespace GameScript
