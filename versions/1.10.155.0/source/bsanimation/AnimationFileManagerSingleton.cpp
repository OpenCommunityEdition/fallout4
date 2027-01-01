#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <cstdint>
#include <string.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x1416a65a0
// AnimationFileManagerSingleton::AnimationFileManagerSingleton   animationfilemanagersingleton.cpp:403
namespace f4m_1416a65b0 {
// src: RTTI / symbols in the executable
extern "C" bool BSTArrayBase_SetAllocSize(void* self, const void* functor, uint32_t a, uint32_t b, uint32_t c);
extern uint8_t DAT_142dc0840[];
extern uint8_t DAT_142dc0870[];
extern uint8_t DAT_142c4a948[];
extern void*   DAT_1459db6a8;
extern uint8_t DAT_145b02f80[];
extern uint8_t DAT_145b02f70[];
extern uint32_t DAT_14382be34;
extern uint32_t DAT_145b02f78;

struct Functor
{
    void* vptr;
    void* data;
};
struct Mgr
{
    void* vptr;
    char  pad[0x40];
};

Mgr* AnimationFileManagerSingleton_ctor(Mgr* self)
{
    self->vptr = (void*)DAT_142dc0840;
    char* p = (char*)self + 8;
    if (p)
        DAT_1459db6a8 = p - 8;
    else
        DAT_1459db6a8 = 0;
    self->vptr = (void*)DAT_142dc0870;
    Functor f;
    f.vptr = (void*)DAT_142c4a948;
    f.data = (void*)DAT_145b02f70;
    BSTArrayBase_SetAllocSize((void*)DAT_145b02f80, &f, DAT_145b02f78, DAT_14382be34, 0x28);
    return self;
}
}   // namespace f4m_1416a65b0

// @f4 0x1416a6650
// AnimationFileManagerSingleton::KillSDM   animationfilemanagersingleton.cpp:529
namespace f4m_1416a6660 {
// The global array block and its element count.  src: reasoned names
extern "C" uint8_t DAT_145b02f70[];
extern "C" uint32_t DAT_145b02f80;

// The other singletons cleared by the teardown.  src: reasoned names
extern "C" void* DAT_1459db6a8;
extern "C" uint64_t IAnimationClipLoaderSingleton_pInstance;

// Destroys one array element.  src: traced callee
extern "C" void LoadingIdleAnimData_dtor(void* element);

// Tears down the second singleton.  src: traced callee
extern "C" void ClearIdleArrays_f();

// One array element.  src: reasoned name
struct Element {
    uint8_t data[0x28];
};

// Destroys the element array, frees its block and clears the global singletons.
// src: reasoned name
void AnimationFileManagerSingleton_KillSDM()
{
    void* data = *(void**)DAT_145b02f70;
    if (data != NULL) {
        uint32_t count = DAT_145b02f80;
        if (count != 0) {
            Element* element = (Element*)data;
            uint64_t remaining = count;
            do {
                LoadingIdleAnimData_dtor(element);
                element = (Element*)((char*)element + sizeof(Element));
            } while (--remaining != 0);
        }
        ((BSTArrayHeapAllocator*)DAT_145b02f70)->Deallocate();
        DAT_145b02f80 = 0;
    }

    ClearIdleArrays_f();

    IAnimationClipLoaderSingleton_pInstance = 0;
    if (DAT_1459db6a8 != NULL) {
        ((void (*)(void*, int32_t))(*(void***)DAT_1459db6a8)[0])(
            DAT_1459db6a8, 0);
        DAT_1459db6a8 = NULL;
    }
}
}   // namespace f4m_1416a6660

// @f4 0x1416a66e0
// AnimationFileManagerSingleton::RequestIdles   animationfilemanagersingleton.cpp:561
namespace f4m_1416a66f0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const BSFixedString &aRhs) throw();
};
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
namespace BSResource {
struct EntryBase;
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
}
struct IdleEntryQueue {
  char pad[0x18];
};
extern void BSResource_EntryQueue_Push(IdleEntryQueue *self, BSResource::EntryBase *apEntry) throw();
struct IdleEntryDB {
  char pad[0x22700];
  struct {
    IdleEntryQueue Buckets[32];
    volatile unsigned int uiStep;
    void Push(BSResource::EntryBase *apEntry, unsigned int auiStepDelay) throw() {
      auiStepDelay += uiStep;
      auiStepDelay &= 31;
      BSResource_EntryQueue_Push(&Buckets[auiStepDelay], apEntry);
    }
  } ReleaseQueueData;
};
extern IdleEntryDB *DAT_1438ccfd0;
struct IdleHandle {
  BSResource::EntryBase *pEntry;
  IdleHandle() throw() : pEntry(0) {}
  IdleHandle(IdleHandle &arRhs) throw() : pEntry(arRhs.Release()) {}
  BSResource::EntryBase *Release() throw() {
    BSResource::EntryBase *entry = pEntry;
    pEntry = 0;
    return entry;
  }
  ~IdleHandle() throw() {
    if (pEntry) {
      BSResource::EntryBase *entry = pEntry;
      IdleEntryDB *db = DAT_1438ccfd0;
      if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->ReleaseQueueData.Push(entry, 31);
    }
  }
};
extern bool LoadIdle_f(const BSFixedString &arAnimationFilename,
                          IdleHandle &arHandle) throw();
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(const BSTSmartPointer &o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
};
class BShkbAnimationGraph {
public:
  void *vtbl;
  volatile long refCount;
};
class BSAnimationGraphManager {
public:
  void *vtbl;
  volatile long refCount;
};
struct LoadingIdleAnimData {
  BSFixedString EventName;
  BSFixedString AnimationFilename;
  IdleHandle Handle;
  BSTSmartPointer<BShkbAnimationGraph> spAnimGraph;
  BSTSmartPointer<BSAnimationGraphManager> spManager;
  LoadingIdleAnimData(const BSFixedString &arEventName,
                      const BSFixedString &arAnimationFilename,
                      IdleHandle &arHandle,
                      const BSTSmartPointer<BShkbAnimationGraph> &aspGraph,
                      const BSTSmartPointer<BSAnimationGraphManager> &aspManager) throw()
      : EventName(arEventName), AnimationFilename(arAnimationFilename),
        Handle(arHandle), spAnimGraph(aspGraph), spManager(aspManager) {}
};
struct LoadingIdleArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};
struct IdleArrayFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, IdleArrayFunctor *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize) throw();
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
extern __declspec(thread) unsigned etMemContextS;
extern BSReadWriteLock DAT_145b02f50;
extern LoadingIdleArray DAT_145b02f58;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) throw() : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};
class AnimationFileManagerSingleton {
public:
  bool RequestIdles(const BSFixedString &arEventName,
                    const BSTSmartPointer<BShkbAnimationGraph> &aspAnimationGraph,
                    const BSFixedString &arAnimationFilename,
                    const BSTSmartPointer<BSAnimationGraphManager> &aspManager);
};
// src: PC_PDB_2019 0x1416a66f0
bool AnimationFileManagerSingleton::RequestIdles(
    const BSFixedString &arEventName,
    const BSTSmartPointer<BShkbAnimationGraph> &aspAnimationGraph,
    const BSFixedString &arAnimationFilename,
    const BSTSmartPointer<BSAnimationGraphManager> &aspManager) {
  bool result = false;
  IdleHandle tempHandle;
  if (LoadIdle_f(arAnimationFilename, tempHandle)) {
    {
    MemoryContext context(0x73);
    DAT_145b02f50.LockForWrite();
    IdleArrayFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &DAT_145b02f58.allocator;
    unsigned int index = BSTArrayBase_AddUninitialized(&DAT_145b02f58.base, &functor,
        DAT_145b02f58.allocator.capacity, sizeof(LoadingIdleAnimData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff)
      new (static_cast<LoadingIdleAnimData *>(DAT_145b02f58.allocator.data) +
           index) LoadingIdleAnimData(arEventName, arAnimationFilename,
                                      tempHandle, aspAnimationGraph, aspManager);
    DAT_145b02f50.UnlockWrite();
    }
    result = true;
  }
  return result;
}
}   // namespace f4m_1416a66f0

// @f4 0x1416a6880
// AnimationFileManagerSingleton::CancelAllLoadingIdlesForGraphManager   animationfilemanagersingleton.cpp:480
namespace f4m_1416a6890 {
struct SmartPointer {
    void* p;
};

struct LoadingIdleAnimData {
    uint8_t pad0[0x20];
    void* pManager;
};

extern unsigned char DAT_145b02f50[];
extern unsigned char DAT_145b02f58[];
extern LoadingIdleAnimData* DAT_145b02f70;
extern uint32_t DAT_145b02f80;

void BSAnimationGraphManager_VisitActiveGraph(void*, void**);
void LoadingHandleQueue_PopAllForManager(void*, const SmartPointer*);
void LoadingIdleAnimData_dtor(void*);
void BSReadWriteLock_LockForWrite(void*);
void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);
void BSReadWriteLock_UnlockWrite(void*);

struct AnimationFileManagerSingleton {
    uint8_t pad0[0x10];
    void CancelAllLoadingIdlesForGraphManager(const SmartPointer& aspManagerC);
};

