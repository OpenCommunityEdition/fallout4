#include "f4_common.h"
#include <stdint.h>
#include <dxgiformat.h>
#include <DirectXMath.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include <emmintrin.h>
#include <windows.h>
#include "NiRefObject.h"
#include <string.h>

// @f4 0x140730590
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407305a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407305a0

// @f4 0x1407305e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407305f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407305f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407305f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407305f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1407305f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1407305f0** item)
{
    EntryManager1407305f0* manager = DAT_1458cd0a0;
    Entry1407305f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407305f0

// @f4 0x140730630
// SkinnedDecalCSData::DeleteBuffers   bstempeffectgeometrydecal.cpp:229
namespace f4m_140730640 {
struct Pool_140730640 { char data[8]; };
extern Pool_140730640 BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef(Pool_140730640* pool, void* item);
void NiAlignedFree(void* item);

struct Owner_140730640
{
    char pad[0x18];
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;

    void SkinnedDecalCSData_DeleteBuffers();
};

void Owner_140730640::SkinnedDecalCSData_DeleteBuffers()
{
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, d);
    NiAlignedFree(a);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, e);
    NiAlignedFree(b);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, f);
    NiAlignedFree(c);
}
}   // namespace f4m_140730640

// @f4 0x140730690
// BSTempEffectGeometryDecal::BSTempEffectGeometryDecal   bstempeffectgeometrydecal.cpp:103
namespace f4m_1407306a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    uint8_t pad68[0x50];
    __int64 mb8; // +0xb8
    int mc0; // +0xc0
    float mc4; // +0xc4
    uint8_t mc8;
    uint8_t mc8_hi; // +0xc8
    unsigned char mca; // +0xca
};

extern unsigned char DAT_142cfd558[];
void BSTempEffect_ctor(void*, int, float);
float BSRandom_FloatTwoPi();

void* BSTempEffectGeometryDecal_ctor(Object* apArg1)
{
    BSTempEffect_ctor(apArg1, 0, 0.0f);
    apArg1->m0 = DAT_142cfd558;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->mb8)[0] = 0x3f800000;
    apArg1->mc0 = 0;
    float result2 = BSRandom_FloatTwoPi();
    apArg1->mc8 = 0xff; apArg1->mc8_hi = 0x0;
    apArg1->mca = 0;
    apArg1->mc4 = result2;
    return apArg1;
}
}   // namespace f4m_1407306a0

// @f4 0x140731ce0
// BSTempEffectGeometryDecal::GetWaitingOnCSWrite   bstempeffectgeometrydecal.cpp:872
namespace f4m_140731cf0 {
extern uint8_t BSGraphics_gRenderer[];
extern uint32_t BSGraphics_Renderer_IsBufferWritePending(uint64_t, uint64_t);

uint8_t BSTempEffectGeometryDecal_GetWaitingOnCSWrite(int64_t argument1)
{
  char value1;

  if (*(int64_t *)(argument1 + 0x30) != 0) {
    value1 = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x30)));
    if (value1 != '\0') {
      value1 = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x38)));
      if (value1 != '\0') {
        value1 = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x40)));
        if (value1 != '\0') {
          return 1;
        }
      }
    }
  }
  return 0;
}
}   // namespace f4m_140731cf0

// @f4 0x140731d60
// BSTempEffectGeometryDecal::FillConstantBuffer   bstempeffectgeometrydecal.cpp:887
namespace f4m_140731d70 {
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif

// src: PC_PDB_2019 0x140731d70
using namespace DirectX;

struct NiPoint3 { float x; float y; float z; };

struct SkinnedDecalCSData {
    unsigned int IndexCount;
    unsigned int VertCount;
    unsigned int Stride;
    unsigned __int64 VertexDesc;
    char pad18[0x30];
    NiPoint3 geomPosition;
};

struct Offs7 { unsigned int v[7]; };
struct DecalConstantBuffer {
    unsigned int stride;
    Offs7 offs;
    unsigned int vertCount;
    unsigned int indexCount;
    unsigned int pad28[2];
    NiPoint3 geomPosition;
    unsigned int pad3c;
    XMFLOAT4X4A modelToProj;
    XMFLOAT4A projVecNeg;
};

class BSTempEffectGeometryDecal {
public:
    void FillConstantBuffer(const SkinnedDecalCSData& arDecalData, const unsigned int& aConstantBufferSizeMax, unsigned char* apConstantBuffer);
    void GetXMProjection(XMMATRIX& xmmodelToProjMat, XMVECTOR& xmprojvec, XMVECTOR& xmprojvecneg);
};

void BSTempEffectGeometryDecal::FillConstantBuffer(const SkinnedDecalCSData& arDecalData, const unsigned int& aConstantBufferSizeMax, unsigned char* apConstantBuffer)
{
    DecalConstantBuffer* cb = (DecalConstantBuffer*)apConstantBuffer;
    unsigned __int64 desc = arDecalData.VertexDesc;
    Offs7 off;
    off.v[0] = (desc >> 14) & 0x3c;
    off.v[1] = (desc >> 18) & 0x3c;
    off.v[2] = (desc >> 6) & 0x3c;
    off.v[3] = (desc >> 10) & 0x3c;
    off.v[4] = (desc >> 22) & 0x3c;
    off.v[5] = (desc >> 26) & 0x3c;
    off.v[6] = (desc >> 34) & 0x3c;
    XMMATRIX xmmodelToProjMat;
    XMVECTOR xmprojvec;
    XMVECTOR xmprojvecneg;
    cb->stride = arDecalData.Stride;
    cb->offs = off;
    cb->vertCount = arDecalData.VertCount;
    cb->indexCount = arDecalData.IndexCount;
    cb->geomPosition = arDecalData.geomPosition;
    GetXMProjection(xmmodelToProjMat, xmprojvec, xmprojvecneg);
    XMStoreFloat4x4A(&cb->modelToProj, xmmodelToProjMat);
    XMStoreFloat4A(&cb->projVecNeg, xmprojvecneg);
}
}   // namespace f4m_140731d70

// @f4 0x140731f80
// BSTempEffectGeometryDecal::Get3D   bstempeffectgeometrydecal.cpp:1151
namespace f4m_140731f90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* BSTempEffectGeometryDecal_Get3D(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_140731f90

// @f4 0x140731f90
// BSTempEffectGeometryDecal::StartFading   bstempeffectgeometrydecal.cpp:1112
namespace f4m_140731fa0 {
struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xc];
	unsigned int u20;
	char pad24[0xa6];
	unsigned char uca;
};


void BSTempEffectGeometryDecal_StartFading(Object* apThis)
{
	apThis->u20 = 0;
	apThis->u10 = 0x3f800000;
	apThis->uca = 1;
}
}   // namespace f4m_140731fa0

// @f4 0x1407321f0
// BSTempEffectGeometryDecal::DetachFromWorld   bstempeffectgeometrydecal.cpp:1119
namespace f4m_140732200 {
// addr: 0x140732200
// src: public symbol PC_PDB_2019 0x140732200
// BSTempEffectGeometryDecal::DetachFromWorld()

class NiAVObject;

class NiRefObject_140732200
{
public:
    virtual ~NiRefObject_140732200();
    virtual void DeleteThis() throw();

