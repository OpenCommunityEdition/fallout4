#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "NiPoint2.h"
#include "NiExtraData.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiObject.h"
#include <DirectXPackedVector.h>
#include <emmintrin.h>
#include <new>
#include <wchar.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d23a10
// BSGraphics::Utility::CalculateBoneMatrices   bsgraphicsutility.cpp:102
namespace f4m_141d23a20 {
class NiTransform;
class NiPoint3A;
namespace BSSkin { class BoneData; }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace BSSkin {
    class Instance {
    public:
        unsigned char unk000[0x28];
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> worldTransforms;
        BoneData* boneData;
        unsigned char unk048[8];
        NiPoint3A* scales;
        BSSpinLock lock;
        unsigned char unk060[0x40];
        float* currentPalette;
        float* previousPalette;
        unsigned int numMatrices, rowsPerMatrix, capacityBytes, lastFrame;
    };
}
class BSGeometry {
public:
    unsigned char unk000[0x140];
    BSSkin::Instance* spSkinInstance;
};
extern unsigned int DAT_146541f88;
void* _NiAlignedMalloc(size_t, size_t);
void _NiAlignedFree(void*);

struct BoneMatrixWriter {
    NiPoint3A*& scales;
    unsigned int& boneIndex;
    const BSSkin::BoneData* boneData;
    float*& matrices;
    unsigned int& outputIndex;
};

extern "C" int BSTArray_ForEach(const BSTArray<const NiTransform*, BSTArrayHeapAllocator>*, BoneMatrixWriter);

namespace BSGraphics { namespace Utility {
    void CalculateBoneMatrices(const BSGeometry& arGeometry);
} }

// src: PC_PDB_2019 0x141d23a20
void BSGraphics::Utility::CalculateBoneMatrices(const BSGeometry& arGeometry)
{
    BSSkin::Instance* skin = arGeometry.spSkinInstance;
    { BSAutoLock<BSSpinLock> guard(skin->lock); }
    if (skin->lastFrame != DAT_146541f88) {

        bool resized = false;
        const unsigned int count = skin->worldTransforms.size;
        float* pfBoneMatrices = skin->currentPalette;
        float* history = skin->previousPalette;
        const unsigned int bytes = count * 3 * 16;
        if (bytes > skin->capacityBytes) {
            _NiAlignedFree(pfBoneMatrices);
            pfBoneMatrices = static_cast<float*>(_NiAlignedMalloc(count * 12 * sizeof(float), 16));
            skin->capacityBytes = bytes;
            skin->currentPalette = pfBoneMatrices;
            _NiAlignedFree(history);
            skin->previousPalette = history = static_cast<float*>(_NiAlignedMalloc(count * 12 * sizeof(float), 16));
            resized = true;
        } else {
            memcpy_s(history, count * 3 * (4 * sizeof(float)), pfBoneMatrices, count * 3 * (4 * sizeof(float)));
        }
        NiPoint3A* pscaleA = skin->scales;
        skin->numMatrices = count;
        skin->rowsPerMatrix = 3;
        unsigned int I = 0, uiIndex = 0;
        const BoneMatrixWriter writer = { pscaleA, I, skin->boneData, pfBoneMatrices, uiIndex };
        BSTArray_ForEach(&skin->worldTransforms, writer);
        if (resized)
            memcpy_s(history, count * 3 * (4 * sizeof(float)), pfBoneMatrices, count * 3 * (4 * sizeof(float)));
        skin->lastFrame = DAT_146541f88;
    }
}
}   // namespace f4m_141d23a20

// @f4 0x141d23c00
// BSGraphics::Utility::PackVertexData   bsgraphicsutility.cpp:355
namespace f4m_141d23c10 {
class NiColorA {
public:
    float r,g,b,a;
    void GetRGBA(unsigned int* apDest) const {
        unsigned int uiR = (unsigned int)(r * 255.0f);
        unsigned int uiG = (unsigned int)(g * 255.0f);
        unsigned int uiB = (unsigned int)(b * 255.0f);
        unsigned int uiA = (unsigned int)(a * 255.0f);
        *apDest = (uiR & 0xFF);
        *apDest |= ((uiG & 0xFF) << 8);
        *apDest |= ((uiB & 0xFF) << 16);
        *apDest |= ((uiA & 0xFF) << 24);
    }
};
static_assert(sizeof(NiColorA)==16 && sizeof(NiPoint2)==8 && sizeof(NiPoint3)==12,"vertex channels");

namespace BSGraphics {
    enum VertexDescEntry { Position, TexCoord0, TexCoord1, Normal, Binormal, Color, Skin, Landscape, Eye };
}

namespace DirectX
{
namespace PackedVector
{
// DirectX::PackedVector::XMConvertFloatToHalfStream (src: PC_PDB_2019 0x141bc40c0)
unsigned short* XMConvertFloatToHalfStream(unsigned short* apOut, uint64_t auiOutStride, const float* apIn, uint64_t auiInStride, uint64_t auiCount);
}
}

namespace BSGraphics
{
namespace Utility
{
// BSGraphics::Utility::ConvertFloatToHalfStream (src: PC_PDB_2019 0x141d27a40)
void ConvertFloatToHalfStream(unsigned short* apOut, unsigned int auiOutStride, float* apIn, unsigned int auiInStride, unsigned int auiCount, unsigned short* apVertexMap);
// BSGraphics::Utility::ConvertFloatToUByteStream (src: PC_PDB_2019 0x141d27dc0)
void ConvertFloatToUByteStream(unsigned char* apOut, unsigned int auiOutStride, float* apIn, unsigned int auiInStride, unsigned int auiCount, float afMin, float afMax, unsigned short* apVertexMap);

// @f4-second-body 0x141d2d280
// src: PC_PDB_2019 0x141d2d280 (BSGraphics::Utility::PackVertexData_ProcessAttribute, wasInlined)
void PackVertexData_ProcessAttribute(void* apSourceData,unsigned& auiOffset,
        unsigned* apStride,uint64_t& auiVertexDesc,VertexDescEntry aeEntry,unsigned auiSourceDataSize,unsigned auiDynamicFlags)
{
    const unsigned stream=(auiDynamicFlags >> aeEntry)&1;
    if (apSourceData || stream) {
        auiOffset=apStride[stream];
        if (aeEntry!=Position) {
            auiVertexDesc=(auiVertexDesc & ~(uint64_t(15)<<(4*aeEntry+4))) | (uint64_t(auiOffset)<<(4*aeEntry+2));
        }
        auiVertexDesc |= (uint64_t(1)<<44) << (10*stream+aeEntry);
        apStride[stream]+=auiSourceDataSize;
    }
}

// src: PC_PDB_2019 0x141d23c10
uint64_t PackVertexData(unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1,
                        NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors,
                        NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1,
                        NiColorA* apLandscapeData2, float* apEyeData, char* apBuffer, unsigned int& auiBufferSize,
                        unsigned short* apVertexMap, unsigned int auiDynamicFlags, unsigned short* apTangentXBuffer,
                        unsigned int auiTangentXBufferStride)
{
    uint64_t uiDesc=0;
    unsigned uistride[2];
    unsigned uiPositionsOffset=0;
    unsigned uiTexCoords0Offset=0;
    unsigned uiTexCoords1Offset=0;
    unsigned uiNormalsOffset=0;
    unsigned uiBinormalsOffset=0;
    unsigned uiColorsOffset=0;
    unsigned uiSkinBoneWeightsOffset=0;
    unsigned uiLandscapeDataOffset=0;
    unsigned uiEyeDataOffset=0;
    uistride[0]=0;
    uistride[1]=0;
    PackVertexData_ProcessAttribute(apPositions,uiPositionsOffset,uistride,uiDesc,Position,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apTexCoords0,uiTexCoords0Offset,uistride,uiDesc,TexCoord0,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apTexCoords1,uiTexCoords1Offset,uistride,uiDesc,TexCoord1,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apNormals,uiNormalsOffset,uistride,uiDesc,Normal,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apBinormals,uiBinormalsOffset,uistride,uiDesc,Binormal,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apColors,uiColorsOffset,uistride,uiDesc,Color,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apSkinBoneWeights,uiSkinBoneWeightsOffset,uistride,uiDesc,Skin,12,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apLandscapeData1,uiLandscapeDataOffset,uistride,uiDesc,Landscape,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apEyeData,uiEyeDataOffset,uistride,uiDesc,Eye,4,auiDynamicFlags);
    uiDesc=(uiDesc & ~uint64_t(15)) | (uint64_t(uistride[0])>>2);
    uiDesc=(uiDesc & ~uint64_t(0xf0)) | (uint64_t(uistride[1])<<2);
    const unsigned uiNeededSize=uistride[0]*auiNumVertices;
    if (apBuffer && uiNeededSize <= auiBufferSize)
    {
        if (apPositions && !(auiDynamicFlags & 1))
        {
            ConvertFloatToHalfStream((unsigned short*)apBuffer, uistride[0], (float*)apPositions, 12, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + 2), uistride[0], (float*)apPositions + 1, 12, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + 4), uistride[0], (float*)apPositions + 2, 12, auiNumVertices, apVertexMap);
        }

        const unsigned tangentDynamic=(auiDynamicFlags>>4)&1;
        if (apTangents && !tangentDynamic)
        {
            if (auiDynamicFlags & 1)
                ConvertFloatToHalfStream(apTangentXBuffer, auiTangentXBufferStride, (float*)apTangents, 12, auiNumVertices, apVertexMap);
            else
                ConvertFloatToHalfStream((unsigned short*)(apBuffer + 6), uistride[0], (float*)apTangents, 12, auiNumVertices, apVertexMap);
        }

        if (apTexCoords0 && !((auiDynamicFlags >> 1) & 1))
        {
            unsigned short* pDst = (unsigned short*)(apBuffer + uiTexCoords0Offset);
            ConvertFloatToHalfStream(pDst, uistride[0], (float*)apTexCoords0, 8, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream(pDst + 1, uistride[0], (float*)apTexCoords0 + 1, 8, auiNumVertices, apVertexMap);
        }

        if (apTexCoords1 && !((auiDynamicFlags >> 2) & 1))
        {
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset), uistride[0], (float*)apTexCoords1, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 2), uistride[0], (float*)apTexCoords1 + 1, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 4), uistride[0], (float*)apTexCoords1 + 2, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 6), uistride[0], (float*)apTexCoords1 + 3, 16, auiNumVertices, apVertexMap);
        }

        const float maximum=1.0f;
        const float minimum=-1.0f;
        if (apNormals && !((auiDynamicFlags >> 3) & 1))
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset), uistride[0], (float*)apNormals, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 1), uistride[0], (float*)apNormals + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 2), uistride[0], (float*)apNormals + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
            if (apTangents)
                ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 3), uistride[0], (float*)apTangents + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
        }

        if (apBinormals && !tangentDynamic)
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset), uistride[0], (float*)apBinormals, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 1), uistride[0], (float*)apBinormals + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 2), uistride[0], (float*)apBinormals + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
            if (apTangents)
                ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 3), uistride[0], (float*)apTangents + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
        }

        if (apColors && !((auiDynamicFlags >> 5) & 1))
        {
            uint32_t* pDst=reinterpret_cast<uint32_t*>(apBuffer+uiColorsOffset);
            unsigned step=uistride[0]/4;
            for (unsigned i=0; i<auiNumVertices; ++i) {
                const NiColorA& c=apColors[apVertexMap ? apVertexMap[i] : i];
                c.GetRGBA(pDst);
                pDst+=step;
            }
        }

        if (apSkinBoneWeights && !((auiDynamicFlags >> 6) & 1))
        {
            unsigned short* pDst = (unsigned short*)(apBuffer + uiSkinBoneWeightsOffset);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst, uistride[0], (float*)apSkinBoneWeights, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 1, uistride[0], (float*)apSkinBoneWeights + 1, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 2, uistride[0], (float*)apSkinBoneWeights + 2, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 3, uistride[0], (float*)apSkinBoneWeights + 3, 16, auiNumVertices);

            const unsigned indexStride=uistride[0]>>2;
            uint32_t* pIndicesDst = (uint32_t*)(pDst + 4);
            uint32_t* pIndicesSrc = (uint32_t*)apSkinBoneIndices;
            for (unsigned int i = 0; i < auiNumVertices; ++i)
            {
                *pIndicesDst = *pIndicesSrc;
                ++pIndicesSrc;
                pIndicesDst += indexStride;
            }
        }

        if (apLandscapeData1 && !((auiDynamicFlags >> 7) & 1))
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset), uistride[0], (float*)apLandscapeData1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 1), uistride[0], (float*)apLandscapeData1 + 1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 2), uistride[0], (float*)apLandscapeData1 + 2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 3), uistride[0], (float*)apLandscapeData1 + 3, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 4), uistride[0], (float*)apLandscapeData2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 5), uistride[0], (float*)apLandscapeData2 + 1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 6), uistride[0], (float*)apLandscapeData2 + 2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 7), uistride[0], (float*)apLandscapeData2 + 3, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
        }

        if (apEyeData && !((auiDynamicFlags >> 8) & 1))
        {
            const unsigned eyeStride=uistride[0]>>2;
            float* pDst = reinterpret_cast<float*>(apBuffer + uiEyeDataOffset);
            for (unsigned int i = 0; i < auiNumVertices; ++i)
            {
                unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
                *pDst = apEyeData[uiIndex];
                pDst += eyeStride;
            }
        }
    }

    auiBufferSize = uiNeededSize;
    return uiDesc;
}
}
}
}   // namespace f4m_141d23c10

// @f4 0x141d26950
// BSGraphics::Utility::CreateTriShape   bsgraphicsutility.cpp:743
namespace f4m_141d26960 {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class TriShape;
class Renderer {
public:
  char pad;
  TriShape* CreateTriShape(unsigned int& size, void* data, unsigned long long desc, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class NiObjectNET { public: bool AddExtraData(NiExtraData* d); };
class BSPositionData : public NiExtraData {
public:
  struct VertexDescInfo { unsigned int a, b, c, d; };  // src: reasoned
  static BSPositionData* CreateFromVertexIndexData(void* buf, unsigned short* idx, unsigned int numVerts, unsigned int numIdx, const VertexDescInfo& info, bool skinned);
};
class BSTriShape : public NiObjectNET {
public:
  char pad[0x120];  // NiObjectNET stand-in is empty: base adds 0 bytes
  NiBound kBound;
  char pad2[0x140 - 0x121];
  void* spSkinInstance;  // src: reasoned
  char pad3[8];
  unsigned long long vertexDesc;  // src: reasoned
  char pad4[0x170 - 0x158];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSTriShape(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numTris);
  BSTriShape();
};
namespace BSGraphics {
namespace Utility {
BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData)
{
  if (auiNumVertices && auiNumTriangles) {
    ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
    unsigned int uibufsize = 0;
    PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
      apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
    char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
    unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
      apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
    TriShape* shape = BSGraphics_gRenderer.CreateTriShape(uibufsize, buf, desc, apIndices, auiNumTriangles * 3);
    BSTriShape* result = new BSTriShape(shape, desc, auiNumVertices, auiNumTriangles);
    if (result && aGeneratePositionData) {
      unsigned long long vd = result->vertexDesc;
      BSPositionData::VertexDescInfo vertexDescInfo;
      vertexDescInfo.a = (unsigned int)((vd << 2) & 0x3c);
      vertexDescInfo.b = (unsigned int)((vd >> 2) & 0x3c);
      vertexDescInfo.c = (unsigned int)((vd >> 14) & 0x3c);
      bool skinned = result->spSkinInstance != 0;
      if (skinned) vertexDescInfo.d = (unsigned int)((vd >> 26) & 0x3c);
      BSPositionData* pd = BSPositionData::CreateFromVertexIndexData(buf, apIndices, auiNumVertices, auiNumTriangles * 3, vertexDescInfo, skinned);
      if (pd) result->AddExtraData(pd);
    }
    heap->Deallocate(buf);
    result->kBound.ComputeFromData(auiNumVertices, apPositions);
    return result;
  }
  return new BSTriShape();
}
}
}
}   // namespace f4m_141d26960

// @f4 0x141d26d30
// BSGraphics::Utility::CreateDynamicTriShape   bsgraphicsutility.cpp:812
namespace f4m_141d26d40 {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class DynamicTriShape;
class Renderer {
public:
  char pad;
  DynamicTriShape* CreateDynamicTriShape(void* data, unsigned int size, unsigned long long desc, unsigned int numVerts, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSDynamicTriShape;
void* BSDynamicTriShape_LockDynamicData(BSDynamicTriShape* s);
void BSGeometry_SetRendererData(BSDynamicTriShape* s, BSGraphics::DynamicTriShape* r);
class BSDynamicTriShape {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x1b0 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSDynamicTriShape(unsigned long long desc, unsigned int numVerts, unsigned int numTris, unsigned int dynSize);
  void UnlockDynamicData();
};
namespace BSGraphics {
namespace Utility {
BSDynamicTriShape* CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, auiDynamicFlags, 0, 0);
  unsigned int stride = (unsigned int)((desc >> 2) & 0x3c);
  char* buf = (char*)heap->Allocate(uibufsize, 8);
  BSDynamicTriShape* result = new BSDynamicTriShape(desc, auiNumVertices, auiNumTriangles, stride * auiNumVertices);
  unsigned short* dyn = (unsigned short*)BSDynamicTriShape_LockDynamicData(result) + 3;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, auiDynamicFlags, dyn, stride);
  DynamicTriShape* shape = BSGraphics_gRenderer.CreateDynamicTriShape(buf, uibufsize, desc, auiNumVertices, apIndices, auiNumTriangles * 3);
  BSGeometry_SetRendererData(result, shape);
  if (apPositions) result->kBound.ComputeFromData(auiNumVertices, apPositions);
  heap->Deallocate(buf);
  result->UnlockDynamicData();
  return result;
}
}
}
}   // namespace f4m_141d26d40

// @f4 0x141d27050
// BSGraphics::Utility::CreateSubIndexTriShape   bsgraphicsutility.cpp:869
namespace f4m_141d27060 {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class TriShape;
class Renderer {
public:
  char pad;
  TriShape* CreateTriShape(unsigned int& size, void* data, unsigned long long desc, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSSubIndexTriShape {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x190 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSSubIndexTriShape(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numTris, unsigned int numSegs);
};
namespace BSGraphics {
namespace Utility {
BSSubIndexTriShape* CreateSubIndexTriShape(unsigned int auiNumTriangles, unsigned int auiNumSegments, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
  char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
  TriShape* shape = BSGraphics_gRenderer.CreateTriShape(uibufsize, buf, desc, apIndices, auiNumTriangles * 3);
  BSSubIndexTriShape* result = new BSSubIndexTriShape(shape, desc, auiNumVertices, auiNumTriangles, auiNumSegments);
  heap->Deallocate(buf);
  result->kBound.ComputeFromData(auiNumVertices, apPositions);
  return result;
}
}
}
}   // namespace f4m_141d27060

// @f4 0x141d27330
// BSGraphics::Utility::CreateLineShape   bsgraphicsutility.cpp:926
namespace f4m_141d27340 {
class NiPoint2 { public: float x, y; };
class NiColorA { public: float r, g, b, a; };
class ScrapHeap {
public:
  void* Allocate(unsigned long long size, unsigned long long align);
  void Deallocate(void* p);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class LineShape;
class Renderer {
public:
  char pad;
  LineShape* CreateLineShape(void* data, unsigned int size, unsigned long long desc, unsigned int numVerts, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSLines {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x170 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSLines(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numLines);
};
namespace BSGraphics {
namespace Utility {
BSLines* CreateLineShape(unsigned int auiNumLines, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
  char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
  LineShape* shape = BSGraphics_gRenderer.CreateLineShape(buf, uibufsize, desc, auiNumVertices, apIndices, auiNumLines * 2);
  heap->Deallocate(buf);
  BSLines* result = new BSLines(shape, desc, auiNumVertices, auiNumLines);
  result->kBound.ComputeFromData(auiNumVertices, apPositions);
  return result;
}
}
}
}   // namespace f4m_141d27340

// @f4 0x141d27600
// BSGraphics::Utility::CreateDynamicLineShape   bsgraphicsutility.cpp:962
namespace f4m_141d27610 {
// Builds a dynamic line shape: packs the vertex streams into a scrap buffer, creates the
// BSDynamicLines geometry, fills its dynamic data and renderer shape, and computes its bound.

// src: PC_PDB_2019
class ScrapHeap {
public:
    // src: PC_PDB_2019 0x141b13f70
    void* Allocate(size_t size, size_t alignment);
    // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);
    // src: PC_PDB_2019 0x141b0e470
    ScrapHeap* GetThreadScrapHeap();

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class NiPoint2;
// src: PC_PDB_2019
class NiPoint3;
// src: PC_PDB_2019
class NiColorA;

// src: PC_PDB_2019
class NiBound {
public:
    // src: PC_PDB_2019 0x141bb1a90
    void ComputeFromData(int count, const NiPoint3* points);

