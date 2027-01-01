#include <directxmath.h>
#include <xmmintrin.h>
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsutility.local.h"
#include "bsmain/bssubindextrishape.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bssegmentedtrishape.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace BSGraphics { namespace Utility { void ApplySkinningToGeometry(BSTriShape *, __m128 *, __m128 *, TriShapeDataAccess *); } }
namespace BSGraphics { extern Renderer gRenderer; }
namespace DirectX { namespace PackedVector { float *XMConvertHalfToFloatStream(float *, unsigned __int64, const unsigned short *, unsigned __int64, unsigned __int64); } }
namespace DirectX { namespace PackedVector { unsigned short *XMConvertFloatToHalfStream(unsigned short *, unsigned __int64, const float *, unsigned __int64, unsigned __int64); } }
namespace BSGraphics { namespace Utility { void SkinVertex(__m128 &, const __m128 &, unsigned char *, DirectX::XMMATRIX *, bool); } }

namespace BSGraphics { namespace Utility {

void SetViewport(float left, float top, float right, float bottom) {}

void ConvertHALFToNiPoint3Stream(const unsigned short *apSrc, NiPoint3 *apDest, unsigned int auiCount, unsigned int auiStride) {
    DirectX::PackedVector::XMConvertHalfToFloatStream(reinterpret_cast<float *>(apDest), 12, apSrc, auiStride, auiCount);
    DirectX::PackedVector::XMConvertHalfToFloatStream(&apDest->y, 12, &apSrc[1], auiStride, auiCount);
    DirectX::PackedVector::XMConvertHalfToFloatStream(&apDest->z, 12, &apSrc[2], auiStride, auiCount);
}

void ConvertNiPoint3ToHALFStream(NiPoint3 *apSrc, unsigned short *apDest, unsigned int auiCount) {
    DirectX::PackedVector::XMConvertFloatToHalfStream(apDest, 8, reinterpret_cast<const float *>(apSrc), 12, auiCount);
    DirectX::PackedVector::XMConvertFloatToHalfStream(&apDest[1], 8, &apSrc->y, 12, auiCount);
    DirectX::PackedVector::XMConvertFloatToHalfStream(&apDest[2], 8, &apSrc->z, 12, auiCount);
}

void CopyNiColorAToFloat(float *afConstant, const NiColorA &aNewValue) {
    *afConstant = aNewValue.r;
    afConstant[1] = aNewValue.g;
    afConstant[2] = aNewValue.b;
    afConstant[3] = aNewValue.a;
}

void CopyNiColorToFloat(float *afConstant, const NiColor &aNewValue) {
    *afConstant = aNewValue.r;
    afConstant[1] = aNewValue.g;
    afConstant[2] = aNewValue.b;
}

void ConvertSegments(BSSegmentedTriShape *apSrc, BSSubIndexTriShape *apDst) {
    BSGeometrySegmentData *pSegmentData = apDst->GetSegmentData();
    pSegmentData->CopyFrom(apSrc->GetSegmentData());
    pSegmentData->EnableAllSegments();
}

void SetClearColor(const NiColorA &arColor) {
    gRenderer.SetClearColor(arColor.r, arColor.g, arColor.b, arColor.a);
}

void ComputeTileCounts(unsigned int auiTotalX, unsigned int auiTotalY, unsigned int auiTileSizeX, unsigned int auiTileSizeY,
                       unsigned int &auiTileCountX, unsigned int &auiTileCountY) {
    auiTileCountX = auiTotalX / auiTileSizeX;
    if (auiTotalX % auiTileSizeX != 0)
        auiTileCountX = auiTotalX / auiTileSizeX + 1;
    auiTileCountY = auiTotalY / auiTileSizeY;
    if (auiTotalY % auiTileSizeY != 0)
        auiTileCountY = auiTotalY / auiTileSizeY + 1;
}

void ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3A *apVerticesOut, NiPoint3A *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess) {
    ApplySkinningToGeometry(apTriShape, reinterpret_cast<__m128 *>(apVerticesOut), reinterpret_cast<__m128 *>(apNormalsOut),
        apTriShapeDataAccess);
}

void SkinVertex(__m128 &avOut, const __m128 &avIn, unsigned int apVertBoneData, const SoftwareSkinningData *apBoneTransforms,
                bool abInverse) {
    SkinVertex(avOut, avIn,
        &apBoneTransforms->pvertices[static_cast<unsigned __int64>(apVertBoneData * apBoneTransforms->uivertstride) + apBoneTransforms->uiskindataoffset], apBoneTransforms->pbonetransf, abInverse);
}

void ReleaseSkinningData(SoftwareSkinningData *apSkinningData) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apSkinningData->pbonetransf);
    if (apSkinningData->uiposstream != 0)
        apSkinningData->pdtrishape->UnlockDynamicData();
    if (apSkinningData->ptridata)
        gRenderer.ReleaseTriShapeDataAccess(apSkinningData->ptridata);
}

}}  // namespace BSGraphics::Utility
