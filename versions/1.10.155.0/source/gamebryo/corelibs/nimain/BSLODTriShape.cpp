#include "gamebryo/corelibs/nimain/bslodtrishape.h"
#include "gamebryo/corelibs/nimain/niobject.h"

namespace CreateNS_BSLODTriShape {

NiObject *Create() {
    return BSLODTriShape::CreateObject();
}

}  // namespace CreateNS_BSLODTriShape

unsigned int BSLODTriShape::GetStartIndex(unsigned int aLodLevel) const {
    int sum = 0;
    if ((aLodLevel &0x80) > 0) {
        unsigned int uistartPrimitive = aLodLevel & 0xFFFFFF7F;
        for (unsigned int uiactiveindex = 0; uiactiveindex < uistartPrimitive; ++uiactiveindex)
            sum += uiNumPrimitivesA[uiactiveindex];
    }
    return sum * 3;
}

unsigned int BSLODTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const {
    unsigned int uiactivePrimCount = 0;
    if ((auiLODMode &0x80) > 0) {
        uiactivePrimCount = uiNumPrimitivesA[auiLODMode & 0xFFFFFF7F];
    } else {
        for (unsigned int uiactiveIndex = 0; uiactiveIndex < auiLODMode; ++uiactiveIndex)
            uiactivePrimCount += uiNumPrimitivesA[uiactiveIndex];
    }
    return uiactivePrimCount;
}

unsigned int BSLODTriShape::GetRenderableTris(unsigned int auiLODMode) {
    return GetNumPrimitivesAtLodMode(auiLODMode);
}