void AnimationFileManagerSingleton::CancelAllLoadingIdlesForGraphManager(const SmartPointer& aspManagerC)
{
    if (aspManagerC.p != 0)
    {
        void* pData;
        BSAnimationGraphManager_VisitActiveGraph(aspManagerC.p, &pData);
    }

    BSReadWriteLock_LockForWrite(DAT_145b02f50);
    LoadingHandleQueue_PopAllForManager(DAT_145b02f58, &aspManagerC);

    uint32_t count = DAT_145b02f80;
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0)
    {
        void** field = (void**)((uint8_t*)DAT_145b02f70 + 0x20);
        do
        {
            if (found != 0xFFFFFFFF)
                break;
            if (*field == aspManagerC.p)
                found = i;
            ++i;
            field = (void**)((uint8_t*)field + 0x28);
        } while (i < count);
    }

    if (found != 0xFFFFFFFF)
    {
        uint32_t remaining = count - found;
        uint32_t removeCount = 1;
        LoadingIdleAnimData* item = (LoadingIdleAnimData*)DAT_145b02f70 + found;
        --remaining;
        if (remaining < removeCount)
            removeCount = remaining;
        else
            removeCount = removeCount;
        LoadingIdleAnimData_dtor(item);
        BSTArrayBase_MoveItems(&DAT_145b02f80, DAT_145b02f70, (int)found,
                      (int)(DAT_145b02f80 - removeCount), (int)removeCount, 0x28);
        --DAT_145b02f80;
    }

    BSReadWriteLock_UnlockWrite(DAT_145b02f50);
}
}   // namespace f4m_1416a6890

// @f4 0x1416a6970
// AnimationFileManagerSingleton::ClearAllLoadedIdlesForGraphManager   animationfilemanagersingleton.cpp:494
namespace f4m_1416a6980 {
uint64_t BSAnimationGraphManager_ForEachAnimationGraph(uint64_t, uint64_t);

uint32_t AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    uint64_t outputValue2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    outputValue1 = 0;
    BSAnimationGraphManager_ForEachAnimationGraph(arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    const uint8_t value4 = outputValue1;
    return static_cast<uint32_t>(value4);
}
}   // namespace f4m_1416a6980

// @f4 0x1416a69b0
// AnimationFileManagerSingleton::ClearAllUnclaimedLoadedIdlesForGraphManager   animationfilemanagersingleton.cpp:514
namespace f4m_1416a69c0 {
extern __declspec(thread) uint32_t etMemContextS;

// The scoped memory context: allocations made in its scope are counted under this id.
struct AutoMemContext
{
    explicit AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer
{
public:
    T* pPtr;
};
class BSAnimationGraphManager;
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> BSAnimationGraphManagerPtr;

// An idle animation that was loaded for one graph.
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    const char* name;
    void* animationEntry;
    void* animationBinding;
    uint64_t idleId;   // 0xffffffff: none
    const BSAnimationGraphManager* graph;
};

extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> DAT_145b02f38;   // the loaded idles
extern BSReadWriteLock DAT_145b02f50;                                       // guards them

// Removes the loaded idles of the given graph that have no id.
struct lambda_577a9ac94a1d5a35b485a81cc94a044f
{
    void operator()(const BSAnimationGraphManagerPtr& graph) const
    {
        DAT_145b02f50.LockForWrite();
        uint32_t index = 0;
        while (index < DAT_145b02f38.size)
        {
            LoadedIdleAnimData* items = static_cast<LoadedIdleAnimData*>(DAT_145b02f38.data);
            if (items[index].graph == graph.pPtr && items[index].idleId == 0xffffffffu)
            {
                items[index].~LoadedIdleAnimData();
                DAT_145b02f38.MoveItems(items, index, index + 1, DAT_145b02f38.size - index - 1, sizeof(LoadedIdleAnimData));
                --DAT_145b02f38.size;
            }
            else
            {
                ++index;
            }
        }
        DAT_145b02f50.UnlockWrite();
    }
};

class BSAnimationGraphManager
{
public:
    const BSAnimationGraphManagerPtr* Graphs() const
    {
        return (graphCapacity & 0x80000000) ? reinterpret_cast<const BSAnimationGraphManagerPtr*>(&graphs) : graphs;
    }

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t graphCapacity;   // the top bit: the only graph is stored in place of the pointer
    uint32_t pad44;
    BSAnimationGraphManagerPtr* graphs;
    uint32_t graphCount;
    uint32_t pad54;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    BSSpinLock updateLock;
    void* unkD0;
    uint32_t activeGraph;
};

// BSAnimationGraphManager::VisitActiveGraph for the visitor above, a template instance the game keeps as its own function.
void BSAnimationGraphManager_VisitActiveGraph(const BSAnimationGraphManager* manager, const lambda_577a9ac94a1d5a35b485a81cc94a044f& visitor)
{
    AutoMemContext context(0x73);
    BSAutoLock<BSSpinLock> lock(const_cast<BSSpinLock&>(manager->updateLock));
    if (manager->activeGraph < manager->graphCount)
        visitor(manager->Graphs()[manager->activeGraph]);
}

// src: reasoned name (it removes the loaded idles without an id from the active graph)
void RemoveLoadedIdlesWithoutId(void*, const BSAnimationGraphManager* manager)
{
    BSAnimationGraphManager_VisitActiveGraph(manager, lambda_577a9ac94a1d5a35b485a81cc94a044f());
}
}   // namespace f4m_1416a69c0

// @f4 0x1416a69d0
// AnimationFileManagerSingleton::CancelIdle   animationfilemanagersingleton.cpp:580
namespace f4m_1416a69e0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct Entry_1416a69e0 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x10];
    uint64_t unk20;
};

extern "C" BSReadWriteLock DAT_145b02f50;
extern "C" Entry_1416a69e0* DAT_145b02f58;
extern "C" uint32_t DAT_145b02f68;
extern "C" void BSTArray_Remove(Entry_1416a69e0** arr, uint32_t idx, uint32_t count);

struct Target_1416a69e0 {
    bool Fn(const uint64_t* a, const uint64_t* b);
};

bool Target_1416a69e0::Fn(const uint64_t* a, const uint64_t* b) {
    BSReadWriteLock_LockForWrite(&DAT_145b02f50);
    bool found = false;
    uint32_t i = 0;
    do {
        if (i >= DAT_145b02f68) {
            break;
        }
        Entry_1416a69e0* e = &DAT_145b02f58[i];
        if (e->unk20 == *b && e->unk08 == *a) {
            BSTArray_Remove(&DAT_145b02f58, i, 1);
            found = true;
        }
        ++i;
    } while (!found);
    DAT_145b02f50.UnlockWrite();
    return found;
}
}   // namespace f4m_1416a69e0

// @f4 0x1416a6f80
// AnimationFileManagerSingleton::GetBindingForClipGeneratorImpl   animationfilemanagersingleton.cpp:470
namespace f4m_1416a6f90 {
struct Arg1;
struct Arg2;
struct Type2_10;

struct Arg1
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Arg2
{
	char pad00[0x90];
	unsigned __int64 u90;
};

struct Type2_10
{
	char pad00[0x30];
	unsigned __int64 u30;
};

extern unsigned __int64 DAT_145a58600;
unsigned __int64 BShkbAnimationGraphHelpers_GetGraphFromContext(Arg1*);
unsigned int BSBehaviorGraphSwapSingleton_GetClipGeneratorBinding(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int AnimationFileManagerSingleton_GetBindingForClipGeneratorImpl(void*, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 r0 = BShkbAnimationGraphHelpers_GetGraphFromContext(apArg1);
	unsigned __int64 v0 = r0;
	if (v0)
	{
	Type2_10* v1 = apArg1->p10;
	if (v1)
	{
	return BSBehaviorGraphSwapSingleton_GetClipGeneratorBinding(DAT_145a58600, v0, apArg1->p10->u30, apArg2->u90 & 0xfffffffffffffffe);

	}
	}
	return 0;
}
}   // namespace f4m_1416a6f90

// @f4 0x1416a73f0
// AnimationFileManagerSingleton::DeactivateDynamicClipImpl   animationfilemanagersingleton.cpp:675
namespace f4m_1416a7400 {
// AnimationFileManagerSingleton_DeactivateDynamicClipImpl - AnimationFileManagerSingleton::DeactivateDynamicClipImpl  // src: PDB 1.10.155

class hkbNode {};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

class hkbGenerator {
public:
    unsigned char unknownFields[0x80];
    hkbBehaviorGraph* behaviorGraph;
};

class hkbContext {
public:
    hkbGenerator* generator;
    hkbBehaviorGraph* behaviorGraph;
};

class BShkbAnimationGraph {};

namespace BShkbAnimationGraphHelpers {
    BShkbAnimationGraph* GetGraphFromContext(const hkbContext& context);
}

void MarkLoadedIdleForRemoval_f(BShkbAnimationGraph* graph, hkbNode* node);

extern "C" int DAT_145b02f48;

void AnimationFileManagerSingleton_DeactivateDynamicClipImpl(void* self, const hkbContext& context, const hkbNode* node)
{
    if (!DAT_145b02f48)
        return;

    BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromContext(context);

    hkbBehaviorGraph* behaviorGraph;
    if (context.behaviorGraph)
        behaviorGraph = context.behaviorGraph;
    else
        behaviorGraph = context.generator->behaviorGraph;

    hkbNode* templateNode = behaviorGraph->getNodeTemplate(node);
    MarkLoadedIdleForRemoval_f(graph, templateNode);
}
}   // namespace f4m_1416a7400

// @f4 0x1416a7460
// AnimationFileManagerSingleton::CheckLoadingClipImpl   animationfilemanagersingleton.cpp:667
namespace f4m_1416a7470 {
// src: reasoned layout: the 1-byte result the slot returns (a class, so it comes back through the caller's buffer)
struct AnimationFileReady {
    bool ready;

