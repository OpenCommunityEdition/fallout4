#include <windows.h>
#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/bsdynamiclines.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "BSDynamicLines.cpp"
namespace DirectX { namespace PackedVector { unsigned short *XMConvertFloatToHalfStream(unsigned short *pOutputStream, unsigned __int64 OutputStride, const float *pInputStream, unsigned __int64 InputStride, unsigned __int64 FloatCount); } }
void _NiFree(void *);
void *_NiMalloc(unsigned __int64);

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

void BSDynamicLines::UpdateDynamicPositions(NiPoint3 *apPositions, bool abComputeBound) {
    unsigned short *pData = static_cast<unsigned short *>(pDynamicData);
    unsigned int uiStride = GetVertexSize1();
    DirectX::PackedVector::XMConvertFloatToHalfStream(pData, uiStride, &apPositions->x, 12, usVertexCount);
    DirectX::PackedVector::XMConvertFloatToHalfStream(&pData[1], uiStride, &apPositions->y, 12, usVertexCount);
    DirectX::PackedVector::XMConvertFloatToHalfStream(&pData[2], uiStride, &apPositions->z, 12, usVertexCount);
    if (abComputeBound)
        kModelBound.ComputeFromData(usVertexCount, apPositions);
}

NiObject *BSDynamicLines::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 140);
    BSDynamicLines *pkObject = new BSDynamicLines;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

void BSDynamicLines::CopyMembers(BSDynamicLines *pkDest, NiCloningProcess &kCloning) {
    BSGeometry::CopyMembers(pkDest, kCloning);
    if (pkDest->QRendererData())
        IRendererResourceManager::pInstance->DecRefDynamicTriShape(pkDest->QRendererData());
    if (QRendererData())
        IRendererResourceManager::pInstance->IncRefDynamicTriShape(QRendererData());
    pkDest->SetRendererData(QRendererData());
    pkDest->usLineCount = usLineCount;
    pkDest->usVertexCount = usVertexCount;
    unsigned int uiDynamicDataSize2 = uiDynamicDataSize;
    if (uiDynamicDataSize2 != pkDest->uiDynamicDataSize) {
        _NiFree(pkDest->pDynamicData);
        pkDest->pDynamicData = _NiMalloc(uiDynamicDataSize2);
    }
    pkDest->uiDynamicDataSize = uiDynamicDataSize2;
    memcpy_s(pkDest->pDynamicData, uiDynamicDataSize, pDynamicData, uiDynamicDataSize);
}

NiObject *BSDynamicLines::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 163);
    return new BSDynamicLines;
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
