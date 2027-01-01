#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>

// @f4 0x1407fe8b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407fe8c0 {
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
}   // namespace f4m_1407fe8c0

// @f4 0x1407fe900
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407fe910 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_op_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_1407fe910

// @f4 0x1407fe950
// AnimationSystemUtils::QueuedReferenceAnimationTask::QueuedReferenceAnimationTask   animationsystemfileloadutils.cpp:25
namespace f4m_1407fe960 {
struct AnimationGraphHolder;
struct AnimationTaskData;

struct AnimatedReference
{
    unsigned char formState[0x28];
    volatile long references;
    unsigned char referenceState[0x1c];
    const void* animationDispatch;

    AnimationGraphHolder* AnimationGraph()
    {
        return reinterpret_cast<AnimationGraphHolder*>(&animationDispatch);
    }
};

struct ReferencePointer
{
    AnimatedReference* reference;

    ReferencePointer(const ReferencePointer& source) : reference(source.reference)
    {
        Attach(source.reference);
    }

    void Attach(AnimatedReference* object)
    {
        if (object)
            _InterlockedIncrement(&object->references);
        reference = object;
    }
};

struct QueuedReferenceAnimationTask;
void IAnimationGraphManagerLoadingTask_ctor(QueuedReferenceAnimationTask* task, const AnimationTaskData* data, uint32_t flags);
void IAnimationGraphManagerHolder_ClearAnimationGraphManager(AnimationGraphHolder* holder);
extern const void* DAT_142d049a8[];
extern const void* DAT_142d04a70[];

struct QueuedReferenceAnimationTask
{
    const void* dispatch;
    unsigned char baseTaskState[0x58];
    const void* secondaryDispatch;
    unsigned char animationState[0x2b0];
    ReferencePointer target;

    QueuedReferenceAnimationTask* AnimationSystemUtils_QueuedReferenceAnimationTask_ctor(const ReferencePointer& reference,
                                               const AnimationTaskData* data, uint32_t flags);
};

QueuedReferenceAnimationTask* QueuedReferenceAnimationTask::AnimationSystemUtils_QueuedReferenceAnimationTask_ctor(
    const ReferencePointer& reference, const AnimationTaskData* data, uint32_t flags)
{
    IAnimationGraphManagerLoadingTask_ctor(this, data, flags);
    dispatch = DAT_142d049a8;
    secondaryDispatch = DAT_142d04a70;
    target.ReferencePointer::ReferencePointer(reference);

    AnimatedReference* object = reference.reference;
    if (object)
    {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(object->AnimationGraph());
        return this;
    }
    IAnimationGraphManagerHolder_ClearAnimationGraphManager(0);
    return this;
}
}   // namespace f4m_1407fe960

// @f4 0x1407fe9e0
// AnimationSystemUtils::QueuedReferenceAnimationTask::QueuedReferenceAnimationTask   animationsystemfileloadutils.cpp:36
namespace f4m_1407fe9f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x2b0];
    void* m318; // +0x318
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x1c];
    unsigned char m48; // +0x48
};


extern unsigned char DAT_142d049a8[];
extern unsigned char DAT_142d04a70[];
void IAnimationGraphManagerHolder_ClearAnimationGraphManager(void*);
void IAnimationGraphManagerLoadingTask_ctor_2(void*, void*, int, int);

void* AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_2(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4, int apArg5)
{
    IAnimationGraphManagerLoadingTask_ctor_2(apArg1, apArg3, apArg4, apArg5);
    apArg1->m0 = DAT_142d049a8;
    apArg1->m60 = DAT_142d04a70;
    apArg1->m318 = apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = value;
    }
    apArg1->m318 = value2;
    if (apArg2->m0 != 0)
    {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(&apArg2->m0->m48);
        return apArg1;
    }
    IAnimationGraphManagerHolder_ClearAnimationGraphManager(apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1407fe9f0

// @f4 0x1407fea70
// AnimationSystemUtils::QueuedReferenceAnimationTask::GetGraphManagerToLoad   animationsystemfileloadutils.cpp:43
namespace f4m_1407fea80 {
struct TargetObject
{
    uint8_t unk00[0x318];
    void* unk318;
};

extern "C" void* AnimationSystemUtils_QueuedReferenceAnimationTask_GetGraphManagerToLoad(TargetObject* self)
{
    void* ptr = self->unk318;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x48;
        return adjusted_ptr;
    }

    return nullptr;
}
}   // namespace f4m_1407fea80