    long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer_140732200
{
public:
    NiPointer_140732200(T* p) : m_pObject(p)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer_140732200()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer_140732200& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* old = m_pObject;
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode;

class NiAVObject : public NiRefObject_140732200
{
public:
    char pad10[0x28 - 0x10];
    NiNode* m_pkParent;
    char pad30[0x108 - 0x30];
    unsigned long long m_uFlags;
    char pad110[0x134 - 0x110];
    unsigned short m_usFadeState;
};

class NiNode : public NiAVObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V0A(); virtual void V0B(); virtual void V0C(); virtual void V0D();
    virtual void V0E(); virtual void V0F(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V1A(); virtual void V1B(); virtual void V1C(); virtual void V1D();
    virtual void V1E(); virtual void V1F(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V2A(); virtual void V2B(); virtual void V2C(); virtual void V2D();
    virtual void V2E(); virtual void V2F(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V3A(); virtual void V3B(); virtual void V3C();
    virtual void DetachChild(NiAVObject* pkChild) throw();
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* pkObject) throw();
    bool AtomicUpdateGeomArray(bool bForce) throw();
};

class BSTempEffectGeometryDecal_140732200
{
public:
    void BSTempEffectGeometryDecal_DetachFromWorld();

    char pad00[0x40];
    NiPointer_140732200<NiAVObject> spGeometry;
    char pad48[0x60 - 0x48];
    NiPointer_140732200<NiNode> spAttachNode;
};

void BSTempEffectGeometryDecal_140732200::BSTempEffectGeometryDecal_DetachFromWorld()
{
    spAttachNode->DetachChild(spGeometry);
    BSFadeNode* spFadeNode = BSFadeNode::FindParentFadeNode(spAttachNode);
    if (spFadeNode)
        spFadeNode->IncRefCount();
    NiNode* pkNode = spAttachNode;
    NiNode* pkParent = pkNode->m_pkParent;
    if (pkParent && pkNode->m_usFadeState == 0)
        pkParent->DetachChild(pkNode);
    if (spFadeNode)
    {
        spFadeNode->m_uFlags &= ~0x40000000ULL;
        spFadeNode->AtomicUpdateGeomArray(false);
    }
    spAttachNode = 0;
    spGeometry = 0;
    if (spFadeNode)
    {
        long lCount = _InterlockedDecrement(&spFadeNode->m_uiRefCount);
        if (lCount == 0)
            spFadeNode->DeleteThis();
    }
}
}   // namespace f4m_140732200

// @f4 0x1407322d0
// BSTempEffectGeometryDecal::GetXMProjection   bstempeffectgeometrydecal.cpp:1159
namespace f4m_1407322e0 {
#define NDEBUG
using namespace DirectX;

// DirectXMath constants not in the shared symbol map, bound by address
extern const XMVECTORF32 DirectX_g_XMIdentityR0;   // g_XMIdentityR0
extern const XMVECTORF32 DirectX_g_XMIdentityR1;   // g_XMIdentityR1
extern const XMVECTORF32 DirectX_g_XMIdentityR2;   // g_XMIdentityR2
extern const XMVECTORF32 DirectX_g_XMNegateX;   // g_XMNegateX
extern const XMVECTORI32 DirectX_g_XMSelect1110;   // g_XMSelect1110

// XMMatrixTranslationFromVector, XMMatrixRotationZ and XMMatrixAffineTransformation2D (the game calls its own copy, 0x140733ff0) (DirectXMath 3.03, SSE path)
// with those constants bound by address
inline XMMATRIX MatrixTranslationFromVector(FXMVECTOR Offset)
{
    XMMATRIX M;
    M.r[0] = DirectX_g_XMIdentityR0.v;
    M.r[1] = DirectX_g_XMIdentityR1.v;
    M.r[2] = DirectX_g_XMIdentityR2.v;
    M.r[3] = XMVectorSelect( g_XMIdentityR3.v, Offset, DirectX_g_XMSelect1110.v );
    return M;
}
inline XMMATRIX MatrixRotationZ(float Angle)
{
    float    SinAngle;
    float    CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos,vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = XM_PERMUTE_PS(vCos,_MM_SHUFFLE(3,2,0,1));
    vCos = _mm_mul_ps(vCos,DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = g_XMIdentityR3;
    return M;
}
inline XMMATRIX DirectX_XMMatrixAffineTransformation2D(FXMVECTOR Scaling, FXMVECTOR RotationOrigin, float Rotation, FXMVECTOR Translation)
{
    XMVECTOR VScaling        = XMVectorSelect(g_XMOne.v, Scaling, g_XMSelect1100.v);
    XMMATRIX MScaling        = XMMatrixScalingFromVector(VScaling);
    XMVECTOR VRotationOrigin = XMVectorSelect(g_XMSelect1100.v, RotationOrigin, g_XMSelect1100.v);
    XMMATRIX MRotation       = MatrixRotationZ(Rotation);
    XMVECTOR VTranslation    = XMVectorSelect(g_XMSelect1100.v, Translation,g_XMSelect1100.v);

    XMMATRIX M;
    M      = MScaling;
    M.r[3] = XMVectorSubtract(M.r[3], VRotationOrigin);
    M      = XMMatrixMultiply(M, MRotation);
    M.r[3] = XMVectorAdd(M.r[3], VRotationOrigin);
    M.r[3] = XMVectorAdd(M.r[3], VTranslation);
    return M;
}

struct ProjectionBasis {
    XMVECTOR axes[3];
    XMMATRIX matrix() const {
        return XMMATRIX(axes[0], axes[1], axes[2], g_XMIdentityR3);
    }
};
struct ProjectionNode {
    char sceneObject[0x70];
    ProjectionBasis world;
};
class BSTempEffectGeometryDecal {
public:
    void GetXMProjection(XMMATRIX& output, XMVECTOR& direction, XMVECTOR& opposite);

    char object[0x48];
    ProjectionNode* node;
    char transformData[0x20];
    ProjectionBasis basis;
    XMFLOAT3 origin, direction;
    float width, height, depth, angle;
};
// src: PC_PDB_2019 0x1407322e0
void BSTempEffectGeometryDecal::GetXMProjection(XMMATRIX& output, XMVECTOR& direction, XMVECTOR& opposite) {
    const BSTempEffectGeometryDecal& projection = *this;
    XMMATRIX world = projection.node->world.matrix();
    XMVECTOR axis = XMVector3Transform(XMLoadFloat3(&projection.direction), world);
    direction = axis;
    opposite = XMVectorNegate(axis);
    XMMATRIX local = projection.basis.matrix();
    XMMATRIX combined = XMMatrixMultiply(world, local);
    XMMATRIX spin = MatrixRotationZ(projection.angle);
    combined = XMMatrixMultiply(combined, spin);
    XMMATRIX offset = MatrixTranslationFromVector(
        XMVector3Transform(XMLoadFloat3(&projection.origin), world));
    combined = XMMatrixMultiply(offset, combined);
    XMMATRIX texture = DirectX_XMMatrixAffineTransformation2D(
        XMVectorReplicate(1.0f / (projection.width * 0.5f)), XMVectorZero(), 0.0f, XMVectorReplicate(0.5f));
    output = XMMatrixMultiply(combined, texture);
}
}   // namespace f4m_1407322e0

// @f4 0x1407328f0
// BSTempEffectGeometryDecal::SaveGame   bstempeffectgeometrydecal.cpp:1192
namespace f4m_140732900 {
class NiMatrix3 {
public:
  __m128 m_pEntry[3];
};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg) throw();
  void SaveData(const NiMatrix3 *, unsigned, unsigned);
  void SaveDataEndian(const void *apData, unsigned auiSize,
                      unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T>
  void SaveData(const T *apData, unsigned auiSize,
                unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = iBufferPosition + sizeof(T);
      if (end > iBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
      iBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

  __forceinline void SaveData(const NiPoint3 *point, unsigned size,
                              unsigned metadata = 0) {
    const NiPoint3 &aPoint = *point;
    if (size == sizeof(NiPoint3)) {
      unsigned uiEnd = iBufferPosition + sizeof(NiPoint3);
      float fX = aPoint.x;
      float fY = aPoint.y;
      float fZ = aPoint.z;
      if (uiEnd > iBufferSize)
        ExpandBuffer(uiEnd);
      float *pDest = reinterpret_cast<float *>(Buffer + iBufferPosition);
      pDest[0] = fX;
      pDest[1] = fY;
      pDest[2] = fZ;
      iBufferPosition = uiEnd;
    } else {
      SaveDataEndian(point, size, sizeof(float), metadata);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *Buffer;
  unsigned iBufferSize;
  unsigned iBufferPosition;
};

class NiAVObject {};
class BSTriShape : public NiAVObject {};
class NiNode : public NiAVObject {};
class NiTexture {
public:
  char textureState[0x42];
  unsigned char m_bIsDDX : 1;
  unsigned char m_bIsSRGB : 1;
  static unsigned QLoadLevel();
};
namespace BSGraphics {
class Renderer {
public:
  bool IsTextureCubeMap(NiTexture *);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
  FileID(const FileID &other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
};
struct ID : FileID {
  unsigned uiDir;
  ID(const ID &other) : FileID(other), uiDir(other.uiDir) {}
};
} // namespace BSResource

struct TextureEntry {
  BSResource::ID id;
  char entryState[0x14];
  NiTexture *Data;
};
class BSTempEffect {
public:
  virtual void SaveGame(BGSSaveGameBuffer *);
  char effectState[0x10];
  TESForm *pCell;
  char timing[0x10];
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  struct SkinnedDecalCSData *pCSData;
  TextureEntry *hBaseTexture;
  class BSGeometry *spDecalGeometry;
  BSTriShape *spGeometry;
  unsigned short *pOldIndex;
  NiNode *spParent, *spDecalParent;
  NiMatrix3 kProjection;
  NiPoint3 pOrigin, pVector;
  float fScale;
  int iNumVerts;
  unsigned iBodyParts;
  float fDecalRotation;
  unsigned char SubTex;
  bool bDecalLoaded, bFading;
  virtual void SaveGame(BGSSaveGameBuffer *);
};
extern void BSSaveGameAVObject(BGSSaveGameBuffer *, NiAVObject const *, bool,
                               bool, unsigned);

// src: PC_PDB_2019 0x140732900
void BSTempEffectGeometryDecal::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  BSTempEffect::SaveGame(apSaveGameBuffer);
  apSaveGameBuffer->SaveFormID(pCell, 0);
  apSaveGameBuffer->SaveData(&pOrigin, sizeof(pOrigin));
  apSaveGameBuffer->SaveData(&pVector, sizeof(pVector));
  apSaveGameBuffer->SaveData(&fScale, sizeof(fScale));
  apSaveGameBuffer->SaveData(&kProjection, sizeof(kProjection), 0);
  apSaveGameBuffer->SaveData(&iBodyParts, sizeof(iBodyParts));
  apSaveGameBuffer->SaveData(&fDecalRotation, sizeof(fDecalRotation));
  apSaveGameBuffer->SaveData(&SubTex, sizeof(SubTex));
  bool validTexture = hBaseTexture != 0;
  apSaveGameBuffer->SaveData(&validTexture, sizeof(validTexture));
  if (validTexture) {
    BSResource::ID key = hBaseTexture->id;
    unsigned dir = key.uiDir;
    unsigned file = key.uiFile;
    unsigned ext = key.uiExt;
    apSaveGameBuffer->SaveData(&dir, sizeof(dir));
    apSaveGameBuffer->SaveData(&file, sizeof(file));
    apSaveGameBuffer->SaveData(&ext, sizeof(ext));
    NiTexture *texture = hBaseTexture->Data;
    unsigned loadLevel = NiTexture::QLoadLevel();
    apSaveGameBuffer->SaveData(&loadLevel, sizeof(loadLevel));
    bool isSRGB = texture->m_bIsSRGB != 0;
    apSaveGameBuffer->SaveData(&isSRGB, sizeof(isSRGB));
    bool isCubeMap = BSGraphics_gRenderer.IsTextureCubeMap(texture);
    apSaveGameBuffer->SaveData(&isCubeMap, sizeof(isCubeMap));
  }
  BSSaveGameAVObject(apSaveGameBuffer, spGeometry, true, true, 0);
  BSSaveGameAVObject(apSaveGameBuffer, spDecalParent, true, false, 0);
}
}   // namespace f4m_140732900

// @f4 0x140732c20
// BSTempEffectGeometryDecal::LoadGame   bstempeffectgeometrydecal.cpp:1241
namespace f4m_140732c30 {
class TESObjectCELL : public TESForm {};
class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!remaining)
      DeleteThis();
  }
  char namedObjectData[28];
  NiNode *m_pkParent;
};
class BSTriShape : public NiAVObject {};
class NiNode : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  void operator=(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
class NiMatrix3 {
public:
  float rows[3][4];
};
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion();
  template <class T> bool LoadFormID(T *&form);
  template <class T> void LoadData(T *value, unsigned size);
  void LoadData(NiPoint3 *value, unsigned size);
  void LoadData(NiMatrix3 *value, unsigned size);
};
class BSTempEffect;
extern void BSTempEffect_LoadGame(BSTempEffect *, BGSLoadGameBuffer *);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *, unsigned int &);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *, void *, unsigned, unsigned);
extern void BGSLoadGameBuffer_LoadData(BGSLoadGameBuffer *, NiMatrix3 *, unsigned);
extern int BSTextureDB_Request(void *, void *, bool, unsigned, unsigned, bool, bool,
                         bool);
extern bool BSLoadGameAVObject_f(BGSLoadGameBuffer *, NiAVObject *&, bool, bool);
template <class T> inline bool BGSLoadGameBuffer::LoadFormID(T *&form) {
  unsigned id = 0;
  bool result = BGSLoadGameBuffer_LoadFormID(this, id);
  form = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
  return result;
}
template <class T>
inline void BGSLoadGameBuffer::LoadData(T *value, unsigned size) {
  BGSLoadGameBuffer_LoadDataEndian(this, value, size, sizeof(T));
}
inline void BGSLoadGameBuffer::LoadData(NiPoint3 *value, unsigned size) {
  BGSLoadGameBuffer_LoadDataEndian(this, value, size, sizeof(float));
}
inline void BGSLoadGameBuffer::LoadData(NiMatrix3 *value, unsigned size) {
  BGSLoadGameBuffer_LoadData(this, value, size);
}
template <class T>
inline bool BSLoadGameAVObject(BGSLoadGameBuffer *buffer, T *&out,
                               bool ignoreDecal, bool ignoreSkinnedDecal) {
  NiAVObject *object = 0;
  bool loaded = BSLoadGameAVObject_f(buffer, object, ignoreDecal, ignoreSkinnedDecal);
  out = dynamic_cast<T *>(object);
  return loaded;
}
template <class T>
inline bool BSLoadGameAVObject(BGSLoadGameBuffer *buffer, NiPointer<T> &out,
                               bool ignoreDecal, bool ignoreSkinnedDecal) {
  T *object = 0;
  bool loaded =
      BSLoadGameAVObject(buffer, object, ignoreDecal, ignoreSkinnedDecal);
  out = object;
  return loaded;
}
namespace BSResource {
class FileID {
public:
  unsigned uiFile, uiExt;
  FileID(unsigned, unsigned);
};
class ID : public FileID {
public:
  unsigned uiDir;
  ID(unsigned dir, unsigned file, unsigned ext)
      : FileID(file, ext), uiDir(dir) {}
};
} // namespace BSResource
struct EffectVTable {
  void (*operations[40])();
  void (*initialize)(BSTempEffect *);
};
class BSTempEffect {
public:
  virtual void LoadGame(BGSLoadGameBuffer *);
  char effectBase[8];
  float fLifetime;
  TESObjectCELL *pCell;
  float fAge;
  bool bInitialized;
  unsigned uiEffectID;
  unsigned reserved;
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  void *pCSData, *hBaseTexture, *spDecalGeometry;
  NiPointer<BSTriShape> spGeometry;
  unsigned short *pOldIndex;
  NiPointer<NiNode> spParent, spDecalParent;
  __declspec(align(16)) NiMatrix3 kProjection;
  NiPoint3 pOrigin, pVector;
  float fScale;
  int iNumVerts;
  unsigned iBodyParts;
  float fDecalRotation;
  unsigned char SubTex;
  bool bDecalLoaded, bFading;
  virtual void LoadGame(BGSLoadGameBuffer *);
};
// src: PC_PDB_2019 0x140732c30
void BSTempEffectGeometryDecal::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  BSTempEffect_LoadGame(this, apLoadGameBuffer);
  apLoadGameBuffer->LoadFormID(pCell);
  bInitialized = false;
  apLoadGameBuffer->LoadData(&pOrigin, sizeof(pOrigin));
  apLoadGameBuffer->LoadData(&pVector, sizeof(pVector));
  apLoadGameBuffer->LoadData(&fScale, sizeof(fScale));
  apLoadGameBuffer->LoadData(&kProjection, sizeof(kProjection));
  apLoadGameBuffer->LoadData(&iBodyParts, sizeof(iBodyParts));
  apLoadGameBuffer->LoadData(&fDecalRotation, sizeof(fDecalRotation));
  if (apLoadGameBuffer->GetVersion() >= 15)
    apLoadGameBuffer->LoadData(&SubTex, sizeof(SubTex));
  bool validTexture;
  apLoadGameBuffer->LoadData(&validTexture, sizeof(validTexture));
  if (validTexture) {
    unsigned dir, file, ext, loadLevel;
    bool isSRGB, isCubeMap;
    apLoadGameBuffer->LoadData(&dir, sizeof(dir));
    apLoadGameBuffer->LoadData(&file, sizeof(file));
    apLoadGameBuffer->LoadData(&ext, sizeof(ext));
    apLoadGameBuffer->LoadData(&loadLevel, sizeof(loadLevel));
    apLoadGameBuffer->LoadData(&isSRGB, sizeof(isSRGB));
    apLoadGameBuffer->LoadData(&isCubeMap, sizeof(isCubeMap));
    BSResource::ID resource(dir, file, ext);
    BSTextureDB_Request(&resource, &hBaseTexture, isCubeMap, loadLevel, 0, false,
                  isSRGB, true);
  }
  BSLoadGameAVObject(apLoadGameBuffer, spGeometry, true, true);
  if (spGeometry.ptr)
    spParent = spGeometry.ptr->m_pkParent;
  BSLoadGameAVObject(apLoadGameBuffer, spDecalParent, true, false);
  if (spGeometry.ptr && spDecalParent.ptr)
    (*reinterpret_cast<EffectVTable **>(this))->initialize(this);
  bDecalLoaded = true;
}
}   // namespace f4m_140732c30

// @f4 0x140732f30
// `anonymous namespace'::ShouldAddTriangle   bstempeffectgeometrydecal.cpp:167
namespace f4m_140732f40 {
typedef __m128 Vector;
typedef const Vector &VectorRef;

extern const Vector DAT_142c5b760;
extern const Vector DirectX_g_XMNegativeZero;
extern const Vector DirectX_g_XMFixUnsigned;
extern const __m128i DirectX_g_XMZero;

static inline Vector fromBits(const __m128i &v) { return reinterpret_cast<const Vector &>(v); }
static inline __m128i toBits(VectorRef v) { return reinterpret_cast<const __m128i &>(v); }
static inline Vector bitOr(Vector a, Vector b) { return fromBits(_mm_or_si128(toBits(a), toBits(b))); }
static inline Vector equalBits(VectorRef a, VectorRef b) { return fromBits(_mm_cmpeq_epi32(toBits(a), toBits(b))); }
static inline Vector flagBits(unsigned n) { return fromBits(_mm_set1_epi32(n)); }

static inline Vector selectMask(int a, int b, int c, int d) {
    return fromBits(_mm_cmpgt_epi32(_mm_set_epi32(d, c, b, a), DirectX_g_XMZero));
}
static inline Vector selectLanes(VectorRef a, VectorRef b, VectorRef mask) {
    Vector first = _mm_andnot_ps(mask, a);
    Vector second = _mm_and_ps(b, mask);
    return _mm_or_ps(first, second);
}
static inline Vector laneX(VectorRef v) { return _mm_shuffle_ps(v, v, 0); }
static inline Vector laneY(VectorRef v) { return _mm_shuffle_ps(v, v, 0x55); }
static inline Vector laneZ(VectorRef v) { return _mm_shuffle_ps(v, v, 0xaa); }
static inline Vector absolute(VectorRef v) { return _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), v), v); }

