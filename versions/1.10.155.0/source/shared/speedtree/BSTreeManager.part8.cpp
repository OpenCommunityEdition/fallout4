#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdexcept>
#include <vector>
#include "MemoryManager.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x140694e80
// BSTreeManager::BSTreeManager   bstreemanager.cpp:98
namespace f4m_140694e90 {
// addr: 0x140694e90
// src: reasoned; PC_PDB_2019 0x140694e90 (BSTreeManager constructor)

extern __declspec(thread) uint32_t etMemContextS;

struct MemContextScope_140694e90
{
    uint32_t saved;
    MemContextScope_140694e90(uint32_t ctx) throw() : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemContextScope_140694e90() throw() { etMemContextS = saved; }
};

struct Settings_140694e90
{
    char pad00[0x328];
    float value;
};

extern class BSTreeManager_140694e90* DAT_1458d0890;
extern bool DAT_143734350;
extern bool DAT_143734320;
extern bool DAT_143734338;
extern Settings_140694e90* BSShaderManager_St;

extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);

struct BSTArray_140694e90
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray_140694e90() throw() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};

struct NiPoint2_140694e90
{
    float x;
    float y;
};

template <class T>
struct BSTSingletonExplicit_140694e90
{
    BSTSingletonExplicit_140694e90() throw() { DAT_1458d0890 = static_cast<T*>(this); }
};

struct SpinLock_140694e90
{
    BSSpinLock lock;
    SpinLock_140694e90() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

class BSTreeManager_140694e90 : public BSTSingletonExplicit_140694e90<BSTreeManager_140694e90>
{
public:
    BSTreeManager_140694e90();

    char pad00;
    bool bTreesEnabled;
    bool bTreeAnimationsEnabled;
    bool m_bForceFullDetail;
    void* pICamera;
    SpinLock_140694e90 kSkinnedLock;
    SpinLock_140694e90 kTreeLock;
    BSTArray_140694e90 skinned;
    BSTArray_140694e90 sorted;
    BSTArray_140694e90 tree;
    char pad68[8];
    NiPoint2_140694e90 kWindDir;
    float fWindStrength;
    float fLastUpdateTime;
    float fLodDistSqr;
};

BSTreeManager_140694e90::BSTreeManager_140694e90() : pICamera(0)
{
    kWindDir.x = 0.0f;
    kWindDir.y = 1.0f;
    MemContextScope_140694e90 scope(0x47);
    m_bForceFullDetail = DAT_143734350;
    fWindStrength = 0.0300000012f;
    BSShaderManager_St->value = 3.0f;
    bTreesEnabled = DAT_143734320;
    bTreeAnimationsEnabled = DAT_143734338;
    fLodDistSqr = 3.402823466e+38F;
}
}   // namespace f4m_140694e90

