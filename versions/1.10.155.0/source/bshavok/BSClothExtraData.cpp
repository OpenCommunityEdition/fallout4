#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bshavok/bsclothextradata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiObject *BSClothExtraData::CreateObject() {
    AutoMemContext memContext(MC_HAVOK_SYSTEM, true, __FILE__, __LINE__);
    return new BSClothExtraData;
}

namespace CreateNS_BSClothExtraData {

NiObject *Create() {
    return BSClothExtraData::CreateObject();
}

}  // namespace CreateNS_BSClothExtraData

void BSClothExtraData::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSClothExtraData::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

bool BSClothExtraData::IsEqual(NiObject *pObject) {
    return NiObject::IsEqual(pObject);
}

NiObject *BSClothExtraData::CreateClone(NiCloningProcess &arCloning) {
    AutoMemContext memContext(MC_HAVOK_SYSTEM, true, __FILE__, __LINE__);
    BSClothExtraData *pClothExtraData = new BSClothExtraData;
    CopyMembers(pClothExtraData, arCloning);
    return pClothExtraData;
}

bool BSClothExtraData::KeepForExport() const {
    return true;
}