static inline Vector packAxis(VectorRef a, VectorRef b, VectorRef c) {
    Vector ab = selectLanes(a, b, selectMask(0, 1, 1, 1));
    return selectLanes(ab, c, selectMask(0, 0, 1, 1));
}
static inline bool hasDepth(__m128 flags, __m128 mask) {
    __m128 value = selectLanes(_mm_setzero_ps(), flags, mask);
    __m128 sign = _mm_and_ps(value, DirectX_g_XMNegativeZero);
    __m128 low = _mm_cvtepi32_ps(_mm_castps_si128(_mm_xor_ps(value, sign)));
    __m128 high = _mm_and_ps(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(sign), 31)), DirectX_g_XMFixUnsigned);
    __m128 number = _mm_mul_ps(_mm_add_ps(high, low), _mm_castsi128_ps(_mm_set1_epi32(0x3f800000)));
    int lanes = _mm_movemask_ps(_mm_cmpgt_ps(number, _mm_setzero_ps())) & 7;
    unsigned condition = lanes == 7 ? 128 : lanes == 0 ? 32 : 0;
    return (condition & 32) == 0;
}

// Test the three vertices against the planar bounds and depth threshold.
bool ShouldAddTriangle_f(VectorRef a, VectorRef b, VectorRef c) {
    const Vector bothX = flagBits(3);
    const Vector bothY = flagBits(12);
    Vector one = DAT_142c5b760;
    Vector zero = _mm_setzero_ps();
    Vector x = packAxis(laneX(a), laneX(b), laneX(c));
    Vector y = packAxis(laneY(a), laneY(b), laneY(c));
    Vector z = packAxis(laneZ(a), laneZ(b), laneZ(c));
    Vector left = _mm_cmplt_ps(x, zero);
    Vector bottom = _mm_cmplt_ps(y, zero);
    Vector right = _mm_cmpgt_ps(x, one);
    Vector top = _mm_cmpgt_ps(y, one);
    Vector outsideDepth = _mm_cmpgt_ps(absolute(z), _mm_set1_ps(0.05f));
    Vector rightFlag = selectLanes(zero, flagBits(2), right);
    Vector leftFlag = selectLanes(zero, flagBits(1), left);
    Vector xFlags = bitOr(leftFlag, rightFlag);
    Vector topFlag = selectLanes(zero, flagBits(8), top);
    Vector bottomFlag = selectLanes(zero, flagBits(4), bottom);
    Vector yFlags = bitOr(bottomFlag, topFlag);
    Vector depth = selectLanes(zero, flagBits(16), outsideDepth);
    Vector flags = bitOr(xFlags, yFlags);
    bool inside = hasDepth(equalBits(flags, zero), depth);
    Vector combined = bitOr(bitOr(laneY(flags), laneZ(flags)), laneX(flags));
    Vector yMask = _mm_and_ps(combined, bothY);
    Vector xMask = _mm_and_ps(combined, bothX);
    bool crossesX = hasDepth(fromBits(_mm_cmpeq_epi32(toBits(xMask), toBits(bothX))), depth);
    bool crossesY = hasDepth(fromBits(_mm_cmpeq_epi32(toBits(yMask), toBits(bothY))), depth);
    return inside | (crossesX | crossesY);
}
}   // namespace f4m_140732f40