// @f4 0x140694fe0
// BSTreeManager::SetCullingCamera   bstreemanager.cpp:122
namespace f4m_140694ff0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void BSTreeManager_SetCullingCamera(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_140694ff0

// @f4 0x140695930
// BSTreeManager::RemoveAllTrees   bstreemanager.cpp:608
namespace f4m_140695940 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() throw() {
    if (_InterlockedDecrement(&m_uiRefCount) == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void Remove(unsigned aiIndex, unsigned aiHowMany) throw();
  void DestructItems(unsigned aiStartIndex, unsigned aiCount) throw() {
    T *next = static_cast<T *>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
      next->~T();
  }
  void Clear() throw() {
    if (this->data) {
      DestructItems(0, size);
      this->Deallocate();
      size = 0;
    }
  }
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

class BaseTreeData {
public:
  long refCount;
  ~BaseTreeData() throw();
  static void operator delete(void *apMem) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(apMem, false);
  }
};
class TESBoundObject {
public:
  char boundModelNameAndProduce[0x108];
};
class TESObjectTREE : public TESBoundObject {
public:
  BaseTreeData *pBaseData;
};
class TESObjectREFR {
public:
  char referenceState[0xe0];
  TESBoundObject *objectReference;
  TESBoundObject *GetObjectReference() const { return objectReference; }
};
class NiAVObject : public NiRefObject {
public:
  char objectData[0x110 - 0x10];
  TESObjectREFR *uiUserData;
};
class BSTreeNode : public NiAVObject {};
class BSLeafAnimNode : public NiAVObject {};

class BSTreeManager {
public:
  struct IQueryCullingCamera;
  char singleton;
  bool bTreesEnabled;
  bool bTreeAnimationsEnabled;
  bool m_bForceFullDetail;
  IQueryCullingCamera *pICamera;
  BSSpinLock kSkinnedLock;
  BSSpinLock kTreeLock;
  BSTArray<NiPointer<BSTreeNode> > kSkinnedTreeList;
  BSTArray<BSTreeNode *> kSortedVisibleTreeA;
  BSTArray<NiPointer<BSLeafAnimNode> > kTreeList;
  void RemoveAllTrees();
};

// src: PC_PDB_2019 0x140695940
void BSTreeManager::RemoveAllTrees() {
  {
    BSAutoLock<BSSpinLock> lock(kSkinnedLock);
    for (int i = kSkinnedTreeList.size - 1; i >= 0; --i) {
      BSTreeNode *node = kSkinnedTreeList[i];
      kSkinnedTreeList.Remove(i, 1);
      TESObjectTREE *tree =
          node->uiUserData
              ? static_cast<TESObjectTREE *>(node->uiUserData->GetObjectReference())
              : 0;
      if (tree) {
        BaseTreeData *data = tree->pBaseData;
        if (data) {
          unsigned uiCount = _InterlockedDecrement(&data->refCount);
          if (uiCount == 0) {
            tree->pBaseData = 0;
            delete data;
          }
        }
      }
    }
  }
  unsigned thread = GetCurrentThreadId();
  long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&kTreeLock.lockCount));
  if (kTreeLock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(count, 1, 0)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    kTreeLock.owningThread = thread;
    _mm_mfence();
  }
  kTreeList.Clear();
  kTreeLock.Unlock();
}
}   // namespace f4m_140695940

// @f4 0x140695b10
// BSTreeManager::SortBranches   bstreemanager.cpp:740
namespace f4m_140695b20 {
class NiAVObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    NiPoint3 worldPosition;   // 0xa0
};

// src: reasoned name (sorts the array of NiAVObject pointers in BSTreeManager::AddSkinnedTree)
// Orders the objects by rising height in the world.
int CompareHeight(const NiAVObject* left, const NiAVObject* right)
{
    const float difference = left->worldPosition.z - right->worldPosition.z;
    if (!(difference >= 0.0f))
        return -1;
    return difference > 0.0f;
}
}   // namespace f4m_140695b20

// @f4 0x140696100
// BSTreeManager::SetTreesEnabled   bstreemanager.cpp:402
namespace f4m_140696110 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140696110 {
    uint8_t unknown0[1];
    bool value;
};

// Stores the incoming value into the object's field.
void BSTreeManager_SetTreesEnabled(Owner_140696110* p, bool value) { p->value = value; }
}   // namespace f4m_140696110

// @f4 0x140696110
// BSTreeManager::UpdateBranchAnimations   bstreemanager.cpp:762
namespace f4m_140696120 {
extern "C" void UpdateBranchAnimations_Impl(void* self, void* a2, void* a3, void* a4, float a5);

extern "C" void BSTreeManager_UpdateBranchAnimations(void* self, void* a2, void* a3, void* a4)
{
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x78);
    void* r10 = a4;
    void* p20 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a4) + 0x20);
    void* p8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r10) + 8);
    UpdateBranchAnimations_Impl(a2, reinterpret_cast<uint8_t*>(a3) + 0xD8, p8, p20, value);
}
}   // namespace f4m_140696120

// @f4 0x1406961b0
// BSTreeManager::SetTreeFlexibility   bstreemanager.cpp:658
namespace f4m_1406961c0 {
// src: PC_PDB_2019 0x1406961c0
struct TESObjectTREE;  // src: PDB 1.10.155

struct BSTreeManager  // src: PDB 1.10.155
{
    enum etTreePart  // src: PDB 1.10.155
    {
        TREE_PART_TRUNK,
        TREE_PART_BRANCH,
        TREE_PART_LEAF,
    };