    AnimationFileReady(bool value) : ready(value) {}
};

// src: reasoned layout from this function: a loaded-file record, its load state in bits 28-30 of +0xC
struct AnimationFileRecord {
    uint8_t unk00[0xC];
    uint32_t flags;  // 0C load state in bits 28-30
};

// src: reasoned layout: one 0x28-byte slot of the animation-file table, its record at +8
struct AnimationFileSlot {
    void* unk00;
    AnimationFileRecord* record;  // 08
    void* unk10;
    void* unk18;
    void* unk20;
};

extern AnimationFileSlot* DAT_145b02f38;  // the animation-file table

// src: reasoned layout from this function: the requesting object, a tagged pointer at +0x90 (low bit is a flag)
struct AnimationFileRequester {
    uint8_t unk00[0x90];
    uintptr_t taggedOwner;  // 90
};

void* BShkbAnimationGraphHelpers_GetGraphFromContext(void* name);                          // the lookup key for a file name
unsigned int GetIndexForLoadedAnimGraph_f(void* key, uintptr_t owner);  // the file's table index, or ~0 when it has none

// src: RTTI (.?AVAnimationFileManagerSingleton@@); only this slot is used here
class AnimationFileManagerView {
public:
    AnimationFileReady AnimationFileManagerSingleton_CheckLoadingClipImpl(void* name, AnimationFileRequester* requester);
};

// src: RTTI (slot 4 of AnimationFileManagerSingleton's vtable); the function's name is not known. Reports a file as
// ready when it has no table slot, or when its record's load state is 3 or 4.
AnimationFileReady AnimationFileManagerView::AnimationFileManagerSingleton_CheckLoadingClipImpl(void* name, AnimationFileRequester* requester)
{
    uintptr_t owner = requester->taggedOwner & ~(uintptr_t)1;
    unsigned int index = GetIndexForLoadedAnimGraph_f(BShkbAnimationGraphHelpers_GetGraphFromContext(name), owner);
    bool ready = true;
    if (index != 0xFFFFFFFF) {
        AnimationFileRecord* record = DAT_145b02f38[index].record;
        uint32_t state;
        ready = record && ((state = record->flags & 0x70000000) == 0x30000000 || state == 0x40000000);
    }
    return AnimationFileReady(ready);
}
}   // namespace f4m_1416a7470

// @f4 0x1416a74f0
// RequestIdleFunctor::RequestIdleFunctor   animationfilemanagersingleton.cpp:541
namespace f4m_1416a7500 {
void BSFixedString_ctor(void* dest, const void* source); // copies a name string

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1416a7500
{
    void*         vtable;
    volatile long refCount; // 0x08
};

// src: reasoned
struct Entry_1416a7500
{
    Entry_1416a7500(const void* a, const void* b, NiRefObject_1416a7500* const* object);

    uint8_t                nameA[8]; // 0x00
    uint8_t                nameB[8]; // 0x08
    NiRefObject_1416a7500* object;   // 0x10
    bool                   done;     // 0x18
};

// Constructor.
Entry_1416a7500::Entry_1416a7500(const void* a, const void* b, NiRefObject_1416a7500* const* o)
{
    BSFixedString_ctor(nameA, a);
    BSFixedString_ctor(nameB, b);
    object = *o;
    if (*o)
        _InterlockedIncrement(&(*o)->refCount);
    done = false;
}
}   // namespace f4m_1416a7500

// @f4 0x1416a7550
// RequestIdleFunctor::operator()   animationfilemanagersingleton.cpp:548
namespace f4m_1416a7560 {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t AnimationFileManagerSingleton_RequestIdles(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1459db6a8;

uint32_t RequestIdleFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSFixedString_QLength((arg1 + 8));
    if (static_cast<uint32_t>(callResult1) == 0) {
        return 0;
    }
    const uint64_t callResult2 = BSFixedString_QLength(arg1);
    if (static_cast<uint32_t>(callResult2) == 0) {
        return 0;
    }
    const uint64_t value3 = DAT_1459db6a8;
    const uint64_t callResult3 = AnimationFileManagerSingleton_RequestIdles(value3, arg1, arg2, arg1 + 0x8, arg1 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(callResult3);
    return 0;
}
}   // namespace f4m_1416a7560

// @f4 0x1416a75c0
// `anonymous namespace'::MarkLoadedIdleForRemoval   animationfilemanagersingleton.cpp:74
namespace f4m_1416a75d0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1416a75d0
{
    explicit ScopedMemoryContext_1416a75d0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1416a75d0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Entry_1416a75d0
{
    char pad00[0x18];
    uint64_t key;       // 0x18
    void* owner;        // 0x20
};

struct ReadWriteLock_1416a75d0;

extern Entry_1416a75d0* DAT_145b02f38;      // entries
extern uint32_t DAT_145b02f48;              // entry count
extern ReadWriteLock_1416a75d0 DAT_145b02f50;

void BSReadWriteLock_LockForRead(ReadWriteLock_1416a75d0* lock) throw();     // lock for write
void BSReadWriteLock_UnlockRead(ReadWriteLock_1416a75d0* lock) throw();     // unlock write

bool MarkLoadedIdleForRemoval_f(void* owner, uint64_t key)
{
    ScopedMemoryContext_1416a75d0 context(0x73);
    BSReadWriteLock_LockForRead(&DAT_145b02f50);
    bool found = false;
    for (uint32_t i = 0; !found && i < DAT_145b02f48; ++i)
    {
        Entry_1416a75d0& entry = DAT_145b02f38[i];
        if (entry.owner == owner && entry.key == key)
        {
            entry.key = 0xffffffff;
            found = true;
        }
    }
    BSReadWriteLock_UnlockRead(&DAT_145b02f50);
    return found;
}
}   // namespace f4m_1416a75d0

// @f4 0x1416a7690
// `anonymous namespace'::GetIndexForLoadedAnimGraph   animationfilemanagersingleton.cpp:94
namespace f4m_1416a76a0 {
// src: PC_PDB_2019 0x1416a76a0
// `anonymous namespace'::GetIndexForLoadedAnimGraph (BSAnimation/AnimationFileManagerSingleton.cpp): under the
// loaded-idle read lock, finds the loaded idle entry of the animation graph (and file, when given) that is still free.

bool operator==(const BSFixedString& arString, const char* apString);

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;           // 00
    volatile uint32_t uiLockCount;     // 04
};

// src: PC_PDB_2019 (LoadedIdleAnimData, reduced to what this search reads)
struct LoadedIdleAnimData
{
    BSFixedString strFilename;       // 00
    void* pAnimationData;            // 08
    void* pBindingData;              // 10
    uint64_t uiLoadedHandle;         // 18
    uint64_t uiAnimationGraph;       // 20
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

extern BSTArray<LoadedIdleAnimData> DAT_145b02f38;   // LoadedHandleAndBindingA (src: PC_PDB_2019 data name)
extern BSReadWriteLock DAT_145b02f50;                // LoadedIdleLock (src: PC_PDB_2019 data name)

namespace
{
    unsigned int GetIndexForLoadedAnimGraph(unsigned __int64 auiAnimationGraph, const char* apFilename)
    {
        DAT_145b02f50.LockForRead();
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; uiIndex == 0xFFFFFFFF && i < DAT_145b02f38.GetSize(); ++i) {
            if (DAT_145b02f38[i].uiAnimationGraph == auiAnimationGraph
                && (!apFilename || DAT_145b02f38[i].strFilename == apFilename)
                && DAT_145b02f38[i].uiLoadedHandle == 0xFFFFFFFF) {
                uiIndex = i;
            }
        }
        DAT_145b02f50.UnlockRead();
        return uiIndex;
    }
}
}   // namespace f4m_1416a76a0

// @f4 0x1416a7760
// <lambda_1cc7119b1d08ea4692e995411f8301ce>::operator()   animationfilemanagersingleton.cpp:191
namespace f4m_1416a7770 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct BSTSetKeyValuePolicy {
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t uiPad00;
    Entry* pEntries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
    typedef Hash hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type Entry;

    bool Contains(const key_type& key) const
    {
        uint32_t hash = typename Traits::hash_policy()(key);
        Entry* entry = allocator.pEntries ? &allocator.pEntries[hash & (uiSize - 1)] : 0;
        if (!entry || !entry->next) {
            return false;
        }
        do {
            if (entry->key == key) {
                return true;
            }
            entry = entry->next;
            if (!entry) {
                return false;
            }
        } while (entry != pTerminator);
        return false;
    }

    __forceinline void Insert(const key_type& key)
    {
        uint32_t hash = typename Traits::hash_policy()(key);
        while (!allocator.pEntries || !SetAt(allocator.pEntries, hash, key)) {
            Rehash();
        }
    }

private:
    static void Construct(Entry* entry, const key_type& key, Entry* next)
    {
        entry->key = key;
        entry->next = next;
    }

    __forceinline bool SetAt(Entry* table, uint32_t hash, const key_type& key)
    {
        const uint32_t mask = uiSize - 1;
        Entry* entry = &table[hash & mask];
        if (!entry->next) {
            Construct(entry, key, pTerminator);
            --uiFree;
            return true;
        }
        Entry* current = entry;
        do {
            if (current->key == key) {
                return true;
            }
            current = current->next;
        } while (current != pTerminator);
        const uint32_t freeCount = uiFree;
        if (!freeCount) {
            return false;
        }
        Entry* freeEntry = 0;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            Entry* candidate = &table[uiLastFree];
            if (!candidate->next) {
                freeEntry = candidate;
            }
        } while (!freeEntry);
        uiFree = freeCount - 1;
        Entry* home = &table[typename Traits::hash_policy()(entry->key) & (uiSize - 1)];
        if (entry == home) {
            Construct(freeEntry, key, entry->next);
            entry->next = freeEntry;
        } else {
            Entry* previous = home;
            while (previous->next != entry) {
                previous = previous->next;
            }
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            previous->next = freeEntry;
            entry->next = pTerminator;
            entry->key = key;
        }
        return true;
    }

    void Rehash();

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    typename Traits::allocator_type allocator;
};

typedef BSTScatterTableTraits<uint64_t, uint64_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<uint64_t>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, uint64_t, BSTSetKeyValuePolicy> >, 8>
    GraphSetTraits;

