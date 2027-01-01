#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141daae20
// BSClothUtils::CreateClothFor3d   bsclothutils.cpp:2445
namespace f4m_141daae30 {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

extern BSFixedString BSClothExtraData_ExtraDataStr; // cloth extra-data name

class NiObject {
public:
    NiObject* Clone();
};

class NiExtraData : public NiObject {};

class NiTransform;

class NiAVObject;

class BSClothExtraData : public NiExtraData {
public:
    bool CreateInstance(NiAVObject& arCloth3d, const NiTransform& arRootTransf, NiAVObject* apModelRoot);
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
    bool RemoveExtraData(const BSFixedString& arKey);
    bool AddExtraData(NiExtraData* apExtra);
};

class NiAVObject : public NiObjectNET {};

// Visitor state handed to the cloth bone-update walk.
struct ClothUpdateFunctor {
    bool bFound;
};

void BSVisit_TraverseScenegraphGeometries(NiAVObject* apObject, ClothUpdateFunctor* apFunctor);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

namespace BSClothUtils {

// src: PC_PDB_2019 0x141daae30
BSClothExtraData* CreateClothFor3d(NiAVObject& arCloth3d, const char* apModelPath, const NiTransform& arRootTransf, NiAVObject* apModelRoot) {
    AllocationContextScope scope;
    scope.Enter(50);
    BSClothExtraData* pClothData = static_cast<BSClothExtraData*>(arCloth3d.GetExtraData(BSClothExtraData_ExtraDataStr));
    if (pClothData) {
        pClothData = static_cast<BSClothExtraData*>(pClothData->Clone());
        arCloth3d.RemoveExtraData(BSClothExtraData_ExtraDataStr);
        arCloth3d.AddExtraData(pClothData);
        pClothData->CreateInstance(arCloth3d, arRootTransf, apModelRoot);
        ClothUpdateFunctor functor = {};
        BSVisit_TraverseScenegraphGeometries(&arCloth3d, &functor);
    }
    scope.Leave();
    return pClothData;
}

}
}   // namespace f4m_141daae30

// @f4 0x141daaef0
// BSClothUtils::CacheCurrentAVObjectName   bsclothutils.cpp:2501
namespace f4m_141daaf00 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char CachedNameExtraDataNameSC_f[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NiStringExtraData_ctor(unsigned __int64, void*);
void NiExtraData_SetName(unsigned __int64, void*);
void NiObjectNET_AddExtraData(Object*, unsigned __int64);

void BSClothUtils_CacheCurrentAVObjectName(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = NiStringExtraData_ctor(r1, &apThis->k10);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	NiExtraData_SetName(v0, CachedNameExtraDataNameSC_f);
	NiObjectNET_AddExtraData(apThis, v0);
}
}   // namespace f4m_141daaf00

// @f4 0x141daaf80
// BSClothUtils::RemoveClothFromWorld   bsclothutils.cpp:2512
namespace f4m_141daaf90 {
void BSVisit_TraverseScenegraphAVObjects(void* apThis, bool** appResult);

bool BSClothUtils_RemoveClothFromWorld(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphAVObjects(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_141daaf90

// @f4 0x141daafb0
// BSClothUtils::Teleport   bsclothutils.cpp:2533
namespace f4m_141daafc0 {
__declspec(align(16)) struct Bounds {
    uint8_t data[0x30];
};

struct Child;

struct Node {
    uint8_t pad0[0x40];
    Child** children;
    int32_t count;
};

void hclCharacterUtils_teleport(Node* node, void* a, void* b, Bounds* out, uint8_t flag);
void BSClothUtils_BSTransformSet_Teleport(Child* child, Bounds* bounds, void* arg);

void BSClothUtils_Teleport(Node* node, void* a, void* b, void* arg, Bounds* result)
{
    Bounds bounds;
    hclCharacterUtils_teleport(node, a, b, &bounds, 1);
    Child** it = node->children;
    Child** end = it + node->count;
    for (; it != end; ++it) {
        BSClothUtils_BSTransformSet_Teleport(*it, &bounds, arg);
    }
    if (result) {
        *result = bounds;
    }
}
}   // namespace f4m_141daafc0

// @f4 0x141dab2d0
// BSClothUtils::BSInstantiationInput::BSInstantiationInput   bsclothutils.cpp:2724
namespace f4m_141dab2e0 {
struct FUN_141dab2e0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[0x30];
    uint8_t unk50[0x0c];
    uint32_t unk5c;
};

extern "C" FUN_141dab2e0_Struct* BSClothUtils_BSInstantiationInput_ctor(FUN_141dab2e0_Struct* self, uint64_t a2, uint64_t a3, uint64_t a4, const uint8_t* src)
{
    self->unk00 = 0;
    self->unk08 = a2;
    self->unk10 = a3;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20 + 0x10), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20 + 0x20), v2);
    self->unk5c = 0x3F800000U;
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x30));
    self->unk00 = a4;
    _mm_store_ps(reinterpret_cast<float*>(self->unk50), v3);
    return self;
}
}   // namespace f4m_141dab2e0

// @f4 0x141dab320
// BSClothUtils::BSInstantiationUtil::BSInstantiationUtil   bsclothutils.cpp:2602
namespace f4m_141dab330 {
class NiAVObject;
struct hclInstantiationOutput;

// src: PDB 1.10.155
// Base of the free-list arena; only its address is passed on here.
struct BSTObjectArenaScrapAllocBase
{
    unsigned int uiTotalSize;            // 0x00
    unsigned int uiUsedSize;             // 0x04
};

void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* apArena);

namespace BSClothUtils
{

struct BSInstantiationInput;

class BSInstantiationUtil
{
public:
    // src: PC_PDB_2019 0x141dab330
    BSInstantiationUtil(NiAVObject* apCloth3d, BSInstantiationInput& arInput, hclInstantiationOutput& arOutput) throw();
    virtual ~BSInstantiationUtil() throw();

    // src: PDB 1.10.155
    unsigned int m_memSizeAndRefCount;   // 0x08
    BSInstantiationInput* m_input;       // 0x10
    hclInstantiationOutput* m_output;    // 0x18
    NiAVObject* pCloth3d;                // 0x20

    // Scrapped arena plus the mesh free list that uses it.
    struct Mesh
    {
        BSTObjectArenaScrapAllocBase allocState;  // 0x28
        void* pHead;                              // 0x30
        void** ppTail;                            // 0x38
        void* pCurr;                              // 0x40
        void* pAvail;                             // 0x48
        void* pCurrAddPos;                        // 0x50
        void* pCurrHeadPos;                       // 0x58
        unsigned int Size;                        // 0x60
    };

    Mesh MeshA;                          // 0x28
};

}

BSClothUtils::BSInstantiationUtil::BSInstantiationUtil(NiAVObject* apCloth3d, BSClothUtils::BSInstantiationInput& arInput, hclInstantiationOutput& arOutput) throw()
{
    Mesh* mesh = &MeshA;

    m_memSizeAndRefCount = 0xFFFF0001;
    m_input = &arInput;
    m_output = &arOutput;
    pCloth3d = apCloth3d;
    BSTObjectArenaScrapAllocBase_ctor(&mesh->allocState);
    mesh->pCurr = nullptr;
    mesh->pAvail = nullptr;
    mesh->pHead = nullptr;
    mesh->ppTail = &mesh->pHead;
    mesh->pCurrAddPos = nullptr;
    mesh->pCurrHeadPos = nullptr;
    mesh->Size = 0;
}
}   // namespace f4m_141dab330

// @f4 0x141dab390
// BSClothUtils::BSInstantiationUtil::getUserDisplayBuffer   bsclothutils.cpp:2606
namespace f4m_141dab3a0 {
void BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();

void BSClothUtils_BSInstantiationUtil_getUserDisplayBuffer(void)
{
    BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();
    return;
}
}   // namespace f4m_141dab3a0

// @f4 0x141dab3a0
// BSClothUtils::BSInstantiationUtil::getUserStaticBuffer   bsclothutils.cpp:2612
namespace f4m_141dab3b0 {
void BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();

void BSClothUtils_BSInstantiationUtil_getUserStaticBuffer(void)
{
    BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();
    return;
}
}   // namespace f4m_141dab3b0

// @f4 0x141dab3b0
// BSClothUtils::BSInstantiationUtil::instantiate   bsclothutils.cpp:2617
namespace f4m_141dab3c0 {
void BSClothUtils_BSInstantiationUtil_instantiateTransformSet(void*);
void hclInstantiationUtil_instantiateBuffers(void*);

void BSClothUtils_BSInstantiationUtil_instantiate(void* apArg1)
{
    hclInstantiationUtil_instantiateBuffers(apArg1);
    BSClothUtils_BSInstantiationUtil_instantiateTransformSet(apArg1);
}
}   // namespace f4m_141dab3c0

// @f4 0x141dab710
// BSClothUtils::BSInstantiationUtil::instantiateBSTriShapeBuffer   bsclothutils.cpp:2668
namespace f4m_141dab720 {
struct vc0 {
    virtual void s0();
    virtual __int64 s1(int);
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned char hkMemoryRouter_s_memoryRouter[];
void BSTArrayBase_ctor(__int64);
void BSTObjectArena_ForEach(__int64, __int64);
void BSVisit_TraverseScenegraphGeometries_2(__int64, __int64);
void BSVisit_TraverseScenegraphGeometries_3(__int64, __int64);
__int64 BSClothUtils_BSTriShapeBuffer_ctor(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve(__int64);

__int64 BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer(__int64 a0, __int64 a1)
{
    struct { __int64 q[4]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v_lh0;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1027;
    __int64 v_lh2;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1045;
    __int64 v1046;
    __int64 v1051;
    __int64 v1060;
    __int64 v1061;
    __int64 v1075;
    __int64 v1076;
    unsigned int v1090;
    __int64 v1095;
    __int64 v1096;
    __int64 v1097;
    unsigned int v1098;
    void* v1103;
    unsigned int v1112;
    __int64 v1113;
    __int64 v1114;
    __int64 v1119;
    __int64 v1128;
    __int64 v1129;
    __int64 v1130;
    __int64 v1135;
    __int64 v1144;
    v1005 = (__int64)((__int64)(a0) + (__int64)40);
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1007);
    (&lframe.q[1])[0] = (__int64)((__int64)(a1));
    v_lh0 = (__int64)(v1010);
    BSTObjectArena_ForEach((__int64)(v1011), (__int64)(v1009));
    v1025 = (__int64)(v_lh0);
    if (v1025 == (__int64)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1006) + 16));
        v_lh1 = (__int64)(v1010);
        v1027 = (__int64)(v1026 & (__int64)(-2));
        v_lh2 = (__int64)(v1027);
        if (v1027 != (__int64)0) {
            v1028 = (__int64)(*(__int64*)((char*)(v1008) + 32));
            v1029 = (__int64)((__int64)&v_lh2);
            v1030 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
            v1031 = (__int64)((__int64)&v_lh1);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
            BSVisit_TraverseScenegraphGeometries_2((__int64)(v1028), (__int64)(v1030));
            v1045 = (__int64)(v_lh1);
            if (v1045 != (__int64)0) {
                v1046 = (__int64)(v1005);
                v1051 = (__int64)BSTObjectArena_Reserve((__int64)(v1046));
                v1060 = (__int64)(v1051);
                if (v1051 != (__int64)0) {
                    v1061 = (__int64)(v1051 + (__int64)32);
                    *(__int64*)((char*)(v1051) + 8) = (__int64)(v1010);
                    *(__int64*)((char*)(v1051) + 16) = (__int64)(v1010);
                    *(int*)((char*)(v1051) + 24) = (int)((unsigned int)(v1010));
                    BSTArrayBase_ctor((__int64)(v1061));
                } else {
                    v1060 = (__int64)(v1010);
                }
                v1075 = (__int64)((__int64)&lframe + (__int64)16);
                v1076 = (__int64)(v1045);
                v_lh0 = (__int64)(v1060);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1060);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
                BSVisit_TraverseScenegraphGeometries_3((__int64)(v1076), (__int64)(v1075));
            }
            v1025 = (__int64)(v_lh0);
            if (v1025 != (__int64)0) goto L141dab805;
        }
        v1090 = (unsigned int)((unsigned int)0);
        return (__int64)((int)(v1090));
    }
    L141dab805:;
    v1095 = (unsigned int)(*(int*)((char*)(v1006) + 28));
    v1096 = (__int64)(*(__int64*)((char*)(v1025) + 16));
    v1097 = (__int64)(*(__int64*)((char*)(v1096) + (v1095)*8));
    v1098 = (unsigned int)((int)(*(int*)hkMemoryRouter_s_memoryRouter));
    v1103 = TlsGetValue(v1098);
    v1112 = (unsigned int)((int)320);
    v1113 = (__int64)(*(__int64*)((char*)v1103 + 88));
    v1114 = (__int64)(*(__int64*)(v1113));
    v1119 = (__int64)((vc0*)(v1113))->s1((int)((int)(v1112)));
    if (v1119 != (__int64)0) {
        v1128 = (__int64)(v1006);
        v1129 = (__int64)(v1097);
        v1130 = (__int64)(v1119);
        v1135 = (__int64)BSClothUtils_BSTriShapeBuffer_ctor((__int64)(v1130), (__int64)(v1129), (__int64)(v1128));
        v1010 = (__int64)(v1135);
    }
    v1144 = (__int64)(v1010);
    return (__int64)(v1144);
}
}   // namespace f4m_141dab720

