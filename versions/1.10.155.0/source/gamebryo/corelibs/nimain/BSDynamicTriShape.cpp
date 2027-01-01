#include <windows.h>
#include "bscore/bsspinlock.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace DirectX { namespace PackedVector { unsigned short *XMConvertFloatToHalfStream(unsigned short *pOutputStream, unsigned __int64 OutputStride, const float *pInputStream, unsigned __int64 InputStride, unsigned __int64 FloatCount); } }
void _NiFree(void *);
namespace BSGraphics { extern Renderer gRenderer; }

BSDynamicTriShape::BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount,
    unsigned int auiDynamicBufferSize) : uiFrameCount(0) {
    ucType = 4;
    SetVertexDesc(auiVertexDesc);
    VertexCount = auiVertexCount;
    TriangleCount = auiTriangleCount;
    uiDynamicDataSize = auiDynamicBufferSize;
    pDynamicData = _NiMalloc(uiDynamicDataSize);
    BSGraphics::gRenderer.BuildDynamicTriShapeData(DynamicData, uiDynamicDataSize);
}

BSDynamicTriShape::BSDynamicTriShape() : uiDynamicDataSize(0), uiFrameCount(0), pDynamicData(0) {
    ucType = 4;
}

BSDynamicTriShape::~BSDynamicTriShape() {
    if (pDynamicData)
        _NiFree(pDynamicData);
    if (QRendererData()) {
        IRendererResourceManager::pInstance->DecRefDynamicTriShape(QRendererData());
        SetRendererData(0);
    }
    BSGraphics::gRenderer.CleanupDynamicTriShapeData(DynamicData);
}

void *BSDynamicTriShape::LockDynamicData() {
    DynamicDataAccessSpinLock.Lock(0);
    return pDynamicData;
}

const void *BSDynamicTriShape::LockDynamicDataForRead() {
    DynamicDataAccessSpinLock.Lock(0);
    return pDynamicData;
}

void BSDynamicTriShape::UnlockDynamicData() {
    DynamicDataAccessSpinLock.Unlock();
}

void BSDynamicTriShape::SetDynamicDataSize(unsigned int auiDynamicDataSize) {
    if (auiDynamicDataSize == uiDynamicDataSize)
        return;
    _NiFree(pDynamicData);
    void *mem = _NiMalloc(auiDynamicDataSize);
    pDynamicData = mem;
    uiDynamicDataSize = auiDynamicDataSize;
    BSGraphics::gRenderer.CleanupDynamicTriShapeData(DynamicData);
    BSGraphics::gRenderer.BuildDynamicTriShapeData(DynamicData, uiDynamicDataSize);
}

void BSDynamicTriShape::UpdateDynamicPositions(NiPoint3 *apPositions, bool abComputeBound) {
    DynamicDataAccessSpinLock.Lock();
    unsigned short *pData = static_cast<unsigned short *>(pDynamicData);
    unsigned int uiVertexSize = GetVertexSize1();
    DirectX::PackedVector::XMConvertFloatToHalfStream(pData, uiVertexSize, &apPositions->x, 12, VertexCount);
    DirectX::PackedVector::XMConvertFloatToHalfStream(&pData[1], uiVertexSize, &apPositions->y, 12, VertexCount);
    DirectX::PackedVector::XMConvertFloatToHalfStream(&pData[2], uiVertexSize, &apPositions->z, 12, VertexCount);
    if (abComputeBound)
        kModelBound.ComputeFromData(VertexCount, apPositions);
    DynamicDataAccessSpinLock.Unlock();
}

void BSDynamicTriShape::CopyMembers(BSDynamicTriShape *pkDest, NiCloningProcess &kCloning) {
    BSGeometry::CopyMembers(pkDest, kCloning);
    if (pkDest->QRendererData() != QRendererData()) {
        if (QRendererData())
            IRendererResourceManager::pInstance->IncRefDynamicTriShape(QRendererData());
        if (pkDest->QRendererData())
            IRendererResourceManager::pInstance->DecRefDynamicTriShape(pkDest->QRendererData());
        pkDest->SetRendererData(QRendererData());
    }
    pkDest->TriangleCount = TriangleCount;
    pkDest->VertexCount = VertexCount;
    pkDest->SetDynamicDataSize(uiDynamicDataSize);
    DynamicDataAccessSpinLock.Lock();
    memcpy_s(pkDest->pDynamicData, uiDynamicDataSize, pDynamicData, uiDynamicDataSize);
    DynamicDataAccessSpinLock.Unlock();
    NiObject *pObject = spSegments ? spSegments->Clone() : 0;
    pkDest->spSegments = static_cast<BSGeometrySegmentData *>(pObject);
}

namespace CreateNS_BSDynamicTriShape {

NiObject *Create() {
    return BSDynamicTriShape::CreateObject();
}

}  // namespace CreateNS_BSDynamicTriShape

void BSDynamicTriShape::LinkObject(NiStream &kStream) {
    BSTriShape::LinkObject(kStream);
}

bool BSDynamicTriShape::RegisterStreamables(NiStream &kStream) {
    return BSTriShape::RegisterStreamables(kStream);
}

void BSDynamicTriShape::SaveBinary(NiStream &kStream) {
    BSTriShape::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&uiDynamicDataSize, 4);
}

bool BSDynamicTriShape::IsEqual(NiObject *pkObject) {
    return false;
}
