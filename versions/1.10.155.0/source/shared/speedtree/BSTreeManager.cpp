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

// @f4 0x1406971f0
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::Add<BSLeafAnimNode *>   bstarray.inl:629
namespace f4m_140697200 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140697200

// @f4 0x140697260
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::Add<BSTreeNode *>   bstarray.inl:629
namespace f4m_140697270 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_2(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140697270

// @f4 0x140697460
// ArrayPartitionRecursive<NiAVObject *,int __cdecl(NiAVObject const *,NiAVObject const *),BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140697470 {
class NiAVObject;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, F&, unsigned, unsigned);

typedef NiAVObject* ItemPtr;
typedef int ItemOrder(const NiAVObject*, const NiAVObject*);

// src: PC_PDB_2019 0x140697470
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140697470

// @f4 0x140697550
// ArrayQuickSortRecursive<BSTreeNode *,DoSortTrees,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140697560 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140697560

// @f4 0x1406975e0
// ArrayQuickSortRecursive<NiAVObject *,int __cdecl(NiAVObject const *,NiAVObject const *),BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1406975f0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_2(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_2(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1406975f0

// @f4 0x140697740
// Find<NiMatrix3,ArrayEqualFunctor<NiMatrix3,NiMatrix3>,BSTArrayHeapAllocator,NiMatrix3>   bstarrayalg.h:197
namespace f4m_140697750 {
struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];

    bool operator==(const NiPoint4& rhs) const {
        enum { allTrue = 0x80, allFalse = 0x20 };
        const int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(m_pt), _mm_load_ps(rhs.m_pt)));
        const unsigned int conditions = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
        return (conditions & allTrue) != 0;
    }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];

    bool operator==(const NiMatrix3& rhs) const {
        return m_pEntry[0] == rhs.m_pEntry[0] && m_pEntry[1] == rhs.m_pEntry[1] && m_pEntry[2] == rhs.m_pEntry[2];
    }
};

template <class T, class V>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const V& value) const { return item == value; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, class F, class A, class V>
unsigned int Find(const BSTArray<T, A>&, const V&, unsigned int, const F&);

// src: PC_PDB_2019 0x140697750
template <>
unsigned int Find<NiMatrix3, ArrayEqualFunctor<NiMatrix3, NiMatrix3>, BSTArrayHeapAllocator, NiMatrix3>(
    const BSTArray<NiMatrix3, BSTArrayHeapAllocator>& arArray, const NiMatrix3& arValue,
    unsigned int aiStartIndex, const ArrayEqualFunctor<NiMatrix3, NiMatrix3>& arFunctor)
{
    unsigned int found = ~0u;
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const NiMatrix3*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_140697750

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

// @f4 0x140697a10
// QuickSort<BSTreeNode *,DoSortTrees,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140697a20 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140697a20

// @f4 0x140697a90
// QuickSort<NiAVObject *,int __cdecl(NiAVObject const *,NiAVObject const *),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140697aa0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_2(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_2(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_2(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_2(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140697aa0

// @f4 0x140697b10
// BSTArray<BSTreeNode *,BSTArrayHeapAllocator>::BSTArray<BSTreeNode *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140697b20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140697b20

// @f4 0x140697b30
// BSTArray<BoneData,BSTArrayHeapAllocator>::BSTArray<BoneData,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_140697b40 {
struct Object_140697b40;

struct Object_140697b40
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct StackObj20_140697b40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
void BSTArrayBase_ctor(void*);
unsigned char BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*, int, int);

void* BSTArray_ctor_2(Object_140697b40* apArg1, int apArg2, int apArg3)
{
    StackObj20_140697b40 tmp;
    BSTArrayHeapAllocator_ctor(apArg1, apArg2, apArg3);
    BSTArrayBase_ctor(&apArg1->m10);
    tmp.m0 = DAT_142c4a948;
    apArg1->m10 = 0;
    tmp.m8 = apArg1;
    if ((BSTArrayBase_InitialReserve(&apArg1->m10, &tmp, ((unsigned int)apArg2 > (unsigned int)apArg3 ? apArg2 : apArg3), 0x40)) != 0 && apArg3 != 0)
    {
        apArg1->m10 = apArg3;
    }
    return apArg1;
}
}   // namespace f4m_140697b40

// @f4 0x140697bc0
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140697bd0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140697bd0

// @f4 0x140697be0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140697bf0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140697bf0

// @f4 0x140697c00
// BSTArray<NiMatrix3,BSTArrayHeapAllocator>::BSTArray<NiMatrix3,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140697c10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140697c10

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

// @f4 0x140697d50
// BSTArray<BSTreeNode *,BSTArrayHeapAllocator>::~BSTArray<BSTreeNode *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140697d60 {
struct BSTreeNode;  // BSTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTreeNodePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140697d60

