#include <directxmath.h>
#include <string.h>
#include <xmmintrin.h>
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsutility.local.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bssubindextrishape.h"
#include "bsshader/bseyecenterextradata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/bssegmentedtrishape.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSGraphics { namespace Utility { unsigned __int64 PackVertexData(unsigned int auiNumVertices, NiPoint3 *apPositions, NiPoint2 *apTexCoords0, NiColorA *apTexCoords1, NiPoint3 *apNormals, NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors, NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices, NiColorA *apLandscapeData1, NiColorA *apLandscapeData2, float *apEyeData, char *apBuffer, unsigned int &auiBufferSize, unsigned short *apVertexMap, unsigned int auiDynamicFlags, unsigned short *apTangentXBuffer, unsigned int auiTangentXBufferStride); } }
namespace BSGraphics { namespace Utility { BSTriShape *ConvertBSDynamicTriShapeToBSTriShape(BSDynamicTriShape *apTriShape); } }
namespace BSGraphics { namespace Utility { void ConvertBSDynamicTriShapeToBSTriShape(NiNode *apNode); } }
namespace BSGraphics { namespace Utility { void ApplySkinningToGeometry(BSTriShape *, __m128 *, __m128 *, TriShapeDataAccess *); } }
namespace BSGraphics { extern Renderer gRenderer; }
namespace DirectX { namespace PackedVector { float *XMConvertHalfToFloatStream(float *, unsigned __int64, const unsigned short *, unsigned __int64, unsigned __int64); } }
namespace DirectX { namespace PackedVector { unsigned short *XMConvertFloatToHalfStream(unsigned short *, unsigned __int64, const float *, unsigned __int64, unsigned __int64); } }
namespace BSGraphics { namespace Utility { void SkinVertex(__m128 &, const __m128 &, unsigned char *, DirectX::XMMATRIX *, bool); } }

