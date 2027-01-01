#include "gamebryo/corelibs/nimain/bsdynposdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"

NiObject *BSDynPosData::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}