// @f4 0x141dad370
// BSClothUtils::BSTransformSet::Teleport   bsclothutils.cpp:1765
#pragma push_macro("g_vectorfConstants")
namespace f4m_141dad380 {
#define g_vectorfConstants g_vectorfConstants_f

class hkBitField {
public:
  hkArray<hkUint32> m_words;
  int m_numBits;
  bool get(int i) const { return (m_words[hkLong(i) >> 5] >> (i & 31)) & 1; }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  struct iterator {
    T *p;
    iterator(T *v) : p(v) {}
    T &operator*() const { return *p; }
    iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const iterator &other) const { return p != other.p; }
  };
  iterator begin() { return empty() ? 0 : static_cast<T *>(data); }
  iterator end() { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class hclTransformSet : public hkReferencedObject {
public:
  hkArray<hkMatrix4f> m_transforms, m_inverseTransposes;
};
class hclSimClothData {
public:
  struct OverridableSimulationInfo {
    char settings[0x1e];
    hkBool m_transferMotionEnabled;
  };
  char data[0x150];
  struct TransferMotionData {
    unsigned m_transformSetIndex, m_transformIndex;
  } m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
  const hclSimClothData *m_simClothData;
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
};
class hclClothInstance {
public:
  char data[0x20];
  hkArray<hclSimClothInstance *> m_simClothInstances;
};
namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
  struct DeformationBone {
    hkQsTransformf PreviousStepTransform;
    unsigned uiBoneIndex;
  };
  char boneMaps[0xe8 - 0x30];
  BSTArray<DeformationBone> DeformationBoneA;
  hkArray<hkQsTransformf> ReferencePoseFromRoot, FrameTransforms,
      LastClothUpdateResultTransforms, ScaleFixupTransformsCache;
  hkQsTransformf PreviousRootTransform;
  hkVector4f SimulationOffset;
  hclClothInstance *pCloth;
  void Teleport(const hkQsTransformf &, const hkBitField *);
};
// src: PC_PDB_2019 0x141dad380
void BSTransformSet::Teleport(const hkQsTransformf &arWorldDelta,
                              const hkBitField *apTransformsToUpdate) {
  for (int i = 0; i < LastClothUpdateResultTransforms.getSize(); ++i) {
    if (!apTransformsToUpdate || apTransformsToUpdate->get(i)) {
      LastClothUpdateResultTransforms[i].setMul(
          arWorldDelta, LastClothUpdateResultTransforms[i]);
    }
  }
  for (DeformationBone &bone : DeformationBoneA)
    bone.PreviousStepTransform.setMul(arWorldDelta, bone.PreviousStepTransform);
  if (pCloth) {
    hkMatrix4f worldDelta;
    worldDelta.set(arWorldDelta);
    for (int i = 0; i < pCloth->m_simClothInstances.getSize(); ++i) {
      hclSimClothInstance *sim = pCloth->m_simClothInstances[i];
      if (sim && sim->m_simClothData &&
          sim->getSimulationInfo().m_transferMotionEnabled) {
        int idx = sim->m_simClothData->m_transferMotionData.m_transformIndex;
        hkMatrix4f before = m_transforms[idx];
        m_transforms[idx].setMul(worldDelta, before);
      }
    }
  }
}
} // namespace BSClothUtils
}   // namespace f4m_141dad380
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141dad820
// BSClothUtils::BSTransformSet::BeginFrame   bsclothutils.cpp:1804
namespace f4m_141dad830 {
// Sets a four-value range and its mode, and resets the progress counter.
// src: reasoned name unknown; kept as the placeholder.

struct Object141dad830 {
    uint8_t unk00[0x18c];
    int32_t mode;
    int32_t progress;
    uint8_t unk194[0x10];
    float valueC;
    float valueD;
    float valueA;
    float valueB;

    void BSClothUtils_BSTransformSet_BeginFrame(float a, float b, float c, float d, int32_t newMode);
};

void Object141dad830::BSClothUtils_BSTransformSet_BeginFrame(float a, float b, float c, float d, int32_t newMode)
{
    valueC = c;
    progress = 0;
    mode = newMode;
    valueA = a;
    valueB = b;
    valueD = d;
}
}   // namespace f4m_141dad830

// @f4 0x141dad9f0
// BSClothUtils::BSTransformSet::TransformUnparentedBones   bsclothutils.cpp:1834
namespace f4m_141dada00 {
struct TransformSource;
struct Visitor;

// 4x4 transform built from a rotation and translation; the last element starts at one.
struct Transform4
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

Transform4* HK2NINS(Transform4* out, const TransformSource* source);
int BSVisit_TraverseScenegraphNodes(Visitor* target, Transform4** transform);

struct TransformOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    Visitor* unk38;

    void BSClothUtils_BSTransformSet_TransformUnparentedBones(const TransformSource* source);
};

// Builds a transform from the source and passes it to the attached object, if there is one.
void TransformOwner::BSClothUtils_BSTransformSet_TransformUnparentedBones(const TransformSource* source)
{
    if (unk38) {
        Transform4 transform;
        transform.m33 = 1.0f;
        HK2NINS(&transform, source);
        Transform4* transformPtr = &transform;
        BSVisit_TraverseScenegraphNodes(unk38, &transformPtr);
    }
}
}   // namespace f4m_141dada00

// @f4 0x141dada40
// BSClothUtils::BSTransformSet::ResetPrediction   bsclothutils.cpp:1862
namespace f4m_141dada50 {
// Sets the two flag bytes at +0x1B4 and +0x1B5 of the object.
void BSClothUtils_BSTransformSet_ResetPrediction(char* object)
{
    object[0x1B4] = 1;
    object[0x1B5] = 1;
}
}   // namespace f4m_141dada50

// @f4 0x141daf330
// BSClothUtils::BSTransformSet::getDebugDisplayTransform   bsclothutils.cpp:2406
namespace f4m_141daf340 {
struct Source_141daf340
{
    uint8_t unk000[0x170];
    __m128 value;                 
};

struct Dest_141daf340
{
    __m128 field00;               
    __m128 field10;               
    __m128 field20;               
};

extern const __m128 vBS2HkScaleSC_f;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DAT_143828650;
extern const float fBS2HkScaleSC_f;

void BSClothUtils_BSTransformSet_getDebugDisplayTransform(Source_141daf340* source, Dest_141daf340* dest)
{
    __m128 value = source->value;
    __m128 broadcast = _mm_set1_ps(fBS2HkScaleSC_f);
    __m128 scaled = _mm_mul_ps(value, vBS2HkScaleSC_f);
    dest->field00 = _mm_and_ps(scaled, DirectX_g_XMMask3);
    __m128 other = DAT_143828650;
    dest->field20 = broadcast;
    dest->field10 = other;
}
}   // namespace f4m_141daf340

// @f4 0x141daf370
// BSClothUtils::BSTransformSet::GetRootTransform   bsclothutils.cpp:2416
namespace f4m_141daf380 {
extern char NiTransform_IDENTITY;  // the default entry

// Returns the part at +0x70 of the object's current entry (index at +0x188 into the table at +0x88), or the default
// NiTransform_IDENTITY without one.
char* BSClothUtils_BSTransformSet_GetRootTransform(const char* object)
{
    uint32_t index = *reinterpret_cast<const uint32_t*>(object + 0x188);
    if (index != 0xFFFFFFFF) {
        return (*reinterpret_cast<char* const* const*>(object + 0x88))[index] + 0x70;
    }
    return &NiTransform_IDENTITY;
}
}   // namespace f4m_141daf380

// @f4 0x141daf3a0
// BSClothUtils::BSTransformSet::QClothSupportsLOD   bsclothutils.cpp:2422
namespace f4m_141daf3b0 {
// One entry of the object under test.
struct Object
{
    unsigned char m_pad000[0x198];  // 0x000
    int m_field198;                 // 0x198
    int m_field19c;                 // 0x19c
};

extern "C" unsigned char DAT_143853860;

// True while both tracked handles are set and the feature is enabled.
bool BSClothUtils_BSTransformSet_QClothSupportsLOD(Object* self)
{
    return self->m_field19c != -1 && self->m_field198 != -1 && DAT_143853860 != 0;
}
}   // namespace f4m_141daf3b0

// @f4 0x141daf3d0
// BSClothUtils::BSTransformSet::GatherDeformationBones   bsclothutils.cpp:2429
namespace f4m_141daf3e0 {
// src: RTTI and reference counting through NiRefObject
class NiAVObject : public NiRefObject
{
};

class NiNode;
class hkaSkeleton;

// src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    bool operator!() const { return !m_pObject; }

private:
    T* m_pObject; // src: reasoned name for the referenced object
};

// src: PC_PDB_2019 0x140df2780
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    // src: reasoned name for reserving and constructing one arena element
    void Append(T item)
    {
        if (void* slot = Reserve())
            new (slot) T(item);
    }

private:
    void* Reserve() throw(); // Q14: Reserve reports allocation failure by returning null.
};

// src: Havok bit field storage and bit lookup
class hkBitField
{
public:
    int get(int index) const
    {
        return (m_words[index >> 5] >> (index & 31)) & 1;
    }

private:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

// src: PC_PDB_2019 hclTransformSet layout
class hclTransformSet : public hkReferencedObject
{
    hkArray<hkTransformf> m_transforms;
    hkArray<hkRotationf> m_inverseTransposes;
};

namespace BSClothUtils
{

// src: PC_PDB_2019 BSTransformSet layout
class BSTransformSet : public hclTransformSet
{
public:
    void GatherDeformationBones(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& arClothDeformedBones);

private:
    // src: PC_PDB_2019 DeformationBone, with reasoned member names
    struct DeformationBone
    {
        hkQsTransformf transform;
        unsigned int boneIndex;
    };

    hkRefPtr<const hkaSkeleton> spSkeleton;
    NiPointer<NiNode> spUnparentedClothNode;
    hkBitField TransformsWritten;
    hkBitField TransformsNeededForScaling;
    hkBitField TransformsToPredict;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
    BSTArray<NiPoint3A, BSTArrayHeapAllocator> SkinBoneScales;
    BSTArray<unsigned short, BSTArrayHeapAllocator> SkinBoneScalesIndices;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
    BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;
};

// src: PC_PDB_2019 0x141daf3e0
void BSTransformSet::GatherDeformationBones(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& arClothDeformedBones)
{
    unsigned int boneCount = DeformationBoneA.size;
    const DeformationBone* end = nullptr;
    const DeformationBone* bones = nullptr;
    if (boneCount)
    {
        bones = static_cast<const DeformationBone*>(DeformationBoneA.data);
        end = bones + boneCount;
    }
    for (const DeformationBone* bone = bones; bone != end; ++bone)
    {
        const unsigned int boneIndex = bone->boneIndex;
        const NiPointer<NiAVObject>* entry = &static_cast<NiPointer<NiAVObject>*>(BoneMap.data)[boneIndex];
        const bool hasBone = !(!*entry);
        if (!*entry)
            continue;
        const NiPointer<NiAVObject>* object = hasBone ? entry : nullptr;
        if (TransformsWritten.get(static_cast<int>(bone->boneIndex)))
        {
            const NiPointer<NiAVObject> heldBone(*object);
            arClothDeformedBones.Append(heldBone);
        }
    }
}

}
}   // namespace f4m_141daf3e0

// @f4 0x141daf4a0
// `anonymous namespace'::FindTriShapeOwnerByName   bsclothutils.cpp:113
namespace f4m_141daf4b0 {
extern "C" void BSVisit_TraverseScenegraphGeometries_2(void* key, void** args);
struct Args { void** target; uint64_t* result; };
uint64_t FindTriShapeOwnerByName_f(void* target, void* key)
{
    uint64_t result = 0;
    if (target) {
        Args args = { &target, &result };
        BSVisit_TraverseScenegraphGeometries_2(key, (void**)&args);
        return result;
    }
    return 0;
}
}   // namespace f4m_141daf4b0

// @f4 0x141daf510
// <lambda_ab125ee52cc16be50a1d26830d77d6a6>::operator()   bsclothutils.cpp:117
namespace f4m_141daf520 {
// Pooled string handle (one pointer).
struct FixedString {
    const char* data;
};

int BSFixedString_QLength(const FixedString* string);                     // nonzero when the string is set
void BSFixedString_ctor(FixedString* string, const FixedString* source); // copy-construct
void BSFixedString_op_assign(FixedString* string, const FixedString* source); // assign
const char* BSFixedString_QString(const FixedString* string);             // text
void BSFixedString_dtor(FixedString* string);                          // release

struct SceneObject;

// Extra data carrying a string at +0x18.
struct StringExtraData {
    uint8_t pad00[0x18];
    FixedString value;    // 18
};

StringExtraData* NiObjectNET_GetExtraData(SceneObject* object, const void* key);

extern const uint8_t CachedNameExtraDataNameSC_f;

struct SceneObject {
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void* Unk_50();           // 50: nonzero for the kind of object searched

    uint8_t pad08[0x8];
    FixedString name;                 // 10
    uint8_t pad18[0x10];
    SceneObject* parent;              // 28
};

// Visitor that looks for an object whose name (or name override from extra data)
// starts with the wanted text; stops once a result is set.
struct FindNamedObjectVisitor {
    const char** wanted;              // 00
    SceneObject** result;             // 08

    bool lambda_ab125ee5_op_call(SceneObject* object);
};

// An exact name match gives the object itself; a prefix-only match gives its parent.
bool FindNamedObjectVisitor::lambda_ab125ee5_op_call(SceneObject* object)
{
    if (object->Unk_50() && BSFixedString_QLength(&object->name))
    {
        FixedString name;
        BSFixedString_ctor(&name, &object->name);
        StringExtraData* extra = NiObjectNET_GetExtraData(object, &CachedNameExtraDataNameSC_f);
        if (extra)
            BSFixedString_op_assign(&name, &extra->value);
        size_t wantedLength = strlen(*wanted);
        if (strncmp(*wanted, BSFixedString_QString(&name), wantedLength) == 0)
        {
            if (wantedLength == strlen(BSFixedString_QString(&name)))
                *result = object;
            else
                *result = object->parent;
        }
        BSFixedString_dtor(&name);
    }
    return *result != 0;
}
}   // namespace f4m_141daf520

// @f4 0x141daf620
// BSClothUtils::ConvertBSTriShapeToBSDynamicTriShape   bsclothutils.cpp:1102
namespace f4m_141daf630 {
// Turns a packed triangle shape into a dynamic one: unpacks positions, UVs,
// normals, tangents and bitangents from the shared vertex block into scrap
// buffers, builds the new shape from them, moves it into the old shape's
// parent with the old shape's properties, then frees the buffers.

class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

class BSShaderProperty
{
public:
    void SetFlag(uint32_t flag, bool on);
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;      // +0x08
};

class NiProperty : public NiRefObject
{
public:
    void* owner;        // +0x10
};

class NiNode;

class BSGeometry : public NiRefObject
{
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void* GetSkinData();          // slot 0x1d8
    virtual void SetSkinData(void* data); // slot 0x1e0