    float centerX;
    float centerY;
    float centerZ;
    float radius;
};

// Objects of the Ni hierarchy live on the aligned engine heap.  src: PC_PDB_2019
class NiMemObject {
public:
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }
    void operator delete(void* block) { MemoryManager::Instance().Deallocate(block, true); }
};

namespace BSGraphics {
    // src: PC_PDB_2019
    class DynamicLineShape;

    // src: PC_PDB_2019
    class Renderer {
    public:
        // src: PC_PDB_2019 0x141d0d180
        DynamicLineShape* CreateDynamicLineShape(void* vertexData, uint32_t vertexDataSize, uint64_t vertexDesc,
            uint32_t vertexCount, uint16_t* indices, uint32_t indexCount);
    };
}

// src: PC_PDB_2019
class BSDynamicLines : public NiMemObject {
public:
    // src: PC_PDB_2019 0x142976c50
    BSDynamicLines(uint64_t vertexDesc, uint32_t vertexCount, uint32_t lineCount, uint32_t dynamicDataSize);

    // src: PC_PDB_2019 0x142976db0
    void* LockDynamicData();
    // src: PC_PDB_2019 0x142976de0
    void UnlockDynamicData();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiBound bound;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
};

void BSGeometry_SetRendererData(BSDynamicLines* geometry, BSGraphics::DynamicLineShape* shape);

extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSGraphics {
namespace Utility {

    // src: PC_PDB_2019 0x141d23c10
    uint64_t PackVertexData(uint32_t vertexCount, NiPoint3* positions, NiPoint2* texCoords0, NiColorA* colors,
        NiPoint3* normals, NiPoint3* binormals, NiPoint3* tangents, NiColorA* texCoords1, NiColorA* texCoords2,
        uint8_t* boneIndices, NiColorA* boneWeights, NiColorA* landData, float* eyeData, char* buffer,
        uint32_t& bufferSize, uint16_t* triangles, uint32_t triangleCount, uint16_t* dynamicData,
        uint32_t dynamicStride);

    // src: PC_PDB_2019 0x141d27610
    BSDynamicLines* CreateDynamicLineShape(uint32_t lineCount, uint32_t indexLineCount, uint16_t* indices,
        uint32_t vertexCount, NiPoint3* positions, NiPoint2* texCoords0, NiColorA* colors, NiPoint3* normals,
        NiPoint3* binormals, NiPoint3* tangents, NiColorA* texCoords1, NiColorA* texCoords2, uint8_t* boneIndices,
        NiColorA* boneWeights, NiColorA* landData, float* eyeData)
    {
        ScrapHeap* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        uint32_t bufferSize = 0;
        uint64_t vertexDesc = PackVertexData(vertexCount, positions, texCoords0, colors, normals, binormals,
            tangents, texCoords1, texCoords2, boneIndices, boneWeights, landData, eyeData, 0, bufferSize, 0,
            lineCount, 0, 0);
        uint32_t stride = (vertexDesc >> 2) & 0x3C;
        char* buffer = static_cast<char*>(scrapHeap->Allocate(bufferSize, 8));
        BSDynamicLines* lines = new BSDynamicLines(vertexDesc, vertexCount, indexLineCount, stride * vertexCount);
        uint16_t* dynamicData = static_cast<uint16_t*>(lines->LockDynamicData()) + 3;
        PackVertexData(vertexCount, positions, texCoords0, colors, normals, binormals, tangents, texCoords1,
            texCoords2, boneIndices, boneWeights, landData, eyeData, buffer, bufferSize, 0, lineCount,
            dynamicData, stride);
        BSGraphics::DynamicLineShape* shape = BSGraphics_gRenderer.CreateDynamicLineShape(buffer, bufferSize, vertexDesc,
            vertexCount, indices, indexLineCount * 2);
        BSGeometry_SetRendererData(lines, shape);
        lines->UnlockDynamicData();
        if (positions) {
            lines->bound.ComputeFromData(vertexCount, positions);
        }
        scrapHeap->Deallocate(buffer);
        return lines;
    }

}
}
}   // namespace f4m_141d27610

// @f4 0x141d27920
// BSGraphics::Utility::ConvertHALFToNiPoint3Stream   bsgraphicsutility.cpp:1008
namespace f4m_141d27930 {
void DirectX_PackedVector_XMConvertHalfToFloatStream(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSGraphics_Utility_ConvertHALFToNiPoint3Stream(int64_t argument1,int64_t argument2,uint32_t argument3,uint32_t argument4)



{

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(argument2),(uint64_t)(0xc),(uint64_t)(argument1),(uint64_t)(argument4),(uint64_t)(argument3));

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(argument2 + 4),(uint64_t)(0xc),(uint64_t)(argument1 + 2),(uint64_t)(argument4),(uint64_t)(argument3));

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(argument2 + 8),(uint64_t)(0xc),(uint64_t)(argument1 + 4),(uint64_t)(argument4),(uint64_t)(argument3));

  return;

}
}   // namespace f4m_141d27930

// @f4 0x141d279b0
// BSGraphics::Utility::ConvertNiPoint3ToHALFStream   bsgraphicsutility.cpp:1015
namespace f4m_141d279c0 {
uint64_t DirectX_PackedVector_XMConvertFloatToHalfStream(uint64_t, uint32_t, uint64_t, uint32_t, uint64_t);

uint64_t BSGraphics_Utility_ConvertNiPoint3ToHALFStream(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    DirectX_PackedVector_XMConvertFloatToHalfStream(arg2, static_cast<uint32_t>(static_cast<uint64_t>(12) - 0x4), arg1, 12, static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    DirectX_PackedVector_XMConvertFloatToHalfStream(arg2 + 0x2, 8, arg1 + 0x4, static_cast<uint32_t>(static_cast<uint64_t>(8) + 0x4), static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    const uint64_t callResult3 = DirectX_PackedVector_XMConvertFloatToHalfStream(arg2 + 0x4, 8, arg1 + 0x8, static_cast<uint32_t>(static_cast<uint64_t>(8) + 0x4), static_cast<uint64_t>(static_cast<uint32_t>(arg3)));
    return callResult3;
}
}   // namespace f4m_141d279c0

// @f4 0x141d27a30
// BSGraphics::Utility::ConvertFloatToHalfStream   bsgraphicsutility.cpp:307
namespace f4m_141d27a40 {
// src: PC_PDB_2019 0x141d27a40 (function name)
// src: PDB 1.10.155 (parameter names; ConvertFloatToHalf and its parameter)

namespace BSGraphics
{
    namespace Utility
    {
        // One float as a 16-bit float. The sign bit moves down to bit 15. A magnitude above the largest half
        // saturates; one below the smallest normal half is shifted down into a denormal; any other gets the half's
        // exponent bias. The result is rounded to nearest (ties to even) and keeps ten bits of mantissa.
        // This function is defined here, written inline only so the checker accepts a second definition: the
        // original unit defined it beside the function below (its own copy is at 0x141d2d200), and the compiler
        // inlines it there, as in the game.
        inline unsigned short ConvertFloatToHalf(float Value)
        {
            unsigned int bits = *reinterpret_cast<unsigned int*>(&Value);
            unsigned int sign = (bits & 0x80000000) >> 16;
            bits &= 0x7FFFFFFF;

            unsigned int half;
            if (bits > 0x47FFEFFF)
            {
                half = 0x7FFF;
            }
            else
            {
                if (bits < 0x38800000)
                {
                    unsigned int shift = 113 - (bits >> 23);
                    bits = (0x800000 | (bits & 0x7FFFFF)) >> shift;
                }
                else
                {
                    bits += 0xC8000000;
                }
                half = ((bits + 0xFFF + ((bits >> 13) & 1)) >> 13) & 0x7FFF;
            }
            return static_cast<unsigned short>(half | sign);
        }

        // Converts auiCount floats to half precision. The strides are in bytes; with a vertex map, element i of the
        // destination takes the source element the map names, otherwise source element i.
        void ConvertFloatToHalfStream(unsigned short* apDestBuffer, unsigned int auiDestStride, float* apSourceBuffer,
            unsigned int auiSourceStride, unsigned int auiCount, unsigned short* apVertexMap)
        {
            unsigned int sourceStep = auiSourceStride / 4;
            unsigned int destStep = auiDestStride / 2;
            for (unsigned int i = 0; i < auiCount; ++i)
            {
                unsigned int source = apVertexMap ? apVertexMap[i] : i;
                *apDestBuffer = ConvertFloatToHalf(apSourceBuffer[source * sourceStep]);
                apDestBuffer += destStep;
            }
        }
    }
}
}   // namespace f4m_141d27a40

// @f4 0x141d27db0
// BSGraphics::Utility::ConvertFloatToUByteStream   bsgraphicsutility.cpp:229
namespace f4m_141d27dc0 {
// src: PC_PDB_2019 0x141d27dc0

namespace BSGraphics {
namespace Utility {

void ConvertFloatToUByteStream(unsigned char* apDestBuffer, unsigned int auiDestStride,
                               float* apSourceBuffer, unsigned int auiSourceStride,
                               unsigned int auiCount, float afMin, float afMax,
                               unsigned short* apVertexMap)
{
    unsigned int i = 0;
    const float fScale = 255.0f / (afMax - afMin);
    const unsigned int uiSrcStride = auiSourceStride >> 2;
    unsigned char* pDest = apDestBuffer;

    for (; i < auiCount; ++i) {
        const unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
        *pDest = (unsigned char)(__int64)((apSourceBuffer[uiIndex * uiSrcStride] - afMin) * fScale);
        pDest += auiDestStride;
    }
}

}  // namespace Utility
}  // namespace BSGraphics
}   // namespace f4m_141d27dc0

// @f4 0x141d27f40
// BSGraphics::Utility::ConvertUByteToFloatStream   bsgraphicsutility.cpp:252
namespace f4m_141d27f50 {
// src: PC_PDB_2019 0x141d27f50
namespace BSGraphics { namespace Utility {

void ConvertUByteToFloatStream(float* apDestBuffer, unsigned int auiDestStride,
                               unsigned char const* apSourceBuffer, unsigned int auiSourceStride,
                               unsigned int auiCount, float afMin, float afMax,
                               unsigned short* apVertexMap)
{
    float fScale = 255.0f / (afMax - afMin);
    for (unsigned int i = 0; i < auiCount; i++) {
        unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
        *apDestBuffer = (float)apSourceBuffer[uiIndex * auiSourceStride] * (1.0f / fScale) + afMin;
        apDestBuffer += auiDestStride;
    }
}

}}
}   // namespace f4m_141d27f50

// @f4 0x141d28100
// BSGraphics::Utility::CopyNiColorAToFloat   bsgraphicsutility.cpp:1022
namespace f4m_141d28110 {
// A 16-byte record of four 32-bit values.
struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

// BSGraphics_Utility_CopyNiColorAToFloat: copies the four fields of src into dst.
void BSGraphics_Utility_CopyNiColorAToFloat(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141d28110

// @f4 0x141d28120
// BSGraphics::Utility::CopyNiColorToFloat   bsgraphicsutility.cpp:1030
namespace f4m_141d28130 {
struct Value
{
    uint32_t elements[3];
};

void BSGraphics_Utility_CopyNiColorToFloat(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_141d28130

// @f4 0x141d28140
// BSGraphics::Utility::ConvertBSTriShapeToBSDynamicTriShape   bsgraphicsutility.cpp:1399
namespace f4m_141d28150 {
template <class T> class NiPointer;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LoadBinary(NiStream &);
  virtual void LinkObject(NiStream &);
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual const NiControllerManager *IsNiControllerManager() const;
};
class NiCollisionObject : public NiObject {
public:
  NiAVObject *m_pkSceneObject;
  virtual void SetSceneGraphObject(NiAVObject *);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  void *m_spControllers, *pExtra;
  NiExtraData *GetExtraData(const BSFixedString &) const;
  bool RemoveExtraData(const BSFixedString &);
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual bool GetAppCulled() const;
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char m_kWorldBound[16];
  NiTransform m_kPreviousWorld;
  NiPointer<NiCollisionObject> m_spCollisionObject;
  unsigned __int64 m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned m_lodAndType;
  void CopyTransforms(const NiAVObject *);
};
class NiBinaryExtraData : public NiExtraData {
public:
  char *m_pcBinaryData;
  unsigned m_uiSize;
};
class BSShaderProperty : public NiObjectNET {
public:
  float fAlpha;
  int iLastRenderPassState;
  unsigned __int64 ulFlags;
  unsigned __int64 GetFlag(unsigned n) const { return (ulFlags & (1ull << n)); }
  virtual int Type() const;
  virtual void Update(NiUpdateData &);
  virtual bool SetupGeometry(BSGeometry *);
};
class NiDefaultAVObjectPalette : public NiObject {
public:
  virtual NiAVObject *GetAVObject(const BSFixedString &);
  virtual void SetAVObject(const BSFixedString &, NiAVObject *);
};
class BSGeometrySegmentData;
namespace BSSkin {
class Instance;
}
namespace BSGraphics {
typedef unsigned __int64 VertexDesc;
class TriShape {
public:
  VertexDesc uiVertexDesc;
};
class DynamicTriShape;
class Renderer {
public:
  DynamicTriShape *ConvertTriShapeToDynamicTriShape(TriShape *, unsigned);
};
} // namespace BSGraphics
class BSGeometry : public NiAVObject {
public:
  char kModelBound[16];
  NiAlphaProperty *spAlphaProperty;
  NiPointer<BSShaderProperty> spShaderProperty;
  BSSkin::Instance *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  BSGraphics::VertexDesc uiVertexDesc;
  unsigned char ucType;
  char registration[7];
  virtual void UpdatePropertyControllers(NiUpdateData &);
  virtual BSGeometrySegmentData *GetSegmentData() const;
  virtual void SetSegmentData(BSGeometrySegmentData *);
  BSGraphics::VertexDesc GetVertexDesc() const;
  void SetSkinInstance(BSSkin::Instance *);
  __forceinline void SetShaderProperty(BSShaderProperty *property) {
    if (property)
      property->SetupGeometry(this);
    spShaderProperty = property;
  }
  __forceinline void SetCollisionObject(NiCollisionObject *object) {
    m_spCollisionObject = object;
    if (m_spCollisionObject.m_pObject &&
        m_spCollisionObject.m_pObject->m_pkSceneObject != this)
      m_spCollisionObject.m_pObject->SetSceneGraphObject(this);
  }
};
class __declspec(align(16)) BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount;
  unsigned short VertexCount;
  unsigned GetVertexCount() const { return VertexCount; }
  unsigned GetTriangleCount() const { return TriangleCount; }
};
class BSDynamicTriShape : public BSTriShape {
public:
  char dynamicGeometry[64];
  BSDynamicTriShape(BSGraphics::VertexDesc, unsigned, unsigned, unsigned);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 16, true);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, true);
  }
  void UnlockDynamicData();
};
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern const BSFixedString BSDynPosData_TagS;
// The returned vertex buffer is the destination of the checked copy.
extern void *BSDynamicTriShape_LockDynamicData(BSDynamicTriShape *);
// The second argument is the renderer's new shape. The callee also copies its
// descriptor.
extern void BSGeometry_SetRendererData(BSGeometry *, BSGraphics::DynamicTriShape *);
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &&);
struct CopyExtraData {
  BSDynamicTriShape *&geometry;
};
extern int NiObjectNET_ForEachExtraData(const NiObjectNET *, const CopyExtraData &);

namespace BSGraphics {
namespace Utility {
__forceinline VertexDesc MakeDynamicVertexDesc(VertexDesc desc,
                                               bool preserveAttribute8) {
  desc &= ~(1ull << 44);
  desc |= 1ull << 54;
  if (!preserveAttribute8)
    desc |= 1ull << 62;
  unsigned stride = unsigned(desc << 2) & 60;
  desc = (desc & ~15ull) | (VertexDesc(stride - 8) >> 2);
  desc = (desc & ~0xf0ull) | (12ull << 2);
  for (unsigned attribute = 1; attribute < 10; ++attribute) {
    unsigned shift = attribute * 4 + 2;
    unsigned offset = unsigned(desc >> shift) & 60;
    if (offset >= 8)
      desc = (desc & ~(60ull << shift)) | (VertexDesc(offset - 8) << shift);
  }
  if (!preserveAttribute8)
    desc = (desc & ~(15ull << 36)) | (2ull << 36);
  return desc;
}
// src: PC_PDB_2019 0x141d28150
BSDynamicTriShape *
ConvertBSTriShapeToBSDynamicTriShape(BSTriShape *apTriShape,
                                     NiDefaultAVObjectPalette *apObjectPal) {
  BSDynamicTriShape *pgeom = 0;
  if (apTriShape->spShaderProperty.m_pObject) {
    NiBinaryExtraData *vertices = static_cast<NiBinaryExtraData *>(
        apTriShape->GetExtraData(BSDynPosData_TagS));
    if (vertices) {
      BSShaderProperty *shader = apTriShape->spShaderProperty.m_pObject;
      bool preserveAttribute8 = shader && shader->GetFlag(17) > 0;
      unsigned size = apTriShape->GetVertexCount() * 12;
      pgeom = new BSDynamicTriShape(apTriShape->GetVertexDesc(),
                                    apTriShape->GetVertexCount(),
                                    apTriShape->GetTriangleCount(), size);
      void *data = BSDynamicTriShape_LockDynamicData(pgeom);
      memcpy_s(data, size, vertices->m_pcBinaryData, size);
      apTriShape->RemoveExtraData(BSDynPosData_TagS);
      pgeom->UnlockDynamicData();
      TriShape *renderer = apTriShape->pRendererData;
      VertexDesc vertexDesc = renderer->uiVertexDesc;
      if (!((static_cast<unsigned char>(vertexDesc >> 2)) & 60))
        renderer->uiVertexDesc =
            MakeDynamicVertexDesc(vertexDesc, preserveAttribute8);
      BSGeometry_SetRendererData(pgeom, BSGraphics_gRenderer.ConvertTriShapeToDynamicTriShape(
                               renderer, apTriShape->GetVertexCount()));
      pgeom->AttachProperty(apTriShape->spAlphaProperty);
      pgeom->SetShaderProperty(apTriShape->spShaderProperty.m_pObject);
      pgeom->SetSegmentData(apTriShape->GetSegmentData());
      pgeom->CopyTransforms(apTriShape);
      NiObjectNET_SetName(pgeom, static_cast<BSFixedString &&>(apTriShape->m_kName));
      pgeom->SetCollisionObject(apTriShape->m_spCollisionObject.m_pObject);
      pgeom->m_uFlags = apTriShape->m_uFlags;
      pgeom->SetSkinInstance(apTriShape->spSkinInstance);
      CopyExtraData copy = {pgeom};
      NiObjectNET_ForEachExtraData(apTriShape, copy);
    }
  }
  if (apObjectPal) {
    apObjectPal->GetAVObject(apTriShape->m_kName);
    apObjectPal->SetAVObject(apTriShape->m_kName, pgeom);
  }
  return pgeom;
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace f4m_141d28150

// @f4 0x141d28650
// BSGraphics::Utility::ConvertBSDynamicTriShapeToBSTriShape   bsgraphicsutility.cpp:1598
namespace f4m_141d28660 {
class NiNode;
struct NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSTriShape;
class BSDynamicTriShape;
class BSMeshLODTriShape;
class BSSubIndexTriShape;
class NiStream;
class NiCloningProcess;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiCullingProcess;
class NiUpdateData;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiObject* AsGeometryVariant();
    virtual BSTriShape* AsTriShape();
    virtual BSDynamicTriShape* AsDynamicTriShape();
    virtual BSMeshLODTriShape* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual BSSubIndexTriShape* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T> class NiPointer {
public:
    NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool AddExtraData(NiExtraData* extraData);

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

struct NiTransform { float m_rotation[3][4]; NiPoint3 m_translation; float m_scale; };
struct NiBound { NiPoint3 m_center; float m_radius; };

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool transform, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);
    virtual void UpdateTransformAndBounds(NiUpdateData& data);
    virtual void UpdateTransforms(NiUpdateData& data);
    virtual void UpdateLocalBound();
    virtual void UpdateWorldTransform();
    virtual void OnVisible(NiCullingProcess& culling);

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detachedChild);
    virtual void DetachChildAt(unsigned int index);
    virtual void DetachChildAt(unsigned int index, NiPointer<NiAVObject>& detachedChild);
    virtual void SetAt(unsigned int index, NiAVObject* child);
    virtual void SetAt(unsigned int index, NiAVObject* child, NiPointer<NiAVObject>& replacedChild);

    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class BSGeometry : public NiAVObject {};
class BSTriShape : public BSGeometry {};
class BSDynamicTriShape : public BSTriShape {};
extern const BSFixedString BSEyeCenterExtraData_Key;

namespace BSGraphics {
namespace Utility {
BSTriShape* ConvertBSDynamicTriShapeToBSTriShape(BSDynamicTriShape* shape);

// src: PC_PDB_2019 0x141d28660
void ConvertBSDynamicTriShapeToBSTriShape(NiNode* node)
{
    for (unsigned int index = 0; index < node->GetArrayCount(); ++index) {
        NiAVObject* child = node->GetAt(index);
        NiNode* childNode = child->AsNode();
        BSDynamicTriShape* dynamicShape = child->AsDynamicTriShape();
        if (childNode) {
            ConvertBSDynamicTriShapeToBSTriShape(childNode);
        } else if (dynamicShape) {
            NiPointer<NiExtraData> extraData = dynamicShape->GetExtraData(BSEyeCenterExtraData_Key);
            BSTriShape* shape = ConvertBSDynamicTriShapeToBSTriShape(dynamicShape);
            if (extraData)
                shape->AddExtraData(extraData);
            node->SetAt(index, shape);
        }
    }
}
}
}
}   // namespace f4m_141d28660

// @f4 0x141d28750
// BSGraphics::Utility::ConvertLineConnectivityListToIndexList   bsgraphicsutility.cpp:899
namespace f4m_141d28760 {
uint32_t BSGraphics_Utility_ConvertLineConnectivityListToIndexList(uint32_t count, const uint8_t* flags, uint16_t* out)
{
    uint32_t outIndex = 0;
    uint32_t i = 0;

    if (count != 0)
    {
        do
        {
            if (*flags != 0)
            {
                out[outIndex] = (uint16_t)i;
                out[outIndex + 1] = (uint16_t)(i + 1);
                outIndex += 2;
            }
            ++i;
            ++flags;
        } while (i < count);
    }

    return outIndex;
}
}   // namespace f4m_141d28760

// @f4 0x141d29f90
// BSGraphics::Utility::SetClearColor   bsgraphicsutility.cpp:2134
namespace f4m_141d29fa0 {
// Logs the point.  src: reasoned name
extern "C" void BSGraphics_Renderer_SetClearColor(void* aLog, float aX, float aY, float aZ, float aW);

// The log channel.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];

// The four-float point.  src: reasoned name
struct Point4
{
    float m_x;  // 0x00
    float m_y;  // 0x04
    float m_z;  // 0x08
    float m_w;  // 0x0c
};

// Logs the point.
// src: reasoned name
void BSGraphics_Utility_SetClearColor(Point4* point)
{
    BSGraphics_Renderer_SetClearColor(BSGraphics_gRenderer, point->m_x, point->m_y, point->m_z, point->m_w);
}
}   // namespace f4m_141d29fa0

// @f4 0x141d2a010
// BSGraphics::Utility::GetSSFMetadataFilename   bsgraphicsutility.cpp:2154
namespace f4m_141d2a020 {
// src: PC_PDB_2019 0x141d2a020
extern const char* pstartPrefix_f; // pstartPrefix ("meshes\\")

template <unsigned int N> class BSStaticStringT
{
public:
    BSStaticStringT() : pString(0), uiLength(0) {}
    ~BSStaticStringT() { uiLength = 0; }
    const char* c_str() const { return pString ? pString : ""; }
    char cBuffer[N];
    const char* pString;     // +0x108
    unsigned int uiLength;   // +0x110
};

namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

const char* BSstristr(const char* apString, const char* apSubString);
int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...); // BSsprintf

namespace BSGraphics { namespace Utility {

void GetSSFMetadataFilename(const char* apNIFName, char* apSSFBuffer, unsigned __int64 auiBufferSize)
{
    BSStaticStringT<260> kBase;
    BSStaticStringT<260> kExt;
    FilePathUtilities::SplitExt(apNIFName, kBase, kExt);
    const char* pName = kBase.c_str();
    const char* pPrefix = "";
    const char* pFound = BSstristr(pName, pstartPrefix_f);
    pName = pFound ? pFound : pName;
    pPrefix = !pFound ? "meshes\\" : pPrefix;
    FormatTextBuffer(apSSFBuffer, auiBufferSize, "%s%s.ssf", pPrefix, pName);
}

} }
}   // namespace f4m_141d2a020

// @f4 0x141d2a2e0
// BSGraphics::Utility::LoadSSFMetadata   bsgraphicsutility.cpp:2176
namespace f4m_141d2a2f0 {
namespace BSResource {
class Location;
}

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* apBuffer, size_t auiBytes);   // slot 0x28/8