    void SetTreeFlexibility(TESObjectTREE* apBaseTree, float afValue, etTreePart aeTreePart);
};

struct OBJ_TREE  // src: PDB 1.10.155
{
    float fTrunkFlexibility;
    float fBranchFlexibility;
    float fTrunkAmplitude;
    float fFrontAmplitude;
    float fBackAmplitude;
    float fSideAmplitude;
    float fFrontFrequency;
    float fBackFrequency;
    float fSideFrequency;
    float fUnused;
    float fLeafAmplitude;
    float fLeafFrequency;
};

struct TESObjectTREE  // src: PDB 1.10.155
{
    char base[216];
    OBJ_TREE Data;
};

void BSTreeManager::SetTreeFlexibility(TESObjectTREE* apBaseTree, float afValue, etTreePart aeTreePart)  // src: PC_PDB_2019 0x1406961c0
{
    switch (aeTreePart)
    {
    case TREE_PART_TRUNK:
        apBaseTree->Data.fTrunkFlexibility = afValue;
        apBaseTree->Data.fTrunkAmplitude = afValue * 0.1f * 0.4f;
        break;

    case TREE_PART_BRANCH:
    {
        float amplitude = 0.4f;
        apBaseTree->Data.fBranchFlexibility = afValue;
        float value = afValue * 0.1f;
        float frequency = 0.0f;
        float scaled = value * 0.4f;
        if (!(scaled > 0.4f))
        {
            amplitude = scaled;
            if (!(scaled >= 0.0f))
                amplitude = 0.0f;
        }
        apBaseTree->Data.fBackAmplitude = amplitude;
        apBaseTree->Data.fFrontAmplitude = amplitude * 0.75f;
        apBaseTree->Data.fSideAmplitude = amplitude * 0.85f;
        float chosen = 5.0f;
        float frequencyScaled = value * chosen;
        if (frequencyScaled > chosen || (chosen = frequencyScaled, frequencyScaled >= 0.0f))
            frequency = chosen;
        apBaseTree->Data.fFrontFrequency = frequency;
        apBaseTree->Data.fBackFrequency = frequency;
        apBaseTree->Data.fSideFrequency = frequency * 0.8f;
        break;
    }

    case TREE_PART_LEAF:
    {
        float amplitude = 10.0f;
        float value = afValue * 0.1f;
        float frequency = 0.0f;
        float scaled = value * 10.0f;
        if (!(scaled > 10.0f))
        {
            amplitude = scaled;
            if (!(scaled >= 0.0f))
                amplitude = 0.0f;
        }
        float chosen = 5.0f;
        float frequencyScaled = value * chosen;
        if (frequencyScaled > chosen || (chosen = frequencyScaled, frequencyScaled >= 0.0f))
            frequency = chosen;
        apBaseTree->Data.fLeafAmplitude = amplitude;
        apBaseTree->Data.fLeafFrequency = frequency;
        break;
    }
    }
}
}   // namespace f4m_1406961c0