    void* name;                     // +0x10
    uint64_t unk18[2];
    NiNode* parent;                 // +0x28
    uint64_t unk30[26];
    NiProperty* property;           // +0x100
    void* unk108;                   // +0x108
    uint64_t unk110[4];
    void* unk130;                   // +0x130
    BSShaderProperty* shader;       // +0x138
    uint64_t unk140;
    void* vertexBlock;              // +0x148
    uint64_t vertexDesc;            // +0x150
    uint8_t type;                   // +0x158
    uint8_t unk159;
    uint16_t unk15a;
    uint32_t unk15c;
    uint32_t triangleCount;         // +0x160
    uint16_t vertexCount;           // +0x164
};

struct VertexLock
{
    void* owned;            // +0x00
    uint64_t unk08[3];
    uint32_t indexOffset;   // +0x20
    uint32_t unk24;
    uint8_t* vertices;      // +0x28
    uint8_t* indices;       // +0x30
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint8_t BSGraphics_gRenderer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* mem);
MemoryManager* MemoryManager_Instance();
uint64_t BSGeometry_GetVertexDesc(BSGeometry* shape);
VertexLock* BSGraphics_Renderer_GetTriShapeDataAccess(void* table, void* block, bool lock);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* table, VertexLock* entry);
void DirectX_PackedVector_XMConvertHalfToFloatStream(float* dst, int32_t dstStride, const uint8_t* src, uint64_t srcStride, uint64_t count);
void BSGraphics_Utility_ConvertUByteToFloatStream(float* dst, int32_t dstStride, const uint8_t* src, uint32_t srcStride, uint32_t count, float low, float high, void* unused);
BSGeometry* BSGraphics_Utility_CreateDynamicTriShape(uint32_t flags, uint32_t triangles, uint8_t* indices, uint32_t count, float* positions, float* uvs, void* a,
    float* normals, float* tangents, float* bitangents, void* b, void* c, void* d, void* e, void* f, void* g);
void BSDynamicTriShape_UpdateDynamicLandPositionsNormalsColors(BSGeometry* shape, float* positions, float* normals, float* tangents, float* bitangents, void* a, bool b);
void NiAVObject_CopyTransforms(BSGeometry* dst, BSGeometry* src);
void NiObjectNET_SetName(BSGeometry* dst, void** name);
void BSGeometry_AttachProperty(BSGeometry* dst, BSShaderProperty* shader);

static inline void* VCall(void* obj, uint32_t offset)
{
    return (*(void***)obj)[offset / 8];
}

static inline BSGeometry* AsDynamicShape(BSGeometry* geom)
{
    return geom && geom->type == 4 ? geom : 0;
}

BSGeometry* BSClothUtils_ConvertBSTriShapeToBSDynamicTriShape(BSGeometry* src)
{
    if (BSGeometry* dynamic = AsDynamicShape(src))
        return dynamic;
    void** srcName = &src->name;
    if (src)
    {

    uint32_t count = src->vertexCount;
    uint64_t desc = BSGeometry_GetVertexDesc(src);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    float* positions = (float*)ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    float* normals;
    if (desc & 0x200800000000000)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        normals = (float*)ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    }
    else
        normals = 0;
    float* tangents;
    if (desc & 0x401000000000000)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        tangents = (float*)ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    }
    else
        tangents = 0;
    float* bitangents = (normals && tangents) ? (float*)ScrapHeap_Allocate(MemoryManager_Instance()->GetThreadScrapHeap(), (uint64_t)count * 12, 8) : 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    float* uvs = (float*)ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), (uint64_t)count * 8, 8);
    VertexLock* lock = BSGraphics_Renderer_GetTriShapeDataAccess(&BSGraphics_gRenderer, src->vertexBlock, true);
    uint8_t* vertices = lock->vertices;
    uint8_t* indices;
    if (lock->owned)
        indices = vertices + lock->indexOffset;
    else
        indices = lock->indices;

    uint32_t stride = (uint32_t)(src->vertexDesc << 2) & 0x3c;
    uint32_t flags = 1;
    DirectX_PackedVector_XMConvertHalfToFloatStream(positions, 12, vertices, stride, count);
    DirectX_PackedVector_XMConvertHalfToFloatStream(positions + 1, 12, vertices + 2, stride, count);
    DirectX_PackedVector_XMConvertHalfToFloatStream(positions + 2, 12, vertices + 4, stride, count);
    if (bitangents)
        DirectX_PackedVector_XMConvertHalfToFloatStream(bitangents, 12, vertices + 6, stride, count);
    uint32_t uvOffset = (uint32_t)(src->vertexDesc >> 6) & 0x3c;
    DirectX_PackedVector_XMConvertHalfToFloatStream(uvs, 8, vertices + uvOffset, stride, count);
    DirectX_PackedVector_XMConvertHalfToFloatStream(uvs + 1, 8, vertices + uvOffset + 2, stride, count);

    if (normals)
    {
        uint32_t normalOffset = (uint32_t)(src->vertexDesc >> 14) & 0x3c;
        flags |= 8;
        BSGraphics_Utility_ConvertUByteToFloatStream(normals, 3, vertices + normalOffset, stride, count, -1.0f, 1.0f, 0);
        BSGraphics_Utility_ConvertUByteToFloatStream(normals + 1, 3, vertices + normalOffset + 1, stride, count, -1.0f, 1.0f, 0);
        BSGraphics_Utility_ConvertUByteToFloatStream(normals + 2, 3, vertices + normalOffset + 2, stride, count, -1.0f, 1.0f, 0);
        if (bitangents)
            BSGraphics_Utility_ConvertUByteToFloatStream(bitangents + 1, 3, vertices + normalOffset + 3, stride, count, -1.0f, 1.0f, 0);
    }
    if (tangents)
    {
        uint32_t tangentOffset = (uint32_t)(src->vertexDesc >> 18) & 0x3c;
        flags |= 0x10;
        BSGraphics_Utility_ConvertUByteToFloatStream(tangents, 3, vertices + tangentOffset, stride, count, -1.0f, 1.0f, 0);
        BSGraphics_Utility_ConvertUByteToFloatStream(tangents + 1, 3, vertices + tangentOffset + 1, stride, count, -1.0f, 1.0f, 0);
        BSGraphics_Utility_ConvertUByteToFloatStream(tangents + 2, 3, vertices + tangentOffset + 2, stride, count, -1.0f, 1.0f, 0);
        if (bitangents)
            BSGraphics_Utility_ConvertUByteToFloatStream(bitangents + 2, 3, vertices + tangentOffset + 3, stride, count, -1.0f, 1.0f, 0);
    }

    BSGeometry* shape = BSGraphics_Utility_CreateDynamicTriShape(flags, src->triangleCount, indices, count, positions, uvs, 0,
        normals, tangents, bitangents, 0, 0, 0, 0, 0, 0);
    BSDynamicTriShape_UpdateDynamicLandPositionsNormalsColors(shape, positions, normals, tangents, bitangents, 0, false);
    if (shape && src->parent)
    {
        _InterlockedIncrement(&src->refCount);
        NiNode* parent = src->parent;
        ((void (*)(NiNode*, BSGeometry*))VCall(parent, 0x1e8))(parent, src);
        ((void (*)(NiNode*, BSGeometry*, bool))VCall(parent, 0x1d0))(parent, shape, true);
        NiAVObject_CopyTransforms(shape, src);
        NiObjectNET_SetName(shape, srcName);
        NiProperty* prop = src->property;
        NiProperty* old = shape->property;
        if (old != prop)
        {
            if (prop)
                _InterlockedIncrement(&prop->refCount);
            shape->property = prop;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        NiProperty* own = shape->property;
        if (own && own->owner != shape)
            ((void (*)(NiProperty*, BSGeometry*))VCall(own, 0x140))(own, shape);
        shape->unk108 = src->unk108;
        ((void (*)(BSGeometry*, void*))VCall(shape, 0x150))(shape, src->unk130);
        BSGeometry_AttachProperty(shape, src->shader);
        shape->shader->SetFlag(1, false);
        shape->SetSkinData(src->GetSkinData());
        if (_InterlockedDecrement(&src->refCount) == 0)
            src->DeleteThis();
    }
    BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, lock);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_Deallocate(DAT_1438cc980.GetThreadScrapHeap(), positions);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_Deallocate(DAT_1438cc980.GetThreadScrapHeap(), normals);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_Deallocate(DAT_1438cc980.GetThreadScrapHeap(), tangents);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_Deallocate(DAT_1438cc980.GetThreadScrapHeap(), bitangents);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap_Deallocate(DAT_1438cc980.GetThreadScrapHeap(), uvs);
    return shape;
    }
    return 0;
}
}   // namespace f4m_141daf630

// @f4 0x141db01f0
// <lambda_43578cf2700f632051568abb56122814>::operator()   bsclothutils.cpp:2487
namespace f4m_141db0200 {
extern unsigned char CachedNameExtraDataNameSC_f[];

void* NiObjectNET_GetExtraData(void*, void*);
void NiObjectNET_RemoveExtraData(void*, void*);

int lambda_43578cf2_op_call(void*, void* object)
{
    if (NiObjectNET_GetExtraData(object, CachedNameExtraDataNameSC_f) != 0) {
        NiObjectNET_RemoveExtraData(object, CachedNameExtraDataNameSC_f);
    }
    return 0;
}
}   // namespace f4m_141db0200

// @f4 0x141db0230
// <lambda_43578cf2700f632051568abb56122814>::<helper_func_cdecl>   bsclothutils.cpp:2493
namespace f4m_141db0240 {
extern unsigned char CachedNameExtraDataNameSC_f[];

void* NiObjectNET_GetExtraData(void*, void*);
void NiObjectNET_RemoveExtraData(void*, void*);

int lambda_43578cf2(void* object)
{
    if (NiObjectNET_GetExtraData(object, CachedNameExtraDataNameSC_f) != 0) {
        NiObjectNET_RemoveExtraData(object, CachedNameExtraDataNameSC_f);
    }
    return 0;
}
}   // namespace f4m_141db0240

// @f4 0x141db0290
// <lambda_a1d1e4a7ea99b3bdbfc7eaaf6e8a0dda>::operator()   bsclothutils.cpp:2514
namespace f4m_141db02a0 {
extern char BSClothExtraData_ExtraDataStr;  // the property key

void* NiObjectNET_GetExtraData(void* object, void* key);
void BSClothExtraData_SetWorld(void* property, int mode);

// Looks the property BSClothExtraData_ExtraDataStr up on the object (NiObjectNET_GetExtraData); when found, flags the holder's byte and runs
// BSClothExtraData_SetWorld on it. Returns 0.
int lambda_a1d1e4a7_op_call(uint8_t** holder, void* object)
{
    void* property = NiObjectNET_GetExtraData(object, &BSClothExtraData_ExtraDataStr);
    if (property) {
        **holder = 1;
        BSClothExtraData_SetWorld(property, 0);
    }
    return 0;
}
}   // namespace f4m_141db02a0

// @f4 0x141db02f0
// <lambda_fbc512259b8494cfe792a34bbecdc6e3>::operator()   bsclothutils.cpp:2632
namespace f4m_141db0300 {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
};

struct Type2_0
{
	Arg1* p0;
};

unsigned int hkStringPtr_getLength(void*);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

unsigned int lambda_fbc51225_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u10 & 0xfffffffffffffffe;
	unsigned int r0 = hkStringPtr_getLength(&apArg1->u10);
	unsigned int r1 = (unsigned int)strncmp((const char*)apThis->u8, (const char*)v0, (int)((unsigned int)r0));
	Type2_0* v2;
	v2 = (Type2_0*)r1;
	if (!(unsigned int)r1)
	{
	Type2_0* v1 = (Type2_0*)apThis->p0;
	apThis->p0->p0 = apArg1;
	v2 = (Type2_0*)v1;
	}
	return !apThis->p0->p0;
}
}   // namespace f4m_141db0300

// @f4 0x141db0380
// <lambda_0e9191264550e60cb5e92cea8e20e451>::operator()   bsclothutils.cpp:2672
namespace f4m_141db0390 {
struct Object;
struct Type1_8;
struct Arg1;
struct Type3_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type3_0
{
	Arg1* p0;
};

unsigned int hkStringPtr_getLength(void*);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

unsigned int lambda_0e919126_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->p8->u10 & 0xfffffffffffffffe;
	unsigned int r0 = hkStringPtr_getLength(&apThis->p8->u10);
	unsigned int r1 = (unsigned int)strncmp((const char*)apArg1->u0, (const char*)v0, (int)((unsigned int)r0));
	Type3_0* v2;
	v2 = (Type3_0*)r1;
	if (!(unsigned int)r1)
	{
	Type3_0* v1 = (Type3_0*)apThis->p0;
	apThis->p0->p0 = apArg1;
	v2 = (Type3_0*)v1;
	}
	return !apThis->p0->p0;
}
}   // namespace f4m_141db0390