namespace BSGraphics { namespace Utility {

void SetViewport(float left, float top, float right, float bottom) {}

void ConvertFloatToUByteStream(unsigned char *apDestBuffer, unsigned int auiDestStride, float *apSourceBuffer,
    unsigned int auiSourceStride, unsigned int auiCount, float afMin, float afMax, unsigned short *apVertexMap) {
    unsigned int uifstride = 0;
    float fscaled = 255.0f / (afMax - afMin);
    unsigned int uiindex = auiSourceStride >> 2;
    unsigned char *pDest = apDestBuffer;
    for (; uifstride < auiCount; ++uifstride) {
        unsigned int uiIndex = apVertexMap ? apVertexMap[uifstride] : uifstride;
        *pDest = static_cast<__int64>((apSourceBuffer[uiIndex * uiindex] - afMin) * fscaled);
        pDest += auiDestStride;
    }
}

void ConvertUByteToFloatStream(float *apDestBuffer, unsigned int auiDestStride, const unsigned char *apSourceBuffer,
    unsigned int auiSourceStride, unsigned int auiCount, float afMin, float afMax, unsigned short *apVertexMap) {
    float fScale = 255.0f / (afMax - afMin);
    for (unsigned int uiindex = 0; uiindex < auiCount; ++uiindex) {
        unsigned int uiIndex = apVertexMap ? apVertexMap[uiindex] : uiindex;
        *apDestBuffer = apSourceBuffer[uiIndex * auiSourceStride] * (1.0f / fScale) + afMin;
        apDestBuffer += auiDestStride;
    }
}

unsigned short ConvertFloatToHalf(float Value) {
    unsigned int Result;
    unsigned int IValue = reinterpret_cast<unsigned int *>(&Value)[0];
    unsigned int Sign = (IValue & 0x80000000) >> 16;
    IValue = IValue & 0x7FFFFFFF;
    if (IValue > 0x47FFEFFF) {
        // too large for a half: the largest one
        Result = 0x7FFF;
    } else {
        if (IValue < 0x38800000) {
            // too small for a normalized half
            unsigned int Shift = 113 - (IValue >> 23);
            IValue = (0x800000 | (IValue & 0x7FFFFF)) >> Shift;
        } else {
            IValue += 0xC8000000;
        }
        Result = ((IValue + 0x0FFF + ((IValue >> 13) & 1)) >> 13) & 0x7FFF;
    }
    return static_cast<unsigned short>(Result | Sign);
}

BSSubIndexTriShape *CreateSubIndexTriShape(unsigned int auiNumTriangles, unsigned int auiNumSegments, unsigned short *apIndices,
    unsigned int auiNumVertices, NiPoint3 *apPositions, NiPoint2 *apTexCoords0, NiColorA *apTexCoords1, NiPoint3 *apNormals,
    NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors, NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices,
    NiColorA *apLandscapeData1, NiColorA *apLandscapeData2, float *apEyeData) {
    ScrapHeap *pscrapheap = MemoryManager::Instance().GetThreadScrapHeap();
    unsigned int uibufsize = 0;
    PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents,
        apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
    char *pdata = static_cast<char *>(pscrapheap->Allocate(uibufsize * 2, 8));
    unsigned __int64 uivertexdesc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1,
        apNormals, apBinormals, apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2,
        apEyeData, pdata, uibufsize, 0, 0, 0, 0);
    BSGraphics::TriShape *ptrishape = BSGraphics::gRenderer.CreateTriShape(uibufsize, pdata, uivertexdesc, apIndices, auiNumTriangles * 3);
    BSSubIndexTriShape *pgeom = new BSSubIndexTriShape(ptrishape, uivertexdesc, auiNumVertices, auiNumTriangles, auiNumSegments);
    pscrapheap->Deallocate(pdata);
    pgeom->GetModelBound().ComputeFromData(auiNumVertices, apPositions);
    return pgeom;
}

unsigned int ConvertLineConnectivityListToIndexList(unsigned int auiVertexCount, bool *apInConnectivityList,
    unsigned short *apOutIndexList) {
    unsigned int uinumindices = 0;
    for (unsigned int i = 0; i < auiVertexCount; ++i, ++apInConnectivityList) {
        if (*apInConnectivityList) {
            apOutIndexList[uinumindices] = i;
            apOutIndexList[uinumindices + 1] = i + 1;
            uinumindices += 2;
        }
    }
    return uinumindices;
}

BSLines *CreateLineShape(unsigned int auiNumLines, unsigned short *apIndices, unsigned int auiNumVertices, NiPoint3 *apPositions,
    NiPoint2 *apTexCoords0, NiColorA *apTexCoords1, NiPoint3 *apNormals, NiPoint3 *apBinormals, NiPoint3 *apTangents,
    NiColorA *apColors, NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices, NiColorA *apLandscapeData1,
    NiColorA *apLandscapeData2, float *apEyeData) {
    ScrapHeap *pscrapheap = MemoryManager::Instance().GetThreadScrapHeap();
    unsigned int uibufsize = 0;
    PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents,
        apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
    char *pdata = static_cast<char *>(pscrapheap->Allocate(uibufsize * 2, 8));
    unsigned __int64 uivertexdesc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1,
        apNormals, apBinormals, apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2,
        apEyeData, pdata, uibufsize, 0, 0, 0, 0);
    BSGraphics::LineShape *ptrishape = BSGraphics::gRenderer.CreateLineShape(pdata, uibufsize, uivertexdesc, auiNumVertices, apIndices,
        auiNumLines * 2);
    pscrapheap->Deallocate(pdata);
    BSLines *pgeom = new BSLines(ptrishape, uivertexdesc, auiNumVertices, auiNumLines);
    pgeom->GetModelBound().ComputeFromData(auiNumVertices, apPositions);
    return pgeom;
}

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