// @f4 0x1406962e0
// GetWindNoise   bstreemanager_win32.cxx:38
namespace f4m_1406962f0 {
#define NDEBUG

using namespace DirectX;

extern "C" const float DAT_142c49dd8;  // Pi

enum etWindType
{
    WIND_TYPE_PERIODIC = 0,
    WIND_TYPE_SMOOTH = 1,
    WIND_TYPE_TURBULENT = 2,
    WIND_TYPE_TURBULENT2 = 3
};

extern "C" __m128 DAT_143734450;  // PeriodicC
extern "C" __m128 DAT_143734460;  // SmoothC
extern "C" const __m128 DAT_142cebcf0;  // SmoothBC
extern SettingT<INISettingCollection> fFlutterTurbulentC0;
extern SettingT<INISettingCollection> fFlutterTurbulentC1;
extern SettingT<INISettingCollection> fFlutterTurbulentC2;
extern SettingT<INISettingCollection> fFlutterTurbulentC3;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC0;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC1;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC2;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC3;

// src: PC_PDB_2019 0x1406962f0
float GetWindNoise(float afTime, etWindType aeWindType)
{
    XMVECTOR TurbulentC = { fFlutterTurbulentC0.Float() * DAT_142c49dd8,
        fFlutterTurbulentC1.Float() * DAT_142c49dd8, fFlutterTurbulentC2.Float() * DAT_142c49dd8,
        fFlutterTurbulentC3.Float() * DAT_142c49dd8 };
    XMVECTOR TurbulentSinC = { fFlutterTurbulentSinC0.Float() * DAT_142c49dd8,
        fFlutterTurbulentSinC1.Float(), fFlutterTurbulentSinC2.Float(), fFlutterTurbulentSinC3.Float() };
    const XMVECTOR time = XMLoadFloat(&afTime);
    XMVECTOR noise;

    switch (aeWindType)
    {
    case WIND_TYPE_PERIODIC:
    {
        XMVECTOR sine, cosine;
        XMVectorSinCosEst(&sine, &cosine, XMVectorSplatX(time) * DAT_143734450);
        noise = XMVectorSplatZ(DAT_143734450) * sine + XMVectorSplatY(cosine);
        break;
    }
    case WIND_TYPE_SMOOTH:
    {
        XMVECTOR sine, cosine;
        XMVectorSinCosEst(&sine, &cosine, XMVectorSplatX(time) * DAT_143734460);
        XMVECTOR harmonics = XMVectorSplatZ(cosine) * cosine;
        noise = XMVectorSplatY(harmonics) * (cosine * cosine) + XMVectorSplatW(sine * DAT_142cebcf0);
        break;
    }
    case WIND_TYPE_TURBULENT:
    {
        XMVECTOR timeVector = XMVectorSplatX(time);
        const XMVECTOR cosinePhase = timeVector * TurbulentC;
        timeVector *= TurbulentSinC;
        const XMVECTOR cosine = XMVectorCosEst(cosinePhase);
        const XMVECTOR sine = XMVectorSinEst(timeVector);
        const XMVECTOR harmonics = (XMVectorSplatW(cosine) * XMVectorSplatZ(cosine)) * (XMVectorSplatY(cosine) * cosine);
        const XMVECTOR flutter = sine * XMVectorSplatY(TurbulentSinC);
        noise = flutter + harmonics;
        break;
    }
    case WIND_TYPE_TURBULENT2:
    {
        XMVECTOR sine = XMVectorSinEst(XMVectorSplatX(time) * TurbulentC) * XMVectorSplatW(TurbulentSinC);
        noise = (XMVectorSplatW(sine) + XMVectorSplatZ(sine)) + (XMVectorSplatY(sine) + sine);
        break;
    }
    default:
        noise = XMVectorSplatW(DAT_143734450);
        break;
    }
    XMStoreFloat(&afTime, noise);
    return afTime;
}
}   // namespace f4m_1406962f0

// @f4 0x140696fc0
// <lambda_e669d7a9f6bd98eaabbd58fc5043365a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140696fd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e669d7a9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140696fd0

// @f4 0x140697040
// <lambda_14de41dcd47f058e21ab547219005aed>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140697050 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_14de41dc_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140697050

// @f4 0x1406970d0
// <lambda_b986e69ebcbeebcb8649410cedf1d82d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406970e0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_b986e69e_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406970e0

// @f4 0x140697120
// <lambda_b986e69ebcbeebcb8649410cedf1d82d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140697130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b986e69e(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140697130

// @f4 0x1406971a0
// <lambda_50590b6e39b55804c74be4b405feaa14>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406971b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_50590b6e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406971b0

// @f4 0x1406971c0
// <lambda_50590b6e39b55804c74be4b405feaa14>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406971d0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_50590b6e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406971d0

// @f4 0x140697940
// BSTreeNodeUtils::Iterate<BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>,UpdateTreeAnimationsFunctor>   bstreemanager.cpp:80
namespace f4m_140697950 {
int64_t BSPrecisionTimer_GetTimer();  // current tick count
extern int64_t BSTreeNodeUtils_kTreeAnimationTimer;  // budget start tick
extern int64_t DAT_145a012f0;  // budget length

struct ItemData
{
	uint8_t unk000[0xE0];
	void*   unkE0;  // E0
};

struct Item
{
	bool IsActive() const { return ((flags >> 42) & 1) != 0; }