// @f4 0x141db0580
// hkBitFieldImpl::inplaceBitwiseOp<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >,hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >,unsigned int (__cdecl*)(unsigned    hkbitfield.inl:209
namespace f4m_141db0590 {
struct hkBitFieldWords
{
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkBitFieldStorage
{
    hkBitFieldWords m_words;
    int m_numBits;
};

// Applies op to each word of ret and the matching word of a, storing the result in ret.
void hkBitFieldImpl_inplaceBitwiseOp(hkBitFieldStorage& ret, const hkBitFieldStorage& a, uint32_t (*op)(uint32_t, uint32_t))
{
    int64_t numWords = a.m_words.m_size;
    uint32_t* dst = ret.m_words.m_data;
    const uint32_t* src = a.m_words.m_data;
    while (numWords--)
        dst[numWords] = op(dst[numWords], src[numWords]);
}
}   // namespace f4m_141db0590

// @f4 0x141db05e0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::Add<NiPointer<NiAVObject> >   bstobjectarena.h:195
namespace f4m_141db05f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object2* BSTObjectArena_Reserve_2(void*, void*);

int BSTObjectArena_Add(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(BSTObjectArena_Reserve_2(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        Object4* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value3->vf1();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace f4m_141db05f0

// @f4 0x141db0630
// BSTArray<NiPoint3A,BSTArrayHeapAllocator>::Add<NiPoint3>   bstarray.inl:629
namespace f4m_141db0640 {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(NiPoint3 p) : NiPoint3(p.x, p.y, p.z) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template<class A> unsigned int Add(A aP0);
};
// src: PC_PDB_2019 0x141db0640
template<> template<>
unsigned int BSTArray<NiPoint3A, BSTArrayHeapAllocator>::Add<NiPoint3>(NiPoint3 aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, capacity, sizeof(NiPoint3A));
    if (index != ~0u)
    {
        NiPoint3 point(aP0);
        new (static_cast<NiPoint3A*>(data) + index) NiPoint3A(point);
    }
    return index;
}
}   // namespace f4m_141db0640

// @f4 0x141db06a0
// BSTArray<NiPoint3A,BSTArrayHeapAllocator>::ConstructItems<NiPoint3>   bstarray.inl:1352
namespace f4m_141db06b0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

// src: PC_PDB_2019 0x141db06b0
template <> template <>
void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::ConstructItems<NiPoint3>(unsigned aiStartIndex, unsigned aiCount, NiPoint3 aP0)
{
    NiPoint3A* next = static_cast<NiPoint3A*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3A(aP0);
}
}   // namespace f4m_141db06b0

// @f4 0x141db0790
// BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_0e9191264550e60cb5e92cea8e20e451> >   bstobjectarena.h:401
namespace f4m_141db07a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Stop = 0,
        ForEachResult_Continue = 1
    };
}

struct Mesh
{
    const char* m_name;
    uint8_t m_pad[0x20];
};

struct Page
{
    Mesh m_meshes[0x20];
    Page* m_next;
};

struct NameHolder
{
    uint8_t m_pad[0x10];
    const char* m_string;
};

struct Functor
{
    Mesh** m_ppResult;
    NameHolder* m_holder;
};

class Arena
{
public:
    uint8_t m_base[8];
    Page* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

int hkStringPtr_getLength(const void*);

extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, uint64_t);

BSContainer::ForEachResult Arena::ForEach(const Functor& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    Page* page = pHead;
    uint32_t count = Size;
    Mesh* curr = (Mesh*)pCurrHeadPos;
    char* end = (char*)page + 0x500;
    while (count != 0)
    {
        --count;
        if (result != BSContainer::ForEachResult_Continue)
            break;
        NameHolder* holder = aFunctor.m_holder;
        const char* raw = holder->m_string;
        const char* str = (const char*)((uintptr_t)raw & ~(uintptr_t)1);
        int len = hkStringPtr_getLength((const void*)((char*)holder + 0x10));
        if (strncmp(curr->m_name, str, len) == 0)
            *aFunctor.m_ppResult = curr;
        result = (*aFunctor.m_ppResult == 0) ? BSContainer::ForEachResult_Continue
                                            : BSContainer::ForEachResult_Stop;
        curr = (Mesh*)((char*)curr + 0x28);
        if ((char*)curr >= end)
        {
            page = page->m_next;
            if (page != 0)
            {
                curr = (Mesh*)page;
                end = (char*)page + 0x500;
            }
        }
    }
    return result;
}
}   // namespace f4m_141db07a0

// @f4 0x141db0860
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_fbc512259b8494cfe792a34bbecdc6e3> >   bstset.h:102
namespace f4m_141db0870 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141db0870

// @f4 0x141db0880
// BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1505
namespace f4m_141db0890 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


// src: Havok SDK (hkaSkeleton: the name follows hkReferencedObject)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
};

// The lambda passed to ForEach (captures the result by reference and the name): find the skeleton with that name.
struct FindSkeletonFunctor
{
    BSContainer::ForEachResult operator()(const hkRefPtr<hkaSkeleton>& arSkeleton) const
    {
        hkaSkeleton* pSkeleton = arSkeleton;
        if (!strncmp(pName, pSkeleton->m_name.cString(), pSkeleton->m_name.getLength()))
            rpFound = pSkeleton;
        return rpFound ? BSContainer::kStop : BSContainer::kContinue;
    }
    hkaSkeleton*& rpFound;
    const char* pName;
};

typedef BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SkeletonSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x141db0890
void BSTScatterTableBase_ForEachImpl(const SkeletonSet::table_type* apTable, const SkeletonSet::SetForEachConstShimFunctor<FindSkeletonFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_141db0890

// @f4 0x141db0970
// BSVisit::TraverseScenegraphAVObjects<<lambda_a1d1e4a7ea99b3bdbfc7eaaf6e8a0dda> >   bsnodevisitation.h:431
namespace f4m_141db0980 {
struct Node_141db0980;

class Object_141db0980 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_141db0980* unk20();
};

struct Node_141db0980 {
    uint8_t unk00[0x128];
    Object_141db0980** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

extern uint8_t BSClothExtraData_ExtraDataStr;

void* NiObjectNET_GetExtraData(Object_141db0980* object, void* type);
void BSClothExtraData_SetWorld(void* target, int arg);

int BSVisit_TraverseScenegraphAVObjects(Object_141db0980* object, uint8_t** flag)
{
    int result = 0;
    if (object) {
        void* found = NiObjectNET_GetExtraData(object, &BSClothExtraData_ExtraDataStr);
        if (found) {
            **flag = 1;
            BSClothExtraData_SetWorld(found, 0);
        }
        if (Node_141db0980* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141db0980* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects(child, flag);
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0980

// @f4 0x141db0a30
// BSVisit::TraverseScenegraphGeometries<<lambda_43578cf2700f632051568abb56122814> >   bsnodevisitation.h:165
namespace f4m_141db0b00 {
struct RttiKey;
extern uint8_t CachedNameExtraDataNameSC_f;
void* NiObjectNET_GetExtraData(void* object, const void* key);
void  NiObjectNET_RemoveExtraData(void* object, const void* key);

struct Node;
struct Container {
    char      pad[0x128];
    Node**    children;  // 0x128
    char      pad2[0x132 - 0x130];
    uint16_t  childCount;  // 0x132
    Node* GetChild(uint32_t index) const { return children[index]; }
};

struct Node {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual Container* GetContainer();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void* GetSpecial();
};

uint32_t BSVisit_TraverseScenegraphGeometries(Node* node, void* arg)
{
    uint32_t result = 0;
    if (node) {
        void* special = node->GetSpecial();
        if (special) {
            if (NiObjectNET_GetExtraData(special, &CachedNameExtraDataNameSC_f)) {
                NiObjectNET_RemoveExtraData(special, &CachedNameExtraDataNameSC_f);
            }
        } else {
            Container* container = node->GetContainer();
            if (container) {
                uint32_t count = container->childCount;
                for (uint32_t i = 0; i < count && result != 1; i++) {
                    result = BSVisit_TraverseScenegraphGeometries(container->GetChild(i), arg);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0b00

// @f4 0x141db0b10
// BSVisit::TraverseScenegraphGeometries<<lambda_ab125ee52cc16be50a1d26830d77d6a6> >   bsnodevisitation.h:165
namespace f4m_141db0a40 {
struct Node_141db0a40;
struct Leaf_141db0a40;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_141db0a40 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_141db0a40* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_141db0a40* AsLeaf();
};

struct Node_141db0a40 {
    uint8_t unk00[0x128];
    Object_141db0a40** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_ab125ee5_op_call(void* visitor, Leaf_141db0a40* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_141db0a40* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_141db0a40* leaf = object->AsLeaf()) {
            result = lambda_ab125ee5_op_call(visitor, leaf);
        } else if (Node_141db0a40* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141db0a40* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0a40

// @f4 0x141db0bd0
// BSVisit::TraverseScenegraphGeometries<<lambda_ce4fe95da14229312382f38b92f82bcb> >   bsnodevisitation.h:165
namespace f4m_141db0be0 {
struct Node_141db0be0;
struct Leaf_141db0be0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_141db0be0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_141db0be0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_141db0be0* AsLeaf();
};

struct Node_141db0be0 {
    uint8_t unk00[0x128];
    Object_141db0be0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_ce4fe95d_op_call(void* visitor, Leaf_141db0be0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_3(Object_141db0be0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_141db0be0* leaf = object->AsLeaf()) {
            result = lambda_ce4fe95d_op_call(visitor, leaf);
        } else if (Node_141db0be0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141db0be0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0be0

// @f4 0x141db0c90
// BSVisit::TraverseScenegraphNodes<<lambda_2fc68331f553379646c9d22e042eb059> >   bsnodevisitation.h:92
namespace f4m_141db0ca0 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_2fc68331_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_2fc68331_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_2fc68331_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0ca0

// @f4 0x141db1160
// hkArrayUtil::destruct<hclTransformSetUsage::TransformTracker>   hkarrayutil.inl:66
namespace f4m_141db1170 {
// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// class key unknown (no RTTI)
class hclTransformSetUsage {
public:
    // class key unknown (no RTTI)
    struct TransformTracker {
    public:
        // hclTransformSetUsage::TransformTracker::~TransformTracker  // src: modding community (Buffout 4 PDB)
        void hclTransformSetUsage_TransformTracker_dtor();
    
        uint8_t data[0x48];  // src: reasoned (the loop step)
    };
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor);
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hclTransformSetUsage::TransformTracker>(hclTransformSetUsage::TransformTracker* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].hclTransformSetUsage_TransformTracker_dtor();
    }
}
}   // namespace f4m_141db1170

// @f4 0x141db11e0
// hkAlgorithm::quickSort<unsigned short,hkAlgorithm::less<unsigned short> >   hksort.inl:143
namespace f4m_141db11f0 {
// src: reasoned; a one-byte functor passed by value (like an STL predicate)
struct Predicate_1414d5c30 {
    bool flag;
};

void hkAlgorithm_quickSortRecursive(void* items, int low, int high, Predicate_1414d5c30 predicate);

// src: reasoned; runs hkAlgorithm_quickSortRecursive over [0, count - 1] when there are at least two items (a sort entry point). Name unknown.
void hkAlgorithm_quickSort(void* items, int count, Predicate_1414d5c30 predicate)
{
    if (count > 1) {
        hkAlgorithm_quickSortRecursive(items, 0, count - 1, predicate);
    }
}
}   // namespace f4m_141db11f0

// @f4 0x141db1200
// hkAlgorithm::quickSortRecursive<unsigned short,hkAlgorithm::less<unsigned short> >   hksort.inl:92
namespace f4m_141db1210 {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141db1210
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<unsigned short, less<unsigned short> >(unsigned short* pArr, int d, int h, less<unsigned short> cmpLess);
}
}   // namespace f4m_141db1210

// @f4 0x141db1370
// BSScrapArray<BSDynamicTriShape *>::BSScrapArray<BSDynamicTriShape *>   bsscraparray.inl:23
namespace f4m_141db1380 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls141db1380 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls141db1380* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls141db1380* Cls141db1380::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_141db1380

// @f4 0x141db13a0
// BSTArray<BSDynamicTriShape *,BSScrapArrayAllocator>::BSTArray<BSDynamicTriShape *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141db13b0 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_141db13b0

// @f4 0x141db13d0
// BSTArray<BSClothUtils::BSTransformSet::DeformationBone,BSTArrayHeapAllocator>::BSTArray<BSClothUtils::BSTransformSet::DeformationBone,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141db13e0 {
// Constructs a BSTArray of 64-byte elements with room reserved for a_capacity of them.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_capacity, uint32_t a_itemSize);

struct Array64
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	Array64* BSTArray_ctor_2(uint32_t a_capacity);
};

Array64* Array64::BSTArray_ctor_2(uint32_t a_capacity)
{
	BSTArrayHeapAllocator_ctor(&allocator);
	BSTArrayBase_ctor(&base);
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	BSTArrayBase_InitialReserve(&base, functor, a_capacity, 0x40);
	return this;
}
}   // namespace f4m_141db13e0

// @f4 0x141db1430
// BSTArray<NiPoint3A,BSTArrayHeapAllocator>::BSTArray<NiPoint3A,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141db1440 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141db1440

// @f4 0x141db1480
// BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141db1490 {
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
}   // namespace f4m_141db1490

// @f4 0x141db1630
// BSClothUtils::BSTriShapeBuffer::BSTriShapeBuffer   bsclothutils.cpp:1203
namespace f4m_141db1640 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* __restrict m0;
    uint8_t pad8[0x8];
    int8_t m10;
    uint8_t pad11[0x17];
    void* m28;
    int m30;
    uint8_t m34;
    unsigned char m35;
    bool pad36[0x2];
    unsigned char m38;
    uint8_t pad39[0x17];
    unsigned char m50;
    uint8_t pad51[0x17];
    unsigned char m68;
    char pad69[0xa7];
    Object4* __restrict m110;
    bool m118;
    uint8_t pad119[0x7];
    void* m120;
    void* m128;
    void* m130;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x160];
    int m160;
    uint16_t m164;
};

struct Object5
{
    uint8_t pad0[0x2c];
    unsigned char m2c;
    uint8_t pad2d[0x3];
    unsigned char m30;
    uint8_t pad31[0x3];
    unsigned char m34;
};

extern unsigned char DAT_142e432a8[];
uint64_t BSGeometry_GetVertexDesc(Object4*);
void BSClothUtils_BSTriShapeBuffer_fillInitialBuffers(Object*);
void BSClothUtils_BSTriShapeBuffer_setupTempBuffer(Object*, void*, uint16_t, void*);
void hclBuffer_ctor(Object*);

void* BSClothUtils_BSTriShapeBuffer_ctor(Object* apArg1, Object2* apArg2, Object5* apArg3)
{
    int64_t mask;
    mask = 0;
    hclBuffer_ctor(apArg1);
    int64_t mask2;
    *(void**)apArg1 = (void*)DAT_142e432a8;
    (&apArg1->m110)[0] = (Object4*)(apArg2);
    if (0 != apArg2)
    {
        _InterlockedIncrement((long*)&apArg2->m8);
    }
    Object4* ts;
    ts = apArg1->m110;
    Object3* sub = (Object3*)&apArg1->m118;
    apArg1->m120 = (void*)mask;
    (&apArg1->m128)[0] = (void*)mask;
    apArg1->m130 = (void*)mask;
    sub->m0 = (void*)mask;
    BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m10, ((ts->m164)), sub);
    Object4* ts2;
    ts2 = (&apArg1->m110)[0];
    int32_t value3;
    value3 = ts2->m160;
    apArg1->m28 = (void*)mask;
    (&apArg1->m34)[0] = 0x2;
    apArg1->m35 = 0x1;
    apArg1->m30 = value3;
    mask = 0x200800000000000;
    if (apArg3->m2c != 0xfa && (BSGeometry_GetVertexDesc(apArg1->m110) & mask) != 0)
    {
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m38, apArg1->m110->m164, &apArg1->m120);
    }
    mask2 = 0x401000000000000;
    if ((&apArg3->m34)[0] != 0xfa && (mask2 & BSGeometry_GetVertexDesc((&apArg1->m110)[0])) != 0)
    {
        auto t1 = apArg1->m110->m164;
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m68, ((t1)), &apArg1->m128);
    }
    if (0xfa != apArg3->m30 && (mask & BSGeometry_GetVertexDesc(apArg1->m110)) != 0 && (BSGeometry_GetVertexDesc(apArg1->m110) & mask2) != 0)
    {
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m50, (apArg1->m110->m164), &apArg1->m130);
    }
    BSClothUtils_BSTriShapeBuffer_fillInitialBuffers(apArg1);
    return apArg1;
}
}   // namespace f4m_141db1640

// @f4 0x141db1810
// BSClothUtils::BSInstantiationUtil::Mesh::Mesh
namespace f4m_141db1820 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	Member20_Object k20;
};

void BSTArrayBase_ctor(void*);

Object* BSInstantiationUtil_Mesh_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSTArrayBase_ctor(&apThis->k20);
	return apThis;
}
}   // namespace f4m_141db1820

