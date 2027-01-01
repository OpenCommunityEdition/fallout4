#include "bscore/bstobjectarena.h"
#include "gamebryo/corelibs/nimain/niobjectgarbage.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

bool NiObjectGarbage::IsEmpty() {
    return ObjectGarbageA.QSize() == 0;
}

unsigned int NiObjectGarbage::GetCount() {
    return ObjectGarbageA.QSize();
}