	uint8_t   unk000[0xA0];
	float     position[4];  // A0
	uint8_t   unk0B0[0x58];
	uint64_t  flags;        // 108
	ItemData* data;         // 110
	uint8_t   unk118[0xA8];
	float     distanceSq;   // 1C0
	uint32_t  pad1C4;       // 1C4
	uint32_t  pad1C8;       // 1C8
	float     elapsed;      // 1CC
};

struct ItemArray
{
	Item**   data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

struct UpdateContext
{
	__m128    origin;   // 00
	float     delta;    // 10
	uint32_t  pad14;    // 14
	uint32_t* counter;  // 18
};

void BSTreeNodeUtils_Iterate(ItemArray& a_items, UpdateContext& a_context)
{
	for (uint32_t i = 0; i < a_items.size; ++i) {
		if ((i & 3) == 0 && BSPrecisionTimer_GetTimer() - BSTreeNodeUtils_kTreeAnimationTimer > DAT_145a012f0)
			return;
		Item* item = a_items.data[i];
		if (item && item->data && item->data->unkE0 && item->IsActive()) {
			item->elapsed += a_context.delta;
			__m128 diff = _mm_sub_ps(_mm_loadu_ps(item->position), a_context.origin);
			__m128 sq = _mm_mul_ps(diff, diff);
			__m128 yz = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(2, 1, 2, 1));
			sq = _mm_add_ss(sq, yz);
			yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
			_mm_store_ss(&item->distanceSq, _mm_add_ss(sq, yz));
			++*a_context.counter;
		}
	}
}
}   // namespace f4m_140697950

// @f4 0x140697c70
// BSFadeNodeCuller::BSFadeNodeCuller   bsfadenodeculler.h:47
namespace f4m_140697c80 {
extern char DAT_142cebd28;

struct VtableObject {
    void* vtable;
};

void NiCullingProcess_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BSFadeNodeCuller_ctor(VtableObject* object)
{
    NiCullingProcess_ctor(object);
    object->vtable = &DAT_142cebd28;
    return object;
}
}   // namespace f4m_140697c80

// @f4 0x140697ca0
// BaseTreeData::BaseTreeData   tesobjecttree_defs.h:95
namespace f4m_140697cb0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BoneData,BSTArrayHeapAllocator>::BSTArray(uint,uint)  // src: modding community (Buffout 4 PDB)
void BSTArray_ctor_2(void* array, uint32_t count, uint32_t capacity);

// An array whose first block has a given size.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BoneDataArray {
    BoneDataArray(uint32_t count) { BSTArray_ctor_2(this, count, count); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The bones of a tree model.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BaseTreeData {
public:
    BaseTreeData(uint32_t boneCount);

    uint32_t flags;
    BoneDataArray bones;
    BSTArray branches;
};

// src: modding community (Buffout 4 PDB)
BaseTreeData::BaseTreeData(uint32_t boneCount) : flags(0), bones(boneCount)
{
}
}   // namespace f4m_140697cb0

// @f4 0x140698000
// UpdateSkinnedTreeAnimationsFunctor::operator()   bstreemanager.cpp:188
namespace f4m_140698010 {
// src: PC_PDB_2019 0x140698010 (declaration types; members are read and written at byte offsets)

void UpdateBranchAnimations_Impl(uint8_t*, uint8_t*, uint8_t*, uint8_t*, float);
void NiAVObject_UpdateSelected(uint8_t*, uint8_t*);

struct Acce0_uint64_t_140698010 {
    uint8_t pad[0xe0];
    uint64_t f;
    uint64_t Get() const { return f; }
};

void UpdateSkinnedTreeAnimationsFunctor_op_call(uint8_t* self, uint8_t* a1)
{
    uint64_t l28[4];
    uint64_t v0;
    uint64_t t0;
    if (((uint64_t)a1 != (uint64_t)0)) {
            v0 = (*(uint64_t*)(a1 + 0x110) != (uint64_t)0) ? ((const Acce0_uint64_t_140698010*)(*(uint64_t*)(a1 + 0x110)))->Get() : (uint64_t)0;
        if ((v0 != (uint64_t)0)) {
            t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x108);
            if ((t0 != (uint64_t)0)) {
                *(float*)(a1 + 0x1cc) = (*(float*)(a1 + 0x1cc) + *(float*)(self));
                UpdateBranchAnimations_Impl(a1, (uint8_t*)(v0 + (uint64_t)0xd8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20), *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10) + 0x78));
                *(uint64_t*)(a1 + 0x108) = (*(uint64_t*)(a1 + 0x108) | (uint64_t)0x10);
                *(float*)((uint8_t*)l28) = 0.0f;
                *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
                *(uint64_t*)((uint8_t*)l28 + 0x14) = (uint64_t)0;
                *(uint32_t*)((uint8_t*)l28 + 0x10) = 0x200;
                NiAVObject_UpdateSelected(a1, ((uint8_t*)l28));
                *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) + 1);
            }
        }
    }
}
}   // namespace f4m_140698010