void ConvertBSDynamicTriShapeToBSTriShape(NiNode *apNode) {
    for (unsigned int i = 0; i < apNode->GetArrayCount(); ++i) {
        NiAVObject *pchild = apNode->GetAt(i);
        NiNode *pnode = pchild->IsNode();
        NiObjectNET *dynamicShape = pchild->IsDynamicTriShape();
        if (pnode) {
            ConvertBSDynamicTriShapeToBSTriShape(pnode);
        } else if (dynamicShape) {
            NiPointer<NiExtraData> extraData(dynamicShape->GetExtraData(BSEyeCenterExtraData::Key));
            BSTriShape *pnewshape = ConvertBSDynamicTriShapeToBSTriShape(static_cast<BSDynamicTriShape *>(dynamicShape));
            if (extraData)
                pnewshape->AddExtraData(extraData);
            apNode->SetAt(i, pnewshape);
        }
    }
}

void GetCompressedNormal(unsigned int auiCompressed, __m128 &arNormal) {
    __m128 voo255 = DirectX::XMVectorDivide(DirectX::g_XMOne, DirectX::XMVectorReplicate(255.0f));
    const unsigned char *pbytes = reinterpret_cast<const unsigned char *>(&auiCompressed);
    __m128 vn = DirectX::XMVectorSet(pbytes[0], pbytes[1], pbytes[2], pbytes[3]);
    arNormal = DirectX::XMVectorSubtract(DirectX::XMVectorMultiply(DirectX::XMVectorMultiply(voo255, vn), DirectX::XMVectorReplicate(2.0f)), DirectX::XMVectorReplicate(1.0f));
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

BSFixedString CustomizationRemapExtraDataKey("CustomizationRemapData");
BSFixedString CustomizationRemapNewBonesExtraDataKey("CustomizationRemapNewBonesData");

unsigned __int64 InsertVertexColors(const unsigned char *apSource, unsigned __int64 aDesc, unsigned int aNumVerts,
    const NiColorA *apColors, unsigned char *apDest) {
    unsigned int newVertexSize = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    unsigned int destSize = newVertexSize + 4;
    unsigned int remaining = destSize * aNumVerts;
    unsigned char *pcurDest = apDest;
    const unsigned char *pcurSource = apSource;
    const NiColorA *pColor = apColors;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        BSmemcpy(pcurDest, remaining, pcurSource, newVertexSize);
        pcurDest += newVertexSize;
        pcurSource += newVertexSize;
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(pColor->g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(pColor->b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(pColor->a * 255.0f);
        *reinterpret_cast<unsigned int *>(pcurDest) = ((auiColor[3] << 8 | auiColor[2] & 0xFF) << 8 | auiColor[1] & 0xFF) << 8 | static_cast<unsigned int>(pColor->r * 255.0f) & 0xFF;
        ++pColor;
        pcurDest += 4;
        remaining -= newVertexSize;
        remaining -= 4;
    }
    return aDesc & 0xFFFFFFFFF0FFFFF0 | (static_cast<unsigned __int64>(newVertexSize) | 0x8000000) << 22 | destSize >> 2;
}

unsigned __int64 InsertSameVertexColorForAllVertices(const unsigned char *apSource, unsigned __int64 aDesc, unsigned int aNumVerts,
    const NiColorA &arColorC, unsigned char *apDest) {
    unsigned int newVertexSize = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    unsigned int destSize = newVertexSize + 4;
    unsigned int remaining = destSize * aNumVerts;
    unsigned char *pcurDest = apDest;
    const unsigned char *pcurSource = apSource;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        BSmemcpy(pcurDest, remaining, pcurSource, newVertexSize);
        pcurDest += newVertexSize;
        pcurSource += newVertexSize;
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(arColorC.g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(arColorC.b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(arColorC.a * 255.0f);
        *reinterpret_cast<unsigned int *>(pcurDest) = ((auiColor[3] << 8 | auiColor[2] & 0xFF) << 8 | auiColor[1] & 0xFF) << 8 | static_cast<unsigned int>(arColorC.r * 255.0f) & 0xFF;
        pcurDest += 4;
        remaining -= newVertexSize;
        remaining -= 4;
    }
    return aDesc & 0xFFFFFFFFF0FFFFF0 | (static_cast<unsigned __int64>(newVertexSize) | 0x8000000) << 22 | destSize >> 2;
}

}}  // namespace BSGraphics::Utility
