#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bshavok/bhkextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "bhkExtraData.cpp"

bhkExtraData::~bhkExtraData() {
    AutoMemContext memContext(MC_GB_COLLISION, true, BS_FILE, 24);
    RemoveAllControllers();
}

NiObject *bhkExtraData::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_GB_EXTRADATA, true, BS_FILE, 38);
    bhkExtraData *pExtraData = new bhkExtraData;
    CopyMembers(pExtraData, arCloneData);
    return pExtraData;
}

void bhkExtraData::ProcessClone(NiCloningProcess &arCloneData) {
    NiObject::ProcessClone(arCloneData);
}

void bhkExtraData::LoadBinary(NiStream &arStream) {
    NiExtraData::LoadBinary(arStream);
    arStream.ReadMultipleLinkIDs();
}

namespace CreateNS_bhkExtraData {

NiObject *Create() {
    return bhkExtraData::CreateObject();
}

}  // namespace CreateNS_bhkExtraData

void bhkExtraData::PrependController(NiTimeController *apController) {
    if (apController)
        pControllerA.Add(apController);
}

void bhkExtraData::SetControllers(NiTimeController *apController) {}
