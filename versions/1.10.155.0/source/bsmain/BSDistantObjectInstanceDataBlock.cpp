#include "bsmain/bsdistantobjectinstancedatablock.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSDistantObjectInstanceDataBlock::BSDistantObjectInstanceDataBlock() : pData(0), pIDs(0), uiInstanceCount(0), uiObject(0) {}

void BSDistantObjectInstanceDataBlock::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool BSDistantObjectInstanceDataBlock::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

bool BSDistantObjectInstanceDataBlock::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}

namespace CreateNS_BSDistantObjectInstanceDataBlock {

NiObject *Create() {
    return BSDistantObjectInstanceDataBlock::CreateObject();
}

}  // namespace CreateNS_BSDistantObjectInstanceDataBlock
