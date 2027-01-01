#include "bscore/bsspinlock.h"
#include "gamebryo/corelibs/nimain/bsdynamiclines.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void * _NiMalloc(unsigned __int64 stSizeInBytes);
void _NiFree(void * pvMem);

BSDynamicLines::BSDynamicLines(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount,
    unsigned int auiDynamicBufferSize) {
    ucType = 13;
    SetVertexDesc(auiVertexDesc);
    usVertexCount = auiVertexCount;
    usLineCount = auiLineCount;
    uiDynamicDataSize = auiDynamicBufferSize;
    pDynamicData = _NiMalloc(auiDynamicBufferSize);
}

void * BSDynamicLines::LockDynamicData() {
    DynamicDataAccessSpinLock.Lock(0);
    return pDynamicData;
}

void BSDynamicLines::SetDynamicDataSize(unsigned int auiDynamicDataSize) {
    if (auiDynamicDataSize != uiDynamicDataSize) {
        _NiFree(pDynamicData);
        void * object = _NiMalloc(auiDynamicDataSize);
        uiDynamicDataSize = auiDynamicDataSize;
        pDynamicData = object;
        return;
    }
    uiDynamicDataSize = auiDynamicDataSize;
}

namespace CreateNS_BSDynamicLines {

NiObject *Create() {
    return BSDynamicLines::CreateObject();
}

}  // namespace CreateNS_BSDynamicLines

void BSDynamicLines::LinkObject(NiStream &kStream) {
    BSGeometry::LinkObject(kStream);
}

bool BSDynamicLines::RegisterStreamables(NiStream &kStream) {
    return BSGeometry::RegisterStreamables(kStream);
}

bool BSDynamicLines::IsEqual(NiObject *pkObject) {
    return false;
}