// @f4 0x1407332a0
// <lambda_319744d88752a709e990baadc312d6a4>::operator()   bstempeffectgeometrydecal.cpp:577
namespace f4m_1407332b0 {
struct Uint16Table_1407332b0 {
    uint16_t* entries;                     
};

struct BufferRef_1407332b0 {
    uint8_t* data;                         
};

struct RecordRef_1407332b0 {
    uint8_t* records;                      
};

struct ModeConfig_1407332b0 {
    uint8_t unk00[0xc8];                   
    uint8_t mode;                          
};

struct RemapState_1407332b0 {
    Uint16Table_1407332b0* volatile sourceTable;
    Uint16Table_1407332b0* destTable;      
    uint32_t* outputCount;                 
    BufferRef_1407332b0* destBuffer;       
    uint16_t* nextIndex;                   
    uint32_t* recordSize;                  
    BufferRef_1407332b0* srcBuffer;        
    uint32_t* elementSize;                 
    uint32_t* extraOffset;                 
    ModeConfig_1407332b0* config;          
    RecordRef_1407332b0* recordRef;        
};

extern "C" const __declspec(align(16)) __m128 subTexMul;
extern "C" const __declspec(align(16)) __m128 subTexAdd1;
extern "C" const __declspec(align(16)) __m128 subTexAdd2;
extern "C" const __declspec(align(16)) __m128 subTexAdd3;

extern "C" uint16_t DirectX_PackedVector_XMConvertFloatToHalf(float value);
// src: PC_PDB_2019 0x1407332b0

// src: PC_PDB_2019 0x1407332b0
void lambda_319744d8_op_call(RemapState_1407332b0* state, uint16_t index)
{
    size_t byteOffset = (size_t)index * 2;
    uint16_t mapped = *(uint16_t*)((uint8_t*)state->sourceTable->entries + byteOffset);
    if (mapped != 0xffff)
    {
        state->destTable->entries[*state->outputCount] = mapped;
        ++*state->outputCount;
        return;
    }

    memcpy_s(state->destBuffer->data + (*state->nextIndex) * (*state->recordSize),
             *state->recordSize,
             state->srcBuffer->data + (*state->elementSize) * index,
             *state->recordSize);

    uint8_t* output = state->destBuffer->data + *state->extraOffset + (*state->nextIndex) * (*state->recordSize);

    uint8_t mode = state->config->mode;

    if (mode > 3)
    {
        const __m128* first = (const __m128*)(state->recordRef->records + (size_t)index * 16);
        *(uint16_t*)output = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(*first));
        uint16_t result = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(
            _mm_load_ss((const float*)((const uint8_t*)first + 4))));
        *(uint16_t*)(output + 2) = result;
    }
    else
    {
        const uint64_t* recs = (const uint64_t*)state->recordRef->records;
        __m128 values = *(__m128*)(recs + (size_t)index * 2);
        values = _mm_mul_ps(values, subTexMul);
        switch (mode)
        {
        case 1:
            values = _mm_add_ps(values, subTexAdd1);
            break;
        case 2:
            values = _mm_add_ps(values, subTexAdd2);
            break;
        case 3:
            values = _mm_add_ps(values, subTexAdd3);
            break;
        }
        *(uint16_t*)output = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(values));
        values = _mm_shuffle_ps(values, values, 0x55);
        *(uint16_t*)(output + 2) = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(values));
    }

    uint16_t* sourceEntries = state->sourceTable->entries;
    uint16_t current = *state->nextIndex;
    *((uint16_t*)((uintptr_t)sourceEntries + byteOffset)) = current;
    state->destTable->entries[*state->outputCount] = current;
    ++*state->outputCount;
    ++*state->nextIndex;
}
}   // namespace f4m_1407332b0

