#include "scaleform/kernel/heappt/heappt_allocengine.h"

namespace Scaleform { namespace HeapPT {

void AllocEngine::compilerAsserts() {}

AllocEngine::~AllocEngine() {
    FreeAll();
}

}}  // namespace Scaleform::HeapPT