// @f4 0x141db1bc0
// hclTransformSetUsage::hclTransformSetUsage   hcltransformsetusage.inl:11
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141db1bd0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_3

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_a;
        int m_aUsed;
        hkArray<unsigned int, hkContainerHeapAllocator> m_b;
        int m_bUsed;
        hkArray<unsigned int, hkContainerHeapAllocator> m_c;
        int m_cUsed;
        TransformTracker() throw() : m_aUsed(0), m_bUsed(0), m_cUsed(0) {}
        ~TransformTracker();
    };

    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;

    hclTransformSetUsage() throw();
};

// src: PC_PDB_2019 0x141db1bd0
hclTransformSetUsage::hclTransformSetUsage() throw()
{
    m_perComponentFlags[0] = 0;
    m_perComponentFlags[1] = 0;
    for (int i = 0; i < m_perComponentTransformTrackers.getSize(); ++i)
    {
        hkString::memSet4(m_perComponentTransformTrackers[i].m_a.begin(), 0, m_perComponentTransformTrackers[i].m_a.getSize());
        hkString::memSet4(m_perComponentTransformTrackers[i].m_c.begin(), 0, m_perComponentTransformTrackers[i].m_c.getSize());
        hkString::memSet4(m_perComponentTransformTrackers[i].m_b.begin(), 0, m_perComponentTransformTrackers[i].m_b.getSize());
    }
    m_perComponentTransformTrackers.setSize(2);
}
}   // namespace f4m_141db1bd0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141db1d40
// hkBitField::hkBitField   hkbitfield.h:471
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141db1d50 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufAlloc is slot 3)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    // Takes a buffer without checks.  src: reasoned
    HK_FORCE_INLINE void _setDataUnchecked(T* ptr, int size, int capacityAndFlags)
    {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = capacityAndFlags;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    // Makes an array of n elements.  src: reasoned
    HK_FORCE_INLINE explicit hkArray(int capacity)
    {
        const int n = capacity;
        T* p = 0;
        if (n) {
            int numBytes = n * (int)sizeof(T);
            p = static_cast<T*>(Allocator::get().bufAlloc(numBytes));
            capacity = numBytes / (int)sizeof(T);
        }
        this->_setDataUnchecked(p, n, capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    }
    // Copies n elements.  src: reasoned
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            *dst++ = *src++;
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        this->m_size = n;
    }
};

// The words of a bit field and its bit count.  src: PC_PDB_2019 (class name)
template <class ArrayType>
class hkBitFieldStorage {
public:
    static HK_FORCE_INLINE int getNumWords(int numBits) { return (numBits + 31) >> 5; }

    HK_FORCE_INLINE explicit hkBitFieldStorage(int numBits)
        : m_words(getNumWords(numBits)), m_numBits(numBits)
    {
        m_words.setSize(getNumWords(numBits));
    }

    ArrayType m_words;
    int m_numBits;
};

// The operations of a bit field over its storage.  src: PC_PDB_2019 (class name)
template <class Storage>
class hkBitFieldBase {
public:
    HK_FORCE_INLINE explicit hkBitFieldBase(int numBits) : m_storage(numBits) {}

    Storage m_storage;
};

// A resizable set of bits stored in 32-bit words.  src: PC_PDB_2019 (class name and base of 0x141db1d50)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    hkBitField(const hkBitField& other);
};

// src: PC_PDB_2019 0x141db1d50
hkBitField::hkBitField(const hkBitField& other)
    : hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >(other.m_storage.m_numBits)
{
    const int n = m_storage.m_words.getSize() < other.m_storage.m_words.getSize() ? m_storage.m_words.getSize()
                                                                                    : other.m_storage.m_words.getSize();
    hkArray<unsigned int, hkContainerHeapAllocator>::copy(m_storage.m_words.m_data, other.m_storage.m_words.m_data, n);
}
}   // namespace f4m_141db1d50
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141db1e70
// BSTArray<BSClothUtils::BSTransformSet::DeformationBone,BSTArrayHeapAllocator>::~BSTArray<BSClothUtils::BSTransformSet::DeformationBone,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141db1e80 {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSClothUtils_BSTransformSet_DeformationBoneArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141db1e80

// @f4 0x141db1eb0
// BSTArray<NiPoint3A,BSTArrayHeapAllocator>::~BSTArray<NiPoint3A,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141db1ec0 {
struct NiPoint3A;  // NiPoint3A
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint3AArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141db1ec0

// @f4 0x141db1f20
// hkArray<unsigned short,hkContainerTempAllocator>::~hkArray<unsigned short,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141db1f30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_dtor(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141db1f30

// @f4 0x141db1f80
// hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>::~hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141db1f90 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkContainerHeapAllocatorImpl : hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hclTransformSetUsage {
    struct TransformTracker {
        ~TransformTracker();
        uint8_t data[0x48];
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141db1f90
template <>
hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::~hkArray() {
    hclTransformSetUsage::TransformTracker* p = m_data;
    for (int32_t i = m_size - 1; i >= 0; --i) {
        p[i].~TransformTracker();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator alloc;
        alloc.get(this).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hclTransformSetUsage::TransformTracker)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141db1f90

// @f4 0x141db2140
// hclTransformSetUsage::TransformTracker::~TransformTracker
namespace f4m_141db2150 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

struct Arrays_141db2150
{
    hkArray<int> a;     // 0x00
    int pad10[2];
    hkArray<int> b;     // 0x18
    int pad28[2];
    hkArray<int> c;     // 0x30

    void hclTransformSetUsage_TransformTracker_dtor();
};

void Arrays_141db2150::hclTransformSetUsage_TransformTracker_dtor()
{
    c.clearAndDeallocate();
    b.clearAndDeallocate();
    a.clearAndDeallocate();
}
}   // namespace f4m_141db2150

// @f4 0x141db22a0
// hclTransformSetUsage::~hclTransformSetUsage
namespace f4m_141db22b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(T* p, int numElem) { bufFree(p, numElem * int(sizeof(T))); }
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkArrayUtil {
template <typename T>
inline void destruct(T* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}
}

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline ~hkArray()
    {
        hkArrayUtil::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// Which transforms of a transform set a cloth instance reads or writes.
class hclTransformSetUsage {
public:
    // The per-component record of the transforms touched.
    struct TransformTracker {
        ~TransformTracker();
        char m_data[0x48];
    };

    ~hclTransformSetUsage();

    uint8_t m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;
};

// src: PC_PDB_2019 0x141db22b0
hclTransformSetUsage::~hclTransformSetUsage()
{
}
}   // namespace f4m_141db22b0

// @f4 0x141db2330
// hclBuffer::operator new   hclbuffer.h:24
namespace f4m_141db2340 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclBuffer_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141db2340

// @f4 0x141db2360
// hclTransformSet::operator new   hcltransformset.h:23
namespace f4m_141db2370 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclTransformSet_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141db2370

// @f4 0x141db2390
// hclTransformSetUsage::TransformTracker::operator delete   hcltransformsetusage.h:80
namespace f4m_141db23a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: Havok SDK naming (reasoned from the slot this code calls)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};

// The slot of the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The per-thread set of allocators.
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* heap;
};

// Returns a 0x48-byte block to the calling thread's heap; a null pointer is ignored.
void hclTransformSetUsage_TransformTracker_op_delete(void* block)
{
    if (block) {
        hkMemoryRouter::getInstance().heap->blockFree(block, 0x48);
    }
}
}   // namespace f4m_141db23a0

// @f4 0x141db23d0
// hclBuffer::operator delete   hclbuffer.h:24
namespace f4m_141db23e0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclBuffer_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141db23e0

// @f4 0x141db2420
// hclInstantiationUtil::operator delete   hclinstantiationutil.h:41
namespace f4m_141db2430 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclInstantiationUtil_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141db2430

// @f4 0x141db2470
// hclTransformSet::operator delete   hcltransformset.h:23
namespace f4m_141db2480 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclTransformSet_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141db2480

// @f4 0x141db2610
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::operator=
namespace f4m_141db2620 {
void hkBitFieldStorage_op_assign(void* apThis);

void* hkBitFieldBase_op_assign(void* apThis)
{
	hkBitFieldStorage_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_141db2620

// @f4 0x141db2630
// hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >::operator=
namespace f4m_141db2640 {
class Allocator_141db2640 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int* size);
    virtual void unk20(void* block, uint32_t size);
};

struct Object_141db2640 {
    uint32_t* data;     
    int32_t size;       
    int32_t capacity;   
    uint32_t unk10;     
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator_141db2640* GlobalAllocator_141db2640()
{
    return reinterpret_cast<Allocator_141db2640*>(hkContainerHeapAllocator_s_alloc);
}

Object_141db2640* hkBitFieldStorage_op_assign(Object_141db2640* dest, Object_141db2640* source)
{
    int32_t capacity = dest->capacity;
    int32_t available = capacity & 0x3fffffff;

    if (available < source->size) {
        if (capacity >= 0)
            GlobalAllocator_141db2640()->unk20(dest->data, (uint32_t)(available * 4));
        int bytes = source->size * 4;
        dest->data = (uint32_t*)GlobalAllocator_141db2640()->unk18(&bytes);
        dest->capacity = bytes / 4;
    }

    int32_t count = source->size;
    uint32_t* destData = dest->data;
    dest->size = count;
    uint32_t* sourceData = source->data;

    for (int32_t i = 0; i < count; ++i)
        destData[i] = sourceData[i];

    dest->unk10 = source->unk10;
    return dest;
}
}   // namespace f4m_141db2640

// @f4 0x141db26f0
// hclTransformSetUsage::TransformTracker::operator=
namespace f4m_141db2700 {
void hkBitFieldStorage_op_assign(void* target, const void* source);

// Copies the three 0x18-byte parts of the source into the target (hkBitFieldStorage_op_assign each); returns the target.
char* hclTransformSetUsage_TransformTracker_op_assign(char* target, const char* source)
{
    hkBitFieldStorage_op_assign(target, source);
    hkBitFieldStorage_op_assign(target + 0x18, source + 0x18);
    hkBitFieldStorage_op_assign(target + 0x30, source + 0x30);
    return target;
}
}   // namespace f4m_141db2700

// @f4 0x141db2890
// hkBitField::operator=
namespace f4m_141db28a0 {
struct ChainedObject
{
    ChainedObject* hkBitField_op_assign();
};

void hkBitFieldStorage_op_assign(ChainedObject* object);

// Runs the setup step and returns the object for chaining.
ChainedObject* ChainedObject::hkBitField_op_assign()
{
    hkBitFieldStorage_op_assign(this);
    return this;
}
}   // namespace f4m_141db28a0

// @f4 0x141db2990
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_fbc512259b8494cfe792a34bbecdc6e3> >::operator()   bstset.h:155
namespace f4m_141db29a0 {
struct StringHolder_141db29a0
{
    char* text;
};

struct NameRef_141db29a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Matcher_141db29a0
{
    void* unk00;
    char* text;
};

struct Target_141db29a0
{
    void** slot;
};

int hkStringPtr_getLength(void* stringBase);

bool BSTSetBase_SetForEachConstShimFunctor_op_call(Matcher_141db29a0** matcher, NameRef_141db29a0** source)
{
    Matcher_141db29a0* self = *matcher;
    NameRef_141db29a0* name = *source;
    char* text = (char*)(name->unk10 & 0xfffffffffffffffe);
    int length = hkStringPtr_getLength(&name->unk10);
    if (strncmp(self->text, text, length) == 0)
    {
        *(void**)self->unk00 = name;
    }
    return *(void**)self->unk00 == 0;
}
}   // namespace f4m_141db29a0

// @f4 0x141db2a10
// BSClothUtils::BSInstantiationUtil::`scalar deleting destructor'
namespace f4m_141db2a20 {
struct Object;
struct Result1;
class Type2_58;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x1c];
	Member28_Object k28;
};

