#pragma once
#include <directxmath.h>
#include <xmmintrin.h>
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometry;
class BSTriShape;
class DECAL_CREATION_DATA;
class NiAVObject;
class NiNode;
class NiRTTI;
class NiTexture;
struct SkinnedDecalCSData;
namespace BSGraphics { class StructuredBuffer; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

struct SkinnedDecalCSData {
    struct SkinnedData {
        __m128 pos;  // 0x0
        __m128 uv_dp;  // 0x10
    };
    struct PackedData {
        unsigned int data[9];  // 0x0
    };
    SkinnedDecalCSData(BSTriShape *);
    SkinnedDecalCSData();
    void DeleteBuffers();
    static const unsigned int MAX_STRIDE_DWORDS;
    unsigned int IndexCount;  // 0x0
    unsigned int VertCount;  // 0x4
    unsigned int Stride;  // 0x8
    unsigned __int64 VertexDesc;  // 0x10
    SkinnedDecalCSData::SkinnedData * pOutputSkinnedData;  // 0x18
    unsigned int * pOutputIndexData;  // 0x20
    unsigned char * pOutputPackedData;  // 0x28
    BSGraphics::StructuredBuffer * pSBOutputSkinnedData;  // 0x30
    BSGraphics::StructuredBuffer * pSBOutputIndexData;  // 0x38
    BSGraphics::StructuredBuffer * pSBOutputPackedData;  // 0x40
    NiPoint3 geomPosition;  // 0x48
};

class BSTempEffectGeometryDecal : public BSTempEffect {
public:
    virtual bool SkinningCS();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    BSTempEffectGeometryDecal(const DECAL_CREATION_DATA & arDecalData, float afLifetime, BSTriShape * apGeometry);
    BSTempEffectGeometryDecal();
    virtual ~BSTempEffectGeometryDecal();
    void DecalProjection();
    bool GetWaitingOnCSWrite();
    void Setup();
    void FillConstantBuffer(const SkinnedDecalCSData & arDecalData, const unsigned int & aConstantBufferSizeMax, unsigned char * apConstantBuffer);
    virtual bool Update(float afTimeDelta);
    virtual NiAVObject * Get3D() const;
    NiNode *QDecalParent() const { return spDecalParent; }
    BSGeometry *QDecalGeometry() const { return spDecalGeometry; }
    BSTriShape *QTargetGeometry() const { return spGeometry; }
    virtual TEMP_EFFECT_TYPE GetType() const { return TEMP_EFFECT_GEOMETRY_DECAL; }
    void SetDecalParent(NiNode *apNode) { spDecalParent = apNode; }
    void StartFading();
    const bool IsFading() const { return bFading; }
    static void SetParallelUpdateEnabled(bool);
    static bool GetParallelUpdateEnabled();
    int GetNumVerts() { return iNumVerts; }
    virtual void Attach();
    void DetachFromWorld();
    void GetXMProjection(DirectX::XMMATRIX & aOutModelToProj, __m128 & aOutProjVec, __m128 & aOutProjVecNeg);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static const NiRTTI ms_RTTI;
protected:
    static bool ms_bParallelUpdateEnabled;
    SkinnedDecalCSData * pCSData;  // 0x30
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hBaseTexture;  // 0x38
    NiPointer<BSGeometry> spDecalGeometry;  // 0x40
    NiPointer<BSTriShape> spGeometry;  // 0x48
    unsigned short * pOldIndex;  // 0x50
    NiPointer<NiNode> spParent;  // 0x58
    NiPointer<NiNode> spDecalParent;  // 0x60
    NiMatrix3 kProjection;  // 0x70
    NiPoint3 pOrigin;  // 0xa0
    NiPoint3 pVector;  // 0xac
    float fScale;  // 0xb8
    int iNumVerts;  // 0xbc
    unsigned int iBodyParts;  // 0xc0
    float fDecalRotation;  // 0xc4
    unsigned char SubTex;  // 0xc8
    bool bDecalLoaded;  // 0xc9
    bool bFading;  // 0xca
};