// @f4 0x140698140
// NiPointer<BSTreeNode>::`scalar deleting destructor'
namespace f4m_140698150 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140698150

// @f4 0x1406981b0
// BSFadeNodeCuller::`scalar deleting destructor'
namespace f4m_1406981c0 {
struct NiCullingProcess;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiCullingProcess_dtor(NiCullingProcess* process);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NiCullingProcess* BSFadeNodeCuller_scalar_deleting_destructor(NiCullingProcess* process, uint32_t deletionFlags)
{
    NiCullingProcess_dtor(process);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, process, false);
    }
    return process;
}
}   // namespace f4m_1406981c0

// @f4 0x140698410
// NiCullingProcess::AppendVirtual   nicullingprocess.h:226
namespace f4m_140698420 {
extern void (*imp_DebugBreak)(void);

void NiCullingProcess_AppendVirtual(void)
{
    imp_DebugBreak();
    return;
}
}   // namespace f4m_140698420

// @f4 0x140698690
// TESObjectTREE::GetTreeType   tesobjecttree.h:87
namespace f4m_1406986a0 {
struct Obj {
    char m_pad[0x110];
    int m_value;
};

int TESObjectTREE_GetTreeType(Obj* self) { return self->m_value; }
}   // namespace f4m_1406986a0

// @f4 0x1406986a0
// UpdateTreeAnimationsFunctor::InitCamV   bstreemanager_win32.cxx:230
namespace f4m_1406986b0 {
// src: Havok hkVector4
struct hkVector4_1406986b0
{
    __m128 quad;
};

// Reasoned: an object with four floats at 0xa0 (not 16-byte aligned).
struct FUN_1406986b0_Object
{
    uint8_t unk00[0xa0];
    float   values[4]; // 0xa0
};

void UpdateTreeAnimationsFunctor_InitCamV(hkVector4_1406986b0& out, const FUN_1406986b0_Object& object)
{
    out.quad = _mm_loadu_ps(object.values);
}
}   // namespace f4m_1406986b0