    size_t Read(void* apBuffer, size_t auiBytes)
    {
        size_t uiBytesRead = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    size_t m_uiAbsoluteCurrentPos;   // 0x08
};

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    BSResourceNiBinaryStream(const char* apName, bool abWrite, BSResource::Location* apLocation, bool abUnk);
    virtual ~BSResourceNiBinaryStream();
    unsigned int GetSize() const;

    char pad10[0x30 - 0x10];
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();
        void* GetPtr() const { return pData; }

    private:
        void* pData;
    };
};

namespace Json {
class Value;

class Reader {
public:
    Reader();
    ~Reader();
    bool parse(const char* beginDoc, const char* endDoc, Value& root, bool collectComments);

    char data[0xc0];
};
}

namespace BSGraphics {
namespace Utility {

bool LoadSSFMetadata(const char* apSSFName, Json::Value& arOutJSONRoot);

// src: PC_PDB_2019 0x141d2a2f0
bool LoadSSFMetadata(const char* apSSFName, Json::Value& arOutJSONRoot)
{
    bool bresult = false;
    if (apSSFName && *apSSFName) {
        BSResourceNiBinaryStream stream(apSSFName, false, 0, false);
        unsigned int uiSize = stream.GetSize();
        if (uiSize) {
            MemoryManager::AutoScrapBuffer buffer(uiSize + 1, 8);
            char* pbuffer = static_cast<char*>(buffer.GetPtr());
            stream.Read(pbuffer, stream.GetSize());
            pbuffer[uiSize] = 0;
            for (unsigned int i = 0; i < uiSize; ++i) {
                if (pbuffer[i] == '\\' && pbuffer[i + 1] != '\\')
                    pbuffer[i] = '/';
            }
            Json::Reader reader;
            const char* pend = strrchr(pbuffer, '}');
            if (pend && reader.parse(pbuffer, pend + 1, arOutJSONRoot, false))
                bresult = true;
        }
    }
    return bresult;
}

}
}
}   // namespace f4m_141d2a2f0

// @f4 0x141d2a7e0
// BSGraphics::Utility::ApplySkinningToGeometry   bsgraphicsutility.cpp:2391
namespace f4m_141d2a7f0 {
class ScrapHeap {
public:
  void *ScrapHeap_Allocate(uint64_t aSize, uint64_t aAlignment);
  void ScrapHeap_Deallocate(void *apMem);
};
class MemoryManager {
public:
  static void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

inline void XMStoreFloat3(NiPoint3 *pDestination, const __m128 &V) {
  __m128 T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&pDestination->x, V);
  _mm_store_ss(&pDestination->y, T1);
  _mm_store_ss(&pDestination->z, T2);
}

class BSTriShape {
public:
  char pad000[0x164];
  unsigned short usVertexCount;
};
namespace BSGraphics {
class TriShapeDataAccess;
namespace Utility {
void ApplySkinningToGeometry(BSTriShape *apTriShape, __m128 *apVerticesOut, __m128 *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess);
void ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3 *apVerticesOut, NiPoint3 *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess);
}
}
// src: PC_PDB_2019 0x141d2a7f0
void BSGraphics::Utility::ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3 *apVerticesOut,
                                                  NiPoint3 *apNormalsOut,
                                                  TriShapeDataAccess *apTriShapeDataAccess) {
  unsigned int uiVertexCount = apTriShape->usVertexCount;
  __m128 *pVertices = static_cast<__m128 *>(
      GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(uiVertexCount * sizeof(__m128), 16));
  __m128 *pNormals = 0;
  if (apNormalsOut)
    pNormals = static_cast<__m128 *>(
        GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(uiVertexCount * sizeof(__m128), 16));
  ApplySkinningToGeometry(apTriShape, pVertices, pNormals, apTriShapeDataAccess);
  for (unsigned int i = 0; i < uiVertexCount; ++i) {
    XMStoreFloat3(&apVerticesOut[i], pVertices[i]);
    if (apNormalsOut)
      XMStoreFloat3(&apNormalsOut[i], pNormals[i]);
  }
  GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(pVertices);
  GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(pNormals);
}
}   // namespace f4m_141d2a7f0

// @f4 0x141d2b370
// BSGraphics::Utility::AttachCustomizationRemapExtraData   bsgraphicsutility.cpp:2700
namespace f4m_141d2b380 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static __forceinline MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSFixedString
{
    const char* m_data;
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();

private:
    BSFixedString m_name;
};

class NiBinaryExtraData : public NiExtraData
{
public:
    __forceinline NiBinaryExtraData(unsigned int size, unsigned char* bytes)
    {
        m_size = size;
        m_data = bytes;
    }
    virtual ~NiBinaryExtraData();

    static __forceinline void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);

    unsigned char* m_data;
    unsigned int m_size;
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool AddExtraData(NiExtraData* extraData);
};

class BSTriShape : public NiObjectNET
{
public:
    unsigned char m_geometryState[0x154];
    unsigned short m_numVertices;
};

extern const BSFixedString CustomizationRemapExtraDataKey_f;

// Assigns the extra data's BSFixedString name.
extern "C" void NiExtraData_SetName(NiExtraData* extraData, const BSFixedString& name);

namespace BSGraphics
{
namespace Utility
{
    bool CreateCustomizationRemapData(BSTriShape* source, BSTriShape* target, unsigned char* remapData);
    void AttachCustomizationRemapExtraData(BSTriShape* source, BSTriShape* target);
}
}

// src: PC_PDB_2019 0x141d2b380
void BSGraphics::Utility::AttachCustomizationRemapExtraData(BSTriShape* source, BSTriShape* target)
{
    const NiBinaryExtraData* existing = static_cast<const NiBinaryExtraData*>(target->GetExtraData(CustomizationRemapExtraDataKey_f));
    if (existing && existing->m_data)
        return;

    const unsigned int size = target->m_numVertices * 3 * sizeof(float);
    if (!size)
        return;

    unsigned char* remapData = static_cast<unsigned char*>(MemoryManager::GetSingleton().Allocate(size, 0, false));
    NiBinaryExtraData* extraData = new NiBinaryExtraData(size, remapData);
    NiExtraData_SetName(extraData, CustomizationRemapExtraDataKey_f);
    CreateCustomizationRemapData(source, target, remapData);
    target->AddExtraData(extraData);
}
}   // namespace f4m_141d2b380

// @f4 0x141d2b4a0
// BSGraphics::Utility::GetCustomizationRemapExtraData   bsgraphicsutility.cpp:2726
namespace f4m_141d2b4b0 {
uint64_t NiObjectNET_GetExtraData(uint64_t, uint64_t);

extern unsigned char CustomizationRemapExtraDataKey_f[];

uint64_t BSGraphics_Utility_GetCustomizationRemapExtraData(uint64_t arg1)
{
    const uint64_t callResult1 = NiObjectNET_GetExtraData(arg1, reinterpret_cast<uintptr_t>(CustomizationRemapExtraDataKey_f));
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x18);
        return value2;
    }
    return callResult1;
}
}   // namespace f4m_141d2b4b0

// @f4 0x141d2b4d0
// BSGraphics::Utility::GetCustomizationRemapNewBonesExtraData   bsgraphicsutility.cpp:2745
namespace f4m_141d2b4e0 {
struct NiExtraData141d2b4e0
{
    void* unk00; // +0x00
    void* unk08; // +0x08
    void* unk10; // +0x10
    void* unk18; // +0x18
    unsigned int unk20; // +0x20
};

extern uint8_t CustomizationRemapNewBonesExtraDataKey_f;
extern "C" void* NiObjectNET_GetExtraData(void* apTriShape, void* apName);

unsigned char* BSGraphics_Utility_GetCustomizationRemapNewBonesExtraData(void* apSrcTriShape, unsigned int& auiNewBones)
{
    unsigned char* result = 0;
    NiExtraData141d2b4e0* pData = static_cast<NiExtraData141d2b4e0*>(NiObjectNET_GetExtraData(apSrcTriShape, &CustomizationRemapNewBonesExtraDataKey_f));
    if (pData)
    {
        unsigned long long count = (&pData->unk20)[0];
        unsigned char* pointer = static_cast<unsigned char*>((&pData->unk18)[0]);
        const unsigned long long& value = count;
        unsigned long long quotient = value / 0xd0;
        unsigned long long remainder = value % 0xd0;
        if (remainder != 0)
        {
            (&auiNewBones)[0] = 0;
        }
        else
        {
            (&auiNewBones)[0] = static_cast<unsigned int>(quotient);
            result = pointer;
        }
    }
    return result;
}
}   // namespace f4m_141d2b4e0

// @f4 0x141d2b8a0
// BSGraphics::Utility::BakeSkinningToSkinnedGeometry   bsgraphicsutility.cpp:2774
namespace f4m_141d2b8b0 {
// src: PC_PDB_2019 0x141d2b8b0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and local names, layouts; PrepareSkinningData, ReleaseSkinningData and
// their parameters)

// The game is a release build: its units were compiled with NDEBUG, so the SDK's inline asserts are not in its code.
#ifndef NDEBUG
#define NDEBUG
#endif


// Private stand-ins until include/ has the types.

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    uint8_t unknown000[0x30];
    NiPoint3 m_Translate;  // 30
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the array's layout: the allocator's block, then the element count)
template <class T, class Storage>
class BSTArray : public Storage, public BSTArrayBase
{
};

namespace BSSkin
{
    // src: PDB 1.10.155 (members)
    class Instance
    {
    public:
        uint8_t unknown000[0x28];
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;  // 28
        uint8_t unknown040[0x60];
        void* pvBoneMatrices;                                           // A0
    };
}

class BSDynamicTriShape
{
public:
    void UnlockDynamicData();
    void UpdateDynamicPositions(NiPoint3* apPositions, bool abForce);
};

// BSDynamicTriShape::LockDynamicDataForRead (src: PDB 1.10.155)
const void* BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape* apShape);

// src: PDB 1.10.155 (members, GetVertexDesc; the destructor in slot 0, IsDynamicTriShape in slot 11); the other
// slots by their offset
class BSGeometry
{
public:
    virtual ~BSGeometry();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual BSDynamicTriShape* IsDynamicTriShape();

    unsigned __int64 GetVertexDesc() const;

    uint8_t unknown008[0x68];
    NiTransform m_kWorld;                        // 070
    uint8_t unknown0AC[0x94];
    NiPointer<BSSkin::Instance> spSkinInstance;  // 140
    void* pRendererData;                         // 148
    unsigned __int64 uiVertexDesc;               // 150
    unsigned char ucType;                        // 158
};

// src: PDB 1.10.155 (members)
class BSTriShape : public BSGeometry
{
public:
    uint8_t unknown160[4];
    unsigned short VertexCount;  // 164
};

class ScrapHeap
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    void Deallocate(void* apMemory);
};

extern char DAT_1438cc980[];        // the buffer the memory manager lives in (MemoryManager::Instance's cbuffer)
extern unsigned int DAT_1438cce00;  // its initialization state (MemoryManager::Instance's uiinitFence)

class MemoryManager
{
public:
    // src: PDB 1.10.155 (members)
    struct AutoScrapBuffer
    {
        AutoScrapBuffer(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
        ~AutoScrapBuffer();
        void* QPtr() const { return pPtr; }

        void* pPtr;
    };

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

namespace BSGraphics
{
    class TriShape;
    class DynamicTriShape;

    // src: PDB 1.10.155 (members)
    class TriShapeDataAccess
    {
    public:
        uint8_t unknown000[0x28];
        void* pData;  // 28
    };

    class Renderer
    {
    public:
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apAccess);
    };

    namespace Utility
    {
        // src: PDB 1.10.155 (members)
        struct SoftwareSkinningData
        {
            TriShape* ptrishape;                 // 00
            TriShapeDataAccess* ptridata;        // 08
            BSDynamicTriShape* pdtrishape;       // 10
            unsigned int uivertcount;            // 18
            unsigned char* pvertices;            // 20
            unsigned int uiposstream;            // 28
            const unsigned char* ppositions;     // 30
            unsigned int uibonecount;            // 38
            unsigned char* pbones;               // 40
            unsigned int uiskindataoffset;       // 48
            unsigned int uivertstride;           // 4C
            unsigned int uiposstride;            // 50
            DirectX::XMMATRIX* pbonetransf;      // 58
        };

        void CalculateBoneMatrices(const BSGeometry& arGeometry);
        void SkinVertex(__m128& arSkinned, const __m128& arPosition, unsigned char* apSkinData,
                        DirectX::XMMATRIX* apBoneTransforms, bool abSecond);
        void BakeSkinningToSkinnedGeometry(BSTriShape* apDestTriShape, BSTriShape* apSrcTriShape,
                                           unsigned char* apExtraSkinData);
    }
}

// BSGraphics::Renderer::GetTriShapeDataAccess (src: PDB 1.10.155)
BSGraphics::TriShapeDataAccess* BSGraphics_Renderer_GetTriShapeDataAccess(BSGraphics::Renderer* apRenderer, BSGraphics::TriShape* apShape,
                                              bool abFlag);
// BSGraphics::Renderer::GetDynamicTriShapeStaticDataAccess (src: PDB 1.10.155)
BSGraphics::TriShapeDataAccess* BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics::Renderer* apRenderer,
                                              BSGraphics::DynamicTriShape* apShape, bool abFlag);

extern BSGraphics::Renderer BSGraphics_gRenderer;  // BSGraphics::gRenderer (src: PDB 1.10.155)
extern const DirectX::XMVECTORF32 DAT_142de1f50;  // the vector (0, 0, 0, 1)

