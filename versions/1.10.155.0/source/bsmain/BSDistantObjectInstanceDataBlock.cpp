#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsdistantobjectinstancedatablock.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "BSDistantObjectInstanceDataBlock.cpp"

BSDistantObjectInstanceDataBlock::BSDistantObjectInstanceDataBlock() : pData(0), pIDs(0), uiInstanceCount(0), uiObject(0) {}

BSDistantObjectInstanceDataBlock::~BSDistantObjectInstanceDataBlock() {
    Instance *oldInstances = pData;
    delete[] oldInstances;
    unsigned int *oldTransforms = pIDs;
    delete[] oldTransforms;
}

void BSDistantObjectInstanceDataBlock::SetInstance(unsigned int auiIndex, const BSDistantObjectInstanceDataBlock::Instance &aData,
    unsigned int auiID) {
    BSmemcpy(&pData[auiIndex], 32, &aData, 32);
    pIDs[auiIndex] = auiID;
}

void BSDistantObjectInstanceDataBlock::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool BSDistantObjectInstanceDataBlock::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}

bool BSDistantObjectInstanceDataBlock::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject);
}

NiObject *BSDistantObjectInstanceDataBlock::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 85);
    return new BSDistantObjectInstanceDataBlock;
}

namespace CreateNS_BSDistantObjectInstanceDataBlock {

NiObject *Create() {
    return BSDistantObjectInstanceDataBlock::CreateObject();
}

}  // namespace CreateNS_BSDistantObjectInstanceDataBlock

NiObject *BSDistantObjectInstanceDataBlock::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 86);
    BSDistantObjectInstanceDataBlock *pkObject = new BSDistantObjectInstanceDataBlock;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}