// @f4 0x140733490
// <lambda_984cb5f7ca9e1dc6a90c4fde6fd1366f>::operator()   bstempeffectgeometrydecal.cpp:631
namespace f4m_1407334a0 {
extern const __m128 DirectX_g_XMMask3;

struct BSGeometrySegmentData
{
    uint32_t GetStartIndex(uint32_t, uint32_t) const;
    uint32_t GetNumPrimitives(uint32_t, uint32_t) const;
};

struct GeometryDecalSegment_1407334a0
{
    BSGeometrySegmentData* segmentData;
};

struct GeometryDecalLambda_1407334a0
{
    GeometryDecalSegment_1407334a0* segment;
    const uint16_t** indices;
    const __m128** vertices;
    const __m128* normals;
    void* shouldAddContext;
    void* markContext;
    uint32_t** output;
    uint32_t* outputCount;

    void operator()(uint32_t aSegment, uint32_t aSubSegment) const;
};

bool ShouldAddTriangle_f(const float*, const float*, const float*);
void lambda_319744d8_op_call(void*, uint16_t);

inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 mul = _mm_mul_ps(a, b);
    __m128 shuf = _mm_shuffle_ps(mul, mul, 0x99);
    mul = _mm_add_ss(mul, shuf);
    shuf = _mm_shuffle_ps(shuf, shuf, 0x55);
    mul = _mm_add_ss(mul, shuf);
    return _mm_shuffle_ps(mul, mul, 0);
}