struct GraphSet {
    uint64_t uiPad00;
    BSTScatterTableBase<GraphSetTraits> kTable;
};

struct ResourceEntry {
    char pad00[0xc];
    uint32_t uiCtrl;

    uint32_t GetState() const { return uiCtrl & 0x70000000; }
    bool IsDone() const
    {
        switch (GetState()) {
        case 0x30000000:
        case 0x40000000:
            return true;
        default:
            return false;
        }
    }
};

struct LoadingIdleAnimData {
    const char* kIdle;
    const char* kGraphProject;
    ResourceEntry* pHandle;
    uint64_t pGraph;
    void* pManager;
};

uint32_t InsertHeapArrayValueOfSize28(unsigned char* array, const void* value);


// src: PC_PDB_2019 0x1416a7770

struct GraphBox { volatile uint64_t value; };

static bool IsEntryStateDone(uint32_t uiCtrl)
{
    switch (uiCtrl & 0x70000000) {
    case 0x30000000:
    case 0x40000000:
        return true;
    default:
        return false;
    }
}

struct LoadedIdleCollector {
    BSContainer::ForEachResult lambda_1cc7119b_op_call(const LoadingIdleAnimData& it, bool& arRemove);

    __forceinline bool QDoneAndMissing(uint32_t uiCtrl, uint64_t uiGraph) const
    {
        return IsEntryStateDone(uiCtrl) && !pGraphs->kTable.Contains(uiGraph);
    }

    GraphSet* pGraphs;
    unsigned char* pIdles;
};

BSContainer::ForEachResult LoadedIdleCollector::lambda_1cc7119b_op_call(const LoadingIdleAnimData& it, bool& arRemove)
{
    const ResourceEntry* pHandle = it.pHandle;
    uint64_t uianimGraph = it.pGraph;
    GraphBox kBox;
    kBox.value = uianimGraph;
    uint32_t uiState;
    arRemove = pHandle
        && (uiState = pHandle->uiCtrl, uianimGraph = kBox.value, QDoneAndMissing(uiState, uianimGraph));
    if (arRemove) {
        pGraphs->kTable.Insert(uianimGraph);
        InsertHeapArrayValueOfSize28(pIdles, &it);
        arRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1416a7770

// @f4 0x1416a7c30
// `anonymous namespace'::PrepareToSendEvents   animationfilemanagersingleton.cpp:254
namespace f4m_1416a7c40 {
struct LinkEntry {
    uint64_t unk00;
    uint64_t owner;
    uint64_t link;
    void* data;
    uint64_t unk20;
};

void AddLoadedIdle(uint64_t* owner, uint64_t* link, void* data);

// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }
    T* operator->() const { return position; }

    T* position;
};

struct LinkEntryArray {
    LinkEntry* entries;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<LinkEntry> begin() { return ArrayIterator<LinkEntry>(!size ? 0 : entries); }
    ArrayIterator<LinkEntry> end() { return ArrayIterator<LinkEntry>(!size ? 0 : entries + size); }
};

// Refreshes every entry's link.
void PrepareToSendEvents_f(LinkEntryArray* array) {
    for (ArrayIterator<LinkEntry> it = array->begin(), end = array->end(); it != end; ++it) {
        AddLoadedIdle(&it->owner, &it->link, it->data);
    }
}
}   // namespace f4m_1416a7c40

// @f4 0x1416a7c90
// `anonymous namespace'::SendEventForLoadedIdles   animationfilemanagersingleton.cpp:269
namespace f4m_1416a7ca0 {
uint64_t BSAnimationGraphManager_VisitActiveGraph_2(uint64_t, uint64_t);

uint32_t SendEventForLoadedIdles_f(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint8_t localState2;
    localState1.value1 = arg1;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    localState2 = 0;
    localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
    BSAnimationGraphManager_VisitActiveGraph_2(value2, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value6 = localState2;
    return static_cast<uint32_t>(value6);
}
}   // namespace f4m_1416a7ca0

// @f4 0x1416a7cf0
// <lambda_24438e4ea355c9909af94f164fd2d84a>::operator()   animationfilemanagersingleton.cpp:274
namespace f4m_1416a7d00 {
uint64_t BShkbAnimationGraph_ReceiveRequestImpl(uint64_t, uint64_t, uint32_t);

uint64_t lambda_24438e4e_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value3 != value2) {
        return value1;
    }
    const uint64_t callResult1 = BShkbAnimationGraph_ReceiveRequestImpl(value2, value1, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value5) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_1416a7d00

// @f4 0x1416a7de0
// `anonymous namespace'::AttachBindingAndTemplate   animationfilemanagersingleton.cpp:316
namespace f4m_1416a7df0 {
// src: PC_PDB_2019 (class names)
class hkbNode;
class hkbAnimationBindingWithTriggers : public hkReferencedObject {
};

// src: PC_PDB_2019 (class and member names, bound in the shared symbol map)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    volatile int iWriterThread;
    volatile int iLock;
};

// An idle animation loaded for the behaviour graphs: its handle, binding and template node.  Reasoned layout.
struct LoadedIdleAnimData {
    void* pHandle;
    unsigned int uiRefCount;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;   // +0x10
    const hkbNode* pTemplate;                                          // +0x18
    unsigned int uiFlags;                                              // +0x20
};

// BSTArray<LoadedIdleAnimData> LoadedHandleAndBindingA
struct LoadedIdleAnimDataArray {
    LoadedIdleAnimData& operator[](unsigned int auiIndex) { return static_cast<LoadedIdleAnimData*>(allocator.data)[auiIndex]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern LoadedIdleAnimDataArray DAT_145b02f38;
extern BSReadWriteLock DAT_145b02f50;

// src: PC_PDB_2019 0x1416a7df0
bool AttachBindingAndTemplate(unsigned int auiIndex, const hkRefPtr<hkbAnimationBindingWithTriggers>& arspBindingWithTriggers,
                              const hkbNode& arTemplate)
{
    bool bAttached = false;
    DAT_145b02f50.LockForRead();
    if (auiIndex < DAT_145b02f38.base.size) {
        DAT_145b02f38[auiIndex].spBindingWithTriggers = arspBindingWithTriggers;
        DAT_145b02f38[auiIndex].pTemplate = &arTemplate;
        bAttached = true;
    }
    DAT_145b02f50.UnlockRead();
    return bAttached;
}
}   // namespace f4m_1416a7df0

// @f4 0x1416a8180
// `anonymous namespace'::ClearIdleArrays   animationfilemanagersingleton.cpp:358
namespace f4m_1416a8190 {
struct RWLock_8190 { void LockForWrite(); void UnlockWrite(); uint8_t pad0[0x10]; };
struct LoadingIdleAnimData_8190 { uint8_t pad0[0x28]; };
struct LoadedIdleAnimData_8190 { uint8_t pad0[0x28]; };
struct RefCounted_8190 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    volatile long m_refs;
};
struct EntryQueue_8190 { uint8_t pad0[0x18]; };
struct EntryDB_8190 {
    uint8_t pad0[0x22700];
    EntryQueue_8190 m_queues[32];
    volatile uint32_t m_index;
};

extern "C" RWLock_8190 DAT_145b02f50;
extern "C" void* DAT_145b02f58;
extern "C" uint32_t DAT_145b02f68;
extern "C" void* DAT_145b02f38;
extern "C" uint32_t DAT_145b02f48;
extern "C" EntryDB_8190* DAT_1438ccfd0;

void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
void BSTArrayBase_MoveItems(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
void BSTArrayHeapAllocator_Deallocate(void*);
void LoadingIdleAnimData_dtor(void*);
void LoadedIdleAnimData_dtor(void*);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
void BSResource_EntryQueue_Push(void*, void*);

// src: PC_PDB_2019 0x1416a8190
void ClearIdleArrays()
{
    BSReadWriteLock_LockForWrite(&DAT_145b02f50);
    void* loading = DAT_145b02f58;
    uint32_t zero = 0;
    if (loading) {
        uint32_t count = DAT_145b02f68;
        if (count) {
            void* cur = loading;
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(cur);
                cur = (uint8_t*)cur + 0x28;
                --n;
            } while (n);
        }
        BSTArrayHeapAllocator_Deallocate(&DAT_145b02f58);
        DAT_145b02f68 = zero;
    }
    while (DAT_145b02f48 > zero) {
        void* arr = DAT_145b02f38;
        void* entry = *(void**)((uint8_t*)arr + 8);
        if (entry) {
            *(void**)((uint8_t*)arr + 8) = (void*)zero;
            EntryDB_8190* db = DAT_1438ccfd0;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                uint32_t slot = db->m_index + 0x1f;
                slot &= 0x1f;
                BSResource_EntryQueue_Push(&db->m_queues[slot], entry);
            }
        }
        void* arr2 = DAT_145b02f38;
        RefCounted_8190* obj = *(RefCounted_8190**)((uint8_t*)arr2 + 0x10);
        if (obj && *(uint16_t*)((uint8_t*)obj + 0xa)) {
            long oldValue;
            long newValue;
            do {
                oldValue = obj->m_refs;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&obj->m_refs, newValue, oldValue) != oldValue);
            if (!(newValue & 0xffff))
                obj->vf3();
        }
        *(void**)((uint8_t*)arr2 + 0x10) = (void*)zero;
        uint32_t count = DAT_145b02f48;
        uint32_t moveCount = count;
        --moveCount;
        uint32_t n = 1;
        if (moveCount < n)
            n = moveCount;
        LoadedIdleAnimData_dtor(DAT_145b02f38);
        BSTArrayBase_MoveItems(&DAT_145b02f48, DAT_145b02f38, zero, DAT_145b02f48 - n, n, 0x28);
        --DAT_145b02f48;
    }
    BSReadWriteLock_UnlockWrite(&DAT_145b02f50);
}
}   // namespace f4m_1416a8190

