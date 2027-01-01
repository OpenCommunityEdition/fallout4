#include <string.h>
#include "bscore/bsspinlock.h"
#include "gamebryo/corelibs/nimain/bsdynamiclines.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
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

void BSDynamicLines::CopyMembers(BSDynamicLines *pkDest, NiCloningProcess &kCloning) {
    BSDynamicLines *pDynamicLines = this;
    BSDynamicLines *pDynamicLines2 = pkDest;
    NiCloningProcess *pCloningProcess = &kCloning;
    pDynamicLines->BSGeometry::CopyMembers(pDynamicLines2, *pCloningProcess);
    if (pDynamicLines2->QRendererData())
        IRendererResourceManager::pInstance->DecRefDynamicTriShape(pDynamicLines2->QRendererData());
    if (pDynamicLines->QRendererData())
        IRendererResourceManager::pInstance->IncRefDynamicTriShape(pDynamicLines->QRendererData());
    pDynamicLines2->SetRendererData(pDynamicLines->QRendererData());
    pDynamicLines2->usLineCount = pDynamicLines->usLineCount;
    pDynamicLines2->usVertexCount = pDynamicLines->usVertexCount;
    unsigned int uiValue = pDynamicLines->uiDynamicDataSize;
    if (uiValue != pDynamicLines2->uiDynamicDataSize) {
        _NiFree(pDynamicLines2->pDynamicData);
        void *pData = _NiMalloc(uiValue);
        pDynamicLines2->pDynamicData = pData;
    }
    pDynamicLines2->uiDynamicDataSize = uiValue;
    BSmemcpy(pDynamicLines2->pDynamicData, pDynamicLines->uiDynamicDataSize, pDynamicLines->pDynamicData, pDynamicLines->uiDynamicDataSize);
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