struct Result1
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* DAT_142c4a7c0[];
void BSTObjectArena_dtor(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* BSClothUtils_BSInstantiationUtil_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	BSTObjectArena_dtor(&apThis->k28);
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x68;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141db2a20

// @f4 0x141db2a80
// BSClothUtils::BSTransformSet::`scalar deleting destructor'
namespace f4m_141db2a90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void BSClothUtils_BSTransformSet_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* BSClothUtils_BSTransformSet_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    BSClothUtils_BSTransformSet_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x1c0);
    }
    return self;
}
}   // namespace f4m_141db2a90

// @f4 0x141db2ae0
// BSClothUtils::BSTriShapeBuffer::`scalar deleting destructor'
namespace f4m_141db2af0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void BSClothUtils_BSTriShapeBuffer_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* BSClothUtils_BSTriShapeBuffer_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    BSClothUtils_BSTriShapeBuffer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x140);
    }
    return self;
}
}   // namespace f4m_141db2af0

// @f4 0x141db2b40
// hclTransformSetUsage::TransformTracker::`scalar deleting destructor'
namespace f4m_141db2b50 {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hclTransformSetUsage_TransformTracker_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hclTransformSetUsage_TransformTracker_scalar_deleting_destructor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hclTransformSetUsage_TransformTracker_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(auiArg0, 0x48);
	}
	}
	return auiArg0;
}
}   // namespace f4m_141db2b50

// @f4 0x141db2b90
// hclInstantiationUtil::`scalar deleting destructor'
namespace f4m_141db2ba0 {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* hclInstantiationUtil_scalar_deleting_destructor(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x20;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141db2ba0

// @f4 0x141db2bf0
// hclTransformSet::`scalar deleting destructor'
namespace f4m_141db2c00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hclTransformSet_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* hclTransformSet_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hclTransformSet_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141db2c00

// @f4 0x141db2c50
// BSTArray<BSDynamicTriShape *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_141db2c60 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_141db2c60

// @f4 0x141db2cb0
// BSTArray<BSClothUtils::BSTransformSet::DeformationBone,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141db2cc0 {
namespace BSClothUtils
{
class BSTransformSet
{
public:
    struct DeformationBone
    {
        hkQsTransformf PreviousStepTransform;
        unsigned int uiBoneIndex;
        DeformationBone(DeformationBone&& other) : PreviousStepTransform(other.PreviousStepTransform), uiBoneIndex(other.uiBoneIndex) {}
    };
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amValue);
};
// src: PC_PDB_2019 0x141db2cc0
template<>
unsigned int BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::Add(BSClothUtils::BSTransformSet::DeformationBone&& amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, capacity, sizeof(BSClothUtils::BSTransformSet::DeformationBone));
    new (static_cast<BSClothUtils::BSTransformSet::DeformationBone*>(data) + index)
        BSClothUtils::BSTransformSet::DeformationBone(static_cast<BSClothUtils::BSTransformSet::DeformationBone&&>(amValue));
    return index;
}
}   // namespace f4m_141db2cc0

// @f4 0x141db2d20
// BSTArray<BSDynamicTriShape *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141db2d30 {
struct Array_141db2d30 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Adds one uninitialised 8-byte item to a scrap-heap array; returns its index.
uint32_t BSTArray_AddUninitialized(Array_141db2d30* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 8);
}
}   // namespace f4m_141db2d30

// @f4 0x141db2d60
// BSTArray<BSClothUtils::BSTransformSet::DeformationBone,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141db2d70 {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSClothUtils_BSTransformSet_DeformationBoneArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSClothUtils::BSTransformSet::DeformationBone) */);
}
}   // namespace f4m_141db2d70

// @f4 0x141db2da0
// BSTArray<NiPoint3A,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141db2db0 {
struct NiPoint3A;  // NiPoint3A

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3AArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(NiPoint3A) */);
}
}   // namespace f4m_141db2db0

// @f4 0x141db2de0
// BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh,BSTObjectArenaScrapAlloc,32>::Allocate   bstobjectarena.h:160
namespace f4m_141db2df0 {
uint64_t BSTObjectArena_Reserve();
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t BSTObjectArena_Allocate()
{
    const uint64_t callResult1 = BSTObjectArena_Reserve();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x18) = 0;
        BSTArrayBase_ctor(callResult1 + 0x20);
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_141db2df0

// @f4 0x141db2e20
// BSTArray<BSClothUtils::BSTransformSet::DeformationBone,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141db2e30 {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSClothUtils_BSTransformSet_DeformationBoneArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141db2e30

// @f4 0x141db2e50
// BSTArray<NiPoint3A,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141db2e60 {
struct NiPoint3A;  // NiPoint3A

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint3AArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141db2e60

// @f4 0x141db2ed0
// BSTArray<BSClothUtils::BSTransformSet::DeformationBone,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141db2ee0 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 64-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141db2ee0 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_141db2ee0::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 64);
}
}   // namespace f4m_141db2ee0

// @f4 0x141db2f60
// BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141db2f70 {
struct Pool_141db2f70;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_141db2f70* pool, unsigned int size);

struct Block_141db2f70
{
    unsigned char data[0x500];
    Block_141db2f70* next;
};

struct Pool_141db2f70
{
    unsigned char pad_0[0x10];
    Block_141db2f70** tail;
    Block_141db2f70* current;
    Block_141db2f70* recycled;
    unsigned char* cursor;
    Block_141db2f70* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_141db2f70(Pool_141db2f70* pool)
{
    Block_141db2f70* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x500)
    {
        Block_141db2f70* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_141db2f70*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x508);
        }
        if (fresh != 0)
        {
            Block_141db2f70** link = &fresh->next;
            *link = 0;
            Block_141db2f70** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x28;
    return result;
}
}   // namespace f4m_141db2f70

// @f4 0x141db2ff0
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141db3000 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141db3000
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<NiAVObject> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_141db3000

// @f4 0x141db3140
// hkArrayBase<hclTransformSetUsage::TransformTracker>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141db3150 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

struct hkpEntry;
void hclTransformSetUsage_TransformTracker_dtor(hkpEntry* entry);

struct hkpEntry {
    uint8_t unk00[0x48];
};

struct hkEntryArray {
    void hkArrayBase_clearAndDeallocate(hkMemoryAllocator* allocator);

    hkpEntry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

// Destroys the entries in reverse and frees the storage.
void hkEntryArray::hkArrayBase_clearAndDeallocate(hkMemoryAllocator* allocator) {
    hkpEntry* data = m_data;
    for (int32_t i = m_size - 1; i >= 0; --i) {
        hclTransformSetUsage_TransformTracker_dtor(&data[i]);
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hkpEntry));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141db3150

// @f4 0x141db31d0
// hclBuffer::_getRuntimeBufferSize   hclbuffer.h:33
namespace f4m_141db31e0 {
class hclBuffer;

int hclBuffer_getRuntimeBufferSize(const hclBuffer*)
{
    return 0;
}
}   // namespace f4m_141db31e0

// @f4 0x141db31e0
// hclBuffer::_prepareRuntimeBuffers   hclbuffer.h:36
namespace f4m_141db31f0 {
// Returns its second argument unchanged.
void* hclBuffer_prepareRuntimeBuffers(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141db31f0

// @f4 0x141db31f0
// hkArrayBase<hclTransformSetUsage::TransformTracker>::_reserve   hkarray.inl:76
namespace f4m_141db3200 {
// src: modding community (Havok hkResult)
struct hkResult_141db3200
{
    hkResult_141db3200(int32_t value) : result(value) {}

    int32_t result; // 0 for success
};

struct Allocator_141db3200;

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
struct Array_141db3200
{
    hkResult_141db3200 hkArrayBase_reserve(Allocator_141db3200* allocator, int32_t count);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Reallocates the array's storage to the capacity, keeping its items.
hkResult_141db3200 hkArrayUtil_reserve(Allocator_141db3200* allocator, Array_141db3200* array, int32_t capacity, int32_t itemSize);

// Makes room for count 0x48-byte items, at least doubling the capacity when it grows.
hkResult_141db3200 Array_141db3200::hkArrayBase_reserve(Allocator_141db3200* allocator, int32_t count)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < count)
    {
        int32_t doubled = capacity * 2;
        return hkArrayUtil_reserve(allocator, this, count < doubled ? doubled : count, 0x48);
    }
    return hkResult_141db3200(0);
}
}   // namespace f4m_141db3200

// @f4 0x141db3240
// hkArrayBase<hclTransformSetUsage::TransformTracker>::_setSize   hkarray.inl:310
namespace f4m_141db3250 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141db3250
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBitField
{
public:
    hkBitField() : m_numBits(0) {}

    hkArray<unsigned int, hkContainerHeapAllocator> m_words;
    int                                             m_numBits;
};

class hclTransformSetUsage
{
public:
    struct TransformTracker
    {
        ~TransformTracker();

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

template void hkArrayBase<hclTransformSetUsage::TransformTracker>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141db3250

// @f4 0x141db3340
// hkArrayBase<hkMatrix4f>::_setSize   hkarray.inl:319
namespace f4m_141db3350 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141db3350
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrix4f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template void hkArrayBase<hkMatrix4f>::_setSize(hkMemoryAllocator& alloc, int n, hkMatrix4f const& fill);
}   // namespace f4m_141db3350

// @f4 0x141db33e0
// hkArrayBase<hkQsTransformf>::_setSize   hkarray.inl:319
namespace f4m_141db33f0 {
// hkArrayBase<hkQsTransformf>::_setSize: grows the storage (doubling) when needed and fills new slots with a copy.
// src: symbol map (?_setSize@?$hkArrayBase@VhkQsTransformf@@@@QEAAXAEAVhkMemoryAllocator@@HAEBVhkQsTransformf@@@Z)

class hkMemoryAllocator;

struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
};

class hkQsTransformf
{
public:
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;

    hkQsTransformf& operator=(const hkQsTransformf& o)
    {
        m_translation = o.m_translation;
        m_rotation = o.m_rotation;
        m_scale = o.m_scale;
        return *this;
    }
};

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator& alloc, int n, const hkQsTransformf& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, sizeof(hkQsTransformf));
    }
    hkArrayUtil::constructWithCopy<hkQsTransformf>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_141db33f0

// @f4 0x141db3500
// hkArrayBase<hclTransformSetUsage::TransformTracker>::clear   hkarray.inl:90
namespace f4m_141db3510 {
// Transform tracker stored in the transform set usage array.  // src: PDB 1.10.155
struct TransformTracker
{
    char data[72];
};

// Havok array base holding transform trackers.  // src: PDB 1.10.155
struct TransformTrackerArray
{
    TransformTracker* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// TransformTracker destructor.
extern "C" void hclTransformSetUsage_TransformTracker_dtor(TransformTracker* element);

// hkArrayBase<TransformTracker>::clear  // src: PDB 1.10.155
void hkArrayBase_clear(TransformTrackerArray* array)
{
    TransformTracker* data = array->m_data;
    for (int index = array->m_size - 1; index >= 0; --index)
    {
        hclTransformSetUsage_TransformTracker_dtor(&data[index]);
    }
    array->m_size = 0;
}
}   // namespace f4m_141db3510

// @f4 0x141db3550
// hclTransformSetUsage::clear   hcltransformsetusage.inl:66
namespace f4m_141db3560 {
// Counter array: pointer and length.
struct CounterArray
{
    int* values;
    int count;  // 0x08
    uint32_t pad0c;
    uint64_t pad10;

    void Clear()
    {
        int* value = values;
        for (int i = count - 1; i >= 0; --i)
            *value++ = 0;
    }
};

// Statistics for one slot: three counter arrays.
struct SlotStatistics
{
    CounterArray first;   // 0x00
    CounterArray second;  // 0x18
    CounterArray third;   // 0x30
};

// Statistics table with two header flags.
struct StatisticsTable
{
    bool dirty;
    bool active;  // 0x01
    uint8_t pad02[6];
    SlotStatistics* slots;  // 0x08
    int slotCount;          // 0x10

    void hclTransformSetUsage_clear();
};

// Clears both flags and every counter of every slot.
void StatisticsTable::hclTransformSetUsage_clear()
{
    dirty = false;
    active = false;
    for (int i = 0; i < slotCount; ++i)
    {
        slots[i].first.Clear();
        slots[i].third.Clear();
        slots[i].second.Clear();
    }
}
}   // namespace f4m_141db3560

// @f4 0x141db35d0
// hkArray<unsigned short,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141db35e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_clearAndDeallocate(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141db35e0

// @f4 0x141db3630
// hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141db3640 {
// src: PC_PDB_2019 0x141db3640 (hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>::clearAndDeallocate,
// BSHavok/BSClothUtils.cpp); body follows the Havok hkArrayBase/hkArrayUtil templates.

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);   // slot 4

	template <class T>
	void _bufFree(T* p, int numElem) { bufFree(p, numElem * (int)sizeof(T)); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hclTransformSetUsage::TransformTracker, 0x48 bytes)
class hclTransformSetUsage
{
public:
	struct TransformTracker
	{
		~TransformTracker();

		char m_data[0x48];
	};
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
	template <class T>
	static void destruct(T* t, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
			t[i].~T();
	}
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clear()
	{
		hkArrayUtil::destruct(m_data, m_size);
		m_size = 0;
	}