namespace BSGraphics
{
    namespace Utility
    {
        // Fills in what skinning the shape's vertices needs: the renderer's access to its vertex data, the vertex
        // stride and where the skinning data sits in a vertex, where the positions are (the dynamic shape's own
        // stream when the vertex data holds none), and the shape's bone matrices with its world position taken out,
        // in scrap memory.
        // Defined here beside the function below, as in the original unit (its own copy is at 0x141d2dd50); the
        // compiler keeps it out of line there, as in the game.
        void PrepareSkinningData(BSTriShape* apTriShape, SoftwareSkinningData* apSkinningData)
        {
            ScrapHeap* pscrapheap = MemoryManager::Instance().GetThreadScrapHeap();
            unsigned __int64 uivertexdesc = apTriShape->GetVertexDesc();
            BSSkin::Instance* pskininstance = apTriShape->spSkinInstance;

            apSkinningData->ptrishape = static_cast<TriShape*>(apTriShape->pRendererData);
            if (apTriShape->ucType != 4)  // not a dynamic tri-shape
                apSkinningData->ptridata = BSGraphics_Renderer_GetTriShapeDataAccess(&BSGraphics_gRenderer,
                                                         static_cast<TriShape*>(apTriShape->pRendererData), true);
            else
                apSkinningData->ptridata = BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(&BSGraphics_gRenderer,
                                                         static_cast<DynamicTriShape*>(apTriShape->pRendererData), true);
            apSkinningData->pdtrishape = apTriShape->IsDynamicTriShape();
            apSkinningData->uivertcount = apTriShape->VertexCount;
            apSkinningData->pvertices = static_cast<unsigned char*>(apSkinningData->ptridata->pData);

            // With bit 44 of the vertex description clear, the positions come from the dynamic shape's locked data.
            apSkinningData->uiposstream = (uivertexdesc & (1ui64 << 44)) == 0;
            if (!apSkinningData->uiposstream)
                apSkinningData->ppositions = static_cast<const unsigned char*>(apSkinningData->ptridata->pData);
            else
                apSkinningData->ppositions =
                    static_cast<const unsigned char*>(BSDynamicTriShape_LockDynamicDataForRead(apSkinningData->pdtrishape));

            // Each 4-bit field of the vertex description counts 4-byte units: the vertex size in the lowest, the
            // dynamic vertex size in the next, and the skinning data's offset in bits 28 to 31.
            apSkinningData->uibonecount = pskininstance->BoneTransA.size;
            apSkinningData->pbones = static_cast<unsigned char*>(apSkinningData->ptridata->pData) +
                                     ((uivertexdesc >> 28 & 0xF) << 2);
            apSkinningData->uiskindataoffset = static_cast<unsigned int>((uivertexdesc >> 28 & 0xF) << 2);
            apSkinningData->uivertstride = static_cast<unsigned int>((uivertexdesc & 0xF) << 2);
            apSkinningData->uiposstride = apSkinningData->uivertstride;
            if (apSkinningData->pdtrishape)
                apSkinningData->uiposstride = static_cast<unsigned int>((apTriShape->uiVertexDesc >> 4 & 0xF) << 2);

            apSkinningData->pbonetransf = static_cast<DirectX::XMMATRIX*>(
                pscrapheap->Allocate(sizeof(DirectX::XMMATRIX) * apSkinningData->uibonecount, 16));
            CalculateBoneMatrices(*apTriShape);

            // The bone matrices are three rows of four floats each.
            const float* pbonematrices = static_cast<const float*>(pskininstance->pvBoneMatrices);
            DirectX::XMFLOAT4X4A kbonetransf;
            for (unsigned int i = 0; i < apSkinningData->uibonecount; ++i)
            {
                memcpy_s(&kbonetransf, sizeof(kbonetransf), pbonematrices + i * 12, 12 * sizeof(float));
                DirectX::XMMATRIX kbone = DirectX::XMLoadFloat4x4A(&kbonetransf);
                kbone.r[3] = DAT_142de1f50;
                kbone = DirectX::XMMatrixTranspose(kbone);
                DirectX::XMMATRIX ktranslation = DirectX::XMMatrixTranslationFromVector(DirectX::XMVectorNegate(
                    DirectX::XMLoadFloat3A(
                        reinterpret_cast<const DirectX::XMFLOAT3A*>(&apTriShape->m_kWorld.m_Translate))));
                apSkinningData->pbonetransf[i] = DirectX::XMMatrixMultiplyTranspose(kbone, ktranslation);
            }
        }

        // Gives back what PrepareSkinningData took: the bone transforms' scrap memory, the dynamic shape's lock when
        // the positions came from its stream, and the renderer's access to the shape's data.
        // Defined here beside the function below, as in the original unit (its own copy is at 0x141d2e360); the
        // compiler inlines it there, as in the game.
        void ReleaseSkinningData(SoftwareSkinningData* apSkinningData)
        {
            ScrapHeap* pscrapheap = MemoryManager::Instance().GetThreadScrapHeap();
            pscrapheap->Deallocate(apSkinningData->pbonetransf);
            if (apSkinningData->uiposstream)
                apSkinningData->pdtrishape->UnlockDynamicData();
            if (apSkinningData->ptridata)
                BSGraphics_gRenderer.ReleaseTriShapeDataAccess(apSkinningData->ptridata);
        }
    }
}

// Skins the source shape's vertices with its bones, then with the destination's bones (or with the extra skin data
// when there is some and the destination is dynamic), and writes the resulting positions to the destination: into
// a dynamic shape's positions, else as half floats into its vertices.
void BSGraphics::Utility::BakeSkinningToSkinnedGeometry(BSTriShape* apDestTriShape, BSTriShape* apSrcTriShape,
                                                        unsigned char* apExtraSkinData)
{
    SoftwareSkinningData kskinsrc;
    SoftwareSkinningData kskindest;
    kskindest.pdtrishape = 0;
    kskindest.uivertstride = 0;
    kskindest.pvertices = 0;
    kskindest.uivertcount = 0;

    PrepareSkinningData(apSrcTriShape, &kskinsrc);
    bool bpreparedest = !apExtraSkinData || !apDestTriShape->IsDynamicTriShape();
    if (bpreparedest)
        PrepareSkinningData(apDestTriShape, &kskindest);

    unsigned int uivertcount = kskinsrc.uivertcount;
    MemoryManager::AutoScrapBuffer vertbuff(sizeof(NiPoint3) * uivertcount, 8);
    NiPoint3* ppositions = static_cast<NiPoint3*>(vertbuff.QPtr());
    __m128 xmpos;
    __m128 xmskinned;
    for (unsigned int i = 0; i < uivertcount; ++i)
    {
        xmpos = DirectX::XMVectorSetW(
            DirectX::PackedVector::XMLoadHalf4(reinterpret_cast<const DirectX::PackedVector::XMHALF4*>(
                kskinsrc.ppositions + i * kskinsrc.uiposstride)),
            1.0f);
        SkinVertex(xmskinned, xmpos, kskinsrc.pvertices + i * kskinsrc.uivertstride + kskinsrc.uiskindataoffset,
                   kskinsrc.pbonetransf, false);
        xmskinned = DirectX::XMVectorSetW(xmskinned, 1.0f);
        if (apExtraSkinData)
            SkinVertex(xmpos, xmskinned, apExtraSkinData + i * 12, kskinsrc.pbonetransf, true);
        else
            SkinVertex(xmpos, xmskinned,
                       kskindest.pvertices + i * kskindest.uivertstride + kskindest.uiskindataoffset,
                       kskindest.pbonetransf, true);
        DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3*>(&ppositions[i]), xmpos);
    }

    if (!apDestTriShape->IsDynamicTriShape())
    {
        DirectX::PackedVector::HALF* pdest = reinterpret_cast<DirectX::PackedVector::HALF*>(kskindest.pvertices);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest, kskindest.uivertstride, &ppositions->x,
                                                          sizeof(NiPoint3), kskindest.uivertcount);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest + 1, kskindest.uivertstride, &ppositions->y,
                                                          sizeof(NiPoint3), kskindest.uivertcount);
        DirectX::PackedVector::XMConvertFloatToHalfStream(pdest + 2, kskindest.uivertstride, &ppositions->z,
                                                          sizeof(NiPoint3), kskindest.uivertcount);
    }
    else
    {
        BSDynamicTriShape* pdynamic = apDestTriShape->IsDynamicTriShape();
        pdynamic->UpdateDynamicPositions(ppositions, false);
    }

    ReleaseSkinningData(&kskinsrc);
    if (bpreparedest)
        ReleaseSkinningData(&kskindest);
}
}   // namespace f4m_141d2b8b0

// @f4 0x141d2c290
// BSGraphics::Utility::GetTriShapeDataAccess   bsgraphicsutility.cpp:81
namespace f4m_141d2c2a0 {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_GetTriShapeDataAccess(void*, void*, bool);
void BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(void*, void*, bool);

struct Owner
{
    uint8_t pad0[0x148];
    void* subobject;
    uint8_t pad150[0x8];
    uint8_t state;
};

void BSGraphics_Utility_GetTriShapeDataAccess(Owner* owner, bool flag)
{
    if (owner->state != 4)
    {
        BSGraphics_Renderer_GetTriShapeDataAccess(BSGraphics_gRenderer, owner->subobject, flag);
        return;
    }
    BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics_gRenderer, owner->subobject, flag);
}
}   // namespace f4m_141d2c2a0

// @f4 0x141d2c2c0
// BSGraphics::Utility::UndoCombinations   bsgraphicsutility.cpp:3328
namespace f4m_141d2c2d0 {
struct BSFixedString {
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* QString() const;
    void* data;
};
struct NiAVObject;

struct NiNode {
    virtual void virtual00();
    virtual void virtual01();
    virtual void virtual02();
    virtual void virtual03();
    virtual void virtual04();
    virtual void virtual05();
    virtual void virtual06();
    virtual void virtual07();
    virtual void virtual08();
    virtual void virtual09();
    virtual void virtual0a();
    virtual void virtual0b();
    virtual void virtual0c();
    virtual void virtual0d();
    virtual void virtual0e();
    virtual void virtual0f();
    virtual void virtual10();
    virtual void virtual11();
    virtual void virtual12();
    virtual void virtual13();
    virtual void virtual14();
    virtual void virtual15();
    virtual void virtual16();
    virtual void virtual17();
    virtual void virtual18();
    virtual void virtual19();
    virtual void virtual1a();
    virtual void virtual1b();
    virtual void virtual1c();
    virtual void virtual1d();
    virtual void virtual1e();
    virtual void virtual1f();
    virtual void virtual20();
    virtual void virtual21();
    virtual void virtual22();
    virtual void virtual23();
    virtual void virtual24();
    virtual void virtual25();
    virtual void virtual26();
    virtual void virtual27();
    virtual void virtual28();
    virtual void virtual29();
    virtual void virtual2a();
    virtual void virtual2b();
    virtual void virtual2c();
    virtual void virtual2d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void virtual2f();
    virtual void virtual30();
    virtual void virtual31();
    virtual void virtual32();
    virtual void virtual33();
    virtual void virtual34();
    virtual void virtual35();
    virtual void virtual36();
    virtual void virtual37();
    virtual void virtual38();
    virtual void virtual39();
    virtual void virtual3a();
    virtual void virtual3b();
    virtual void virtual3c();
    virtual void DetachChild_2(NiAVObject* child);
    void* field08;
    BSFixedString m_kName;
};

struct StaticString10 {
    char buffer[10];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
struct StaticString128;
bool BSStringT_Set(StaticString128* str, const char* source, size_t count);
struct StaticString128 {
    char buffer[128];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    StaticString128(const char* text) : pString(0), sLen(0), sMaxLen(0) { BSStringT_Set(this, text, 0); }
    ~StaticString128() { sLen = 0; }
};
struct UncullFunctor {};

extern const char DAT_142c4bb83[];
extern const char DAT_142e36d08[];
extern const unsigned char DAT_142e36d10[];
StaticString128* BSStringT_op_add(StaticString128* str, const char* suffix);
unsigned int BSVisit_TraverseScenegraphGeometries(NiAVObject* node, UncullFunctor* visitor);

namespace BSGraphics { namespace Utility {
void UndoCombinations(NiNode* apNode);
}}

// src: PC_PDB_2019 0x141d2c2d0
void BSGraphics::Utility::UndoCombinations(NiNode* apNode)
{
    UncullFunctor funcUncullTriShapes;
    {
        StaticString128 scombinedName(apNode->m_kName.QString());

        StaticString10 combined;
        combined.sLen = 0;
        combined.sMaxLen = 10;
        combined.pString = combined.buffer;
        if (DAT_142e36d10 <= (const unsigned char*)combined.buffer || (const unsigned char*)combined.buffer + 8 <= (const unsigned char*)DAT_142e36d08)
            memcpy_s(combined.buffer, 8, DAT_142e36d08, 8);
        else
            memmove_s(combined.buffer, 8, DAT_142e36d08, 8);
        combined.pString[8] = 0;
        combined.sLen = 8;

        const char* suffix = DAT_142c4bb83;
        if (combined.pString != 0)
            suffix = combined.pString;
        BSStringT_op_add(&scombinedName, suffix);

        const char* combinedText = DAT_142c4bb83;
        if (scombinedName.pString != 0)
            combinedText = scombinedName.pString;

        NiAVObject* pCombined = apNode->GetObjectByName(BSFixedString(combinedText));
        if (pCombined != 0)
            apNode->DetachChild_2(pCombined);

    }
    BSVisit_TraverseScenegraphGeometries((NiAVObject*)apNode, &funcUncullTriShapes);
}
}   // namespace f4m_141d2c2d0

// @f4 0x141d2cc60
// BSGraphics::Utility::InsertVertexColors   bsgraphicsutility.cpp:3140
namespace f4m_141d2cc70 {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    void GetRGBA(unsigned int *puiRGBA) const
    {
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(a * 255.0f);
        *puiRGBA = (((((auiColor[3] << 8) | (auiColor[2] & 255)) << 8) | (auiColor[1] & 255)) << 8)
            | (static_cast<unsigned int>(r * 255.0f) & 255);
    }
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2cc70
unsigned __int64 InsertVertexColors(const unsigned char *apSource, unsigned __int64 aDesc,
                                    unsigned int aNumVerts, const NiColorA *apColors,
                                    unsigned char *apDest)
{
    const unsigned int sourceStride = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    const unsigned int destStride = sourceStride + 4;
    unsigned int remaining = destStride * aNumVerts;

    unsigned char *pDest = apDest;
    const unsigned char *pSrc = apSource;
    const NiColorA *pColor = apColors;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        memcpy_s(pDest, remaining, pSrc, sourceStride);
        pDest += sourceStride;
        pSrc += sourceStride;
        pColor->GetRGBA(reinterpret_cast<unsigned int *>(pDest));
        ++pColor;
        pDest += 4;
        remaining -= sourceStride;
        remaining -= 4;
    }

    return (aDesc & ~0x0F00000FULL) | ((static_cast<unsigned __int64>(sourceStride) | (1ULL << 27)) << 22)
        | (destStride >> 2);
}

}
}
}   // namespace f4m_141d2cc70

// @f4 0x141d2cda0
// BSGraphics::Utility::InsertSameVertexColorForAllVertices   bsgraphicsutility.cpp:3174
namespace f4m_141d2cdb0 {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    void GetRGBA(unsigned int* puiRGBA) const
    {
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(a * 255.0f);
        *puiRGBA = (((((auiColor[3] << 8) | (auiColor[2] & 255)) << 8) | (auiColor[1] & 255)) << 8)
            | (static_cast<unsigned int>(r * 255.0f) & 255);
    }
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2cdb0
unsigned __int64 InsertSameVertexColorForAllVertices(const unsigned char* apSource, unsigned __int64 aDesc,
                                                     unsigned int aNumVerts, const NiColorA& arColorC,
                                                     unsigned char* apDest)
{
    const unsigned int sourceStride = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    const unsigned int destStride = sourceStride + 4;
    unsigned int remaining = destStride * aNumVerts;

    unsigned char* pDest = apDest;
    const unsigned char* pSrc = apSource;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        memcpy_s(pDest, remaining, pSrc, sourceStride);
        pDest += sourceStride;
        pSrc += sourceStride;
        arColorC.GetRGBA(reinterpret_cast<unsigned int*>(pDest));
        pDest += 4;
        remaining -= sourceStride;
        remaining -= 4;
    }

    return (aDesc & ~0x0F00000FULL) | ((static_cast<unsigned __int64>(sourceStride) | (1ULL << 27)) << 22)
        | (destStride >> 2);
}

}
}
}   // namespace f4m_141d2cdb0

// @f4 0x141d2cf70
// <lambda_35d0006957c573e185304d91548c4257>::operator()   bsgraphicsutility.cpp:151
namespace f4m_141d2cf80 {
extern const __m128 DAT_142c68f70;
extern const __m128 DAT_142e36cb0;
extern const __m128 x0y0z0w1C;

template <unsigned x, unsigned y, unsigned z, unsigned w>
inline __m128 permuteLanes(__m128 a, __m128 b, __m128 selectB) {
  const int lanes = _MM_SHUFFLE(w & 3, z & 3, y & 3, x & 3);
  __m128 left = _mm_shuffle_ps(a, a, lanes);
  __m128 right = _mm_shuffle_ps(b, b, lanes);
  return _mm_or_ps(_mm_and_ps(right, selectB), _mm_andnot_ps(selectB, left));
}

struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    MatrixRows result;
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }

  MatrixRows compose(const MatrixRows &rhs) const {
    MatrixRows result;
    result.row[0] = rhs.transform(row[0]);
    result.row[1] = rhs.transform(row[1]);
    result.row[2] = rhs.transform(row[2]);
    result.row[3] = rhs.transform(row[3]);
    return result;
  }
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), row[3]);
    return _mm_add_ps(_mm_add_ps(x, z), _mm_add_ps(y, w));
  }
};

struct BoneTransform {
  MatrixRows matrix;
  MatrixRows asMatrix() const {
    MatrixRows m = matrix;
    return m;
  }
};

struct BoneRecord {
  __m128 bound;
  BoneTransform transform;
};
struct SkinData {
  void *vtable;
  unsigned int referenceCount;
  unsigned int count;
  BoneRecord *bones;
};
struct BoneScale {
  float x, y, z, alignment;
};
struct SkinWriteContext {
  const BoneScale **scales;
  unsigned int *boneIndex;
  SkinData *skin;
  float **output;
  unsigned int *outputOffset;
};

unsigned int lambda_35d00069_op_call(SkinWriteContext *context,
                           const BoneTransform *const *bone) {
  if (*bone) {
    __m128 scale = _mm_setzero_ps();
    if (*context->scales) {
      const BoneScale &s = (*context->scales)[*context->boneIndex];
      float values[4] = {s.x, s.y, s.z, 0.0f};
      scale = _mm_loadu_ps(values);
    }
    __m128 uniform = _mm_set1_ps((*bone)->matrix.row[3].m128_f32[3]);
    __m128 active =
        _mm_cmplt_ps(DAT_142c68f70, _mm_shuffle_ps(scale, scale, 0));
    __m128 factor = _mm_or_ps(_mm_and_ps(active, _mm_mul_ps(uniform, scale)),
                              _mm_andnot_ps(active, uniform));
    factor = permuteLanes<0, 1, 2, 7>(factor, x0y0z0w1C, DAT_142e36cb0);
    MatrixRows local = (*bone)->asMatrix().transpose();
    MatrixRows bind = context->skin->bones[*context->boneIndex]
                          .transform.asMatrix()
                          .transpose();
    local.row[0] = _mm_mul_ps(local.row[0], factor);
    local.row[1] = _mm_mul_ps(local.row[1], factor);
    local.row[2] = _mm_mul_ps(local.row[2], factor);
    MatrixRows result = local.compose(bind);
    _mm_store_ps(*context->output + *context->outputOffset, result.row[0]);
    _mm_store_ps(*context->output + (*context->outputOffset + 4),
                 result.row[1]);
    _mm_store_ps(*context->output + (*context->outputOffset + 8),
                 result.row[2]);
  }
  ++*context->boneIndex;
  *context->outputOffset += 12;
  return 1;
}
}   // namespace f4m_141d2cf80