// @f4 0x1416a8300
// `anonymous namespace'::LoadIdle   animationfilemanagersingleton.cpp:376
namespace f4m_1416a8310 {
// src: PC_PDB_2019 0x1416a8310
class FixedLengthMemoryManagementPol;


template <class T, int N, class Policy>
class BSStringT {
public:
    T fixedBuffer[N];   // 0x0
    T* pData;           // 0x108
    uint32_t uiSize;    // 0x110

    explicit BSStringT(const T* apString) : pData(0), uiSize(0) { Set(apString, 0); }
    bool Set(const T* apString, uint64_t aSize);

    uint32_t Length() const {
        uint16_t size = (uint16_t)uiSize;
        if (size == 0xFFFF) {
            return (uint32_t)strlen(pData);
        }
        return size;
    }
    const T* c_str() const { return pData ? pData : ""; }
    void SetAt(uint64_t index, T c) {
        if (pData && index < Length())
            pData[index] = c;
    }
    void SetLast(T c) { SetAt(Length() - 1ULL, c); }
};

namespace BSResource { struct RequestHandle; }

struct AnimationDBArgs {
    void* pLoadArgs;
    BSFixedString dataName;
};

const char* BSFixedString_QString(const BSFixedString* s);
unsigned int BSFixedString_QLength(const BSFixedString* s);
const BSFixedString& BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor(BSFixedString* dst, const BSFixedString& src);
void BSFixedString_dtor(BSFixedString* s);
int BShkbHkxDB_Request(const char* path, BSResource::RequestHandle& handle, bool a, unsigned int b, const AnimationDBArgs& args);

bool LoadIdle_f(const BSFixedString& arAnimationFilename, BSResource::RequestHandle& arHandle)
{
    int result = 1;
    if (BSFixedString_QLength(&arAnimationFilename) != 0) {
        BSStringT<char, 260, FixedLengthMemoryManagementPol> animationFilename(BSFixedString_QString(&arAnimationFilename));
        animationFilename.SetLast('t');
        {
            AnimationDBArgs args;
            args.pLoadArgs = 0;
            BSFixedString_ctor(&args.dataName, BShkbHkxDBUtils_QhkxDBDataName());
            result = BShkbHkxDB_Request(animationFilename.c_str(), arHandle, false, 1, args);
            BSFixedString_dtor(&args.dataName);
        }
        if (result == 1) {
            animationFilename.SetLast('x');
            AnimationDBArgs args;
            args.pLoadArgs = 0;
            BSFixedString_ctor(&args.dataName, BShkbHkxDBUtils_QhkxDBDataName());
            result = BShkbHkxDB_Request(animationFilename.c_str(), arHandle, false, 1, args);
            BSFixedString_dtor(&args.dataName);
        }
    }
    return result != 1;
}
}   // namespace f4m_1416a8310

// @f4 0x1416a85a0
// <lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b>::operator()   animationfilemanagersingleton.cpp:497
namespace f4m_1416a85b0 {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);
extern "C" void BSTArray_ConditionalRemove(void* self, void* a, bool flag);
extern "C" char DAT_145b02f50;
extern "C" char DAT_145b02f38;

extern "C" uint32_t lambda_1638893e_op_call(void* self, void* arg)
{
    BSReadWriteLock_LockForWrite(&DAT_145b02f50);
    void* v = *reinterpret_cast<void**>(self);
    struct {
        void* a;
        void* b;
    } pair;
    pair.a = arg;
    pair.b = v;
    BSTArray_ConditionalRemove(&DAT_145b02f38, &pair, true);
    BSReadWriteLock_UnlockWrite(&DAT_145b02f50);
    return 1;
}
}   // namespace f4m_1416a85b0

// @f4 0x1416a8860
// <lambda_87262e31c5693142546efdbe410009e7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416a8870 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_87262e31_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416a8870

// @f4 0x1416a88f0
// <lambda_b351af7240895f8ceaa76b51221e1839>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1416a8900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b351af72_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1416a8900

// @f4 0x1416a8940
// <lambda_b351af7240895f8ceaa76b51221e1839>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1416a8950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b351af72(ManagedObject* const& object)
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
}   // namespace f4m_1416a8950

// @f4 0x1416a89a0
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::Add<BSFixedString const &,BSFixedString const &,BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB:   bstarray.inl:677
namespace f4m_1416a89b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
void* BSTArray_ConstructItems(void*, int, int, void*, void*, void*, void*, void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    StackObj40 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c4a948;
    int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 0x28);
    if (result != -1)
    {
        BSTArray_ConstructItems(apArg1, result, 1, apArg2, apArg3, apArg4, apArg5, apArg6);
    }
    return result;
}
}   // namespace f4m_1416a89b0

// @f4 0x1416a9050
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_669773bc1f2b3055a70d0b8b4cc28df5> >   bstarray.h:614
namespace f4m_1416a8ea0 {
// src: PC_PDB_2019 0x1416aa090
// Field names are inferred from the animation data and the invalid-handle test.
struct LoadedIdleAnimData
{
    const char* animationFilename;
    void* animationBinding;
    void* animationGraph;
    uint64_t idleHandle;
    void* animationTriggers;

    ~LoadedIdleAnimData();
};

// src: PC_PDB_2019 0x1416a8ea0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t index, uint32_t count);
};

// src: reasoned name for the array's element iterator
class IdleAnimIterator
{
public:
    IdleAnimIterator(LoadedIdleAnimData* item = nullptr) : item(item) {}
    ~IdleAnimIterator() {}

    IdleAnimIterator& SetEnd(const BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>& array)
    {
        item = array.size == 0 ? nullptr : static_cast<LoadedIdleAnimData*>(array.data) + array.size;
        return *this;
    }

    LoadedIdleAnimData* item;
};

// src: PC_PDB_2019 0x1416a8ea0
void BSTArray_ConditionalRemove_2(BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>* array,
                  const void* aFunctor, bool abRemoveFast)
{
    typedef LoadedIdleAnimData Item;
    IdleAnimIterator current(array->size == 0 ? nullptr : static_cast<Item*>(array->data));
    // Q14: Keep the end iterator temporary alive through the loop comparison.
    while (current.item != (array != nullptr ? IdleAnimIterator().SetEnd(*array).item : nullptr))
    {
        if (current.item->idleHandle == UINT32_MAX)
        {
            if (abRemoveFast)
            {
                uint32_t index = static_cast<uint32_t>(current.item - static_cast<Item*>(array->data));
                uint32_t remaining = array->size - index - 1;
                uint32_t count = remaining < 1 ? remaining : 1;
                static_cast<Item*>(array->data)[index].~Item();
                array->MoveItems(array->data, index, array->size - count, count, sizeof(Item));
                --array->size;
                current = IdleAnimIterator(array->size == 0 ? nullptr : static_cast<Item*>(array->data) + index);
            }
            else
            {
                uint32_t index = static_cast<uint32_t>(current.item - static_cast<Item*>(array->data));
                array->Remove(index, 1);
                current = IdleAnimIterator(array->size == 0 ? nullptr : static_cast<Item*>(array->data) + index);
            }
        }
        else
        {
            ++current.item;
        }
    }
}
}   // namespace f4m_1416a8ea0

// @f4 0x1416a9670
// Find<LoadingIdleAnimData,<lambda_4d2de6a0d4bbff7993ad3ef24d1db5da>,BSTArrayHeapAllocator,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:197
namespace f4m_1416a9680 {
uint32_t Find_f(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr + 0) + i * 40ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 32) == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_1416a9680

// @f4 0x1416a9b10
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1416a9b20 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1416a9b20

// @f4 0x1416a9b30
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1416a9b40 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416a9b40

// @f4 0x1416a9cf0
// LoadedIdleAnimData::LoadedIdleAnimData   animationfilemanagersingleton.cpp:28
namespace f4m_1416a9d00 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class BSAnimationDBData;
namespace BShkbHkxDB
{
struct DBTraits;
}

namespace BSResource
{
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Data, class Args> class Entry;

template <class EntryType, class DB>
class RHandleType
{
public:
    RHandleType(const RHandleType& source) : entry(source.release()) {}
    ~RHandleType();

private:
    EntryType* release() const
    {
        EntryType* ownedEntry = entry;
        entry = nullptr;
        return ownedEntry;
    }

    mutable EntryType* entry;
};
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> IdleDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, IdleDB>::CArgs> IdleEntry;
typedef BSResource::RHandleType<IdleEntry, IdleDB> IdleHandle;

class LoadedIdleAnimData
{
public:
    LoadedIdleAnimData(const BSFixedString&, const IdleHandle&, unsigned __int64);
    ~LoadedIdleAnimData();

private:
    BSFixedString animationName;
    IdleHandle resource;
    hkRefPtr<hkReferencedObject> animation;
    unsigned __int64 animationIndex;
    unsigned __int64 animationID;
};

// src: PDB 1.10.155
LoadedIdleAnimData::LoadedIdleAnimData(const BSFixedString& name, const IdleHandle& handle, unsigned __int64 id)
    : animationName(name), resource(handle), animation(), animationIndex(0xffffffffU), animationID(id)
{}
}   // namespace f4m_1416a9d00

// @f4 0x1416a9d40
// `anonymous namespace'::LoadingHandleQueue::LoadingHandleQueue
namespace f4m_1416a9d50 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// LoadingHandleQueue_ctor: construct the array allocator and base, then return it.
void* LoadingHandleQueue_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416a9d50

// @f4 0x1416a9d60
// LoadingIdleAnimData::LoadingIdleAnimData   animationfilemanagersingleton.cpp:51
namespace f4m_1416a9d70 {
struct FixedString
{
    const char* text;