// @f4 0x140698e40
// DirectX::XMVectorSinCosEst   directxmathvector.inl:4549
namespace f4m_140698e50 {
// src: PC_PDB_2019 0x140698e50
// DirectX::XMVectorSinCosEst reduces to [-pi, pi], folds to [-pi/2, pi/2],
// then evaluates the 7/6-degree minimax sine and cosine polynomials.

namespace {
__declspec(align(16)) struct Vec4F { union { float f[4]; __m128 v; }; inline operator __m128() const { return v; } inline operator __m128i() const { return _mm_castps_si128(v); } };
__declspec(align(16)) struct Vec4I { union { int i[4]; __m128 v; }; inline operator __m128() const { return v; } inline operator __m128i() const { return _mm_castps_si128(v); } };
}
extern const Vec4F DirectX_g_XMNoFraction;
extern const Vec4I DirectX_g_XMAbsMask;
extern const Vec4F DirectX_g_XMOne;
extern const Vec4F DirectX_g_XMNegativeOne;
extern const Vec4I DirectX_g_XMNegativeZero;
extern const Vec4F DirectX_g_XMReciprocalTwoPi;
extern const Vec4F DirectX_g_XMTwoPi;
extern const Vec4F DirectX_g_XMPi;
extern const Vec4F DirectX_g_XMHalfPi;
extern const Vec4F DirectX_g_XMSinCoefficients1;
extern const Vec4F DirectX_g_XMCosCoefficients1;

inline __m128 Round(__m128 V)
{
    __m128i vTest = _mm_and_si128(_mm_castps_si128(V), DirectX_g_XMAbsMask);
    vTest = _mm_cmplt_epi32(vTest, DirectX_g_XMNoFraction);
    __m128i vInt = _mm_cvtps_epi32(V);
    __m128 vResult = _mm_cvtepi32_ps(vInt);
    vResult = _mm_and_ps(vResult, _mm_castsi128_ps(vTest));
    vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
    return _mm_or_ps(vResult, _mm_castsi128_ps(vTest));
}
inline __m128 ModAngles(__m128 Angles)
{
    __m128 vResult = _mm_mul_ps(Angles, DirectX_g_XMReciprocalTwoPi);
    vResult = Round(vResult);
    vResult = _mm_mul_ps(vResult, DirectX_g_XMTwoPi);
    return _mm_sub_ps(Angles, vResult);
}
namespace DirectX {
void XMVectorSinCosEst(__m128* pSin, __m128* pCos, const __m128& V)
{
    __m128 x = ModAngles(V);
    __m128 sign = _mm_and_ps(x, (__m128)DirectX_g_XMNegativeZero);
    __m128 c = _mm_or_ps(DirectX_g_XMPi, sign);
    __m128 absx = _mm_andnot_ps(sign, x);
    __m128 rflx = _mm_sub_ps(c, x);
    __m128 comp = _mm_cmple_ps(absx, DirectX_g_XMHalfPi);
    __m128 select0 = _mm_and_ps(comp, x);
    __m128 select1 = _mm_andnot_ps(comp, rflx);
    x = _mm_or_ps(select0, select1);
    select0 = _mm_and_ps(comp, DirectX_g_XMOne);
    select1 = _mm_andnot_ps(comp, DirectX_g_XMNegativeOne);
    sign = _mm_or_ps(select0, select1);
    __m128 x2 = _mm_mul_ps(x, x);
    const __m128 SEC = DirectX_g_XMSinCoefficients1;
    __m128 k = _mm_shuffle_ps(SEC, SEC, 0xff);
    __m128 r = _mm_mul_ps(k, x2);
    k = _mm_shuffle_ps(SEC, SEC, 0xaa); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    k = _mm_shuffle_ps(SEC, SEC, 0x55); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    r = _mm_add_ps(r, DirectX_g_XMOne); r = _mm_mul_ps(r, x); *pSin = r;
    const __m128 CEC = DirectX_g_XMCosCoefficients1;
    k = _mm_shuffle_ps(CEC, CEC, 0xff); r = _mm_mul_ps(k, x2);
    k = _mm_shuffle_ps(CEC, CEC, 0xaa); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    k = _mm_shuffle_ps(CEC, CEC, 0x55); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    r = _mm_add_ps(r, DirectX_g_XMOne); r = _mm_mul_ps(r, sign); *pCos = r;
}
}
}   // namespace f4m_140698e50

// @f4 0x142a546f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a54700 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a54700

// @f4 0x142a54700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a54710 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a54710

// @f4 0x142a54710
// `dynamic initializer for 'BSTreeManager::bEnableTreeAnimations''   bstreemanager.cpp:48
namespace f4m_142a54720 {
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
extern Setting BSTreeManager_bEnableTreeAnimations;   // INISetting "bEnableTreeAnimations:Trees"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bEnableTreeAnimations();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableTreeAnimations:Trees": registers it with the INISettingCollection.
// src: STRING "bEnableTreeAnimations:Trees" (the key of the setting at BSTreeManager_bEnableTreeAnimations)
void InitINISetting_bEnableTreeAnimations_Trees()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSTreeManager_bEnableTreeAnimations);
    etMemContextS = uiSaved;
    atexit_f(destroy_bEnableTreeAnimations);
}
}   // namespace f4m_142a54720

// @f4 0x142a54770
// `dynamic initializer for 'BSTreeManager::bEnableTrees''   bstreemanager.cpp:47
namespace f4m_142a54780 {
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
extern Setting BSTreeManager_bEnableTrees;   // INISetting "bEnableTrees:Trees"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bEnableTrees();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableTrees:Trees": registers it with the INISettingCollection.
// src: STRING "bEnableTrees:Trees" (the key of the setting at BSTreeManager_bEnableTrees)
void InitINISetting_bEnableTrees_Trees()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSTreeManager_bEnableTrees);
    etMemContextS = uiSaved;
    atexit_f(destroy_bEnableTrees);
}
}   // namespace f4m_142a54780