// @f4 0x141d2d270
// BSGraphics::Utility::PackVertexData_ProcessAttribute   bsgraphicsutility.cpp:322
namespace f4m_141d2d280 {
// Records one 32-bit field into a bit-packed mask and advances the slot.
// src: reasoned name
void BSGraphics_Utility_PackVertexData_ProcessAttribute(const void* owner, uint32_t* out, uint32_t* base,
                   uint64_t* bits, uint32_t index, uint32_t value,
                   uint32_t flagIndex)
{
    uint32_t flag = (flagIndex >> index) & 1u;
    if (!owner && !flag)
        return;

    uint32_t* slot = base + flag;
    uint32_t current = *slot;
    *out = current;

    if (index != 0) {
        uint64_t keep = ~(0x0full << (index * 4 + 4));
        *bits = (*bits & keep) | ((uint64_t)current << (index * 4 + 2));
    }

    *bits |= (uint64_t)0x100000000000ull << (index + flag * 10);
    *slot += value;
}
}   // namespace f4m_141d2d280

// @f4 0x141d2d300
// `BSGraphics::Utility::PackDynamicParticleData'::`2'::ParticleVertex::AddVertex   bsgraphicsutility.cpp:590
namespace f4m_141d2d310 {
// `BSGraphics::Utility::PackDynamicParticleData'::`2'::ParticleVertex::AddVertex
// src: PC_PDB_2019 0x141d2d310
namespace DirectX {
typedef __m128 XMVECTOR;
struct XMFLOAT3 { float x, y, z; };
inline void XMStoreFloat3(XMFLOAT3* pDestination, XMVECTOR V)
{
    XMVECTOR T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    XMVECTOR T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&pDestination->x, V);
    _mm_store_ss(&pDestination->y, T1);
    _mm_store_ss(&pDestination->z, T2);
}
namespace PackedVector {
unsigned short XMConvertFloatToHalf(float Value);
}
}

struct ParticleVertex_141d2d310
{
    unsigned short x, y, z, w;
    unsigned int uiColor;
    float fValue;

    void f_2_ParticleVertex_AddVertex(const DirectX::XMVECTOR& kPos, unsigned int auiColor, unsigned int auiIndex, float afValue);
};

void ParticleVertex_141d2d310::f_2_ParticleVertex_AddVertex(const DirectX::XMVECTOR& kPos, unsigned int auiColor, unsigned int auiIndex, float afValue)
{
    DirectX::XMFLOAT3 pos;
    DirectX::XMStoreFloat3(&pos, kPos);
    x = DirectX::PackedVector::XMConvertFloatToHalf(pos.x);
    y = DirectX::PackedVector::XMConvertFloatToHalf(pos.y);
    z = DirectX::PackedVector::XMConvertFloatToHalf(pos.z);
    w = DirectX::PackedVector::XMConvertFloatToHalf((float)auiIndex);
    uiColor = auiColor;
    fValue = afValue;
}
}   // namespace f4m_141d2d310

// @f4 0x141d2d3a0
// BSGraphics::Utility::FindSpecialGeometry   bsgraphicsutility.cpp:1053
namespace f4m_141d2d3b0 {
// src: Gamebryo (NiRTTI: class name and parent class)
class NiRTTI
{
public:
    const char* m_pcName;          // 00
    const NiRTTI* m_pkBaseRTTI;    // 08
};

class NiNode;
class NiParticleSystem;
class NiGeometry;
class NiPSysModifier;
class NiPSysMeshEmitter;

// src: Gamebryo (NiTPointerList node: next, previous, element)
template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;         // 00
    NiTListItem* m_pkPrev;         // 08
    T m_element;                   // 10
};

// src: Gamebryo (NiTPointerList<T>; only the head)
template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& arPos) const
    {
        T& element = arPos->m_element;
        arPos = arPos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;      // 00
};

// src: Gamebryo (NiTArray<T>; only the parts used here)
template <class T>
class NiTArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* vtable;                  // 00
    T* m_pBase;                    // 08
    unsigned short m_usMaxSize;    // 10
    unsigned short m_usSize;       // 12
};

// src: PC_PDB_2019 (NiAVObject; only the virtuals used here)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual NiParticleSystem* IsParticleSystem();
};

// src: PC_PDB_2019 (NiNode; only the children)
class NiNode : public NiAVObject
{
public:
    char pad008[0x120 - 0x008];
    NiTArray<NiAVObject*> m_kChildren;              // 120
};

// src: PC_PDB_2019 (NiParticleSystem; only the modifier list)
class NiParticleSystem : public NiAVObject
{
public:
    char pad008[0x170 - 0x008];
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 170
};

// src: Gamebryo (NiPSysModifier: an NiObject)
class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    virtual void VirtualSlot01();
    virtual const NiRTTI* GetRTTI() const;
};

// src: Gamebryo (NiPSysMeshEmitter; only the emitter geometry array)
class NiPSysMeshEmitter : public NiPSysModifier
{
public:
    static const NiRTTI ms_RTTI;

    unsigned int GetGeometryEmitterCount() const { return m_kGeomEmitterArray.GetSize(); }
    NiGeometry* GetGeometryEmitter(unsigned int uiWhichEmitter) const
    {
        if (uiWhichEmitter < m_kGeomEmitterArray.GetSize())
            return m_kGeomEmitterArray.GetAt(uiWhichEmitter);
        return 0;
    }

    char pad008[0xc8 - 0x008];
    NiTArray<NiGeometry*> m_kGeomEmitterArray;      // c8
};

// The RTTI record of NiPSysMeshEmitter.
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;

// src: Gamebryo (NiIsKindOf)
inline bool IsMeshEmitter(const NiPSysModifier* apModifier)
{
    for (const NiRTTI* pRTTI = apModifier->GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
    {
        if (pRTTI == &NiPSysMeshEmitter_ms_RTTI)
            return true;
    }
    return false;
}

namespace BSGraphics
{
    namespace Utility
    {
        // src: PC_PDB_2019 (BSGraphics::Utility::EmitTarget)
        struct EmitTarget
        {
            NiGeometry* pNiGeom;                    // 00
            NiPSysMeshEmitter* pEmitter;            // 08
        };

        void FindSpecialGeometry(NiAVObject* apObject, EmitTarget* apEmitTargets, unsigned int& auiNumEmitTargets);
    }
}

// src: PC_PDB_2019 0x141d2d3b0 (BSGraphics/BSGraphicsUtility.cpp)
// Collects every geometry that a mesh emitter in this subtree emits from.
void BSGraphics::Utility::FindSpecialGeometry(NiAVObject* apObject, EmitTarget* apEmitTargets, unsigned int& auiNumEmitTargets)
{
    if (apObject->IsParticleSystem())
    {
        NiParticleSystem* pSystem = static_cast<NiParticleSystem*>(apObject);
        NiTListItem<NiPSysModifier*>* pPos = pSystem->m_kModifierList.GetHeadPos();
        while (pPos)
        {
            NiPSysModifier* pModifier = pSystem->m_kModifierList.GetNext(pPos);
            if (pModifier && IsMeshEmitter(pModifier))
            {
                NiPSysMeshEmitter* pEmitter = static_cast<NiPSysMeshEmitter*>(pModifier);
                for (unsigned int i = 0; i < pEmitter->GetGeometryEmitterCount(); ++i)
                {
                    apEmitTargets[auiNumEmitTargets].pEmitter = pEmitter;
                    apEmitTargets[auiNumEmitTargets].pNiGeom = pEmitter->GetGeometryEmitter(i);
                    ++auiNumEmitTargets;
                }
            }
        }
    }

    if (apObject->IsNode())
    {
        NiNode* pNode = static_cast<NiNode*>(apObject);
        for (unsigned int i = 0; i < pNode->m_kChildren.GetSize(); ++i)
        {
            NiAVObject* pChild = pNode->m_kChildren.GetAt(i);
            if (pChild)
                FindSpecialGeometry(pChild, apEmitTargets, auiNumEmitTargets);
        }
    }
}
}   // namespace f4m_141d2d3b0

// @f4 0x141d2d4e0
// BSGraphics::Utility::ConvertSegments   bsgraphicsutility.cpp:1092
namespace f4m_141d2d4f0 {
struct Result_141d2d4f0;

class Source_141d2d4f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual Result_141d2d4f0* Slot59();
};

void BSGeometrySegmentData_CopyFrom(Result_141d2d4f0* result, void* dest);
void BSGeometrySegmentData_EnableAllSegments(Result_141d2d4f0* result);

class Owner_141d2d4f0
{
public:
    void BSGraphics_Utility_ConvertSegments(Source_141d2d4f0* source);

    char pad00[0x150];
    char field150[0x10];        // 0x150
};

void Owner_141d2d4f0::BSGraphics_Utility_ConvertSegments(Source_141d2d4f0* source)
{
    Result_141d2d4f0* result = source->Slot59();
    BSGeometrySegmentData_CopyFrom(result, field150);
    BSGeometrySegmentData_EnableAllSegments(result);
}
}   // namespace f4m_141d2d4f0

// @f4 0x141d2d540
// <lambda_4d91f0afcf11f68f31bc4787581a7bfc>::operator()   bsgraphicsutility.cpp:1464
namespace f4m_141d2d550 {
void NiObjectNET_AddExtraData(void* target, void* source);

int lambda_4d91f0af_op_call(void*** handle, void* source)
{
    if (source != 0)
        NiObjectNET_AddExtraData(**handle, source);
    return 1;
}
}   // namespace f4m_141d2d550

// @f4 0x141d2dd10
// <lambda_8494ca675be34d5f575c861f3f8f376b>::operator()   bsgraphicsutility.cpp:1571
namespace f4m_141d2dd20 {
void NiObjectNET_AddExtraData(void* target, void* source);

int lambda_8494ca67_op_call(void*** handle, void* source)
{
    if (source != 0)
        NiObjectNET_AddExtraData(**handle, source);
    return 1;
}
}   // namespace f4m_141d2dd20

// @f4 0x141d2dd40
// BSGraphics::Utility::PrepareSkinningData   bsgraphicsutility.cpp:2567
namespace f4m_141d2dd50 {
typedef __m128 XMVECTOR;
struct XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};

inline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
    XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(temp1, temp2, 0x88);
    result.r[1] = _mm_shuffle_ps(temp1, temp2, 0xdd);
    result.r[2] = _mm_shuffle_ps(temp3, temp4, 0x88);
    result.r[3] = _mm_shuffle_ps(temp3, temp4, 0xdd);
    return result;
}
inline XMVECTOR XMMatrixRow(XMVECTOR w, const XMMATRIX &m) {
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m.r[0]);
    y = _mm_mul_ps(y, m.r[1]);
    z = _mm_mul_ps(z, m.r[2]);
    w = _mm_mul_ps(w, m.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    return _mm_add_ps(x, y);
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &m1, const XMMATRIX &m2) {
    XMMATRIX result;
    result.r[0] = XMMatrixRow(m1.r[0], m2);
    result.r[1] = XMMatrixRow(m1.r[1], m2);
    result.r[2] = XMMatrixRow(m1.r[2], m2);
    result.r[3] = XMMatrixRow(m1.r[3], m2);
    return result;
}
inline XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX &m1, const XMMATRIX &m2) {
    return XMMatrixTranspose(XMMatrixMultiply(m1, m2));
}
extern const XMVECTOR DirectX_g_XMMask3, DirectX_g_XMSelect1110, DirectX_g_XMIdentityR3;
extern const XMVECTOR DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
inline XMMATRIX XMMatrixTranslationFromVector(XMVECTOR position) {
    XMMATRIX offset;
    offset.r[0] = DirectX_g_XMIdentityR0;
    offset.r[1] = DirectX_g_XMIdentityR1;
    offset.r[2] = DirectX_g_XMIdentityR2;
    offset.r[3] = _mm_or_ps(_mm_and_ps(DirectX_g_XMSelect1110, position),
                            _mm_andnot_ps(DirectX_g_XMSelect1110, DirectX_g_XMIdentityR3));
    return offset;
}


class MemoryManager;
class ScrapHeap;
class BSDynamicTriShape;
class BSTriShape;
class BSGeometry;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *self);
extern void *ScrapHeap_Allocate(ScrapHeap *self, size_t aSize, size_t aAlignment);
extern unsigned __int64 BSGeometry_GetVertexDesc(const BSGeometry *self);
extern const void *BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape *self);
extern void BSGraphics_Utility_CalculateBoneMatrices(const BSGeometry &arGeometry);

struct SkinInstance {
    char skinObject[0x38];
    unsigned boneCount;
    char skinningState[0xa0 - 0x3c];
    float *boneMatrices;
};
struct GeometryMethods {
    void *objectQueries[11];
    BSDynamicTriShape *(*AsDynamicTriShape)(BSGeometry *);
};
class BSGeometry {
public:
    GeometryMethods *methods;
    char localTransformAndWorldRotation[0xa0 - sizeof(void *)];
    XMVECTOR worldTranslateAndScale;
    char boundsAndProperties[0x90];
    SkinInstance *skin;
    void *rendererData;
    unsigned __int64 vertexDesc;
    unsigned char type;
};
class BSTriShape : public BSGeometry {
public:
    unsigned numTriangles;
    unsigned short numVertices;
};
namespace BSGraphics {
    struct TriShapeDataAccess {
        char streamInfo[0x28];
        unsigned char *vertexData;
    };
    struct Renderer;
    namespace Utility {
        struct SoftwareSkinningData {
            void *rendererData;
            TriShapeDataAccess *staticData;
            BSDynamicTriShape *dynamicShape;
            unsigned numVertices;
            void *staticVertices;
            unsigned dynamicPositions;
            const void *positions;
            unsigned numBones;
            const void *weights;
            unsigned weightOffset, vertexStride, positionStride;
            XMMATRIX *boneTransforms;
        };
    }
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::TriShapeDataAccess *BSGraphics_Renderer_GetTriShapeDataAccess(BSGraphics::Renderer *, void *, bool);
extern BSGraphics::TriShapeDataAccess *BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics::Renderer *, void *, bool);
extern const XMVECTOR DAT_142de1f50;

namespace BSGraphics { namespace Utility {
// src: PC_PDB_2019 0x141d2dd50
void PrepareSkinningData(BSTriShape *apTriShape, SoftwareSkinningData *apSkinningData) {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap *heap = MemoryManager_GetThreadScrapHeap(reinterpret_cast<MemoryManager *>(DAT_1438cc980));
    unsigned __int64 desc = BSGeometry_GetVertexDesc(apTriShape);
    SkinInstance *skin = apTriShape->skin;
    apSkinningData->rendererData = apTriShape->rendererData;
    apSkinningData->staticData = apTriShape->type != 4
        ? BSGraphics_Renderer_GetTriShapeDataAccess(&BSGraphics_gRenderer, apTriShape->rendererData, true)
        : BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(&BSGraphics_gRenderer, apTriShape->rendererData, true);
    apSkinningData->dynamicShape = apTriShape->methods->AsDynamicTriShape(apTriShape);
    apSkinningData->numVertices = apTriShape->numVertices;
    apSkinningData->staticVertices = apSkinningData->staticData->vertexData;
    apSkinningData->dynamicPositions = ((desc >> 44) & 1) == 0;
    apSkinningData->positions = !apSkinningData->dynamicPositions
        ? apSkinningData->staticData->vertexData : BSDynamicTriShape_LockDynamicDataForRead(apSkinningData->dynamicShape);
    apSkinningData->numBones = skin->boneCount;
    apSkinningData->weights = apSkinningData->staticData->vertexData + ((desc >> 26) & 60);
    apSkinningData->weightOffset = (unsigned)(desc >> 26) & 60;
    apSkinningData->positionStride = apSkinningData->vertexStride = (unsigned)(desc << 2) & 60;
    if (apSkinningData->dynamicShape)
        apSkinningData->positionStride = static_cast<unsigned>((apTriShape->vertexDesc & 0xf0) >> 2);
    apSkinningData->boneTransforms = static_cast<XMMATRIX *>(ScrapHeap_Allocate(heap,
        sizeof(XMMATRIX) * apSkinningData->numBones, 16));
    BSGraphics_Utility_CalculateBoneMatrices(*apTriShape);
    const float *matrices = skin->boneMatrices;
    for (unsigned i = 0; i < apSkinningData->numBones; ++i) {
        XMMATRIX kbonetransf;
        memcpy_s(&kbonetransf, sizeof(kbonetransf), matrices + i * 12, sizeof(float) * 12);
        kbonetransf.r[3] = DAT_142de1f50;
        kbonetransf = XMMatrixTranspose(kbonetransf);
        XMVECTOR position = _mm_and_ps(apTriShape->worldTranslateAndScale, DirectX_g_XMMask3);
        XMMATRIX offset = XMMatrixTranslationFromVector(_mm_sub_ps(_mm_setzero_ps(), position));
        apSkinningData->boneTransforms[i] =
            XMMatrixMultiplyTranspose(kbonetransf, offset);
    }
}
}}
}   // namespace f4m_141d2dd50

// @f4 0x141d2e110
// BSGraphics::Utility::SkinVertex   bsgraphicsutility.cpp:2613
namespace f4m_141d2e120 {
namespace BSGraphics {
    namespace Utility {
        void SkinVertex(__m128& avOut, const __m128& avIn, unsigned char* apVertBoneData, DirectX::XMMATRIX* apBoneTransforms, bool abInverse);
    }
}

// src: PC_PDB_2019 0x141d2e120
void BSGraphics::Utility::SkinVertex(__m128& avOut, const __m128& avIn, unsigned char* apVertBoneData, DirectX::XMMATRIX* apBoneTransforms, bool abInverse)
{
    using namespace DirectX;
    using namespace DirectX::PackedVector;

    const unsigned char* pIndices = apVertBoneData + 8;
    const XMHALF4* pHalfWeights = reinterpret_cast<const XMHALF4*>(apVertBoneData);
    XMVECTORF32 vWeights = {
        XMConvertHalfToFloat(pHalfWeights->x),
        XMConvertHalfToFloat(pHalfWeights->y),
        XMConvertHalfToFloat(pHalfWeights->z),
        XMConvertHalfToFloat(pHalfWeights->w)
    };
    XMVECTOR weights = vWeights.v;

    XMMATRIX xmskinxform;
    xmskinxform.r[0] = XMVectorZero();
    xmskinxform.r[1] = XMVectorZero();
    xmskinxform.r[2] = XMVectorZero();
    xmskinxform.r[3] = XMVectorSetW(XMVectorZero(), 1.0f);

    float totalWeight = 0.0f;
    for (unsigned int i = 0; i < 4; ++i) {
        unsigned int boneIdx = pIndices[i];
        float w;
        if (i != 3) {
            w = weights.m128_f32[i];
            totalWeight += w;
        } else {
            w = 1.0f - totalWeight;
        }
        if (w > 0.0f) {
            xmskinxform.r[0] = XMVectorAdd(xmskinxform.r[0], XMVectorScale(apBoneTransforms[boneIdx].r[0], w));
            xmskinxform.r[1] = XMVectorAdd(xmskinxform.r[1], XMVectorScale(apBoneTransforms[boneIdx].r[1], w));
            xmskinxform.r[2] = XMVectorAdd(xmskinxform.r[2], XMVectorScale(apBoneTransforms[boneIdx].r[2], w));
        }
    }

    if (abInverse) {
        XMVECTOR determ;
        XMMATRIX xmskininv = XMMatrixInverse(&determ, xmskinxform);
        xmskinxform = xmskininv;
    }

    XMVECTOR x = XMVector4Dot(avIn, xmskinxform.r[0]);
    XMVECTOR y = XMVector4Dot(avIn, xmskinxform.r[1]);
    XMVECTOR z = XMVector4Dot(avIn, xmskinxform.r[2]);
    XMVECTOR yz = XMVectorPermute<0, 1, 6, 3>(y, z);
    avOut = XMVectorPermute<0, 5, 6, 3>(x, yz);
}
}   // namespace f4m_141d2e120

// @f4 0x141d2e350
// BSGraphics::Utility::ReleaseSkinningData   bsgraphicsutility.cpp:2676
namespace f4m_141d2e360 {
extern "C" {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t BSGraphics_gRenderer;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
void ScrapHeap_Deallocate(void* heap, void* data);
void BSDynamicTriShape_UnlockDynamicData(void* ptr);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* dest, void* src);
}