	void _clearAndDeallocate(hkMemoryAllocator& alloc)
	{
		clear();
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			alloc._bufFree<T>(m_data, getCapacity());
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;                 // 00
	int m_size;                // 08
	int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
	void clearAndDeallocate();
};

template <class T, class Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
	this->_clearAndDeallocate(Allocator::get(this));
}

template void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141db3640

// @f4 0x141db36b0
// hkArrayBase<hclTransformSetUsage::TransformTracker>::copy   hkarray.inl:99
namespace f4m_141db36c0 {
// Copies one sub-object pair.  src: reasoned name
extern "C" void hkBitFieldStorage_op_assign(void* aDestination, const void* aSource);

// One 0x18-byte sub-object.
// src: reasoned name
struct SubObject
{
    char pad0[0x18];
};

// A 0x48-byte element made of three sub-objects.
// src: reasoned name
struct Element
{
    SubObject m_first;   // +0x00
    SubObject m_second;  // +0x18
    SubObject m_third;   // +0x30
};

// Copies the three sub-objects of each element pair.
// src: reasoned name
void hkArrayBase_copy(Element* aDestination, const Element* aSource, int aCount)
{
    for (int i = 0; i < aCount; ++i)
    {
        hkBitFieldStorage_op_assign(&aDestination[i].m_first, &aSource[i].m_first);
        hkBitFieldStorage_op_assign(&aDestination[i].m_second, &aSource[i].m_second);
        hkBitFieldStorage_op_assign(&aDestination[i].m_third, &aSource[i].m_third);
    }
}
}   // namespace f4m_141db36c0

// @f4 0x141db3900
// BSClothUtils::BSTriShapeBuffer::fillInitialBuffers   bsclothutils.cpp:1391
namespace f4m_141db3910 {
class BSTriShape {
public:
  char geometry[0x150];
  unsigned __int64 uiVertexDesc;
  unsigned char ucType;
  char geometryFlags[7];
  unsigned TriangleCount;
  unsigned short VertexCount;
};
class BSDynamicTriShape : public BSTriShape {};
struct hclBuffer {
  char bufferDescription[0x40];
  unsigned numNormals;
  char normalLayout[0x14];
  unsigned numTangents;
  char tangentLayout[0x14];
  unsigned numBiNormals;
  char remainingLayout[0x9c];
};
namespace BSClothUtils {
class BSTriShapeBuffer : public hclBuffer {
  BSTriShape *spTriShape;
  __m128 *pPositionBuffer, *pNormalBuffer, *pBiNormalBuffer, *pTangentBuffer;

protected:
  void fillInitialBuffers();
};
} // namespace BSClothUtils

extern const void *BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape *);
extern void BSDynamicTriShape_UnlockDynamicData(BSDynamicTriShape *);
extern float *DirectX_PackedVector_XMConvertHalfToFloatStream(float *, size_t, const unsigned short *, size_t,
                            size_t);
extern void BSGraphics_Utility_ConvertUByteToFloatStream(float *, unsigned, const unsigned char *, unsigned,
                          unsigned, float, float, unsigned short *);
extern const __m128 DirectX_g_XMInfinity, DirectX_g_XMQNaN;

namespace DirectX {
typedef __m128 XMVECTOR;
inline XMVECTOR XMVector3Normalize(const XMVECTOR &V) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));

  XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);

  XMVECTOR vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vResult, vZeroMask);
  vLengthSq = _mm_cmpneq_ps(DirectX_g_XMInfinity, vLengthSq);
  vResult = _mm_div_ps(V, vResult);
  vResult = _mm_and_ps(vResult, vZeroMask);

  XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DirectX_g_XMQNaN);
  XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
  vResult = _mm_or_ps(vTemp2, vTemp1);
  return vResult;
}

} // namespace DirectX

// src: PC_PDB_2019 0x141db3910
void BSClothUtils::BSTriShapeBuffer::fillInitialBuffers() {
  BSDynamicTriShape *shape = spTriShape->ucType == 4
                                 ? static_cast<BSDynamicTriShape *>(spTriShape)
                                 : 0;
  unsigned vertexCount = spTriShape->VertexCount;
  if (!shape)
    return;
  const unsigned char *data =
      static_cast<const unsigned char *>(BSDynamicTriShape_LockDynamicDataForRead(shape));
  unsigned stride = static_cast<unsigned>((spTriShape->uiVertexDesc >> 2) & 60);
  if (pPositionBuffer) {
    const unsigned short *positions =
        reinterpret_cast<const unsigned short *>(data);
    DirectX_PackedVector_XMConvertHalfToFloatStream(&pPositionBuffer->m128_f32[0], 16, positions, stride,
                  vertexCount);
    DirectX_PackedVector_XMConvertHalfToFloatStream(&pPositionBuffer->m128_f32[1], 16, positions + 1, stride,
                  vertexCount);
    DirectX_PackedVector_XMConvertHalfToFloatStream(&pPositionBuffer->m128_f32[2], 16, positions + 2, stride,
                  vertexCount);
    if (pTangentBuffer)
      DirectX_PackedVector_XMConvertHalfToFloatStream(&pTangentBuffer->m128_f32[0], 16, positions + 3, stride,
                    vertexCount);
  }
  if (pNormalBuffer) {
    const unsigned char *source =
        data + (static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pNormalBuffer->m128_f32[0], 4, source, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pNormalBuffer->m128_f32[1], 4, source + 1, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pNormalBuffer->m128_f32[2], 4, source + 2, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    if (pTangentBuffer)
      BSGraphics_Utility_ConvertUByteToFloatStream(&pTangentBuffer->m128_f32[1], 4, source + 3, stride,
                    vertexCount, -1.0f, 1.0f, 0);
  }
  if (pBiNormalBuffer) {
    unsigned offset =
        (static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pBiNormalBuffer->m128_f32[0], 4, data + offset, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pBiNormalBuffer->m128_f32[1], 4, data + offset + 1, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pBiNormalBuffer->m128_f32[2], 4, data + offset + 2, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    if (pTangentBuffer)
      BSGraphics_Utility_ConvertUByteToFloatStream(&pTangentBuffer->m128_f32[2], 4, data + offset + 3,
                    stride, vertexCount, -1.0f, 1.0f, 0);
  }
  if (pNormalBuffer) {
    for (unsigned i = 0; i < numNormals; ++i)
      pNormalBuffer[i] = DirectX::XMVector3Normalize(pNormalBuffer[i]);
  }
  if (pBiNormalBuffer) {
    for (unsigned i = 0; i < numBiNormals; ++i)
      pBiNormalBuffer[i] = DirectX::XMVector3Normalize(pBiNormalBuffer[i]);
  }
  if (pTangentBuffer) {
    for (unsigned i = 0; i < numTangents; ++i)
      pTangentBuffer[i] = DirectX::XMVector3Normalize(pTangentBuffer[i]);
  }
  BSDynamicTriShape_UnlockDynamicData(shape);
}
}   // namespace f4m_141db3910

// @f4 0x141db3d80
// hclTransformSet::getDebugDisplayTransform   hcltransformset.h:55
namespace f4m_141db3d90 {
class hclTransformSet;

extern const __m128 DAT_143828650;  // a constant vector
extern const __m128 DAT_143828480;  // a constant vector

// src: RTTI (slot 6 of hclTransformSet's vtable); the function's name is not known. Writes the identity entry (a zero
// vector, then the constants DAT_143828650 and DAT_143828480) into the output.
void hclTransformSet_getDebugDisplayTransform(hclTransformSet* object, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = DAT_143828650;
    out[2] = DAT_143828480;
}
}   // namespace f4m_141db3d90

// @f4 0x141db3da0
// hkMatrix4f::getIdentity   hkmatrix4f.inl:376
namespace f4m_141db3db0 {
extern char DAT_143828620;

class BGSProcedureRangeExecState
{
public:
    const void* hkMatrix4f_getIdentity() const;
};

const void* BGSProcedureRangeExecState::hkMatrix4f_getIdentity() const
{
    return &DAT_143828620;
}
}   // namespace f4m_141db3db0

// @f4 0x141db3db0
// hkArrayBase<hclSimClothInstance *>::getSize   hkarray.inl:41
namespace f4m_141db3dc0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3dc0

// @f4 0x141db3dc0
// hkArrayBase<hclClothState const *>::getSize   hkarray.inl:41
namespace f4m_141db3dd0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3dd0

// @f4 0x141db3dd0
// hkArrayBase<hclTransformSetDefinition const *>::getSize   hkarray.inl:41
namespace f4m_141db3de0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_3(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3de0

// @f4 0x141db3de0
// hkArrayBase<hclClothState::TransformSetAccess>::getSize   hkarray.inl:41
namespace f4m_141db3df0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_4(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3df0

// @f4 0x141db3df0
// hkArrayBase<hclTransformSetUsage::TransformTracker>::getSize   hkarray.inl:41
namespace f4m_141db3e00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_5(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3e00

// @f4 0x141db3e00
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::getStartBit   hkbitfield.inl:142
namespace f4m_141db3e10 {
// Returns a null pointer.
void *hkBitFieldBase_getStartBit()
{
    return 0;
}
}   // namespace f4m_141db3e10

// @f4 0x141db3e10
// hkMatrix4UtilImpl<float>::invert   hkmatrix4util.inl:113
namespace f4m_141db3e20 {
void hkMatrix4UtilAlgo_invert(void* apThis);

void* hkMatrix4UtilImpl_invert(void* apThis)
{
	hkMatrix4UtilAlgo_invert(apThis);
	return apThis;
}
}   // namespace f4m_141db3e20

// @f4 0x141db3e40
// hclBuffer::notifyActive   hclbuffer.h:48
namespace f4m_141db3e50 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



Arg1* hclBuffer_notifyActive(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace f4m_141db3e50

// @f4 0x141db3e50
// BSClothUtils::BSTriShapeBuffer::notifyBeginAccess   bsclothutils.cpp:1249
namespace f4m_141db3e60 {
extern const __m128 DAT_143828680;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

struct hclBufferUsage
{
    unsigned char m_perComponentFlags[4];
    bool m_trianglesRead;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkQsTransformf { public: __m128 q[3]; };
class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
class hkMatrix4f
{
public:
    hkVector4f col[4];
    void set(const hkQsTransformf& t);
};
class NiTransform { public: float data[13]; };

hkQsTransformf& NI2HKNS(hkQsTransformf& out, const NiTransform& in);
namespace __hkMatrix4UtilAlgo { hkResult invert(hkMatrix4f& m, const hkSimdFloat32& tol); }

namespace BSClothUtils {

class NiTriShapeLike
{
public:
    uint8_t pad[0x70];
    NiTransform world;
};

class hclBuffer
{
public:
    virtual void v0();
    uint8_t pad08[8];
    __m128* ptr10;           // 0x10
    uint8_t pad18[0x20];
    __m128* ptr38;           // 0x38
    uint8_t pad40[0x10];
    __m128* ptr50;           // 0x50
    uint8_t pad58[0x10];
    __m128* ptr68;           // 0x68
    uint8_t pad70[0x10];
    hkMatrix4f m80;          // 0x80
    hkMatrix4f mC0;          // 0xc0
    uint8_t padOO[0x110 - 0x100];
};

class BSTriShapeBuffer : public hclBuffer
{
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual hkResult notifyBeginAccess(const hclBufferUsage&);

    NiTriShapeLike* spTriShape;   // 0x110
    __m128* pPositionBuffer;      // 0x118
    __m128* pNormalBuffer;        // 0x120
    __m128* pBiNormalBuffer;      // 0x128
    __m128* pTangentBuffer;       // 0x130
};

// src: PC_PDB_2019 0x141db3e60
hkResult BSTriShapeBuffer::notifyBeginAccess(const hclBufferUsage&)
{
    ptr10 = pPositionBuffer;
    ptr38 = pNormalBuffer;
    ptr68 = pBiNormalBuffer;
    ptr50 = pTangentBuffer;
    hkQsTransformf trishapeTransfWS;
    NI2HKNS(trishapeTransfWS, spTriShape->world);
    m80.set(trishapeTransfWS);
    mC0 = m80;
    hkSimdFloat32 tol;
    tol.m_real = DAT_143828680;
    __hkMatrix4UtilAlgo::invert(mC0, tol);
    return HK_SUCCESS;
}

}
}   // namespace f4m_141db3e60

// @f4 0x141db44f0
// hclTransformSet::notifyEndAccess   hcltransformset.h:51
namespace f4m_141db4500 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



Arg1* hclTransformSet_notifyEndAccess(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace f4m_141db4500

// @f4 0x141db4500
// hclBuffer::notifyInactive   hclbuffer.h:52
namespace f4m_141db4510 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



Arg1* hclBuffer_notifyInactive(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace f4m_141db4510

// @f4 0x141db4510
// hclInstantiationUtil::postInstantiate   hclinstantiationutil.h:68
namespace f4m_141db4520 {
class hclInstantiationUtil;

// src: RTTI (slot 9 of hclInstantiationUtil's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclInstantiationUtil_postInstantiate(hclInstantiationUtil* object)
{
}
}   // namespace f4m_141db4520

// @f4 0x141db4520
// hclInstantiationUtil::preInstantiate   hclinstantiationutil.h:65
namespace f4m_141db4530 {
class hclInstantiationUtil;

// src: RTTI (slot 8 of hclInstantiationUtil's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclInstantiationUtil_preInstantiate(hclInstantiationUtil* object)
{
}
}   // namespace f4m_141db4530

// @f4 0x141db4530
// hkArray<unsigned short,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_141db4540 {
extern char hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

static inline void ConstructWithCopy_141db4540(uint16_t* p, int n, const uint16_t& t) { for (int i = 0; i < n; ++i) p[i] = t; }
struct Array_141db4540
{
    uint16_t* data;             // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArray_pushBack(const uint16_t* value);
};

void Array_141db4540::hkArray_pushBack(const uint16_t* value)
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, 2);
    ConstructWithCopy_141db4540(data + size, 1, *value);
    ++size;
}
}   // namespace f4m_141db4540

// @f4 0x141db4590
// hkArray<unsigned short,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_141db45a0 {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerTempAllocator_s_alloc[];

uint64_t hkArray_reserve(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerTempAllocator_s_alloc), arg1, (static_cast<int32_t>(static_cast<uint32_t>(arg3)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(arg3), 2);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_141db45a0

// @f4 0x141db45f0
// hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141db4600 {
struct hkMemoryAllocator;

// Heap allocator shared by Havok containers.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult
{
	hkResult() {}

	int m_enum;
};

// hkArrayUtil::_reserve: grows an array's block to the requested capacity.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// Array with the capacity's top two bits used as flags (a negative capacity means the block is not owned).
template <class T>
struct hkArrayBase
{
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

	int getCapacity() const
	{
		return m_capacityAndFlags & 0x3fffffff;
	}
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
struct hkArray : public hkArrayBase<T>
{
	void setSize(int size);
};

// Bit set stored in an array of 32-bit words.
struct hkBitField
{
	hkBitField() : m_numBits(0) {}

	hkArray<unsigned int, hkContainerHeapAllocator> m_words;
	int m_numBits;
};

struct hclTransformSetUsage
{
	// Which transforms are read, read before being written, and written.
	struct TransformTracker
	{
		hkBitField m_read;
		hkBitField m_readBeforeWrite;
		hkBitField m_written;
	};
};

// Default-constructs n trackers in place.
inline void constructTrackers(hclTransformSetUsage::TransformTracker* t, int n)
{
	for (int i = 0; i < n; ++i)
	{
		new (t + i) hclTransformSetUsage::TransformTracker();
	}
}

// hclTransformSetUsage::TransformTracker::~TransformTracker
void hclTransformSetUsage_TransformTracker_dtor(hclTransformSetUsage::TransformTracker* tracker);

// Resizes the array, destroying the trackers past the new size and default-constructing new ones.
// src: PC_PDB_2019 0x141db4600
template <>
void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::setSize(int size)
{
	const int cap = getCapacity();
	if (cap < size)
	{
		int cap2 = 2 * cap;
		int newCap = (size < cap2) ? cap2 : size;
		hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(hclTransformSetUsage::TransformTracker));
	}

	hclTransformSetUsage::TransformTracker* tail = m_data + size;
	for (int i = m_size - size - 1; i >= 0; --i)
	{
		hclTransformSetUsage_TransformTracker_dtor(tail + i);
	}

	constructTrackers(m_data + m_size, size - m_size);
	m_size = size;
}
}   // namespace f4m_141db4600

// @f4 0x141db4700
// hkArray<hkMatrix4f,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141db4710 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrix4f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141db4710
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::setSize(int n, hkMatrix4f const& fill);
}   // namespace f4m_141db4710

// @f4 0x141db47b0
// hkArray<hkQsTransformf,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141db47c0 {
// src: PC_PDB_2019 0x141db47c0 (types)
class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:

    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;   // 00
    hkQuaternionf m_rotation;   // 10
    hkVector4f m_scale;         // 20
};

struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator;

// The container heap allocator instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template <class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size, const T& fill);
};

// src: PC_PDB_2019 0x141db47c0
template <>
void hkArray<hkQsTransformf, hkContainerHeapAllocator>::setSize(int size, const hkQsTransformf& fill)
{
    int capacity = m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size)
    {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkQsTransformf));
    }
    int count = size - m_size;
    hkQsTransformf* dst = m_data + m_size;
    for (int i = 0; i < count; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace f4m_141db47c0

// @f4 0x141db4860
// BSClothUtils::BSTriShapeBuffer::setupTempBuffer   bsclothutils.cpp:1377
namespace f4m_141db4870 {
struct Arg3;
struct Arg1;

struct Arg3
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned char uc;
	char pad0d[0x3];
	unsigned int u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BSClothUtils_BSTriShapeBuffer_setupTempBuffer(void*, Arg1* apArg1, unsigned int auiArg2, Arg3* apArg3)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate((unsigned __int64)((unsigned int)auiArg2) << 4, 0x10, true);
	apArg3->u0 = r1;
	apArg1->u10 = 1;
	apArg1->uc = 0x10;
	apArg1->u8 = (unsigned int)auiArg2;
	apArg1->u0 = 0;
}
}   // namespace f4m_141db4870

