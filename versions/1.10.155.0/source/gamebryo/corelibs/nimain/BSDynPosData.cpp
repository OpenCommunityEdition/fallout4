#include "bscore/bsassert.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsdynposdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"

#undef BS_FILE
#define BS_FILE "BSDynPosData.cpp"

const BSFixedString BSDynPosData::TagS("DynPosData");

NiObject *BSDynPosData::CreateClone(NiCloningProcess &arCloningProcess) {
    BSASSERT(35, false, "This ExtraData should not be on an object during cloning.  It is very transitory and should have been removed already.");
    return this;
}