// @f4 0x1407fea90
// AnimationSystemUtils::QueueAnimationsForProject   animationsystemfileloadutils.cpp:52
namespace f4m_1407feaa0 {
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
public:
  explicit MemoryContext(unsigned context) : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = saved; }
  unsigned saved;
};
class FixedLengthMemoryManagementPol;
template <class T, unsigned N, class Policy> class BSStringT {
public:
  T buffer[N];
  T *data;
  unsigned short length, capacity;
  BSStringT() : data(0), length(0), capacity(0) {}
  const T *c_str() const { return data ? data : ""; }
  bool Set(const T *string, size_t maxLength) throw();
};
template <unsigned N>
class BSStaticStringT
    : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
namespace FilePathUtilities {
bool SplitPath(const char *, BSStaticStringT<260> &,
               BSStaticStringT<260> &) throw();
bool SplitExt(const char *, BSStaticStringT<260> &,
              BSStaticStringT<260> &) throw();
bool Join(const char *, const char *, BSStaticStringT<260> &) throw();
bool NormPath(const char *, BSStaticStringT<260> &, bool) throw();
} // namespace FilePathUtilities
extern BSFixedString *BSFixedString_ctor(BSFixedString *, const char *) throw();
extern BSFixedString &BSFixedString_op_assign(BSFixedString *, BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern const BSTArray<BSFixedString> &
AnimationFileLookupSingleton_GetBehaviorProjectFilenames(const BSFixedString &) throw();
extern const BSFixedString &BShkbHkxDBUtils_QProjecthkxDBDataName() throw();
namespace BShkbHkxDBUtils {
const BSFixedString &QhkxDBDataName() throw();
}
namespace BShkbHkxDB {
class QueuedHandles {
public:
  bool AddRequest(const char *, bool, const BSFixedString &) throw();
};
} // namespace BShkbHkxDB
struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
};
template <class T> class BSAutoQueuedResourceCollection {
public:
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &
  operator->() throw();
};
namespace AnimationSystemUtils {

// src: PC_PDB_2019 0x1407feaa0
bool QueueAnimationsForProject(
    const char *pBehaviorProjectPath,
    BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> &arHandleQueue,
    BSFixedString &arProjectName) {
  MemoryContext context(0x73);
  arHandleQueue->AddRequest(pBehaviorProjectPath, false, BShkbHkxDBUtils_QProjecthkxDBDataName());
  BSStaticStringT<260> projectName, projectPath, fileInProjectToLoad,
      normFileInProjectToLoad;
  bool success = false;
  if (FilePathUtilities::SplitPath(pBehaviorProjectPath, projectPath,
                                   projectName) &&
      FilePathUtilities::SplitExt(projectName.c_str(), projectName,
                                  fileInProjectToLoad)) {

    BSFixedString name;
    BSFixedString_op_assign(&arProjectName, *BSFixedString_ctor(&name, projectName.c_str()));
    BSFixedString_dtor(&name);
    const BSTArray<BSFixedString> &files = AnimationFileLookupSingleton_GetBehaviorProjectFilenames(arProjectName);
    for (unsigned i = 0; i < files.size; ++i) {
      const BSFixedString *filenames =
          static_cast<const BSFixedString *>(files.data);
      const char *filename = BSFixedString_QString(filenames + i);
      if (FilePathUtilities::Join(projectPath.c_str(), filename,
                                  fileInProjectToLoad)) {
        if (!FilePathUtilities::NormPath(fileInProjectToLoad.c_str(),
                                         normFileInProjectToLoad, true))
          normFileInProjectToLoad.Set(fileInProjectToLoad.c_str(), 0);
        const char *normalized = normFileInProjectToLoad.c_str();
        arHandleQueue->AddRequest(normalized, false,
                                  BShkbHkxDBUtils::QhkxDBDataName());
      }
    }
    success = true;
  }
  return success;
}
} // namespace AnimationSystemUtils
}   // namespace f4m_1407feaa0