// @f4 0x142af7f60
// `anonymous namespace'::`dynamic initializer for 'CachedNameExtraDataNameSC''   bsclothutils.cpp:105
namespace f4m_142af7f70 {
class BSFixedString;

extern BSFixedString CachedNameExtraDataNameSC_f;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_CachedNameExtraDataNameSC();

// src: The initializer's string literal supplies the name.
void InitializeCachedGeomNameFixedString()
{
    BSFixedString_ctor_2(&CachedNameExtraDataNameSC_f, "CachedGeomName");
    atexit_f(destroy_CachedNameExtraDataNameSC);
}
}   // namespace f4m_142af7f70

// @f4 0x142af7f90
// BSClothUtils::`dynamic initializer for 'bAnimClothLOD''   bsclothutils.cpp:1081
namespace f4m_142af7fa0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bAnimClothLOD;   // INISetting "bAnimClothLOD:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSClothUtils_destroy_bAnimClothLOD();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAnimClothLOD:Cloth": registers it with the INISettingCollection.
// src: STRING "bAnimClothLOD:Cloth" (the key of the setting at BSClothUtils_bAnimClothLOD)
void InitINISetting_bAnimClothLOD_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSClothUtils_bAnimClothLOD);
    etMemContextS = uiSaved;
    atexit_f(BSClothUtils_destroy_bAnimClothLOD);
}
}   // namespace f4m_142af7fa0

// @f4 0x142af7ff0
// BSClothUtils::`dynamic initializer for 'bDrawClothDeformedBones''   bsclothutils.cpp:1075
namespace f4m_142af8000 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bDrawClothDeformedBones;   // INISetting "bDrawClothDeformedBones:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSClothUtils_destroy_bDrawClothDeformedBones();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawClothDeformedBones:Cloth": registers it with the INISettingCollection.
// src: STRING "bDrawClothDeformedBones:Cloth" (the key of the setting at BSClothUtils_bDrawClothDeformedBones)
void InitINISetting_bDrawClothDeformedBones_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSClothUtils_bDrawClothDeformedBones);
    etMemContextS = uiSaved;
    atexit_f(BSClothUtils_destroy_bDrawClothDeformedBones);
}
}   // namespace f4m_142af8000

// @f4 0x142af8050
// BSClothUtils::`dynamic initializer for 'bDrawParticleStepPositions''   bsclothutils.cpp:1078
namespace f4m_142af8060 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bDrawParticleStepPositions;   // INISetting "bDrawParticleStepPositions:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSClothUtils_destroy_bDrawParticleStepPositions();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawParticleStepPositions:Cloth": registers it with the INISettingCollection.
// src: STRING "bDrawParticleStepPositions:Cloth" (the key of the setting at BSClothUtils_bDrawParticleStepPositions)
void InitINISetting_bDrawParticleStepPositions_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSClothUtils_bDrawParticleStepPositions);
    etMemContextS = uiSaved;
    atexit_f(BSClothUtils_destroy_bDrawParticleStepPositions);
}
}   // namespace f4m_142af8060

// @f4 0x142af80b0
// BSClothUtils::`dynamic initializer for 'bEnablePrediction''   bsclothutils.cpp:1084
namespace f4m_142af80c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bEnablePrediction;   // INISetting "bEnablePrediction:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSClothUtils_destroy_bEnablePrediction();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnablePrediction:Cloth": registers it with the INISettingCollection.
// src: STRING "bEnablePrediction:Cloth" (the key of the setting at BSClothUtils_bEnablePrediction)
void InitINISetting_bEnablePrediction_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSClothUtils_bEnablePrediction);
    etMemContextS = uiSaved;
    atexit_f(BSClothUtils_destroy_bEnablePrediction);
}
}   // namespace f4m_142af80c0

// @f4 0x142af8110
// BSClothUtils::`dynamic initializer for 'bEnableScaling''   bsclothutils.cpp:1087
namespace f4m_142af8120 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bEnableScaling;   // INISetting "bEnableScaling:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSClothUtils_destroy_bEnableScaling();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableScaling:Cloth": registers it with the INISettingCollection.
// src: STRING "bEnableScaling:Cloth" (the key of the setting at BSClothUtils_bEnableScaling)
void InitINISetting_bEnableScaling_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSClothUtils_bEnableScaling);
    etMemContextS = uiSaved;
    atexit_f(BSClothUtils_destroy_bEnableScaling);
}
}   // namespace f4m_142af8120

// @f4 0x142af8170
// BSClothUtils::`dynamic initializer for 'bLoadLocalSetupData''   bsclothutils.cpp:1072
namespace f4m_142af8180 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bLoadLocalSetupData;   // INISetting "bLoadLocalSetupData:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSClothUtils_destroy_bLoadLocalSetupData();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadLocalSetupData:Cloth": registers it with the INISettingCollection.
// src: STRING "bLoadLocalSetupData:Cloth" (the key of the setting at BSClothUtils_bLoadLocalSetupData)
void InitINISetting_bLoadLocalSetupData_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSClothUtils_bLoadLocalSetupData);
    etMemContextS = uiSaved;
    atexit_f(BSClothUtils_destroy_bLoadLocalSetupData);
}
}   // namespace f4m_142af8180

// @f4 0x142af81d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af81e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af81e0

// @f4 0x142af8340
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af8350 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146544244;
extern float DAT_146544248;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146544244 = fBS2HkScaleSC_f;
	DAT_146544248 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af8350

// @f4 0x142c00110
// `anonymous namespace'::`dynamic atexit destructor for 'CachedNameExtraDataNameSC''
namespace f4m_142c00120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CachedNameExtraDataNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_CachedNameExtraDataNameSC() { BSFixedString_dtor(&CachedNameExtraDataNameSC_f); }
}   // namespace f4m_142c00120

// @f4 0x142c00120
// BSClothUtils::`dynamic atexit destructor for 'bAnimClothLOD''
namespace f4m_142c00130 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_bAnimClothLOD;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAnimClothLOD:Cloth" (the key of the setting at BSClothUtils_bAnimClothLOD)
void DestroyINISetting_bAnimClothLOD_Cloth()
{
	BSClothUtils_bAnimClothLOD = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bAnimClothLOD));
	Setting_dtor(&BSClothUtils_bAnimClothLOD);
}
}   // namespace f4m_142c00130

// @f4 0x142c00160
// BSClothUtils::`dynamic atexit destructor for 'bDrawClothDeformedBones''
namespace f4m_142c00170 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_bDrawClothDeformedBones;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawClothDeformedBones:Cloth" (the key of the setting at BSClothUtils_bDrawClothDeformedBones)
void DestroyINISetting_bDrawClothDeformedBones_Cloth()
{
	BSClothUtils_bDrawClothDeformedBones = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bDrawClothDeformedBones));
	Setting_dtor(&BSClothUtils_bDrawClothDeformedBones);
}
}   // namespace f4m_142c00170

// @f4 0x142c001a0
// BSClothUtils::`dynamic atexit destructor for 'bDrawParticleStepPositions''
namespace f4m_142c001b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_bDrawParticleStepPositions;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawParticleStepPositions:Cloth" (the key of the setting at BSClothUtils_bDrawParticleStepPositions)
void DestroyINISetting_bDrawParticleStepPositions_Cloth()
{
	BSClothUtils_bDrawParticleStepPositions = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bDrawParticleStepPositions));
	Setting_dtor(&BSClothUtils_bDrawParticleStepPositions);
}
}   // namespace f4m_142c001b0

// @f4 0x142c001e0
// BSClothUtils::`dynamic atexit destructor for 'bEnablePrediction''
namespace f4m_142c001f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_bEnablePrediction;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnablePrediction:Cloth" (the key of the setting at BSClothUtils_bEnablePrediction)
void DestroyINISetting_bEnablePrediction_Cloth()
{
	BSClothUtils_bEnablePrediction = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bEnablePrediction));
	Setting_dtor(&BSClothUtils_bEnablePrediction);
}
}   // namespace f4m_142c001f0

// @f4 0x142c00220
// BSClothUtils::`dynamic atexit destructor for 'bEnableScaling''
namespace f4m_142c00230 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_bEnableScaling;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableScaling:Cloth" (the key of the setting at BSClothUtils_bEnableScaling)
void DestroyINISetting_bEnableScaling_Cloth()
{
	BSClothUtils_bEnableScaling = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bEnableScaling));
	Setting_dtor(&BSClothUtils_bEnableScaling);
}
}   // namespace f4m_142c00230

// @f4 0x142c00260
// BSClothUtils::`dynamic atexit destructor for 'bLoadLocalSetupData''
namespace f4m_142c00270 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_bLoadLocalSetupData;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bLoadLocalSetupData:Cloth" (the key of the setting at BSClothUtils_bLoadLocalSetupData)
void DestroyINISetting_bLoadLocalSetupData_Cloth()
{
	BSClothUtils_bLoadLocalSetupData = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bLoadLocalSetupData));
	Setting_dtor(&BSClothUtils_bLoadLocalSetupData);
}
}   // namespace f4m_142c00270

// @f4 0x142c002a0
// BSClothUtils::`dynamic atexit destructor for 'fMaxBoneSpeedBeforeDefaultStiffness''
namespace f4m_142c002b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxBoneSpeedBeforeDefaultStiffness" (the key of the setting at BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness)
void DestroyINISetting_fMaxBoneSpeedBeforeDefaultStiffness()
{
	BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness));
	Setting_dtor(&BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness);
}
}   // namespace f4m_142c002b0

// @f4 0x142c002e0
// BSClothUtils::`dynamic atexit destructor for 'fMaxRootAngleBeforeTeleport''
namespace f4m_142c002f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_fMaxRootAngleBeforeTeleport;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxRootAngleBeforeTeleport:Cloth" (the key of the setting at BSClothUtils_fMaxRootAngleBeforeTeleport)
void DestroyINISetting_fMaxRootAngleBeforeTeleport_Cloth()
{
	BSClothUtils_fMaxRootAngleBeforeTeleport = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxRootAngleBeforeTeleport));
	Setting_dtor(&BSClothUtils_fMaxRootAngleBeforeTeleport);
}
}   // namespace f4m_142c002f0

// @f4 0x142c00320
// BSClothUtils::`dynamic atexit destructor for 'fMaxRootDistanceBeforeTeleport''
namespace f4m_142c00330 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSClothUtils_fMaxRootDistanceBeforeTeleport;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxRootDistanceBeforeTeleport:Cloth" (the key of the setting at BSClothUtils_fMaxRootDistanceBeforeTeleport)
void DestroyINISetting_fMaxRootDistanceBeforeTeleport_Cloth()
{
	BSClothUtils_fMaxRootDistanceBeforeTeleport = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxRootDistanceBeforeTeleport));
	Setting_dtor(&BSClothUtils_fMaxRootDistanceBeforeTeleport);
}
}   // namespace f4m_142c00330