// @f4 0x140697d90
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140697da0 {
struct RefBase_140697da0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140697da0 { RefBase_140697da0* obj; };

struct ScrapArr_140697da0 {
    Elem_140697da0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140697da0::BSTArray_dtor_2() {
    Elem_140697da0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140697da0

// @f4 0x140697e00
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140697e10 {
struct RefBase_140697e10 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140697e10 { RefBase_140697e10* obj; };

struct ScrapArr_140697e10 {
    Elem_140697e10* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_3();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140697e10::BSTArray_dtor_3() {
    Elem_140697e10* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_140697e10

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

// @f4 0x140698220
// BSTArray<BSTreeNode *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140698230 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140698230

// @f4 0x140698280
// BSTArray<NiMatrix3,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140698290 {
// Row data of a 3x3 rotation matrix, stored as three 16-byte rows.  src: PC_PDB_2019 layout
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&other.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&other.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&other.m_pEntry[2].x));
    }
};

// Private array template until the shared BSTArray lands.  src: PC_PDB_2019 layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aValue);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x140698290
template <>
uint32_t BSTArray<NiMatrix3, BSTArrayHeapAllocator>::Add(const NiMatrix3& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t count = capacity;
    uint32_t index = BSTArrayBase::AddUninitialized(functor, count, sizeof(NiMatrix3));
    if (index != 0xFFFFFFFF) {
        new (&(*this)[index]) NiMatrix3(aValue);
    }
    return index;
}
}   // namespace f4m_140698290

// @f4 0x140698310
// BSTArray<BSTreeNode *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140698320 {
struct BSTreeNode;  // BSTreeNode

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTreeNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTreeNode*));
}
}   // namespace f4m_140698320

// @f4 0x140698350
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140698360 {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSLeafAnimNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace f4m_140698360

// @f4 0x140698390
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406983a0 {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTreeNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace f4m_1406983a0

// @f4 0x1406983d0
// BSTArray<NiMatrix3,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1406983e0 {
struct NiMatrix3;  // NiMatrix3

// BSTArray<NiMatrix3, BSTArrayHeapAllocator>
struct NiMatrix3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiMatrix3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(NiMatrix3) */);
}
}   // namespace f4m_1406983e0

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

// @f4 0x140698420
// BSTArray<BSTreeNode *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140698430 {
struct BSTreeNode;  // BSTreeNode

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTreeNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140698430