// @f4 0x142a547d0
// `dynamic initializer for 'BSTreeManager::bForceFullDetail''   bstreemanager.cpp:49
namespace f4m_142a547e0 {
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
extern Setting BSTreeManager_bForceFullDetail;   // INISetting "bForceFullDetail:Trees"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bForceFullDetail();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceFullDetail:Trees": registers it with the INISettingCollection.
// src: STRING "bForceFullDetail:Trees" (the key of the setting at BSTreeManager_bForceFullDetail)
void InitINISetting_bForceFullDetail_Trees()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSTreeManager_bForceFullDetail);
    etMemContextS = uiSaved;
    atexit_f(destroy_bForceFullDetail);
}
}   // namespace f4m_142a547e0

// @f4 0x142a54830
// `dynamic initializer for 'BSTreeManager::bPickSkinnedTrees''   bstreemanager.cpp:50
namespace f4m_142a54840 {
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
extern Setting BSTreeManager_bPickSkinnedTrees;   // INISetting "bPickSkinnedTrees:Trees"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bPickSkinnedTrees();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPickSkinnedTrees:Trees": registers it with the INISettingCollection.
// src: STRING "bPickSkinnedTrees:Trees" (the key of the setting at BSTreeManager_bPickSkinnedTrees)
void InitINISetting_bPickSkinnedTrees_Trees()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSTreeManager_bPickSkinnedTrees);
    etMemContextS = uiSaved;
    atexit_f(destroy_bPickSkinnedTrees);
}
}   // namespace f4m_142a54840

// @f4 0x142a54890
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a548a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a548a0

// @f4 0x142bb77a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bb77b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bb77b0

// @f4 0x142bb77b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb77c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bb77c0

// @f4 0x142bb77c0
// `dynamic atexit destructor for 'BSTreeManager::bEnableTreeAnimations''
namespace f4m_142bb77d0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bEnableTreeAnimations:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bEnableTreeAnimations;

// Exit-time destructor of the INI setting "bEnableTreeAnimations:Trees".  src: STRING "bEnableTreeAnimations:Trees" (the setting's key)
void DestroyINISetting_bEnableTreeAnimations_Trees()
{
    BSTreeManager_bEnableTreeAnimations.~SettingT();
}
}   // namespace f4m_142bb77d0

// @f4 0x142bb7800
// `dynamic atexit destructor for 'BSTreeManager::bEnableTrees''
namespace f4m_142bb7810 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bEnableTrees:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bEnableTrees;

// Exit-time destructor of the INI setting "bEnableTrees:Trees".  src: STRING "bEnableTrees:Trees" (the setting's key)
void DestroyINISetting_bEnableTrees_Trees()
{
    BSTreeManager_bEnableTrees.~SettingT();
}
}   // namespace f4m_142bb7810

// @f4 0x142bb7840
// `dynamic atexit destructor for 'BSTreeManager::bForceFullDetail''
namespace f4m_142bb7850 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceFullDetail:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bForceFullDetail;

// Exit-time destructor of the INI setting "bForceFullDetail:Trees".  src: STRING "bForceFullDetail:Trees" (the setting's key)
void DestroyINISetting_bForceFullDetail_Trees()
{
    BSTreeManager_bForceFullDetail.~SettingT();
}
}   // namespace f4m_142bb7850

// @f4 0x142bb7880
// `dynamic atexit destructor for 'BSTreeManager::bPickSkinnedTrees''
namespace f4m_142bb7890 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPickSkinnedTrees:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bPickSkinnedTrees;

// Exit-time destructor of the INI setting "bPickSkinnedTrees:Trees".  src: STRING "bPickSkinnedTrees:Trees" (the setting's key)
void DestroyINISetting_bPickSkinnedTrees_Trees()
{
    BSTreeManager_bPickSkinnedTrees.~SettingT();
}
}   // namespace f4m_142bb7890