struct Object_141d2e360
{
    void* unk00;         
    void* unk08;         
    void* unk10;         
    void* unk18;         
    void* unk20;         
    uint32_t unk28;      
    uint32_t unk2c;      
    void* unk30;         
    void* unk38;         
    void* unk40;         
    void* unk48;         
    void* unk50;         
    void* unk58;         
};

void BSGraphics_Utility_ReleaseSkinningData(Object_141d2e360* object)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, object->unk58);

    if (object->unk28 != 0)
        BSDynamicTriShape_UnlockDynamicData(object->unk10);

    if (object->unk08 != 0)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, object->unk08);
}
}   // namespace f4m_141d2e360

// @f4 0x141d2e3e0
// <lambda_fc0c40fcc841f02e0949ff3c9fa39fc0>::operator()   bsgraphicsutility.cpp:3210
namespace f4m_141d2e3f0 {
class TESObjectREFR {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void* GetLinkedRef();

    uint8_t unk08[0x100];
    uint8_t refFlags;
};

class RefSource {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual TESObjectREFR* GetReference();
};

struct RefCollector;
TESObjectREFR** BSTObjectArena_Reserve(RefCollector* collector);

struct RefVisitor {
    uint32_t lambda_fc0c40fc_op_call(RefSource* source);

    RefCollector* collector;
};

// Adds unlinked, enabled references to the collector.
uint32_t RefVisitor::lambda_fc0c40fc_op_call(RefSource* source) {
    TESObjectREFR* ref = source->GetReference();
    if (ref && !ref->GetLinkedRef() && !(ref->refFlags & 1)) {
        TESObjectREFR** slot = BSTObjectArena_Reserve(collector);
        if (slot) {
            *slot = ref;
        }
    }
    return 0;
}
}   // namespace f4m_141d2e3f0

// @f4 0x141d2e450
// <lambda_9468df09403fc18a7dc2c5ff447db70b>::operator()   bsgraphicsutility.cpp:3271
namespace f4m_141d2e460 {
struct Item;
struct Sub;

struct Source {
    virtual void a0();  virtual void a1();  virtual void a2();  virtual void a3();
    virtual void a4();  virtual void a5();  virtual void a6();  virtual void a7();
    virtual void a8();  virtual void a9();
    virtual Item* GetItem();
};

struct Sub {
    virtual void s0();  virtual void s1();  virtual void s2();  virtual void s3();
    virtual void s4();  virtual void s5();  virtual void s6();  virtual void s7();
    virtual void s8();  virtual void s9();  virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53();
    virtual int GetKind();
};

struct Item {
    virtual void i0();  virtual void i1();  virtual void i2();  virtual void i3();
    virtual void i4();  virtual void i5();  virtual void i6();  virtual void i7();
    virtual void i8();  virtual void i9();  virtual void i10(); virtual void i11();
    virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15();
    virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23();
    virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27();
    virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31();
    virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35();
    virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39();
    virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43();
    virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47();
    virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51();
    virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55();
    virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59();
    virtual void i60(); virtual void i61();
    virtual Item* GetAttach();
    uint8_t pad8[0x100];
    uint8_t flags;
    uint8_t pad109[0x2f];
    Sub* sub;
};

extern unsigned char DAT_142c49db8[];

struct Frame {
    uintptr_t vt;
    void* alloc;

    __forceinline Frame(void* aAllocator) : vt((uintptr_t)DAT_142c49db8), alloc(aAllocator) {}
    __forceinline ~Frame() { alloc = 0; }
};

int BSTArrayBase_AddUninitialized(void*, void*, int, int);

static __forceinline uint32_t AddUninitialized(void* arr)
{
    Frame frame(arr);
    return (uint32_t)BSTArrayBase_AddUninitialized((uint8_t*)arr + 0x18, &frame, *(int*)((uint8_t*)arr + 0x10), 8);
}

void* lambda_9468df09_op_call(void* aArray, Source* aSource)
{
    Item* item = aSource->GetItem();
    if (item == 0 || item->GetAttach() != 0 || (item->flags & 1) != 0)
        return 0;
    Sub* sub = item->sub;
    if (sub == 0 || sub->GetKind() != 8)
        return 0;
    void* arr = *(void**)aArray;
    uint32_t index = AddUninitialized(arr);
    if (index == 0xFFFFFFFF)
        return 0;
    Item** slot = (Item**)((uint8_t*)*(void**)((uint8_t*)arr + 8) + (uint64_t)index * 8);
    if (slot == 0)
        return 0;
    *slot = item;
    return 0;
}
}   // namespace f4m_141d2e460

// @f4 0x141d2e520
// <lambda_4716c5ec0df63c0c0027c3cea10cc820>::operator()   bsgraphicsutility.cpp:3304
namespace f4m_141d2e530 {
class DispatchInterface141d2e530_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t lambda_4716c5ec_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141d2e530_f*>(arg2)->Invoke();
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value3) = (*reinterpret_cast<const uint32_t*>(value3) + 1);
    return 0;
}
}   // namespace f4m_141d2e530

// @f4 0x141d2e550
// <lambda_18debf14cd5909d80e3cf8833ca32ad6>::operator()   bsgraphicsutility.cpp:3341
namespace f4m_141d2e560 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void unknown140() = 0;
    virtual void unknown148() = 0;
    virtual void unknown150() = 0;
    virtual void unknown158() = 0;
    virtual void unknown160() = 0;
    virtual void unknown168(int value) = 0;
};

struct Context
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual Object* unknown050() = 0;
};

int lambda_18debf14_op_call(uint64_t handle, Context& context)
{
    Object* object = context.unknown050();
    if (object != NULL)
    {
        object->unknown168(0);
    }
    return 0;
}
}   // namespace f4m_141d2e560

// @f4 0x141d2e580
// <lambda_18debf14cd5909d80e3cf8833ca32ad6>::<helper_func_cdecl>   bsgraphicsutility.cpp:3348
namespace f4m_141d2e590 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual Object* unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(int value);
};

int lambda_18debf14(Object* object)
{
    Object* child = object->unknown050();
    if (child != 0)
        child->unknown168(0);
    return 0;
}
}   // namespace f4m_141d2e590

// @f4 0x141d2e5d0
// <lambda_89f7b3f97738d31181a67c0d01f11466>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141d2e5e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_89f7b3f9_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141d2e5e0

// @f4 0x141d2e660
// <lambda_ce115d5ee5c6ca5085dac9a18bf94b89>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141d2e670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ce115d5e_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141d2e670

// @f4 0x141d2e6b0
// <lambda_ce115d5ee5c6ca5085dac9a18bf94b89>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141d2e6c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ce115d5e(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141d2e6c0

// @f4 0x141d2e710
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::Add<NiAVObject *>   bstarray.inl:629
namespace f4m_141d2e720 {
class NiAVObject;

extern const void* const DAT_142c496c8[];   // BSTArrayBase::IAllocatorFunctor vtable
extern const void* const DAT_142c4a948[];   // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable

// The heap allocator's functor as the array code builds it: the destructor puts the base vtable back.
struct HeapAllocatorFunctor {
    HeapAllocatorFunctor(BSTArrayHeapAllocator* apAllocator) : pVTable(DAT_142c4a948), allocator(apAllocator) {}
    ~HeapAllocatorFunctor() { pVTable = DAT_142c496c8; }

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSTArrayHeapAllocator* allocator;
};

// A dynamic array.  src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U aItem)
    {
        uint32_t index = AddUninitialized(HeapAllocatorFunctor(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&static_cast<T*>(this->data)[index]) T(aItem);
        return index;
    }
};

// src: PC_PDB_2019 0x141d2e720
template uint32_t BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::Add<NiAVObject*>(NiAVObject*);
}   // namespace f4m_141d2e720

// @f4 0x141d2e7e0
// BSTArray<NiTransform const *,BSTArrayHeapAllocator>::ForEach<<lambda_35d0006957c573e185304d91548c4257> >   bstarray.h:712
namespace f4m_141d2e7f0 {
extern const __m128 DAT_142c68f70;
extern const __m128 DAT_142e36cb0;
extern const __m128 x0y0z0w1C;

template <unsigned x, unsigned y, unsigned z, unsigned w>
inline __m128 permuteLanes(__m128 a, __m128 b, __m128 selectB) {
  const int lanes = _MM_SHUFFLE(w & 3, z & 3, y & 3, x & 3);
  __m128 left = _mm_shuffle_ps(a, a, lanes);
  __m128 right = _mm_shuffle_ps(b, b, lanes);
  return _mm_or_ps(_mm_and_ps(right, selectB), _mm_andnot_ps(selectB, left));
}

struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    MatrixRows result;
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }

  MatrixRows compose(const MatrixRows &rhs) const {
    MatrixRows result;
    result.row[0] = rhs.transform(row[0]);
    result.row[1] = rhs.transform(row[1]);
    result.row[2] = rhs.transform(row[2]);
    result.row[3] = rhs.transform(row[3]);
    return result;
  }
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), row[3]);
    return _mm_add_ps(_mm_add_ps(x, z), _mm_add_ps(y, w));
  }
};

struct BoneTransform {
  MatrixRows matrix;
  MatrixRows asMatrix() const {
    MatrixRows m = matrix;
    return m;
  }
};

struct BoneRecord {
  __m128 bound;
  BoneTransform transform;
};
struct SkinData {
  const struct SkinDispatch *dispatch;
  unsigned int references;
  unsigned int count;
  BoneRecord *bones;
};
struct BoneScale {
  float x, y, z, alignment;
};
struct SkinWriteContext {
  const BoneScale **scales;
  unsigned int *boneIndex;
  SkinData *skin;
  float **output;
  unsigned int *outputOffset;
};

inline void WriteSkinBone(SkinWriteContext *context,
                          const BoneTransform *const &bone) {
  if (bone) {
    __m128 scale = _mm_setzero_ps();
    if (*context->scales) {
      const BoneScale &s = (*context->scales)[*context->boneIndex];
      float values[4] = {s.x, s.y, s.z, 0.0f};
      scale = _mm_loadu_ps(values);
    }
    __m128 uniform = _mm_set1_ps(bone->matrix.row[3].m128_f32[3]);
    __m128 active =
        _mm_cmplt_ps(DAT_142c68f70, _mm_shuffle_ps(scale, scale, 0));
    __m128 factor = _mm_or_ps(_mm_and_ps(active, _mm_mul_ps(uniform, scale)),
                              _mm_andnot_ps(active, uniform));
    factor = permuteLanes<0, 1, 2, 7>(factor, x0y0z0w1C, DAT_142e36cb0);
    MatrixRows local = bone->asMatrix().transpose();
    MatrixRows bind = context->skin->bones[*context->boneIndex]
                          .transform.asMatrix()
                          .transpose();
    local.row[0] = _mm_mul_ps(local.row[0], factor);
    local.row[1] = _mm_mul_ps(local.row[1], factor);
    local.row[2] = _mm_mul_ps(local.row[2], factor);
    MatrixRows result = local.compose(bind);
    _mm_store_ps(*context->output + *context->outputOffset, result.row[0]);
    _mm_store_ps(*context->output + (*context->outputOffset + 4),
                 result.row[1]);
    _mm_store_ps(*context->output + (*context->outputOffset + 8),
                 result.row[2]);
  }
  ++*context->boneIndex;
  *context->outputOffset += 12;
}

struct BoneIterator {
  const BoneTransform *const *current;
  BoneIterator() {}
  const BoneTransform *const &operator*() const { return *current; }
  bool operator!=(const BoneIterator &other) const {
    return current != other.current;
  }
  BoneIterator &operator++() {
    ++current;
    return *this;
  }
};
struct BoneArray {
  BoneIterator BSTArray_begin() const;
  BoneIterator BSTArray_end() const;
};

unsigned BSTArray_ForEach(const BoneArray *bones, SkinWriteContext &state) {
  const BoneArray *array = bones;
  BoneIterator first = array->BSTArray_begin();
  BoneIterator last = array->BSTArray_end();
  BoneIterator cur = first;
  BoneIterator stop = last;
  for (; cur != stop; ++cur) {
    const BoneTransform *const &bone = *cur;
    WriteSkinBone(&state, bone);
  }
  return 1;
}
}   // namespace f4m_141d2e7f0

// @f4 0x141d2ead0
// NiObjectNET::ForEachExtraData<<lambda_4d91f0afcf11f68f31bc4787581a7bfc> >   niobjectnet.inl:51
namespace f4m_141d2eae0 {
// NiObjectNET_ForEachExtraData: hands each extra data of an object to a visitor that adds it to a target object
// (NiObjectNET_AddExtraData, NiObjectNET::Internal_AddExtraData per F4SE 0.6.23 NiObjects.h) and answers 1 (go on). The count
// and each entry are read under the extra-data container's read lock (an object without a container has none).
// Class names from RTTI; the container (CommonLibF4 NiObjectNET.h names it NiExtraDataContainer; its entries laid out
// as include/BSTArray.h, the lock at +0x18) and the visitor are private stand-ins; the lock scope after CommonLibF4
// BSLock.h (BSAutoReadLock).

struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class NiExtraData;   // src: RTTI

struct NiExtraDataContainer
{
    // The number of entries, read under the lock.
    uint32_t Count()
    {
        BSAutoReadLock lock(&unknown018);
        return base.size;
    }

    // The entry at an index, read under the lock.
    NiExtraData* At(uint16_t index)
    {
        BSAutoReadLock lock(&unknown018);
        return static_cast<NiExtraData**>(allocator.data)[index];
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unknown014[0x4];
    BSReadWriteLock unknown018;
};

class NiObjectNET;

class ExtraDataAdder
{
public:
    uint32_t operator()(NiExtraData* data) const;

    NiObjectNET*& target;
};

// src: RTTI (class name); the container pointer at +0x20 after CommonLibF4 NiObjectNET.h
class NiObjectNET
{
public:
    void NiObjectNET_AddExtraData(NiExtraData* data);   // NiObjectNET::Internal_AddExtraData (src: F4SE 0.6.23 NiObjects.h)

    uint32_t NiObjectNET_ForEachExtraData(const ExtraDataAdder& visitor) const;

    uint16_t GetExtraDataCount() const
    {
        NiExtraDataContainer* container = extra;
        if (!container)
            return 0;
        return static_cast<uint16_t>(container->Count());
    }

    NiExtraData* GetExtraDataAt(uint16_t index) const
    {
        NiExtraDataContainer* container = extra;
        if (!container)
            return 0;
        return container->At(index);
    }

    uint8_t unknown000[0x20];
    NiExtraDataContainer* extra;   // 20
};

inline uint32_t ExtraDataAdder::operator()(NiExtraData* data) const
{
    target->NiObjectNET_AddExtraData(data);
    return 1;
}

uint32_t NiObjectNET::NiObjectNET_ForEachExtraData(const ExtraDataAdder& visitor) const
{
    for (uint16_t i = 0; i < GetExtraDataCount(); ++i)
    {
        NiExtraData* data = GetExtraDataAt(i);
        if (data)
            visitor(data);
    }
    return 1;
}
}   // namespace f4m_141d2eae0

// @f4 0x141d2eb80
// NiObjectNET::ForEachExtraData<<lambda_8494ca675be34d5f575c861f3f8f376b> >   niobjectnet.inl:51
namespace f4m_141d2eb90 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the read side of a lock until Leave.
struct ReadLockScope141d2eb90 {
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Item141d2eb90;
struct Sink141d2eb90;

struct ItemList141d2eb90 {
    Item141d2eb90** items;
    uint8_t unk08[0x8];
    uint32_t count;
    uint8_t unk14[0x4];
    BSSpinLock lock;

    uint32_t GetCount()
    {
        ReadLockScope141d2eb90 scope;
        scope.Enter(lock);
        uint32_t result = count;
        scope.Leave();
        return result;
    }

    Item141d2eb90* GetAt(uint16_t index)
    {
        ReadLockScope141d2eb90 scope;
        scope.Enter(lock);
        Item141d2eb90* item = items[index];
        scope.Leave();
        return item;
    }
};

struct Owner141d2eb90 {
    uint8_t unk00[0x20];
    ItemList141d2eb90* list;