// src: PC_PDB_2019 0x1407334a0
void GeometryDecalLambda_1407334a0::operator()(uint32_t aSegment, uint32_t aSubSegment) const
{
    uint32_t start = segment->segmentData->GetStartIndex(aSegment, aSubSegment);
    uint32_t count = segment->segmentData->GetNumPrimitives(aSegment, aSubSegment);
    if (count != 0)
    {
        uint64_t remaining = count;
        __m128 zero = _mm_setzero_ps();
        uint32_t cursor = start;

        do
        {
            uint32_t first = (*indices)[cursor++];
            uint32_t second = (*indices)[cursor++];
            uint32_t third = (*indices)[cursor++];

            __m128 ab = _mm_sub_ps((*vertices)[second], (*vertices)[first]);
            __m128 ac = _mm_sub_ps((*vertices)[third], (*vertices)[first]);

            __m128 ab1 = _mm_shuffle_ps(ab, ab, 0xc9);
            __m128 ac1 = _mm_shuffle_ps(ac, ac, 0xd2);
            __m128 ab2 = _mm_shuffle_ps(ab1, ab1, 0xc9);
            __m128 ac2 = _mm_shuffle_ps(ac1, ac1, 0xd2);

            __m128 cross = _mm_mul_ps(ac1, ab1);
            cross = _mm_sub_ps(cross, _mm_mul_ps(ac2, ab2));
            cross = _mm_and_ps(cross, DirectX_g_XMMask3);
            __m128 dot = Dot3(cross, *normals);
            __m128 mask = _mm_cmplt_ps(dot, zero);

            if ((_mm_movemask_ps(mask) & 7) == 7)
            {
                const __m128* triVerts = *(const __m128**)shouldAddContext;
                if (ShouldAddTriangle_f((const float*)&triVerts[first],
                                  (const float*)&triVerts[second],
                                  (const float*)&triVerts[third]))
                {
                    lambda_319744d8_op_call(markContext, (uint16_t)first);
                    lambda_319744d8_op_call(markContext, (uint16_t)second);
                    lambda_319744d8_op_call(markContext, (uint16_t)third);

                    uint32_t packed = (uint32_t)(uint8_t)aSubSegment;
                    packed |= (uint32_t)(uint8_t)aSegment << 8;
                    packed <<= 8;

                    uint32_t* out = *output;
                    out[*outputCount] = packed;
                    ++*outputCount;
                }
            }
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_1407334a0

// @f4 0x140733640
// <lambda_b2683a3f45f62f964497ef8a6a26c731>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140733650 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b2683a3f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140733650

// @f4 0x1407336c0
// <lambda_9af16878eee4e1d130da4514c0bed04b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407336d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9af16878_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407336d0

// @f4 0x140733750
// <lambda_34b05dac7aabff8b2f4aa0d0b878cd43>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140733760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_34b05dac_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140733760

// @f4 0x1407337a0
// <lambda_34b05dac7aabff8b2f4aa0d0b878cd43>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407337b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_34b05dac(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407337b0

// @f4 0x140733820
// <lambda_b932c5681b70b04849c85b5f9c4a0eef>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140733830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b932c568_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140733830

// @f4 0x140733840
// <lambda_b932c5681b70b04849c85b5f9c4a0eef>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140733850 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b932c568(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140733850

// @f4 0x1407338b0
// BSLoadGameAVObject<BSTriShape>   bgssaveloadglobalfunc.h:40
namespace f4m_1407338c0 {
class NiAVObject
{
public:
    virtual ~NiAVObject();
};

class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();
};

class BSTriShape : public BSGeometry
{
public:
    virtual ~BSTriShape();
};

bool BSLoadGameAVObject_f(void* source, NiAVObject** object);

// Looks up an object and returns it as a BSTriShape when it is one.
bool BSLoadGameAVObject_2(void* source, BSTriShape** shape)
{
    NiAVObject* object = 0;
    bool result = BSLoadGameAVObject_f(source, &object);
    *shape = dynamic_cast<BSTriShape*>(object);
    return result;
}
}   // namespace f4m_1407338c0

// @f4 0x140733910
// BSLoadGameAVObject<BSTriShape>   bgssaveloadglobalfunc.h:55
namespace f4m_140733920 {
// Loads a scene object from a save-game buffer through the untyped loader and keeps it in the caller's smart pointer
// only when it is a BSTriShape (an object of another type leaves the pointer empty); answers the loader's result.
// Names from the PDB (src: PDB 1.10.155): BSLoadGameAVObject (the template and the untyped overload, in a comment),
// BGSLoadGameBuffer, NiPointer with m_pObject, NiRefObject with m_uiRefCount and DeleteThis; class names also from
// RTTI. The Ni types are private stand-ins until include/ has them.

class BGSLoadGameBuffer;   // src: RTTI

// src: RTTI; members and slots from PDB 1.10.155
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject {};      // src: RTTI
class NiObjectNET : public NiObject {};      // src: RTTI
class NiAVObject : public NiObjectNET {};    // src: RTTI
class BSGeometry : public NiAVObject {};     // src: RTTI
class BSTriShape : public BSGeometry {};     // src: RTTI

// src: PDB 1.10.155 (member name)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// BSLoadGameAVObject, the untyped loader (src: PDB 1.10.155)
bool BSLoadGameAVObject_f(BGSLoadGameBuffer* buffer, NiAVObject*& object, bool ignoreDecal, bool ignoreSkinnedDecal);

// src: PDB 1.10.155 (function template name)
template <class T>
bool BSLoadGameAVObject(BGSLoadGameBuffer* buffer, NiPointer<T>& object, bool ignoreDecal, bool ignoreSkinnedDecal)
{
    NiAVObject* loaded = 0;
    bool result = BSLoadGameAVObject_f(buffer, loaded, ignoreDecal, ignoreSkinnedDecal);
    object = dynamic_cast<T*>(loaded);
    return result;
}

template bool BSLoadGameAVObject<BSTriShape>(BGSLoadGameBuffer* buffer, NiPointer<BSTriShape>& object, bool ignoreDecal,
                                             bool ignoreSkinnedDecal);
}   // namespace f4m_140733920

// @f4 0x140733990
// BSLoadGameAVObject<NiNode>   bgssaveloadglobalfunc.h:40
namespace f4m_1407339a0 {
extern "C" void* DAT_1436d8a40;
extern "C" void* DAT_1436d89f0;
extern "C" void* RTDynamicCast(void* obj, void* typeSrc, void* typeDst, void* typeNiNode, int flags);
extern "C" bool BSLoadGameAVObject_f(void* self, void** out);

extern "C" bool BSLoadGameAVObject_3(void* self, void** out)
{
    void* obj = nullptr;
    bool result = BSLoadGameAVObject_f(self, &obj);
    void* casted = RTDynamicCast(obj, nullptr, &DAT_1436d89f0, &DAT_1436d8a40, 0);
    *out = casted;
    return result;
}
}   // namespace f4m_1407339a0

// @f4 0x1407339f0
// BSLoadGameAVObject<NiNode>   bgssaveloadglobalfunc.h:55
namespace f4m_140733a00 {
// Reference-counted engine object.  src: RTTI
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;  // 0x08
};

class NiObject : public NiRefObject
{
};

// Scene graph object.  src: RTTI
class NiAVObject : public NiObject
{
};

// Scene graph node.  src: RTTI
class NiNode : public NiAVObject
{
};

// Counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* object;
};

struct ModelSource;

bool BSLoadGameAVObject_f(ModelSource* source, NiAVObject** object);

// Loads the source's 3D and keeps it when it is a node; returns whether loading worked.
bool BSLoadGameAVObject_4(ModelSource* source, NiPointer<NiNode>* node)
{
    NiAVObject* object = 0;
    bool loaded = BSLoadGameAVObject_f(source, &object);
    *node = dynamic_cast<NiNode*>(object);
    return loaded;
}
}   // namespace f4m_140733a00

// @f4 0x140733a70
// BSTEAutoScrapPtr<unsigned char>::BSTEAutoScrapPtr<unsigned char>   bstempeffectgeometrydecal.cpp:66
namespace f4m_140733a80 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct Holder_140733a80
{
    void* block;
};

Holder_140733a80* BSTEAutoScrapPtr_ctor(Holder_140733a80* self, uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    self->block = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), size, 0x10);
    return self;
}
}   // namespace f4m_140733a80

