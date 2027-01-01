#include "bscore/bsspinlock.h"
#include "bscore/bstobjectarena.h"
#include "gamebryo/corelibs/nimain/niobjectgarbage.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

BSSpinLock NiObjectGarbage::CritSec;

void NiObjectGarbage::Init(float afTime) {
    fMaxTime = afTime;
}

bool NiObjectGarbage::IsEmpty() {
    return ObjectGarbageA.QEmpty();
}

unsigned int NiObjectGarbage::GetCount() {
    return ObjectGarbageA.QSize();
}