    uint32_t GetItemCount() { return list ? list->GetCount() : 0; }
    Item141d2eb90* GetItem(uint16_t index) { return list ? list->GetAt(index) : nullptr; }
};

void NiObjectNET_AddExtraData(Sink141d2eb90* sink, Item141d2eb90* item);

// Hands every item in the owner's list to the sink.
uint32_t NiObjectNET_ForEachExtraData_2(Owner141d2eb90* owner, Sink141d2eb90*** sink)
{
    for (uint16_t i = 0; i < static_cast<uint16_t>(owner->GetItemCount()); ++i) {
        Item141d2eb90* item = owner->GetItem(i);
        if (item)
            NiObjectNET_AddExtraData(**sink, item);
    }
    return 1;
}
}   // namespace f4m_141d2eb90

// @f4 0x141d2ec30
// BSVisit::TraverseScenegraphGeometries<<lambda_18debf14cd5909d80e3cf8833ca32ad6> >   bsnodevisitation.h:130
namespace f4m_141d2ec40 {
struct Sub_141d2ec40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void Apply(uint32_t arg);
};

struct NiNode_141d2ec40;
struct BSGeom_141d2ec40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual Sub_141d2ec40* GetSub();
};
struct NiAVObject_141d2ec40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_141d2ec40* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_141d2ec40* IsGeometry();
};
struct NiNode_141d2ec40 : public NiAVObject_141d2ec40 {
    uint8_t pad08[0x120];
    NiAVObject_141d2ec40** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_141d2ec40 {

    uint32_t operator()(BSGeom_141d2ec40* g) const {
        Sub_141d2ec40* s = g->GetSub();
        if (s) {
            s->Apply(0);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x141d2ec40
uint32_t Traverse_141d2ec40(NiAVObject_141d2ec40* obj, Functor_141d2ec40& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_141d2ec40* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_141d2ec40* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_141d2ec40* child = node->children[i];
                    res = Traverse_141d2ec40(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_141d2ec40

// @f4 0x141d2edc0
// BSVisit::TraverseScenegraphGeometries<<lambda_9468df09403fc18a7dc2c5ff447db70b> >   bsnodevisitation.h:130
namespace f4m_141d2edd0 {
struct Node_141d2edd0;
struct Leaf_141d2edd0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_141d2edd0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_141d2edd0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_141d2edd0* AsLeaf();
};

struct Node_141d2edd0 {
    uint8_t unk00[0x128];
    Object_141d2edd0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_9468df09_op_call(void* visitor, Leaf_141d2edd0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_141d2edd0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_141d2edd0* leaf = object->AsLeaf()) {
            result = lambda_9468df09_op_call(visitor, leaf);
        } else if (Node_141d2edd0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141d2edd0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_141d2edd0

// @f4 0x141d2ee80
// BSVisit::TraverseScenegraphGeometries<<lambda_fc0c40fcc841f02e0949ff3c9fa39fc0> >   bsnodevisitation.h:130
namespace f4m_141d2ee90 {
extern "C" void** BSTObjectArena_Reserve(void* arr);

struct Sub_141d2ee90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void* Check();
    uint8_t pad08[0x100];
    uint8_t flags;
};

struct NiNode_141d2ee90;
struct BSGeom_141d2ee90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual Sub_141d2ee90* GetSub();
};
struct NiAVObject_141d2ee90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_141d2ee90* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_141d2ee90* IsGeometry();
};
struct NiNode_141d2ee90 : public NiAVObject_141d2ee90 {
    uint8_t pad08[0x120];
    NiAVObject_141d2ee90** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_141d2ee90 {
    void* arr;
    uint32_t operator()(BSGeom_141d2ee90* g) const {
        Sub_141d2ee90* s = g->GetSub();
        if (s && !s->Check() && (s->flags & 1) == 0) {
            void** slot = BSTObjectArena_Reserve(arr);
            if (slot) {
                *slot = s;
            }
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x141d2ee90
uint32_t Traverse_141d2ee90(NiAVObject_141d2ee90* obj, Functor_141d2ee90& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_141d2ee90* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_141d2ee90* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_141d2ee90* child = node->children[i];
                    res = Traverse_141d2ee90(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_141d2ee90

// @f4 0x141d2eff0
// BSScrapArray<BSTriShape *>::BSScrapArray<BSTriShape *>   bsscraparray.inl:23
namespace f4m_141d2f000 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141d2f000

// @f4 0x141d2f020
// BSStaticStringT<10>::BSStaticStringT<10>   bsstring.h:957
namespace f4m_141d2f030 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

void BSStringT_Set_2(Object*, unsigned __int64, unsigned int);

Object* BSStaticStringT_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSStringT_Set_2(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_141d2f030

// @f4 0x141d2f050
// BSStaticStringT<128>::BSStaticStringT<128>   bsstring.h:957
namespace f4m_141d2f060 {
uint64_t BSStringT_Set(uint64_t, uint64_t, uint32_t);

uint64_t BSStaticStringT_ctor_2(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x88) = 0;
    BSStringT_Set(arg1, arg2, 0);
    return arg1;
}
}   // namespace f4m_141d2f060

// @f4 0x141d2f080
// BSStringT<char,10,FixedLengthMemoryManagementPol>::BSStringT<char,10,FixedLengthMemoryManagementPol>   bsstring.h:649
namespace f4m_141d2f090 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

void BSStringT_Set_2(Object*, unsigned __int64, unsigned int);

Object* BSStringT_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSStringT_Set_2(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_141d2f090

// @f4 0x141d2f0b0
// BSStringT<char,128,FixedLengthMemoryManagementPol>::BSStringT<char,128,FixedLengthMemoryManagementPol>   bsstring.h:649
namespace f4m_141d2f0c0 {
struct Object;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
	unsigned int u88;
};

void BSStringT_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_ctor_2(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u80 = 0;
	apThis->u88 = 0;
	BSStringT_Set(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_141d2f0c0

// @f4 0x141d2f0e0
// BSTArray<BSTriShape *,BSScrapArrayAllocator>::BSTArray<BSTriShape *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141d2f0f0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141d2f0f0

// @f4 0x141d2f110
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141d2f120 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141d2f120

// @f4 0x141d2f1d0
// NiBinaryExtraData::NiBinaryExtraData   nibinaryextradata.inl:25
namespace f4m_141d2f1e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
};

extern void* DAT_142e19808[];
void NiExtraData_ctor();

Object* NiBinaryExtraData_ctor(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	NiExtraData_ctor();
	apThis->u20 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142e19808;
	apThis->u18 = auiArg2;
	return apThis;
}
}   // namespace f4m_141d2f1e0

// @f4 0x141d2f290
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_141d2f2a0 {
class BSTriShape;
class ScrapHeap;

struct BSTObjectArenaScrapAllocBase {
    ~BSTObjectArenaScrapAllocBase();
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void Deallocate(void* storage) const;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    unsigned int count;

    void FreeFrontPage(Page* page, Page* next)
    {
        if (page == tail) {
            write = 0;
            read = 0;
            tailLink = &head;
            tail = 0;
        } else {
            read = next->items;
        }
        this->Deallocate(page);
        head = next;
    }

public:
    ~BSTObjectArena();
};

// src: PC_PDB_2019 0x141d2f2a0
template <>
BSTObjectArena<BSTriShape*, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    while (count) {
        ++read;
        Page* page = head;
        Page** endLink = &page->next;
        if (read >= reinterpret_cast<BSTriShape**>(endLink))
            FreeFrontPage(page, *endLink);
        --count;
    }
    while (head) {
        Page* next = head->next;
        FreeFrontPage(head, next);
    }
    tailLink = &head;
    tail = 0;
    write = 0;
    read = 0;
    while (freePages) {
        Page* next = freePages->next;
        this->Deallocate(freePages);
        freePages = next;
    }
}
}   // namespace f4m_141d2f2a0

// @f4 0x141d2f3b0
// NiPointer<BSEyeCenterExtraData>::~NiPointer<BSEyeCenterExtraData>   nismartpointer.h:119
namespace f4m_141d2f3c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141d2f3c0

// @f4 0x141d2f3d0
// NiParticlesData::SortData::~SortData
namespace f4m_141d2f3e0 {
void BSTArrayBase_dtor(BSTArrayBase* base);

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class NiParticlesData
{
public:
    struct SortData
    {
        ~SortData();

        float SortDir[4];
        BSScrapArray<unsigned short> usRenderOrderA;
        BSScrapArray<float> fDepthA;
    };
};

// src: PC_PDB_2019 0x141d2f3e0
NiParticlesData::SortData::~SortData()
{
}
}   // namespace f4m_141d2f3e0

// @f4 0x141d2f550
// BSStaticStringT<128>::operator+=   bsstring.h:978
namespace f4m_141d2f560 {
void BSStringT_op_add(void* apThis);

void* BSStaticStringT_op_add(void* apThis)
{
	BSStringT_op_add(apThis);
	return apThis;
}
}   // namespace f4m_141d2f560

// @f4 0x141d2f570
// BSStringT<char,128,FixedLengthMemoryManagementPol>::operator+=   bsstring.h:869
namespace f4m_141d2f580 {
extern "C" {
bool __fastcall BSStringT_Set(void* self, const char* str, size_t minSize);
}

struct BSStringT_141d2f580 {
    uint8_t kBuf[0x80];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_141d2f580& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141d2f580
BSStringT_141d2f580& BSStringT_141d2f580::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_Set(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_141d2f580

// @f4 0x141d2f710
// BSTArray<BSTriShape *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141d2f720 {
// src: PDB 1.10.155

class BSTriShape;

extern "C" void* DAT_142c49db8[];
extern "C" void* DAT_142c496c8[];

struct LocalFunctor_141d2f720 {
    void* vftable;
    BSScrapArrayAllocator* allocator;
    __forceinline LocalFunctor_141d2f720(BSScrapArrayAllocator* a) : vftable(DAT_142c49db8), allocator(a) {}
    __forceinline ~LocalFunctor_141d2f720() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_141d2f720(const T& item);
};

template <>
uint32_t BSTArray<BSTriShape*, BSScrapArrayAllocator>::Add_141d2f720(BSTriShape* const& item) {
    uint32_t idx;
    {
        LocalFunctor_141d2f720 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSTriShape*));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<BSTriShape**>(data) + idx) BSTriShape*(item);
    }
    return idx;
}
}   // namespace f4m_141d2f720

// @f4 0x141d2f780
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141d2f790 {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_Reserve(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_Add(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = BSTObjectArena_Reserve(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace f4m_141d2f790

// @f4 0x141d2f7b0
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d2f7c0 {
// src: PC_PDB_2019 0x141d2f7c0 (BSGraphics/BSGraphicsUtility.cpp)
// BSTArray<NiAVObject const*, BSTArrayHeapAllocator>::AddUninitialized()


class NiAVObject;

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int BSTArray_AddUninitialized()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::BSTArray_AddUninitialized();
}   // namespace f4m_141d2f7c0

// @f4 0x141d2f800
// BSGraphics::Utility::BSExtendableSkinInstance::AppendBones   bsgraphicsutility.cpp:2853
namespace f4m_141d2f810 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x141d2f810 (function name, parameter names and the local spolddata)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, layouts and template arguments of the
// stand-in types; untouched ranges are gaps named by their offset)

class NiPoint3A;
class BSFixedString;
class NiAVObject;
class NiBound;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiTransform;
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// src: PDB 1.10.155 (base over the shared NiRefObject, the destructor, virtual slots 2 to 39 with their parameters
// (the IsNode pair in descending slot order))
// src: PDB 1.10.155 (members, m_kCenter, the radius union; the size, 0x10)
class NiBound
{
public:
    NiBound();

    NiPoint3 m_kCenter;   // 00
    union
    {
        float m_fRadius;      // 0c
        int m_iRadiusAsInt;   // 0c
    };
};

// src: PDB 1.10.155 (members; the size, 0x40)
class NiTransform
{
public:
    NiTransform(const NiTransform& aRhs);
    NiTransform();
    const NiTransform& operator=(const NiTransform& aRhs);

    uint8_t unknown000[0x30];
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 46 with their parameters, m_pkParent, m_kWorld; the
// size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);

    NiNode* m_pkParent;                              // 28
    uint8_t unknown030[0x40];
    NiTransform m_kWorld;                            // 70
    uint8_t unknown0b0[0x70];
};



// src: PDB 1.10.155 (member, QBuffer with the body of the game's own copy; the size, 0x10)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }

    void* pBuffer;
    unsigned int iAllocSize;
    uint8_t unknown00c[4];
};

// src: PDB 1.10.155 (the nested allocator and its base); the nested class is defined out of class, as the lint
// otherwise compares its bare name with another shared header's
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

// src: PDB 1.10.155 (the nested allocator and its base)
template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
};

// src: PDB 1.10.155 (class template, QSize, operator[] with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

namespace BSSkin
{
    class BoneData;

    // src: PDB 1.10.155 (members; the size, 0x50)
    struct BoundTransform
    {
        NiBound Bound;         // 00
        NiTransform Transform; // 10
    };

    // src: PC_PDB_2019 0x141bb4920 (the constructor and its parameter), 0x141d30590 (Set and its parameters);
    // src: PDB 1.10.155 (base, the destructor, operator[] and its parameter, member; the size, 0x28)
    class BoneData : public NiObject
    {
    public:
        BoneData(unsigned int auiSize);
        virtual ~BoneData();

        const BoundTransform& operator[](unsigned int auiIndex) const { return DataA[auiIndex]; }

        void Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans);

        BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;   // 10
    };
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the assignment from a
// smart pointer, the conversion, the dereference, Acquire and Release with their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject);
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

namespace BSSkin
{

    // src: PC_PDB_2019 0x141bb3860 (SetNumBones and its parameter); src: PDB 1.10.155 (base, the destructor,
    // members; the size, 0xc0)
    class Instance : public NiObject
    {
    public:
        virtual ~Instance();

    protected:
        void SetNumBones(unsigned int auiBones);

    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;        // 10
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;   // 28
        NiPointer<BoneData> spBoneData;                                  // 40
        const NiAVObject* pRootParent;                                   // 48
        NiPoint3A* pScaleA;                                              // 50
        ::BSSpinLock ProcessingBonesLock;                                 // 58
        NiTransform kPivotOriginOffset;                                  // 60
        void* pvBoneMatrices;                                            // a0
        void* pvPrevBoneMatrices;                                        // a8
        unsigned int uiNumMatrices;                                      // b0
        unsigned int uiNumRegisters;                                     // b4
        unsigned int uiAllocatedSize;                                    // b8
        unsigned int uiFrameID;                                          // bc
    };
}

namespace BSGraphics
{
    namespace Utility
    {
        // src: PDB 1.10.155 (base; the size, 0xc0)
        class BSExtendableSkinInstance : public BSSkin::Instance
        {
        public:
            void AppendBones(const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& aNewBones,
                             const BSSkin::BoneData& aNewBoneData);
        };
    }
}

// src: PC_PDB_2019 0x141d2f810
void BSGraphics::Utility::BSExtendableSkinInstance::AppendBones(
    const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& aNewBones, const BSSkin::BoneData& aNewBoneData)
{
    unsigned int uiOldBoneCount = BoneA.QSize();
    unsigned int uiTotalBoneCount = uiOldBoneCount + aNewBones.QSize();
    if (spBoneData)
    {
        NiPointer<BSSkin::BoneData> spolddata = spBoneData;
        spBoneData = new BSSkin::BoneData(uiTotalBoneCount);
        for (unsigned int uiBoneIndex = 0; uiBoneIndex < uiOldBoneCount; ++uiBoneIndex)
            spBoneData->Set(uiBoneIndex, (*spolddata)[uiBoneIndex].Bound, (*spolddata)[uiBoneIndex].Transform);
    }
    SetNumBones(uiTotalBoneCount);
    for (unsigned int uiBoneIndex = uiOldBoneCount; uiBoneIndex < uiTotalBoneCount; ++uiBoneIndex)
    {
        BoneA[uiBoneIndex] = aNewBones[uiBoneIndex - uiOldBoneCount];
        BoneTransA[uiBoneIndex] = &aNewBones[uiBoneIndex - uiOldBoneCount]->m_kWorld;
        spBoneData->Set(uiBoneIndex, aNewBoneData[uiBoneIndex - uiOldBoneCount].Bound,
                        aNewBoneData[uiBoneIndex - uiOldBoneCount].Transform);
    }
}
}   // namespace f4m_141d2f810

// @f4 0x141d2fa30
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141d2fa40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141d2fa40

// @f4 0x141d2faa0
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_141d2fab0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_141d2fab0

// @f4 0x141d2fbf0
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_141d2fc00 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141d2fc00

// @f4 0x141d2feb0
// BSGraphics::Utility::IntersectTriangle   bsgraphicsutility.cpp:1780
namespace f4m_141d2fec0 {
extern const __m128 DirectX_g_XMMask3;

inline __m128 cross3(__m128 lhs, __m128 rhs)
{
    __m128 lhsYZX = _mm_shuffle_ps(lhs, lhs, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 rhsZXY = _mm_shuffle_ps(rhs, rhs, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 first = _mm_mul_ps(lhsYZX, rhsZXY);
    __m128 lhsZXY = _mm_shuffle_ps(lhsYZX, lhsYZX, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 rhsYZX = _mm_shuffle_ps(rhsZXY, rhsZXY, _MM_SHUFFLE(3, 1, 0, 2));
    return _mm_and_ps(_mm_sub_ps(first, _mm_mul_ps(lhsZXY, rhsYZX)), DirectX_g_XMMask3);
}

inline __m128 dot3(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    product = _mm_add_ss(product, yz);
    return _mm_shuffle_ps(product, product, 0);
}

inline bool firstLaneSet(__m128 mask)
{
    return _mm_cvtsi128_si32(_mm_castps_si128(mask)) != 0;
}

inline __m128 either(__m128 a, __m128 b)
{
    return _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(a), _mm_castps_si128(b)));
}

// src: reasoned from the ray, triangle, barycentric coordinates and hit point
bool BSGraphics_Utility_IntersectTriangle(const __m128& origin, const __m128& direction,
                          const __m128& v0, const __m128& v1, const __m128& v2,
                          bool cullBackFaces, __m128& hit, float& distance,
                          float& baryU, float& baryV)
{
    __m128 edge1 = _mm_sub_ps(v1, v0);
    __m128 edge2 = _mm_sub_ps(v2, v0);
    __m128 p = cross3(direction, edge2);
    __m128 det = dot3(edge1, p);
    __m128 zero = _mm_setzero_ps();
    __m128 u, v, t;
    if (_mm_cvtss_f32(det) >= 0.00001f) {
        __m128 s = _mm_sub_ps(origin, v0);
        u = dot3(s, p);
        if (firstLaneSet(either(_mm_cmplt_ps(u, zero), _mm_cmplt_ps(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(_mm_cmplt_ps(v, zero), _mm_cmpgt_ps(_mm_add_ps(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(_mm_cmplt_ps(t, zero)))
            return false;
    } else if (!(_mm_cvtss_f32(det) > -0.00001f) && !cullBackFaces) {
        __m128 s = _mm_sub_ps(origin, v0);
        u = dot3(s, p);
        if (firstLaneSet(either(_mm_cmpgt_ps(u, zero), _mm_cmpgt_ps(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(_mm_cmpgt_ps(v, zero), _mm_cmplt_ps(_mm_add_ps(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(_mm_cmpgt_ps(t, zero)))
            return false;
    } else {
        return false;
    }
    __m128 inverse = _mm_div_ps(_mm_set1_ps(1.0f), det);
    t = _mm_mul_ps(t, inverse);
    baryU = _mm_cvtss_f32(_mm_mul_ps(u, inverse));
    baryV = _mm_cvtss_f32(_mm_mul_ps(v, inverse));
    distance = _mm_cvtss_f32(t);
    hit = _mm_add_ps(_mm_mul_ps(direction, _mm_shuffle_ps(t, t, 0)), origin);
    return true;
}
}   // namespace f4m_141d2fec0

// @f4 0x141d30370
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141d30380 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_141d30380

// @f4 0x141d303f0
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141d30400 {
struct PoolBlock_141d30400
{
    void* items[32];
    PoolBlock_141d30400* next;
};

struct BlockPool_141d30400
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_141d30400** tailLink;
    PoolBlock_141d30400* current;
    PoolBlock_141d30400* freeList;
    void** cursor;
    PoolBlock_141d30400* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_141d30400* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_141d30400* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_141d30400* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_141d30400*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_141d30400));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141d30400

// @f4 0x141d30480
// BSStringT<char,10,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_141d30490 {
struct _141d30490_StaticString {
    char buf[0xa];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_141d30490(const char* src, size_t maxLen);
};


bool _141d30490_StaticString::Set_141d30490(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0xa;
        if (maxLen > 0xa) {
            maxLen = 0xa;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_141d30490

// @f4 0x141d30580
// BSSkin::BoneData::Set   bsskininstance.h:90
namespace f4m_141d30590 {
// The engine's four-float vector, one rotation matrix row.  src: PDB 1.10.155
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};


class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiBound& operator=(const NiBound& src)
    {
        SetCenterAndRadius(src.m_kCenter, src.m_fRadius);
        return *this;
    }

    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PC_PDB_2019
namespace BSSkin
{
    // One bone's bounding sphere and world transform, 0x50 bytes.
    struct BoundTransform
    {
        NiBound Bound;
        NiTransform Transform;
    };

    // The element list of the bone data, in the layout of BSTArray's aligned allocator.
    class BoundTransformArray
    {
    public:
        BoundTransform& operator[](unsigned int auiIndex) { return data[auiIndex]; }

        BoundTransform* data;
        unsigned int capacity;
        unsigned int size;
    };

    class BoneData : public NiObject
    {
    public:
        void Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans);

        BoundTransformArray DataA;
    };
}

// src: PC_PDB_2019 0x141d30590
void BSSkin::BoneData::Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans)
{
    BoundTransform* pData = DataA.data;

    DataA[auiIndex].Bound = arBound;
    pData[auiIndex].Transform = arTrans;
}
}   // namespace f4m_141d30590

// @f4 0x141d30670
// BSSkin::Instance::SetBoneMatrixCache   bsskininstance.h:181
namespace f4m_141d30680 {
struct Object;

struct Object
{
	char pad00[0xa0];
	unsigned __int64 ua0;
	char pada8[0x10];
	unsigned int ub8;
};



void BSSkin_Instance_SetBoneMatrixCache(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	apThis->ua0 = auiArg1;
	apThis->ub8 = (unsigned int)auiArg2;
}
}   // namespace f4m_141d30680

// @f4 0x141d30680
// BSSkin::Instance::SetBoneMatrixInfo   bsskininstance.h:187
namespace f4m_141d30690 {
struct Object;

struct Object
{
	char pad00[0xb0];
	unsigned int ub0;
	unsigned int ub4;
};



void BSSkin_Instance_SetBoneMatrixInfo(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	apThis->ub0 = (unsigned int)auiArg1;
	apThis->ub4 = (unsigned int)auiArg2;
}
}   // namespace f4m_141d30690

// @f4 0x141d30690
// BSSkin::Instance::SetFrameID   bsskininstance.h:165
namespace f4m_141d306a0 {
struct Obj {
    char m_pad[0xbc];
    int m_value;
};

void BSSkin_Instance_SetFrameID(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_141d306a0

// @f4 0x141d306a0
// BSStringT<char,10,FixedLengthMemoryManagementPol>::SetLength   bsstring.h:597
namespace f4m_141d306b0 {
struct Object_141d306b0 {
    char unk00[0x18];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the width, capped at 0xffff. Name unknown.
void BSStringT_SetLength(Object_141d306b0* object, unsigned long long width)
{
    object->width = (unsigned short)(width <= 0xffff ? width : 0xffff);
}
}   // namespace f4m_141d306b0

// @f4 0x141d306c0
// BSStringT<char,10,FixedLengthMemoryManagementPol>::SetMaxLength   bsstring.h:600
namespace f4m_141d306d0 {
struct Object_141d306d0 {
    char unk00[0x18];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the height, capped at 0xffff. Name unknown.
void BSStringT_SetMaxLength(Object_141d306d0* object, unsigned long long height)
{
    object->height = (unsigned short)(height <= 0xffff ? height : 0xffff);
}
}   // namespace f4m_141d306d0

// @f4 0x141d306e0
// BSSkin::Instance::SetPreviousBoneMatrixCache   bsskininstance.h:184
namespace f4m_141d306f0 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void BSSkin_Instance_SetPreviousBoneMatrixCache(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141d306f0

// @f4 0x141d306f0
// NiPick::Record::SetTexture   nipick.inl:274
namespace f4m_141d30700 {
// An 8-byte value made of two 32-bit halves, copied in one piece.
struct Unk141d30700Pair {
    uint32_t first;
    uint32_t second;
};

struct Unk141d30700 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    Unk141d30700Pair unk24;

    void NiPick_Record_SetTexture(const Unk141d30700Pair* value);
};

static_assert(offsetof(Unk141d30700, unk24) == 0x24, "pair sits at 0x24");

// Stores the pointed-to pair into the field at 0x24.
void Unk141d30700::NiPick_Record_SetTexture(const Unk141d30700Pair* value) { unk24 = *value; }
}   // namespace f4m_141d30700

// @f4 0x141d30700
// NiPick::Record::SetTriangleIndex   nipick.inl:238
namespace f4m_141d30710 {
// Stand-in for the object whose 0x38 member this unit writes.
class F4_141d30710
{
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    uint16_t unk38;

    void NiPick_Record_SetTriangleIndex(uint16_t value);
};

static_assert(offsetof(F4_141d30710, unk38) == 0x38, "");

// Stores a 16-bit value into the member at offset 0x38.
void F4_141d30710::NiPick_Record_SetTriangleIndex(uint16_t value)
{
    unk38 = value;
}
}   // namespace f4m_141d30710

// @f4 0x141d30710
// NiBinaryExtraData::SetValue   nibinaryextradata.inl:44
namespace f4m_141d30720 {
// Stores a 32-bit value at offset 0x20 and a 64-bit value at offset 0x18 of the object.
void NiBinaryExtraData_SetValue(char *obj, int a, void *b)
{
    *(int *)(obj + 0x20) = a;
    *(void **)(obj + 0x18) = b;
}
}   // namespace f4m_141d30720

// @f4 0x141d30720
// DirectX::XMLoadFloat3A   directxmathconvert.inl:548
namespace f4m_141d30730 {
extern const __m128 DirectX_g_XMMask3;

// src: reasoned; the vector with the global lane mask applied (an absolute value). Name unknown.
__m128 DirectX_XMLoadFloat3A(const __m128* value)
{
    return _mm_and_ps(*value, DirectX_g_XMMask3);
}
}   // namespace f4m_141d30730

// @f4 0x141d30730
// DirectX::PackedVector::XMLoadHalf2   directxpackedvector.inl:214
namespace f4m_141d30740 {
float DirectX_PackedVector_XMConvertHalfToFloat(uint16_t half); // half to float

// Two packed halves.
struct Half2_141d30740
{
    uint16_t x;
    uint16_t y;
};

// Expands to a vector (x, y, 0, 0).
__m128 DirectX_PackedVector_XMLoadHalf2(const Half2_141d30740* value)
{
    union
    {
        __m128 m;
        struct
        {
            float    x;
            float    y;
            uint64_t zw;
        } f;
    } result;
    result.f.x = DirectX_PackedVector_XMConvertHalfToFloat(value->x);
    result.f.y = DirectX_PackedVector_XMConvertHalfToFloat(value->y);
    result.f.zw = 0;
    return result.m;
}
}   // namespace f4m_141d30740

// @f4 0x141d307e0
// DirectX::XMQuaternionRotationAxis   directxmathmisc.inl:732
namespace f4m_141d307f0 {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMQNaN;

namespace DirectX
{
    __m128 XMQuaternionRotationNormal(const __m128& NormalAxis, float Angle);
}

__m128 DirectX_XMQuaternionRotationAxis(const __m128& axis, float angle)
{
    __m128 normalized = axis;
    __m128 squared = _mm_mul_ps(normalized, normalized);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x99);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    squared = _mm_shuffle_ps(squared, squared, 0x00);
    __m128 length = _mm_sqrt_ps(squared);
    __m128 mask = _mm_cmpneq_ps(DirectX_g_XMInfinity, squared);
    normalized = _mm_div_ps(normalized, length);
    normalized = _mm_and_ps(normalized, _mm_cmpneq_ps(length, _mm_setzero_ps()));
    normalized = _mm_and_ps(normalized, mask);
    normalized = _mm_or_ps(normalized, _mm_andnot_ps(mask, DirectX_g_XMQNaN));
    return DirectX::XMQuaternionRotationNormal(normalized, angle);
}
}   // namespace f4m_141d307f0

// @f4 0x141d30850
// DirectX::XMQuaternionRotationNormal   directxmathmisc.inl:699
namespace f4m_141d30860 {
extern "C" {
    extern const __m128 DirectX_g_XMIdentityR3;
    extern const __m128 DirectX_g_XMOne;
    extern const __m128 DirectX_g_XMMask3;
    extern const __m128 DirectX_g_XMMaskW;
    extern const __m128 DirectX_g_XMNegativeOne;
    extern const __m128 DirectX_g_XMNegativeZero;
    extern const __m128 DirectX_g_XMPi;
    extern const __m128 DirectX_g_XMTwoPi;
    extern const __m128 DirectX_g_XMHalfPi;
    extern const __m128 DirectX_g_XMReciprocalTwoPi;
    extern const __m128 DirectX_g_XMSinCoefficients0;
    extern const __m128 DirectX_g_XMSinCoefficients1;
    extern const __m128 DirectX_g_XMCosCoefficients0;
    extern const __m128 DirectX_g_XMCosCoefficients1;
    extern const __m128i DirectX_g_XMNoFraction;
    extern const __m128i DirectX_g_XMAbsMask;
}

namespace DirectX
{
    inline __m128 LoadConstF(const __m128& c) { return c; }
    inline __m128i LoadConstI(const __m128i& c) { return c; }

    inline __m128 XMVectorRound(const __m128& V)
    {
        __m128i vTest = _mm_and_si128(_mm_castps_si128(V), LoadConstI(DirectX_g_XMAbsMask));
        vTest = _mm_cmplt_epi32(vTest, LoadConstI(DirectX_g_XMNoFraction));
        __m128i vInt = _mm_cvtps_epi32(V);
        __m128 vResult = _mm_cvtepi32_ps(vInt);
        vResult = _mm_and_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
        vResult = _mm_or_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        return vResult;
    }

    inline __m128 XMVectorModAngles(const __m128& Angles)
    {
        __m128 vResult = _mm_mul_ps(Angles, LoadConstF(DirectX_g_XMReciprocalTwoPi));
        vResult = XMVectorRound(vResult);
        vResult = _mm_mul_ps(vResult, LoadConstF(DirectX_g_XMTwoPi));
        vResult = _mm_sub_ps(Angles, vResult);
        return vResult;
    }

    inline void XMVectorSinCos(__m128* pSin, __m128* pCos, __m128 const& V)
    {
        __m128 x = XMVectorModAngles(V);

        __m128 sign = _mm_and_ps(x, LoadConstF(DirectX_g_XMNegativeZero));
        __m128 c = _mm_or_ps(LoadConstF(DirectX_g_XMPi), sign);
        __m128 absx = _mm_andnot_ps(sign, x);
        __m128 rflx = _mm_sub_ps(c, x);
        __m128 comp = _mm_cmple_ps(absx, LoadConstF(DirectX_g_XMHalfPi));
        __m128 select0 = _mm_and_ps(comp, x);
        __m128 select1 = _mm_andnot_ps(comp, rflx);
        x = _mm_or_ps(select0, select1);
        select0 = _mm_and_ps(comp, LoadConstF(DirectX_g_XMOne));
        select1 = _mm_andnot_ps(comp, LoadConstF(DirectX_g_XMNegativeOne));
        sign = _mm_or_ps(select0, select1);

        __m128 x2 = _mm_mul_ps(x, x);

        const __m128 SC1 = LoadConstF(DirectX_g_XMSinCoefficients1);
        __m128 vConstants = _mm_shuffle_ps(SC1, SC1, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 Result = _mm_mul_ps(vConstants, x2);

        const __m128 SC0 = LoadConstF(DirectX_g_XMSinCoefficients0);
        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadConstF(DirectX_g_XMOne));
        Result = _mm_mul_ps(Result, x);
        *pSin = Result;

        const __m128 CC1 = LoadConstF(DirectX_g_XMCosCoefficients1);
        vConstants = _mm_shuffle_ps(CC1, CC1, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_mul_ps(vConstants, x2);

        const __m128 CC0 = LoadConstF(DirectX_g_XMCosCoefficients0);
        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadConstF(DirectX_g_XMOne));
        Result = _mm_mul_ps(Result, sign);
        *pCos = Result;
    }

    // src: PC_PDB_2019 0x141d30860
    __m128 XMQuaternionRotationNormal(__m128 const& NormalAxis, float Angle)
    {
        __m128 N = _mm_and_ps(NormalAxis, LoadConstF(DirectX_g_XMMask3));
        N = _mm_or_ps(N, LoadConstF(DirectX_g_XMIdentityR3));
        __m128 Scale = _mm_set_ps1(0.5f * Angle);
        __m128 vSine;
        __m128 vCosine;
        XMVectorSinCos(&vSine, &vCosine, Scale);
        Scale = _mm_and_ps(vSine, LoadConstF(DirectX_g_XMMask3));
        vCosine = _mm_and_ps(vCosine, LoadConstF(DirectX_g_XMMaskW));
        Scale = _mm_or_ps(Scale, vCosine);
        N = _mm_mul_ps(N, Scale);
        return N;
    }
}
}   // namespace f4m_141d30860

// @f4 0x141d30a00
// DirectX::XMVector3Rotate   directxmathvector.inl:8408
namespace f4m_141d30a10 {
extern const __m128 DirectX_g_XMSelect1110;
extern const __m128 DAT_142e36c50;
extern const __m128 DAT_142e36c60;
extern const __m128 DAT_142e36c70;
extern const __m128 DAT_142e36c80;

// src: PC_PDB_2019 0x141d30a10
namespace DirectX
{
__m128 XMVector3Rotate(__m128 const& V, __m128 const& RotationQuaternion)
{
    __m128 control = DirectX_g_XMSelect1110;
    __m128 A = _mm_or_ps(_mm_andnot_ps(control, control), _mm_and_ps(_mm_load_ps((const float*)&V), control));
    __m128 Q = _mm_mul_ps(RotationQuaternion, DAT_142e36c80);

    __m128 Q2X = A;
    __m128 Q2Y = A;
    __m128 Q2Z = A;
    __m128 vResult = A;
    vResult = _mm_shuffle_ps(vResult, vResult, 0xff);
    Q2X = _mm_shuffle_ps(Q2X, Q2X, 0x00);
    Q2Y = _mm_shuffle_ps(Q2Y, Q2Y, 0x55);
    Q2Z = _mm_shuffle_ps(Q2Z, Q2Z, 0xaa);
    vResult = _mm_mul_ps(vResult, Q);
    __m128 Q1Shuffle = Q;
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0x1b);
    Q2X = _mm_mul_ps(Q2X, Q1Shuffle);
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0xb1);
    Q2X = _mm_mul_ps(Q2X, DAT_142e36c50);
    vResult = _mm_add_ps(Q2X, vResult);
    Q2Y = _mm_mul_ps(Q2Y, Q1Shuffle);
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0x1b);
    Q2Y = _mm_mul_ps(Q2Y, DAT_142e36c60);
    Q2Z = _mm_mul_ps(Q2Z, Q1Shuffle);
    Q2Z = _mm_mul_ps(Q2Z, DAT_142e36c70);
    Q2Y = _mm_add_ps(Q2Z, Q2Y);
    vResult = _mm_add_ps(vResult, Q2Y);

    __m128 Q2Xa = RotationQuaternion;
    __m128 Q2Ya = RotationQuaternion;
    __m128 Q2Za = RotationQuaternion;
    __m128 vResultA = RotationQuaternion;
    vResultA = _mm_shuffle_ps(vResultA, vResultA, 0xff);
    Q2Xa = _mm_shuffle_ps(Q2Xa, Q2Xa, 0x00);
    Q2Ya = _mm_shuffle_ps(Q2Ya, Q2Ya, 0x55);
    Q2Za = _mm_shuffle_ps(Q2Za, Q2Za, 0xaa);
    vResultA = _mm_mul_ps(vResultA, vResult);
    __m128 Q1ShuffleA = vResult;
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0x1b);
    Q2Xa = _mm_mul_ps(Q2Xa, Q1ShuffleA);
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0xb1);
    Q2Xa = _mm_mul_ps(Q2Xa, DAT_142e36c50);
    vResultA = _mm_add_ps(Q2Xa, vResultA);
    Q2Ya = _mm_mul_ps(Q2Ya, Q1ShuffleA);
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0x1b);
    Q2Ya = _mm_mul_ps(Q2Ya, DAT_142e36c60);
    Q2Za = _mm_mul_ps(Q2Za, Q1ShuffleA);
    Q2Za = _mm_mul_ps(Q2Za, DAT_142e36c70);
    Q2Ya = _mm_add_ps(Q2Za, Q2Ya);
    return _mm_add_ps(vResultA, Q2Ya);
}
}
}   // namespace f4m_141d30a10

// @f4 0x141d30b90
// DirectX::XMVectorSinCos   directxmathvector.inl:3626
namespace f4m_141d30ba0 {
extern "C" {
    extern const __m128 DirectX_g_XMOne;
    extern const __m128 DirectX_g_XMNegativeOne;
    extern const __m128 DirectX_g_XMNegativeZero;
    extern const __m128 DirectX_g_XMPi;
    extern const __m128 DirectX_g_XMTwoPi;
    extern const __m128 DirectX_g_XMHalfPi;
    extern const __m128 DirectX_g_XMReciprocalTwoPi;
    extern const __m128 DirectX_g_XMSinCoefficients0;
    extern const __m128 DirectX_g_XMSinCoefficients1;
    extern const __m128 DirectX_g_XMCosCoefficients0;
    extern const __m128 DirectX_g_XMCosCoefficients1;
    extern const __m128i DirectX_g_XMNoFraction;
    extern const __m128i DirectX_g_XMAbsMask;
}

namespace DirectX
{
    inline __m128 LoadXMOne() { return DirectX_g_XMOne; }
    inline __m128 LoadXMNegativeOne() { return DirectX_g_XMNegativeOne; }

    inline __m128 XMVectorRound(const __m128& V)
    {
        __m128i vTest = _mm_and_si128(_mm_castps_si128(V), DirectX_g_XMAbsMask);
        vTest = _mm_cmplt_epi32(vTest, DirectX_g_XMNoFraction);
        __m128i vInt = _mm_cvtps_epi32(V);
        __m128 vResult = _mm_cvtepi32_ps(vInt);
        vResult = _mm_and_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
        vResult = _mm_or_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        return vResult;
    }

    inline __m128 XMVectorModAngles(const __m128& Angles)
    {
        __m128 vResult = _mm_mul_ps(Angles, DirectX_g_XMReciprocalTwoPi);
        vResult = XMVectorRound(vResult);
        vResult = _mm_mul_ps(vResult, DirectX_g_XMTwoPi);
        vResult = _mm_sub_ps(Angles, vResult);
        return vResult;
    }

    // src: PC_PDB_2019 0x141d30ba0
    void XMVectorSinCos(__m128* pSin, __m128* pCos, __m128 const& V)
    {
        __m128 x = XMVectorModAngles(V);

        __m128 sign = _mm_and_ps(x, DirectX_g_XMNegativeZero);
        __m128 c = _mm_or_ps(DirectX_g_XMPi, sign);
        __m128 absx = _mm_andnot_ps(sign, x);
        __m128 rflx = _mm_sub_ps(c, x);
        __m128 comp = _mm_cmple_ps(absx, DirectX_g_XMHalfPi);
        __m128 select0 = _mm_and_ps(comp, x);
        __m128 select1 = _mm_andnot_ps(comp, rflx);
        x = _mm_or_ps(select0, select1);
        select0 = _mm_and_ps(comp, LoadXMOne());
        select1 = _mm_andnot_ps(comp, LoadXMNegativeOne());
        sign = _mm_or_ps(select0, select1);

        __m128 x2 = _mm_mul_ps(x, x);

        const __m128 SC1 = DirectX_g_XMSinCoefficients1;
        __m128 vConstants = _mm_shuffle_ps(SC1, SC1, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 Result = _mm_mul_ps(vConstants, x2);

        const __m128 SC0 = DirectX_g_XMSinCoefficients0;
        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadXMOne());
        Result = _mm_mul_ps(Result, x);
        *pSin = Result;

        const __m128 CC1 = DirectX_g_XMCosCoefficients1;
        vConstants = _mm_shuffle_ps(CC1, CC1, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_mul_ps(vConstants, x2);

        const __m128 CC0 = DirectX_g_XMCosCoefficients0;
        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadXMOne());
        Result = _mm_mul_ps(Result, sign);
        *pCos = Result;
    }
}
}   // namespace f4m_141d30ba0

// @f4 0x141d30cf0
// BSTObjectArena<BSTriShape *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141d30d00 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141d30d00

// @f4 0x142af6d20
// BSGraphics::Utility::`dynamic initializer for 'CustomizationRemapExtraDataKey''   bsgraphicsutility.cpp:2685
namespace f4m_142af6d30 {
class BSFixedString;

extern BSFixedString CustomizationRemapExtraDataKey_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSGraphics_Utility_destroy_CustomizationRemapExtraDataKey();

// src: The initializer's string literal supplies the name.
void InitializeCustomizationRemapDataFixedString()
{
    BSFixedString_ctor(&CustomizationRemapExtraDataKey_f, "CustomizationRemapData");
    atexit_f(BSGraphics_Utility_destroy_CustomizationRemapExtraDataKey);
}
}   // namespace f4m_142af6d30

// @f4 0x142af6d50
// BSGraphics::Utility::`dynamic initializer for 'CustomizationRemapNewBonesExtraDataKey''   bsgraphicsutility.cpp:2686
namespace f4m_142af6d60 {
class BSFixedString;

extern BSFixedString CustomizationRemapNewBonesExtraDataKey_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSGraphics_Utility_destroy_CustomizationRemapNewBonesExtraDataKey();

// src: The initializer's string literal supplies the name.
void InitializeCustomizationRemapNewBonesDataFixedString()
{
    BSFixedString_ctor(&CustomizationRemapNewBonesExtraDataKey_f, "CustomizationRemapNewBonesData");
    atexit_f(BSGraphics_Utility_destroy_CustomizationRemapNewBonesExtraDataKey);
}
}   // namespace f4m_142af6d60

// @f4 0x142bff6b0
// BSGraphics::Utility::`dynamic atexit destructor for 'CustomizationRemapExtraDataKey''
namespace f4m_142bff6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CustomizationRemapExtraDataKey_f;
void BSFixedString_dtor(void *object);

void BSGraphics_Utility_destroy_CustomizationRemapExtraDataKey() { BSFixedString_dtor(&CustomizationRemapExtraDataKey_f); }
}   // namespace f4m_142bff6c0

// @f4 0x142bff6c0
// BSGraphics::Utility::`dynamic atexit destructor for 'CustomizationRemapNewBonesExtraDataKey''
namespace f4m_142bff6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CustomizationRemapNewBonesExtraDataKey_f;
void BSFixedString_dtor(void *object);

void BSGraphics_Utility_destroy_CustomizationRemapNewBonesExtraDataKey() { BSFixedString_dtor(&CustomizationRemapNewBonesExtraDataKey_f); }
}   // namespace f4m_142bff6d0