// @f4 0x140733ad0
// BSTEAutoScrapPtr<unsigned short>::BSTEAutoScrapPtr<unsigned short>   bstempeffectgeometrydecal.cpp:66
namespace f4m_140733ae0 {
class MemoryManager;
class ScrapHeap;
uint8_t * BSTEAutoScrapPtr_ctor_2(uint8_t *self,uint32_t a1);
class MemoryManager {
    friend uint8_t * BSTEAutoScrapPtr_ctor_2(uint8_t *self,uint32_t a1);
public:
    ScrapHeap * GetThreadScrapHeap();
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class ScrapHeap {
public:
    void * Allocate(unsigned __int64, unsigned __int64);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

uint8_t * BSTEAutoScrapPtr_ctor_2(uint8_t *self,uint32_t a1)
{
    uint8_t *v1;

    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v1 = ((uint8_t *)(((ScrapHeap *)((((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->GetThreadScrapHeap())))))->Allocate((uint64_t)a1 * 2, 0x10)));
    *(uint8_t **)self = v1;
    return self;
}
}   // namespace f4m_140733ae0

// @f4 0x140733b30
// BSTEAutoScrapPtr<unsigned int>::BSTEAutoScrapPtr<unsigned int>   bstempeffectgeometrydecal.cpp:66
namespace f4m_140733b40 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

struct Holder_140733b40
{
    void* block;
};

Holder_140733b40* BSTEAutoScrapPtr_ctor_3(Holder_140733b40* self, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    self->block = ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count << 2, 0x10);
    return self;
}
}   // namespace f4m_140733b40

// @f4 0x140733b90
// BSTEAutoScrapPtr<__m128>::BSTEAutoScrapPtr<__m128>   bstempeffectgeometrydecal.cpp:66
namespace f4m_140733ba0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

struct Holder_140733ba0
{
    void* block;
};

Holder_140733ba0* BSTEAutoScrapPtr_ctor_4(Holder_140733ba0* self, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    self->block = ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count << 4, 0x10);
    return self;
}
}   // namespace f4m_140733ba0

// @f4 0x140733bf0
// ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>::ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>   bstempeffect.h:89
namespace f4m_140733c00 {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char DAT_142cfd788[];

uint64_t ConcreteTempEffectFactory_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfd788);
    ITempEffectFactory_RegisterFactory(3, arg1);
    return arg1;
}
}   // namespace f4m_140733c00