// @f4 0x140698450
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140698460 {
struct RefBase_140698460 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140698460 {
    RefBase_140698460* obj;
};
struct Elem16_140698460 {
    RefBase_140698460* obj;
    uint64_t unk08;
};

struct ScrapArr_140698460 {
    Elem8_140698460* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140698460::BSTArray_Clear(bool freeMem) {
    Elem8_140698460* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140698460

// @f4 0x1406984d0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1406984e0 {
struct RefBase_1406984e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1406984e0 {
    RefBase_1406984e0* obj;
};
struct Elem16_1406984e0 {
    RefBase_1406984e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1406984e0 {
    Elem8_1406984e0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_2(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1406984e0::BSTArray_Clear_2(bool freeMem) {
    Elem8_1406984e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406984e0

// @f4 0x140698570
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140698580 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140698580

// @f4 0x1406985c0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1406985d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1406985d0

// @f4 0x140698610
// BSPrecisionTimer::ElapsedTime   bsprecisiontimer.h:45
namespace f4m_140698620 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern float BSPrecisionTimer_fFrequencyMSRecip;
unsigned __int64 BSPrecisionTimer_GetTimer();

float BSPrecisionTimer_ElapsedTime(Object* apThis)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	return (float)((__int64)(r0 - apThis->u0)) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace f4m_140698620

// @f4 0x140698680
// BSFadeNodeCuller::GetRTTI   bsfadenodeculler.h:42
namespace f4m_140698690 {
extern void* BSFadeNodeCuller_ms_RTTI;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x146732c90.
void* BSFadeNodeCuller_GetRTTI()
{
    return &BSFadeNodeCuller_ms_RTTI;
}
}   // namespace f4m_140698690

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

// @f4 0x1406986b0
// BSTArray<BoneData,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1406986c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 64);
}
}   // namespace f4m_1406986c0

// @f4 0x1406986f0
// BSTArray<BoneData,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140698700 {
extern const void* const DAT_142c4a948[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor40ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {DAT_142c4a948, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x40) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140698700

// @f4 0x140698750
// NiCullingProcess::IsBhkBlendCollisionObject   nicullingprocess.h:44
namespace f4m_140698760 {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkBlendCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698760

// @f4 0x140698760
// NiCullingProcess::IsBhkLimitedHingeConstraint   nicullingprocess.h:44
namespace f4m_140698770 {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkLimitedHingeConstraint(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698770

// @f4 0x140698770
// NiCullingProcess::IsBhkNiCollisionObject   nicullingprocess.h:44
namespace f4m_140698780 {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkNiCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698780

// @f4 0x140698780
// NiCullingProcess::IsBhkRigidBody   nicullingprocess.h:44
namespace f4m_140698790 {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkRigidBody(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698790

// @f4 0x140698790
// NiCullingProcess::IsDynamicTriShape   nicullingprocess.h:44
namespace f4m_1406987a0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsDynamicTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987a0

// @f4 0x1406987a0
// NiCullingProcess::IsFadeNode   nicullingprocess.h:44
namespace f4m_1406987b0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsFadeNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987b0

// @f4 0x1406987b0
// NiCullingProcess::IsGeometry   nicullingprocess.h:44
namespace f4m_1406987c0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsGeometry(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987c0

// @f4 0x1406987c0
// NiCullingProcess::IsLight   nicullingprocess.h:44
namespace f4m_1406987d0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsLight(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987d0

// @f4 0x1406987d0
// NiCullingProcess::IsLinesGeom   nicullingprocess.h:44
namespace f4m_1406987e0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsLinesGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987e0

// @f4 0x1406987e0
// NiCullingProcess::IsMultiBoundNode   nicullingprocess.h:44
namespace f4m_1406987f0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsMultiBoundNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987f0

// @f4 0x1406987f0
// NiCullingProcess::IsNiGeometry   nicullingprocess.h:44
namespace f4m_140698800 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiGeometry(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698800

// @f4 0x140698800
// NiCullingProcess::IsNiTriBasedGeom   nicullingprocess.h:44
namespace f4m_140698810 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiTriBasedGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698810

// @f4 0x140698810
// NiCullingProcess::IsNiTriShape   nicullingprocess.h:44
namespace f4m_140698820 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698820

// @f4 0x140698820
// NiCullingProcess::IsNode   nicullingprocess.h:44
namespace f4m_140698830 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698830

// @f4 0x140698830
// NiCullingProcess::IsNode   nicullingprocess.h:44
namespace f4m_140698840 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNode_2(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698840

// @f4 0x140698840
// NiCullingProcess::IsParticleSystem   nicullingprocess.h:44
namespace f4m_140698850 {
class BSFadeNodeCuller;

int NiCullingProcess_IsParticleSystem(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698850

// @f4 0x140698850
// NiCullingProcess::IsParticlesGeom   nicullingprocess.h:44
namespace f4m_140698860 {
class BSFadeNodeCuller;

int NiCullingProcess_IsParticlesGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698860

// @f4 0x140698860
// NiCullingProcess::IsSegmentedTriShape   nicullingprocess.h:44
namespace f4m_140698870 {
class BSFadeNodeCuller;

int NiCullingProcess_IsSegmentedTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698870

// @f4 0x140698870
// NiCullingProcess::IsSubIndexTriShape   nicullingprocess.h:44
namespace f4m_140698880 {
class BSFadeNodeCuller;

int NiCullingProcess_IsSubIndexTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698880

// @f4 0x140698880
// NiCullingProcess::IsSwitchNode   nicullingprocess.h:44
namespace f4m_140698890 {
class BSFadeNodeCuller;

int NiCullingProcess_IsSwitchNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698890

// @f4 0x140698890
// NiCullingProcess::IsTriShape   nicullingprocess.h:44
namespace f4m_1406988a0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988a0

// @f4 0x1406988a0
// NiCullingProcess::IsTriStrips   nicullingprocess.h:44
namespace f4m_1406988b0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsTriStrips(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988b0

// @f4 0x1406988b0
// NiCullingProcess::IsbhkNPCollisionObject   nicullingprocess.h:44
namespace f4m_1406988c0 {
class BSFadeNodeCuller;

int NiCullingProcess_IsbhkNPCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988c0

// @f4 0x1406988c0
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406988d0 {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLeafAnimNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace f4m_1406988d0

// @f4 0x1406988f0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140698900 {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTreeNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace f4m_140698900

// @f4 0x1406989c0
// BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1406989d0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSLeafAnimNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1406989d0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLeafAnimNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLeafAnimNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSLeafAnimNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSLeafAnimNode>));
        size -= count;
    }
}
}   // namespace f4m_1406989d0

// @f4 0x140698aa0
// BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140698ab0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTreeNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140698ab0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTreeNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTreeNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSTreeNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSTreeNode>));
        size -= count;
    }
}
}   // namespace f4m_140698ab0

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