    FixedString();
};

void BSFixedString_ctor_2(FixedString* string);
void BSFixedString_op_assign(FixedString* destination, const FixedString* source);

inline FixedString::FixedString()
{
    BSFixedString_ctor_2(this);
}

struct ResourceNames
{
    FixedString name;
    FixedString path;
};

struct OwnedResource;
struct ResourceOwner
{
    OwnedResource* resource;

    ResourceOwner() : resource(0) {}
};

void BSResource_RHandleType_op_assign(ResourceOwner* destination, ResourceOwner* source);

struct SharedResource;
struct SharedResourceDispatch
{
    void (*destroy)(SharedResource* resource, uint32_t flags);
};

struct SharedResource
{
    const SharedResourceDispatch* dispatch;
    volatile long references;
};

struct SharedResourcePtr
{
    SharedResource* resource;

    SharedResourcePtr() : resource(0) {}

    void Assign(SharedResource* replacement)
    {
        SharedResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                previous->dispatch->destroy(previous, 1);
            }
        }
    }
};

struct ResourceBinding
{
    ResourceNames names;
    ResourceOwner owner;
    SharedResourcePtr resource;
    SharedResourcePtr dependency;

    ResourceBinding() {}

    ResourceBinding* LoadingIdleAnimData_ctor(ResourceBinding&& source);
};

ResourceBinding* ResourceBinding::LoadingIdleAnimData_ctor(ResourceBinding&& source)
{
    this->ResourceBinding::ResourceBinding();
    BSFixedString_op_assign(&names.name, &source.names.name);
    BSFixedString_op_assign(&names.path, &source.names.path);
    BSResource_RHandleType_op_assign(&owner, &source.owner);
    resource.Assign(source.resource.resource);
    dependency.Assign(source.dependency.resource);
    return this;
}
}   // namespace f4m_1416a9d70

// @f4 0x1416a9e40
// LoadingIdleAnimData::LoadingIdleAnimData   animationfilemanagersingleton.cpp:48
namespace f4m_1416a9e50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    Object6* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void BSFixedString_ctor(void*, void*);

void* LoadingIdleAnimData_ctor_2(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4, Object3* apArg5, Object5* apArg6)
{
    BSFixedString_ctor(apArg1, apArg2);
    BSFixedString_ctor(&apArg1->m8, apArg3);
    void* value = apArg4->m0;
    apArg4->m0 = 0;
    apArg1->m10 = value;
    apArg1->m18 = apArg5->m0;
    if (apArg5->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg5->m0->m8);
    }
    apArg1->m20 = apArg6->m0;
    if (apArg6->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg6->m0->m8);
    }
    return apArg1;
}
}   // namespace f4m_1416a9e50

