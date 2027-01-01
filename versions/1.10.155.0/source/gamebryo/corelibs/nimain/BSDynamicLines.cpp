#include "bscore/bsspinlock.h"
#include "gamebryo/corelibs/nimain/bsdynamiclines.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

BSDynamicLines::BSDynamicLines(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount,
    unsigned int auiDynamicBufferSize) {
    ucType = 13;
    SetVertexDesc(auiVertexDesc);
    usVertexCount = auiVertexCount;
    usLineCount = auiLineCount;
    uiDynamicDataSize = auiDynamicBufferSize;
    pDynamicData = _NiMalloc(auiDynamicBufferSize);
}

BSDynamicLines::BSDynamicLines() : uiDynamicDataSize(0), pDynamicData(0) {
    ucType = 13;
}

BSDynamicLines::~BSDynamicLines() {
    if (pDynamicData)
        _NiFree(pDynamicData);
    if (QRendererData()) {
        IRendererResourceManager *obj = IRendererResourceManager::pInstance;
        obj->DecRefDynamicLines(QRendererData());
        SetRendererData(0);
    }
}

void *BSDynamicLines::LockDynamicData() {
    DynamicDataAccessSpinLock.Lock(0);
    return pDynamicData;
}

void BSDynamicLines::UnlockDynamicData() {
    DynamicDataAccessSpinLock.Unlock();
}

void BSDynamicLines::SetDynamicDataSize(unsigned int auiDynamicDataSize) {
    if (auiDynamicDataSize != uiDynamicDataSize) {
        _NiFree(pDynamicData);
        void *object = _NiMalloc(auiDynamicDataSize);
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

void BSDynamicLines::SaveBinary(NiStream &kStream) {
    BSGeometry::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiDynamicDataSize);
}

bool BSDynamicLines::IsEqual(NiObject *pkObject) {
    return false;
}