// @f4 0x1407ff140
// <lambda_a08261ca87b4757ada7a88a36a4491c5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ff150 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a08261ca_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ff150

// @f4 0x1407ff1c0
// <lambda_227f9f1eee2e8f86cb9c447f8f00af55>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ff1d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_227f9f1e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ff1d0

// @f4 0x1407ff250
// <lambda_c9ed5910159173cff0c565000f078044>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ff260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c9ed5910_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407ff260

// @f4 0x1407ff2a0
// <lambda_c9ed5910159173cff0c565000f078044>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407ff2b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c9ed5910(ManagedObject* const& object)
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
}   // namespace f4m_1407ff2b0

// @f4 0x1407ff320
// <lambda_d8f0bb2246e1ae47bc20122d2ceae008>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ff330 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_d8f0bb22_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1407ff330

// @f4 0x1407ff340
// <lambda_d8f0bb2246e1ae47bc20122d2ceae008>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407ff350 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_d8f0bb22(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407ff350

// @f4 0x1407ff410
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_a08261ca87b4757ada7a88a36a4491c5> >   bsqueuedresourcecollection.h:192
namespace f4m_1407ff420 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_2(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_1407ff420

// @f4 0x1407ff530
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_c9ed5910159173cff0c565000f078044> >   bsqueuedresourcecollection.h:192
namespace f4m_1407ff540 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_2(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_2(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_1407ff540

// @f4 0x1407ff640
// AnimationSystemUtils::QueuedReferenceAnimationTask::`scalar deleting destructor'
namespace f4m_1407ff650 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace AnimationSystemUtils {

struct AnimationTargetHandle_1407ff650 {
    virtual void Slot0();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

struct AnimationTarget_1407ff650 {
    char unknown[0x20];
    AnimationTargetHandle_1407ff650 handle;
};

struct AnimationTargetPtr_1407ff650 {
    AnimationTarget_1407ff650* target;

    ~AnimationTargetPtr_1407ff650() throw()
    {
        if (target) {
            AnimationTargetHandle_1407ff650& handle = target->handle;
            if (((_InterlockedExchangeAdd(&handle.refCount, -1) - 1) & 0x3ff) == 0) {
                handle.DeleteThis();
            }
        }
    }
};

struct IAnimationGraphManagerLoadingTask_FUN_14081e2e0 {
    char unknown[0x318];
    ~IAnimationGraphManagerLoadingTask_FUN_14081e2e0() throw();
};

struct QueuedReferenceAnimationTask : IAnimationGraphManagerLoadingTask_FUN_14081e2e0 {
    AnimationTargetPtr_1407ff650 target;

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_destructor(uint32_t flags);
};

void* QueuedReferenceAnimationTask::AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_destructor(uint32_t flags)
{
    this->QueuedReferenceAnimationTask::~QueuedReferenceAnimationTask();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

}
}   // namespace f4m_1407ff650

// @f4 0x142a6ba40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6ba50 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6ba50

// @f4 0x142a6ba50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6ba60 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6ba60

// @f4 0x142a6ba60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6ba70 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6ba70

// @f4 0x142a6ba70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6ba80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6ba80

// @f4 0x142bc23d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc23e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc23e0

// @f4 0x142bc23e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc23f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc23f0

// @f4 0x142bc23f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc2400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc2400