// @f4 0x1416a9ec0
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::~BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1416a9ed0 {
extern void LoadedIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadedIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1416a9ed0

// @f4 0x1416a9f30
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::~BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1416a9f40 {
extern void LoadingIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_2(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1416a9f40

// @f4 0x1416aa010
// hkRefPtr<hkbAnimationBindingWithTriggers>::~hkRefPtr<hkbAnimationBindingWithTriggers>   hkrefptr.inl:61
namespace f4m_1416aa020 {
class hkClass;

class hkReferencedObject1416aa020 {
public:
    virtual ~hkReferencedObject1416aa020();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416aa020 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416aa020 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416aa020(hkReferencedObject1416aa020*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416aa020* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1416aa020

// @f4 0x1416aa130
// `anonymous namespace'::LoadingHandleQueue::~LoadingHandleQueue
namespace f4m_1416aa140 {
extern void LoadingIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void LoadingHandleQueue_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1416aa140

// @f4 0x1416aa1a0
// LoadingIdleAnimData::~LoadingIdleAnimData
namespace f4m_1416aa1b0 {
struct RefCounted
{
    virtual void Delete(uint32_t flags);
    long count;
};

struct FixedString
{
    const char* text;
};

struct Resource;

struct DeferredQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct DeferredRelease
{
    char state[0x22700];
    DeferredQueue queues[32];
    volatile uint32_t currentQueue;
};

extern DeferredRelease* DAT_1438ccfd0;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push(DeferredQueue* queue, Resource* resource);
void BSFixedString_dtor(FixedString* string);

struct ResourceBinding
{
    FixedString name;
    FixedString path;
    Resource* resource;
    RefCounted* source;
    RefCounted* target;

    void LoadingIdleAnimData_dtor();
};

inline void Release(RefCounted* object)
{
    if (object && !_InterlockedDecrement(&object->count))
        object->Delete(1);
}

void ResourceBinding::LoadingIdleAnimData_dtor()
{
    Release(target);
    Release(source);

    Resource* pending = resource;
    if (pending)
    {
        DeferredRelease* release = DAT_1438ccfd0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pending))
        {
            uint32_t previous = release->currentQueue + 31;
            previous &= 31;
            BSResource_EntryQueue_Push(&release->queues[previous], pending);
        }
    }

    BSFixedString_dtor(&path);
    return BSFixedString_dtor(&name);
}
}   // namespace f4m_1416aa1b0

// @f4 0x1416aa250
// hkbAnimationBindingWithTriggers::operator new   hkbanimationbindingset.h:27
namespace f4m_1416aa260 {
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
void* hkbAnimationBindingWithTriggers_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1416aa260

// @f4 0x1416aa2a0
// BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTrait   bsresourceentrydb.h:363
namespace f4m_1416aa2b0 {
class BSAnimationDBData;

namespace BShkbHkxDB
{
struct DBTraits;
}

namespace BSResource
{

struct EntryBase
{
};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class TArgs>
class Entry : public EntryBase
{
};

template <class TTraits>
class EntryDB;

template <class TTraits, class TDB>
class EntryDBTraits
{
public:
    struct CArgs;
};

template <class TEntry>
struct EntryQueue
{
    uint64_t aPad00[3];
    void Push(TEntry* apEntry);
};

typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimEntry;

template <>
class EntryDB<BShkbHkxDB::DBTraits>
{
public:
    uint8_t aPad00[0x22700];
    EntryQueue<AnimEntry> aQueues[32];
    uint32_t uiCurQueue;
};

template <class TEntry, class TDB>
class RHandleType
{
public:
    mutable TEntry* pEntry;

    RHandleType& operator=(const RHandleType& arRhs);
};

}

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

// src: PC_PDB_2019 0x1416aa2b0
template <>
BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >&
BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::operator=(
    const BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >& arRhs)
{
    AnimEntry* pNew = arRhs.pEntry;
    AnimEntry* pOld = pEntry;
    if (pNew != pOld)
    {
        arRhs.pEntry = nullptr;
        pEntry = pNew;
        if (pOld)
        {
            EntryDB<BShkbHkxDB::DBTraits>* pDB = DAT_1438ccfd0;
            if (EntryDBBaseUtil::ReleaseEntryAction(pOld))
            {
                uint32_t uiIdx = pDB->uiCurQueue + 31u;
                const uint32_t* pIdx = &uiIdx;
                pDB->aQueues[*pIdx & 31u].Push(pOld);
            }
        }
    }
    return *this;
}
}   // namespace f4m_1416aa2b0

// @f4 0x1416aa330
// hkRefPtr<hkaAnimationBinding>::operator=   hkrefptr.inl:109
namespace f4m_1416aa340 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416aa340

// @f4 0x1416aa3c0
// hkRefPtr<hkbAnimationBindingWithTriggers>::operator=   hkrefptr.inl:73
namespace f4m_1416aa3d0 {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr_1416aa3d0 {
    RefCountedObject* object;
};

void hkRefPtr_op_assign_2(RefPtr_1416aa3d0* self, RefPtr_1416aa3d0* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace f4m_1416aa3d0

// @f4 0x1416aa460
// hkRefPtr<hkbAnimationBindingWithTriggers>::operator=   hkrefptr.inl:109
namespace f4m_1416aa470 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_3(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416aa470

// @f4 0x1416aa5d0
// AnimationFileManagerSingleton::`scalar deleting destructor'
namespace f4m_1416aa5e0 {
class AnimationFileManagerSingleton;
extern AnimationFileManagerSingleton* DAT_1459db6a8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class IAnimationClipLoaderSingleton {
public:
    virtual ~IAnimationClipLoaderSingleton() throw() {}
};

class AnimationFileManagerSingleton : public IAnimationClipLoaderSingleton {
public:
    ~AnimationFileManagerSingleton() throw()
    {
        DAT_1459db6a8 = 0;
    }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* AnimationFileManagerSingleton_scalar_deleting_destructor(uint32_t flags);
};

void* AnimationFileManagerSingleton::AnimationFileManagerSingleton_scalar_deleting_destructor(uint32_t flags)
{
    this->AnimationFileManagerSingleton::~AnimationFileManagerSingleton();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_1416aa5e0

// @f4 0x1416aa630
// IAnimationClipLoaderSingleton::`scalar deleting destructor'
namespace f4m_1416aa640 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IAnimationClipLoaderSingleton, vtable slot 0 is its scalar deleting destructor)
class IAnimationClipLoaderSingleton
{
public:
	virtual ~IAnimationClipLoaderSingleton() {}

	void* IAnimationClipLoaderSingleton_scalar_deleting_destructor(unsigned int flags);
};

void* IAnimationClipLoaderSingleton::IAnimationClipLoaderSingleton_scalar_deleting_destructor(unsigned int flags)
{
	this->IAnimationClipLoaderSingleton::~IAnimationClipLoaderSingleton();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416aa640

// @f4 0x1416aa680
// LoadedIdleAnimData::`scalar deleting destructor'
namespace f4m_1416aa690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void LoadedIdleAnimData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedIdleAnimData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    LoadedIdleAnimData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416aa690

// @f4 0x1416aa6e0
// LoadingIdleAnimData::`scalar deleting destructor'
namespace f4m_1416aa6f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void LoadingIdleAnimData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadingIdleAnimData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    LoadingIdleAnimData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416aa6f0

// @f4 0x1416aa740
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1416aa750 {
extern void BSTArray_ConstructItems_2(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize28(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x28);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_2(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_1416aa750

// @f4 0x1416aa900
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416aa910 {
struct LoadedIdleAnimData;  // LoadedIdleAnimData

// BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>
struct LoadedIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedIdleAnimDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(LoadedIdleAnimData) */);
}
}   // namespace f4m_1416aa910

// @f4 0x1416aa940
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416aa950 {
struct LoadingIdleAnimData;  // LoadingIdleAnimData

// BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>
struct LoadingIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadingIdleAnimDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(LoadingIdleAnimData) */);
}
}   // namespace f4m_1416aa950

// @f4 0x1416aa980
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416aa990 {
extern "C" void LoadedIdleAnimData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                LoadedIdleAnimData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1416aa990

// @f4 0x1416aa9f0
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416aaa00 {
extern "C" void LoadingIdleAnimData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                LoadingIdleAnimData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1416aaa00

// @f4 0x1416aaa60
// `anonymous namespace'::LoadingHandleQueue::Clear   animationfilemanagersingleton.cpp:182
namespace f4m_1416aaa70 {
void LoadingIdleAnimData_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void LoadingHandleQueue_Clear(int64_t *argument1)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *argument1;

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 2) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);

      do {

        LoadingIdleAnimData_dtor((uint64_t)(value1));

        value1 = value1 + 0x28;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));

    *(uint32_t *)(argument1 + 2) = 0;

  }

  return;

}
}   // namespace f4m_1416aaa70

// @f4 0x1416aaad0
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416aaae0 {
struct LoadingIdleAnimData;
extern void LoadedIdleAnimData_dtor(LoadingIdleAnimData* item);

struct LoadingIdleAnimData {
    unsigned char animationData[40];
    ~LoadingIdleAnimData() { LoadedIdleAnimData_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416aaae0
void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    LoadingIdleAnimData* first = static_cast<LoadingIdleAnimData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~LoadingIdleAnimData();
}
}   // namespace f4m_1416aaae0

// @f4 0x1416aab10
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416aab20 {
struct LoadingIdleAnimData;
extern void LoadingIdleAnimData_dtor(LoadingIdleAnimData* item);

struct LoadingIdleAnimData {
    unsigned char animationData[40];
    ~LoadingIdleAnimData() { LoadingIdleAnimData_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void BSTArray_DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416aab20
void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::BSTArray_DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    LoadingIdleAnimData* first = static_cast<LoadingIdleAnimData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~LoadingIdleAnimData();
}
}   // namespace f4m_1416aab20

// @f4 0x1416aabb0
// `anonymous namespace'::LoadingHandleQueue::IsLoading   animationfilemanagersingleton.cpp:145
namespace f4m_1416aabc0 {
// src: PC_PDB_2019 0x1416aabc0
// LoadingHandleQueue::IsLoading: reports whether a load for this animation file and graph manager is queued.

struct BSAnimationGraphManager;

struct BSTSmartPointerAnimationGraphManager {
    BSAnimationGraphManager* pObject;
};

struct LoadingHandle {
    uint64_t handle;
    BSFixedString animationFilename;
    uint64_t requestData;
    uint64_t reserved;
    BSTSmartPointerAnimationGraphManager spManager;
};

struct LoadingHandleQueue {
    LoadingHandle* pEntries;
    uint32_t capacity;
    uint32_t padding;
    uint32_t count;

    bool LoadingHandleQueue_IsLoading(const BSFixedString& arAnimationFilename,
                       const BSTSmartPointerAnimationGraphManager& aspManager) const;
};

bool LoadingHandleQueue::LoadingHandleQueue_IsLoading(const BSFixedString& arAnimationFilename,
                                       const BSTSmartPointerAnimationGraphManager& aspManager) const
{
    bool found = false;
    for (uint32_t index = 0; !found && index < count; ++index) {
        const LoadingHandle& entry = pEntries[index];
        found = entry.spManager.pObject == aspManager.pObject &&
                entry.animationFilename.pData == arAnimationFilename.pData;
    }
    return found;
}
}   // namespace f4m_1416aabc0

// @f4 0x1416aac00
// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1416aac10 {
// AnimationFileManagerSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationFileManagerSingleton {
public:
    virtual ~AnimationFileManagerSingleton();
};

extern AnimationFileManagerSingleton* g_1459db6a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>
struct AnimationFileManagerSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDM::KillSDM()
{
    if (g_1459db6a8) {
        g_1459db6a8->~AnimationFileManagerSingleton();
        g_1459db6a8 = nullptr;
    }
}
}   // namespace f4m_1416aac10

// @f4 0x1416aac30
// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_1416aac40 {
// AnimationFileManagerSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationFileManagerSingleton {
public:
    virtual ~AnimationFileManagerSingleton();
};

extern AnimationFileManagerSingleton* g_1459db6a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>
struct AnimationFileManagerSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDMBase::KillSDM()
{
    if (g_1459db6a8) {
        g_1459db6a8->~AnimationFileManagerSingleton();
        g_1459db6a8 = nullptr;
    }
}
}   // namespace f4m_1416aac40

// @f4 0x1416aac60
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1416aac70 {
struct LoadedIdleAnimData;  // LoadedIdleAnimData

// BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>
struct LoadedIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadedIdleAnimDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(LoadedIdleAnimData) */);
}
}   // namespace f4m_1416aac70

// @f4 0x1416aac90
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1416aaca0 {
struct LoadingIdleAnimData;  // LoadingIdleAnimData

// BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>
struct LoadingIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadingIdleAnimDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(LoadingIdleAnimData) */);
}
}   // namespace f4m_1416aaca0

// @f4 0x1416aacc0
// `anonymous namespace'::LoadingHandleQueue::PopAllForManager   animationfilemanagersingleton.cpp:171
namespace f4m_1416aacd0 {
struct Elem_1416aacd0
{
    char pad00[0x20];
    uint64_t key;               // 0x20
};

void LoadingIdleAnimData_dtor(Elem_1416aacd0* elem) throw();
struct Array_1416aacd0
{
    Elem_1416aacd0* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

void LoadingHandleQueue_PopAllForManager(Array_1416aacd0* array, const uint64_t* key)
{
    uint32_t i = 0;
    while (i < array->base.size)
    {
        Elem_1416aacd0* e = &array->data[i];
        if (e->key == *key)
        {
            if (array->base.size == 1)
            {
                if (array->data)
                {
                    Elem_1416aacd0* p = array->data;
                    for (uint32_t n = array->base.size; n >= 1; --n)
                    {
                        LoadingIdleAnimData_dtor(p);
                        ++p;
                    }
                    array->base.size = 0;
                }
            }
            else
            {
                LoadingIdleAnimData_dtor(e);
                BSTArrayBase* b = &array->base;
                b->MoveItems(array->data, i, i + 1, b->size - i - 1, sizeof(Elem_1416aacd0));
                --b->size;
            }
        }
        else
        {
            ++i;
        }
    }
}
}   // namespace f4m_1416aacd0

// @f4 0x1416aade0
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1416aadf0 {
class Element_FUN_1416aa090 {
public:
    ~Element_FUN_1416aa090() throw();
    char data[0x28];
};

class ElementArray_1416aadf0 {
public:
    Element_FUN_1416aa090* data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_Remove_2(uint32_t index, uint32_t count);
};

void ElementArray_1416aadf0::BSTArray_Remove_2(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        Element_FUN_1416aa090* it = data;
        if (it)
        {
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Element_FUN_1416aa090();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Element_FUN_1416aa090* e = &data[index];
    if (count)
    {
        uint64_t i = count;
        do
        {
            e->~Element_FUN_1416aa090();
            ++e;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, index, index + count, base.size - index - count, 0x28);
    base.size -= count;
}
}   // namespace f4m_1416aadf0

// @f4 0x1416aaea0
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1416aaeb0 {
struct Elem_1416aaeb0 {
    uint8_t unk00[0x28];
};

struct Arr_1416aaeb0 {
    Elem_1416aaeb0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void LoadingIdleAnimData_dtor(Elem_1416aaeb0* elem);

void BSTArray_Remove(Arr_1416aaeb0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Elem_1416aaeb0* p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    LoadingIdleAnimData_dtor(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem_1416aaeb0* p = arr->data + index;
        if (count) {
            size_t i = count;
            do {
                LoadingIdleAnimData_dtor(p);
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, index, index + count, arr->base.size - index - count, sizeof(Elem_1416aaeb0));
        arr->base.size -= count;
    }
}
}   // namespace f4m_1416aaeb0

// @f4 0x1416aaf60
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1416aaf70 {
extern void BSTArray_Remove_2(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_RemoveAt(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    BSTArray_Remove_2(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace f4m_1416aaf70

// @f4 0x1416aaff0
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1416ab000 {
struct BindingEntry
{
    void* sourceOwner;
    const void* source;
    void* binding;
    void* targetOwner;
    const void* target;
};

struct BindingIterator
{
    BindingEntry* entry;

    BindingIterator(BindingEntry* position) : entry(position) {}
};

struct BindingArray
{
    BindingEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    BindingIterator BSTArray_RemoveAt_2(const BindingIterator& position);
};

void BSTArray_Remove(BindingArray* array, uint32_t index, uint32_t count);

BindingIterator BindingArray::BSTArray_RemoveAt_2(const BindingIterator& position)
{
    const ptrdiff_t index = position.entry - entries;
    BSTArray_Remove(this, static_cast<uint32_t>(index), 1);

    if (count == 0)
        return BindingIterator(0);

    return BindingIterator(entries + static_cast<uint32_t>(index));
}
}   // namespace f4m_1416ab000

// @f4 0x1416ab080
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1416ab090 {
extern void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_RemoveFast_2(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    BSTArray_RemoveFast(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace f4m_1416ab090

// @f4 0x1416ab110
// BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1416ab120 {
// The element destructor, called for each element that is removed.
void LoadedIdleAnimData_dtor(void* element);

// One 0x28-byte element of the array.
struct Element {
    uint8_t bytes[0x28];
};

// The array object: the heap allocator followed by the shared base that holds the element count.
struct ArrayObject {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Removes count elements starting at index, moving the last moveCount of them into the freed
// slots and shrinking the array.
void BSTArray_RemoveFast(ArrayObject* self, uint32_t index, uint32_t count)
{
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;

    Element* item = static_cast<Element*>(self->alloc.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        LoadedIdleAnimData_dtor(item);
        ++item;
    }

    self->base.MoveItems(self->alloc.data, index, self->base.size - moveCount, moveCount, sizeof(Element));
    self->base.size -= count;
}
}   // namespace f4m_1416ab120

// @f4 0x1416ab1c0
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1416ab1d0 {
// An element of 40 bytes.
struct Entry28
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
	uint64_t m_value18;
	uint64_t m_value20;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry28* a_entry) : m_entry(a_entry) {}

	Entry28* m_entry;
};

// A BSTArray of 40-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_RemoveFast_3(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_RemoveFast_4(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::BSTArray_RemoveFast_4(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry28*)data);
	BSTArray_RemoveFast_3(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry28*)data + index);
}
}   // namespace f4m_1416ab1d0

// @f4 0x1416ab250
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1416ab260 {
// The element destructor, called for each element that is removed.
void LoadingIdleAnimData_dtor(void* element);

// One 0x28-byte element of the array.
struct Element {
    uint8_t bytes[0x28];
};

// The array object: the heap allocator followed by the shared base that holds the element count.
struct ArrayObject {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Removes count elements starting at index, moving the last moveCount of them into the freed
// slots and shrinking the array.
void BSTArray_RemoveFast_3(ArrayObject* self, uint32_t index, uint32_t count)
{
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;

    Element* item = static_cast<Element*>(self->alloc.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        LoadingIdleAnimData_dtor(item);
        ++item;
    }

    self->base.MoveItems(self->alloc.data, index, self->base.size - moveCount, moveCount, sizeof(Element));
    self->base.size -= count;
}
}   // namespace f4m_1416ab260

// @f4 0x1416ab300
// `anonymous namespace'::LoadingHandleQueue::RemoveLoadingIdle   animationfilemanagersingleton.cpp:158
namespace f4m_1416ab310 {
struct BindingEntry
{
    void* sourceOwner;
    const void* source;
    void* binding;
    void* targetOwner;
    const void* target;
};

struct BindingArray
{
    BindingEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    bool LoadingHandleQueue_RemoveLoadingIdle(const void* const& source, const void* const& target);
};

void BSTArray_Remove(BindingArray* array, uint32_t index, uint32_t count);

bool BindingArray::LoadingHandleQueue_RemoveLoadingIdle(const void* const& source, const void* const& target)
{
    bool removed = false;
    for (uint32_t index = 0; !removed && index < count; ++index)
    {
        BindingEntry& entry = entries[index];
        if (entry.target == target && entry.source == source)
        {
            BSTArray_Remove(this, index, 1);
            removed = true;
        }
    }
    return removed;
}
}   // namespace f4m_1416ab310

// @f4 0x1416ab380
// BSTArray<LoadingIdleAnimData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1416ab390 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_1416ab390

// @f4 0x1416ab4b0
// hkRefPtr<hkbAnimationBindingWithTriggers>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1416ab4c0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416ab4c0

// @f4 0x142ae0990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ae09a0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ae09a0

// @f4 0x142ae09a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae09b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae09b0

// @f4 0x142ae09b0
// `anonymous namespace'::`dynamic initializer for 'LoadedHandleAndBindingA''   animationfilemanagersingleton.cpp:66
namespace f4m_142ae09c0 {
extern unsigned char DAT_145b02f38[];
extern unsigned char DAT_145b02f48[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_LoadedHandleAndBindingA();

void init_LoadedHandleAndBindingA()
{
    BSTArrayHeapAllocator_ctor(DAT_145b02f38);
    BSTArrayBase_ctor(DAT_145b02f48);
    atexit_f(destroy_LoadedHandleAndBindingA);
}
}   // namespace f4m_142ae09c0

// @f4 0x142ae09e0
// `anonymous namespace'::`dynamic initializer for 'LoadedIdleLock''   animationfilemanagersingleton.cpp:67
namespace f4m_142ae09f0 {
extern unsigned char DAT_145b02f50[];
void BSReadWriteLock_ctor(void*);

void init_LoadedIdleLock()
{
    BSReadWriteLock_ctor(DAT_145b02f50);
}
}   // namespace f4m_142ae09f0

// @f4 0x142ae09f0
// `anonymous namespace'::`dynamic initializer for 'LoadingQueue''   animationfilemanagersingleton.cpp:208
namespace f4m_142ae0a00 {
extern unsigned char DAT_145b02f58[];
extern unsigned char DAT_145b02f68[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_LoadingQueue();

void init_LoadingQueue()
{
    BSTArrayHeapAllocator_ctor(DAT_145b02f58);
    BSTArrayBase_ctor(DAT_145b02f68);
    atexit_f(destroy_LoadingQueue);
}
}   // namespace f4m_142ae0a00

// @f4 0x142ae0a20
// `anonymous namespace'::`dynamic initializer for 'WaitingForEventSendAS''   animationfilemanagersingleton.cpp:209
namespace f4m_142ae0a30 {
extern unsigned char DAT_145b02f70[];
extern unsigned char DAT_145b02f80[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_WaitingForEventSendAS();

void init_WaitingForEventSendAS()
{
    BSTArrayHeapAllocator_ctor(DAT_145b02f70);
    BSTArrayBase_ctor(DAT_145b02f80);
    atexit_f(destroy_WaitingForEventSendAS);
}
}   // namespace f4m_142ae0a30

// @f4 0x142bfc4a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfc4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfc4b0

// @f4 0x142bfc4b0
// `anonymous namespace'::`dynamic atexit destructor for 'LoadedHandleAndBindingA''
namespace f4m_142bfc4c0 {
extern BSTArrayHeapAllocator DAT_145b02f38;
extern BSTArrayBase DAT_145b02f48;
void LoadedIdleAnimData_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145b02f38: its items (LoadedIdleAnimData_dtor), its block, then the base and allocator.
void destroy_LoadedHandleAndBindingA()
{
    char* item = static_cast<char*>(DAT_145b02f38.data);
    if (item) {
        uint32_t count = DAT_145b02f48.size;
        if (count) {
            size_t n = count;
            do {
                LoadedIdleAnimData_dtor(item);
                item += 0x28;
            } while (--n);
        }
        DAT_145b02f38.Deallocate();
        DAT_145b02f48.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b02f48);
    BSTArrayHeapAllocator_dtor(&DAT_145b02f38);
}
}   // namespace f4m_142bfc4c0

// @f4 0x142bfc520
// `anonymous namespace'::`dynamic atexit destructor for 'LoadingQueue''
namespace f4m_142bfc530 {
extern BSTArrayHeapAllocator DAT_145b02f58;
extern BSTArrayBase DAT_145b02f68;
void LoadingIdleAnimData_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145b02f58: its items (LoadingIdleAnimData_dtor), its block, then the base and allocator.
void destroy_LoadingQueue()
{
    char* item = static_cast<char*>(DAT_145b02f58.data);
    if (item) {
        uint32_t count = DAT_145b02f68.size;
        if (count) {
            size_t n = count;
            do {
                LoadingIdleAnimData_dtor(item);
                item += 0x28;
            } while (--n);
        }
        DAT_145b02f58.Deallocate();
        DAT_145b02f68.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145b02f68);
    BSTArrayHeapAllocator_dtor(&DAT_145b02f58);
}
}   // namespace f4m_142bfc530

// @f4 0x142bfc590
// `anonymous namespace'::`dynamic atexit destructor for 'WaitingForEventSendAS''
namespace f4m_142bfc5a0 {
struct FUN_142bfc5a0_Element {
    uint8_t data[0x28];
};

void LoadingIdleAnimData_dtor(FUN_142bfc5a0_Element* element);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern BSTArrayHeapAllocator DAT_145b02f70;
extern uint32_t DAT_145b02f80;

// Exit-time destructor of a global array: destroys each element, frees the storage and tears the array down.
void destroy_WaitingForEventSendAS()
{
    FUN_142bfc5a0_Element* element = (FUN_142bfc5a0_Element*)DAT_145b02f70.data;
    if (element) {
        uint32_t count = DAT_145b02f80;
        if (count) {
            uint64_t remaining = count;
            do {
                LoadingIdleAnimData_dtor(element);
                ++element;
                --remaining;
            } while (remaining);
        }
        DAT_145b02f70.Deallocate();
        DAT_145b02f80 = 0;
    }
    BSTArrayBase_dtor(&DAT_145b02f80);
    BSTArrayHeapAllocator_dtor(&DAT_145b02f70);
}
}   // namespace f4m_142bfc5a0

// @f4 0x142bfc600
// ``anonymous namespace'::GetHandleAndNameAtIndex'::`2'::`dynamic atexit destructor for 'nullHandle''
namespace f4m_142bfc610 {
struct EntryQueue_142bfc610 {
    void BSResource_EntryQueue_Push(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x22a00];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1438ccfd0;
extern void* nullHandle_f;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void GetHandleAndNameAtIndex_2_destroy_nullHandle()
{
    void* pEntry = nullHandle_f;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1438ccfd0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 31;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push(pEntry);
        }
    }
}
}   // namespace f4m_142bfc610