// @f4 0x140733c20
// BSTEAutoScrapPtr<unsigned char>::~BSTEAutoScrapPtr<unsigned char>   bstempeffectgeometrydecal.cpp:67
namespace f4m_140733c30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_dtor(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace f4m_140733c30

// @f4 0x140733c70
// BSTEAutoScrapPtr<unsigned short>::~BSTEAutoScrapPtr<unsigned short>   bstempeffectgeometrydecal.cpp:67
namespace f4m_140733c80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_dtor_2(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace f4m_140733c80

// @f4 0x140733cc0
// BSTEAutoScrapPtr<unsigned int>::~BSTEAutoScrapPtr<unsigned int>   bstempeffectgeometrydecal.cpp:67
namespace f4m_140733cd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_dtor_3(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace f4m_140733cd0

// @f4 0x140733d10
// BSTEAutoScrapPtr<__m128>::~BSTEAutoScrapPtr<__m128>   bstempeffectgeometrydecal.cpp:67
namespace f4m_140733d20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_dtor_4(void* const* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace f4m_140733d20

// @f4 0x140733d60
// ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>::~ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>   bstempeffect.h:96
namespace f4m_140733d70 {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char DAT_142cfd788[];
extern unsigned char DAT_142c5afb8[];

uint64_t ConcreteTempEffectFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfd788);
    ITempEffectFactory_UnregisterFactory(3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140733d70

// @f4 0x140733e00
// ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>::`scalar deleting destructor'
namespace f4m_140733e10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfd788[];
extern unsigned char DAT_1438cc980[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfd788;
    ITempEffectFactory_UnregisterFactory(3, apArg2);
    apArg1->m0 = DAT_142c5afb8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140733e10

// @f4 0x140733e70
// BSTempEffectGeometryDecal::`scalar deleting destructor'
namespace f4m_140733e80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTempEffectGeometryDecal_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectGeometryDecal_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTempEffectGeometryDecal_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140733e80

// @f4 0x140733ed0
// ConcreteTempEffectFactory<BSTempEffectGeometryDecal,3>::Create   bstempeffect.h:104
namespace f4m_140733ee0 {
class MemoryManager;
class BSTempEffectGeometryDecal;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTempEffectGeometryDecal* BSTempEffectGeometryDecal_ctor(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTempEffectGeometryDecal* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTempEffectGeometryDecal* ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xd0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSTempEffectGeometryDecal_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140733ee0

// @f4 0x140733f30
// BSTempEffectGeometryDecal::GetRTTI   bstempeffectgeometrydecal.h:120
namespace f4m_140733f40 {
struct NiRTTI;
extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;

class BSTempEffectGeometryDecal {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectGeometryDecal::GetRTTI() const
{
    return &BSTempEffectGeometryDecal_ms_RTTI;
}
}   // namespace f4m_140733f40

// @f4 0x140733f40
// BSTempEffectGeometryDecal::GetType   bstempeffectgeometrydecal.h:143
namespace f4m_140733f50 {
// src: RTTI .?AVBSTempEffectGeometryDecal@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectGeometryDecal {
public:
    virtual uint32_t BSTempEffectGeometryDecal_GetType();  // vtable slot 47
};

// Returns the constant 3 for this class.
uint32_t BSTempEffectGeometryDecal::BSTempEffectGeometryDecal_GetType()
{
    return 3;
}
}   // namespace f4m_140733f50

// @f4 0x140733f50
// FixedStrings::QDecal   globalfunc.h:556
namespace f4m_140733f60 {
// src: reasoned name

extern unsigned char FixedStrings_strDecal[];

void* FixedStrings_QDecal()
{
    return FixedStrings_strDecal;
}
}   // namespace f4m_140733f60

// @f4 0x140733f60
// BSEffectShaderProperty::SetClampMode   bseffectshaderproperty.h:148
namespace f4m_140733f70 {
struct Inner_140733f70 {
    char pad[0xb4];
    uint8_t value;
};

struct Obj_140733f70 {
    char pad[0x58];
    Inner_140733f70* inner;
    void BSEffectShaderProperty_SetClampMode(uint8_t v);
};

void Obj_140733f70::BSEffectShaderProperty_SetClampMode(uint8_t v) {
    inner->value = v;
}
}   // namespace f4m_140733f70

// @f4 0x140733f70
// NiAVObject::SetWorldScale   niavobject.inl:303
namespace f4m_140733f80 {
void NiAVObject_SetWorldScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xac) = value;
}
}   // namespace f4m_140733f80

// @f4 0x140733f80
// DirectX::XMConvertVectorUIntToFloat   directxmathconvert.inl:124
namespace f4m_140733f90 {
// src: PC_PDB_2019 0x140733f90, DirectXMath (DirectXMathConvert.inl), XMConvertVectorUIntToFloat

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

extern const __m128 DirectX_g_XMNegativeZero;   // g_XMNegativeZero
extern const __m128 DirectX_g_XMFixUnsigned;   // g_XMFixUnsigned

namespace DirectX
{
    XMVECTOR XMConvertVectorUIntToFloat(FXMVECTOR VUInt, unsigned int DivExponent)
    {
        // For the values that are higher than 0x7FFFFFFF, a fixup is needed
        XMVECTOR vMask = _mm_and_ps(VUInt, DirectX_g_XMNegativeZero);
        // Force all values positive
        XMVECTOR vResult = _mm_xor_ps(VUInt, vMask);
        // Convert to floats
        vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
        // Convert 0x80000000 -> 0xFFFFFFFF
        __m128i iMask = _mm_srai_epi32(_mm_castps_si128(vMask), 31);
        // For only the ones that are too big, add the fixup
        vMask = _mm_and_ps(_mm_castsi128_ps(iMask), DirectX_g_XMFixUnsigned);
        vResult = _mm_add_ps(vResult, vMask);
        // Apply the divisor 2^-DivExponent
        unsigned int uScale = 0x3F800000U - (DivExponent << 23);
        // Splat
        iMask = _mm_set1_epi32(uScale);
        vResult = _mm_mul_ps(vResult, _mm_castsi128_ps(iMask));
        return vResult;
    }
}
}   // namespace f4m_140733f90

// @f4 0x140733fc0
// DirectX::XMLoadFloat3   directxmathconvert.inl:518
namespace f4m_140733fd0 {
// src: Gamebryo NiPoint3
struct NiPoint3_140733fd0
{
    float x, y, z;
};

// Reasoned: a point loaded into a vector (x, y, z, 0).
__m128 DirectX_XMLoadFloat3(const NiPoint3_140733fd0& p)
{
    __m128 xy = _mm_unpacklo_ps(_mm_load_ss(&p.x), _mm_load_ss(&p.y));
    return _mm_movelh_ps(xy, _mm_load_ss(&p.z));
}
}   // namespace f4m_140733fd0

// @f4 0x140733fe0
// DirectX::XMMatrixAffineTransformation2D   directxmathmatrix.inl:1832
namespace f4m_140733ff0 {
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
#define XMMatrixAffineTransformation2D XMMatrixAffineTransformation2D_header
#undef XMMatrixAffineTransformation2D

// src: PC_PDB_2019 0x140733ff0
// src: DirectXMath (Windows 8 SDK) DirectXMathMatrix.inl, XMMatrixAffineTransformation2D (MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORI32 DirectX_g_XMSelect1100;   // g_XMSelect1100
extern const XMVECTORI32 DirectX_g_XMMaskX;   // g_XMMaskX
extern const XMVECTORI32 DirectX_g_XMMaskY;   // g_XMMaskY
extern const XMVECTORI32 DirectX_g_XMMaskZ;   // g_XMMaskZ
extern const XMVECTORF32 DirectX_g_XMIdentityR3;   // g_XMIdentityR3
extern const XMVECTORF32 DirectX_g_XMOne;   // g_XMOne
extern const XMVECTORF32 DirectX_g_XMIdentityR2;   // g_XMIdentityR2
extern const XMVECTORF32 DirectX_g_XMNegateX;   // g_XMNegateX

static inline XMMATRIX ScalingFromVector(FXMVECTOR Scale)
{
    XMMATRIX M;
    M.r[0] = _mm_and_ps(Scale, DirectX_g_XMMaskX);
    M.r[1] = _mm_and_ps(Scale, DirectX_g_XMMaskY);
    M.r[2] = _mm_and_ps(Scale, DirectX_g_XMMaskZ);
    M.r[3] = DirectX_g_XMIdentityR3.v;
    return M;
}

static inline XMMATRIX RotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = XM_PERMUTE_PS(vCos, _MM_SHUFFLE(3,2,0,1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2.v;
    M.r[3] = DirectX_g_XMIdentityR3.v;
    return M;
}

namespace DirectX
{

XMMATRIX XMMatrixAffineTransformation2D(FXMVECTOR Scaling, FXMVECTOR RotationOrigin, float Rotation, FXMVECTOR Translation)
{
    XMVECTOR VScaling        = XMVectorSelect(DirectX_g_XMOne.v, Scaling, DirectX_g_XMSelect1100.v);
    XMMATRIX MScaling        = ScalingFromVector(VScaling);
    XMVECTOR VRotationOrigin = XMVectorSelect(DirectX_g_XMSelect1100.v, RotationOrigin, DirectX_g_XMSelect1100.v);
    XMMATRIX MRotation       = RotationZ(Rotation);
    XMVECTOR VTranslation    = XMVectorSelect(DirectX_g_XMSelect1100.v, Translation, DirectX_g_XMSelect1100.v);

    XMMATRIX M;
    M      = MScaling;
    M.r[3] = XMVectorSubtract(M.r[3], VRotationOrigin);
    M      = XMMatrixMultiply(M, MRotation);
    M.r[3] = XMVectorAdd(M.r[3], VRotationOrigin);
    M.r[3] = XMVectorAdd(M.r[3], VTranslation);
    return M;
}

}
}   // namespace f4m_140733ff0

// @f4 0x140734210
// DirectX::PackedVector::XMStoreHalf2   directxpackedvector.inl:1392
namespace f4m_140734220 {
struct Vec { float x, y, z, w; };

extern "C" uint16_t DirectX_PackedVector_XMConvertFloatToHalf(float f);

void DirectX_PackedVector_XMStoreHalf2(uint16_t* out, Vec* v)
{
    __m128 v0 = _mm_load_ps(&v->x);
    out[0] = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(v0));
    __m128 v1 = _mm_load_ss(&v->y);
    out[1] = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(v1));
}
}   // namespace f4m_140734220

// @f4 0x142a63f00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a63f10 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a63f10

// @f4 0x142a63f10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a63f20 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a63f20

// @f4 0x142a63f20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a63f30 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a63f30

// @f4 0x142a63f30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a63f40 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a63f40

// @f4 0x142a63f40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a63f50 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a63f50

// @f4 0x142a63f50
// `dynamic initializer for 'BSTempEffectGeometryDecal::ms_RTTI''   bstempeffectgeometrydecal.cpp:55
namespace f4m_142a63f60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectGeometryDecal_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectGeometryDecal type by name.  src: STRING "BSTempEffectGeometryDecal"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectGeometryDecal_ms_RTTI, "BSTempEffectGeometryDecal", &BSTempEffect_ms_RTTI);
}
}   // namespace f4m_142a63f60

// @f4 0x142a63f70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a63f80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a63f80

// @f4 0x142a63fe0
// `dynamic initializer for 'sSkinnedDecalTempEffectFactory''   bstempeffectgeometrydecal.cpp:58
namespace f4m_142a63ff0 {
extern unsigned char sSkinnedDecalTempEffectFactory_f[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sSkinnedDecalTempEffectFactory();

void init_sSkinnedDecalTempEffectFactory()
{
    ITempEffectFactory_RegisterFactory(3, sSkinnedDecalTempEffectFactory_f);
    atexit_f(destroy_sSkinnedDecalTempEffectFactory);
}
}   // namespace f4m_142a63ff0

// @f4 0x142bbd3d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbd3e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbd3e0

// @f4 0x142bbd3e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbd3f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbd3f0

// @f4 0x142bbd3f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbd400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbd400

// @f4 0x142bbd400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbd410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbd410

// @f4 0x142bbd410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbd420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbd420

// @f4 0x142bbd460
// `dynamic atexit destructor for 'sSkinnedDecalTempEffectFactory''
namespace f4m_142bbd470 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfd788[];
extern void* sSkinnedDecalTempEffectFactory_f;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* destroy_sSkinnedDecalTempEffectFactory()
{
    sSkinnedDecalTempEffectFactory_f = DAT_142cfd788;
    ITempEffectFactory_UnregisterFactory(3);
    sSkinnedDecalTempEffectFactory_f = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bbd470
