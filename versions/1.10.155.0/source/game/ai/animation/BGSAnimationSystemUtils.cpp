#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <utility>
#include <cstdint>

// @f4 0x140f90240
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f90250 {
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
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f90250

// @f4 0x140f90290
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f902a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f902a0

// @f4 0x140f902f0
// <lambda_60fd672839750c2a8c0c47f0f87b32ae>::operator()   aiprocess.h:1380
namespace f4m_140f90300 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_60fd6728_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f90300

// @f4 0x140f90320
// <lambda_ed62f4823db8e8122328248cfc17b1c4>::operator()   aiprocess.h:1395
namespace f4m_140f90330 {
struct BGSObjectInstance
{
	void* pObject;
};

struct EquippedItem
{
	BGSObjectInstance Item;
};

struct EquippedWeapon : EquippedItem {};

void __fastcall BSTArray_Add_2(void* a1, const EquippedWeapon* a2);

__int64 __fastcall lambda_ed62f482_op_call(const EquippedWeapon* a1, const EquippedWeapon* a2)
{
	BSTArray_Add_2(a1->Item.pObject, a2);
	return 1;
}
}   // namespace f4m_140f90330

// @f4 0x140f90660
// BGSAnimationSystemUtils::GlobalSaveGame   bgsanimationsystemutils.cpp:227
namespace f4m_140f90670 {
// Always false (a trivial override).
bool BGSAnimationSystemUtils_GlobalSaveGame()
{
    return false;
}
}   // namespace f4m_140f90670

// @f4 0x140f90670
// BGSAnimationSystemUtils::GlobalLoadGame   bgsanimationsystemutils.cpp:235
namespace f4m_140f90680 {
// Always false (a trivial override).
bool BGSAnimationSystemUtils_GlobalLoadGame()
{
    return false;
}
}   // namespace f4m_140f90680

// @f4 0x140f90840
// BGSAnimationSystemUtils::LoadActiveDynamicIdlesForActor   bgsanimationsystemutils.cpp:269
namespace f4m_140f90850 {
class BSFixedString {
public:
  const char *pData;
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
  bool operator==(const BSFixedString &rhs) const { return pData == rhs.pData; }
};
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const throw();
};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena() throw();

  __forceinline unsigned FindIndex(const T &value) const {
    unsigned index = 0;
    for (const_iterator it = begin(), last = end(); it != last; ++index, ++it)
      if (*it == value)
        return index;
    return ~0u;
  }

  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  __forceinline Page *AllocatePage() {
    Page *pPage = pFree;
    if (pPage)
      pFree = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppNext = pPage;
      ppNext = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  __forceinline void push_back(const T &arItem) throw() {
    if (!pTail || reinterpret_cast<char *>(pEnd) ==
                      pTail->buffer + sizeof(pTail->buffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pTail = pPage;
      else
        pTail = 0;
      if (!pBegin)
        pBegin = reinterpret_cast<T *>(pPage);
      pEnd = reinterpret_cast<T *>(pPage);
    }
    ++uiSize;
    T *pItem = pEnd++;
    if (pItem)
      new (pItem) T(arItem);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};

class ExtraDataList;
class Actor {
public:
  char referenceState[0x100];
  ExtraDataList *spExtraList;
};
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned) throw();
};
extern void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer *, BSFixedString &) throw();
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
    FilenameArena;
class ExtraDataList {
public:
  void SetSavedDynamicIdles(const BSFixedString &,
                            const FilenameArena &) throw();
};
namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f90850
void LoadActiveDynamicIdlesForActor(Actor &arActor,
                                    BGSLoadGameBuffer *apLoadGameBuffer) {
  BSFixedString projectName;
  BGSLoadGameBuffer_LoadStringA(apLoadGameBuffer, projectName);
  unsigned uinumIdleToLoad = 0;
  apLoadGameBuffer->LoadDataEndian(&uinumIdleToLoad, 4, 4);
  FilenameArena filenameToLoadA;
  unsigned i = 0;
  if (i >= uinumIdleToLoad)
    return;
  do {
    BSFixedString filename;
    BGSLoadGameBuffer_LoadStringA(apLoadGameBuffer, filename);
    if (filenameToLoadA.FindIndex(filename) == ~0u)
      filenameToLoadA.push_back(filename);
  } while (++i < uinumIdleToLoad);
  if (uinumIdleToLoad)
    arActor.spExtraList->SetSavedDynamicIdles(projectName, filenameToLoadA);
}
} // namespace BGSAnimationSystemUtils
}   // namespace f4m_140f90850

// @f4 0x140f90aa0
// BGSAnimationSystemUtils::ApplyActiveDynamicIdlesForLoadedActor   bgsanimationsystemutils.cpp:290
namespace f4m_140f90ab0 {
class BSFixedString {
public:
    void* data;

    BSFixedString() throw();
    ~BSFixedString() throw();
};

class ExtraDataList;
class BSAnimationGraphManager;

class IAnimationGraphManagerHolder {
public:
    void* vtable;
};

class Actor {
public:
    void* vtable;
    unsigned char padToGraphHolder[0x40];
    IAnimationGraphManagerHolder graphHolder;
    unsigned char padToExtraDataList[0xb0];
    ExtraDataList* extraDataList;
};

struct ArenaPage {
    BSFixedString items[32];
    ArenaPage* next;
};

extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* arena) throw();
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page) throw();
extern "C" void BSTObjectArena_dtor(void* arena) throw();

class LocalArena {
public:
    void* allocator;
    ArenaPage* pHead;
    ArenaPage** ppTail;
    ArenaPage* pCurr;
    ArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    LocalArena() {
        BSTObjectArenaScrapAllocBase_ctor(this);
        ppTail = &pHead;
        pHead = 0;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        Size = 0;
    }

    __forceinline void Clear(bool freeMemory) {
        if (Size != 0) {
            ArenaPage** head = &pHead;
            do {
                reinterpret_cast<BSFixedString*>(pCurrHeadPos)->~BSFixedString();
                pCurrHeadPos += sizeof(BSFixedString);
                ArenaPage** next = &pHead->next;
                if (pCurrHeadPos >= reinterpret_cast<char*>(next)) {
                    ArenaPage* nextPage = *next;
                    if (*head == pCurr) {
                        pCurrAddPos = 0;
                        pCurrHeadPos = 0;
                        ppTail = head;
                        pCurr = 0;
                    } else {
                        pCurrHeadPos = reinterpret_cast<char*>(nextPage);
                    }
                    if (!freeMemory) {
                        *next = pAvail;
                        pAvail = *head;
                    } else {
                        BSTObjectArenaScrapAlloc_Deallocate(this, *head);
                    }
                    *head = nextPage;
                }
                --Size;
            } while (Size != 0);
        }

        while (pHead != 0) {
            ArenaPage* page = pHead;
            ArenaPage* next = page->next;
            if (page == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            if (!freeMemory) {
                page->next = pAvail;
                pAvail = page;
            } else {
                BSTObjectArenaScrapAlloc_Deallocate(this, page);
            }
            pHead = next;
        }

        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        if (freeMemory) {
            while (pAvail != 0) {
                ArenaPage* next = pAvail->next;
                BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
                pAvail = next;
            }
        }
    }

    ~LocalArena() throw() {
        BSTObjectArena_dtor(this);
    }
};

static_assert(sizeof(BSFixedString) == 8, "BSFixedString layout");
static_assert(sizeof(ArenaPage) == 0x108, "arena page layout");
static_assert(sizeof(LocalArena) == 0x40, "arena layout");

struct LoadActiveIdlesCapture {
    BSFixedString* projectName;
    LocalArena* arena;
};

struct HkbGraphVisitor {
    LoadActiveIdlesCapture* capture;
};

extern "C" bool ExtraDataList_GetSavedDynamicIdles(ExtraDataList* list, const BSFixedString* projectName,
                               LocalArena* arena);
extern "C" bool AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(void* singleton, const BSAnimationGraphManager* manager);
extern "C" void IAnimationGraphManagerHolder_RevertAnimationGraphManager(IAnimationGraphManagerHolder* holder, bool force);
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph(const BSAnimationGraphManager* manager,
                               const HkbGraphVisitor* visitor);
extern "C" void ExtraDataList_SetSavedDynamicIdles(ExtraDataList* list, const BSFixedString* projectName,
                               const LocalArena* arena);
extern "C" void BSFixedString_ctor(BSFixedString* destination, const char* text);
extern "C" int atexit_f(void (*destructor)());
extern "C" void QEmptyString_2_destroy_empty();
extern "C" BSFixedString DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" void* DAT_1459db6a8;
extern "C" char DAT_142c4bb83;

namespace BGSAnimationSystemUtils {

// src: PC_PDB_2019 0x140f90ab0
void ApplyActiveDynamicIdlesForLoadedActor(Actor& actor,
                                           const BSAnimationGraphManager& manager) {
    LocalArena loadedDynamicIdleA;
    BSFixedString projectName;
    if (ExtraDataList_GetSavedDynamicIdles(actor.extraDataList, &projectName, &loadedDynamicIdleA)) {
        if (AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(DAT_1459db6a8, &manager)) {
            IAnimationGraphManagerHolder_RevertAnimationGraphManager(&actor.graphHolder, false);
        }
        LoadActiveIdlesCapture loadActiveIdles = { &projectName, &loadedDynamicIdleA };
        HkbGraphVisitor myhkbVisitor = { &loadActiveIdles };
        BSAnimationGraphManager_ForEachAnimationGraph(&manager, &myhkbVisitor);
        loadedDynamicIdleA.Clear(true);
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    ExtraDataList_SetSavedDynamicIdles(actor.extraDataList, &DAT_1458d4170, &loadedDynamicIdleA);
}

}
}   // namespace f4m_140f90ab0

// @f4 0x140f915b0
// BGSAnimationSystemUtils::ReleaseUnrecoverableSubgraphsForLoadedActor   bgsanimationsystemutils.cpp:444
namespace f4m_140f915c0 {
#pragma warning(disable : 4700)

extern "C" {
    bool ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(void* pExtraDataList, void* pOutArray);
    void ExtraDataList_ClearUnrecoverableSubgraphs(void* pExtraDataList);
    void BSAnimationGraphManager_ForEachAnimationGraph_2(void* pManager, void* pFunctor);
    void BSTArrayBase_ctor(void* pBase);
    void BSTArrayBase_dtor(void* pBase);
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void* pCore);
}

struct BSAnimationGraphManager {
    void** vtable;  // +0
    volatile long refCount;  // +8
};

struct AnimationGraphManagerHolder {
    void* vtable;  // +0
};

struct Actor {
    unsigned char pad0[0x48];
    AnimationGraphManagerHolder IAnimationGraphManagerHolder;  // +0x48
    unsigned char pad1[0xb0];  // +0x50..0xff
    void* spExtraList_pPtr;  // +0x100
};

struct BSTSmallArrayHeapAllocatorCore {
    unsigned int uiAllocSize : 31;  // +0
    unsigned int uiUsingInternalBuffer : 1;  // +0, bit 31
    union {
        void* pExternal;  // +8
        unsigned char inlineBuffer[16];
    } Buffer;
};

struct BSTSmallArray {
    BSTSmallArrayHeapAllocatorCore ExtendedBuffer;  // +0
    BSTArrayBase base;  // +0x18
};

struct SubBehaviorReleaseFunctor {
    BSTSmallArray* savedArray;  // +0
    Actor* actor;               // +8
    unsigned char flag;         // +0x10
};

struct VisithkbGraphFunctor {
    SubBehaviorReleaseFunctor* rFunctor;  // +0
};

typedef bool (*GetGraphMgrImplFn)(AnimationGraphManagerHolder* self, BSAnimationGraphManager** out);
typedef void (*ManagerDtorFn)(BSAnimationGraphManager* self, int flags);

namespace BGSAnimationSystemUtils {

void ReleaseUnrecoverableSubgraphsForLoadedActor(Actor& arActor)  // src: PC_PDB_2019 0x140f915c0
{
    BSTSmallArray savedArray;
    BSTSmallArrayHeapAllocatorCore* core = &savedArray.ExtendedBuffer;
    core->uiAllocSize = 0;
    core->uiUsingInternalBuffer = 1;
    BSTArrayBase_ctor(&savedArray.base);
    if (ExtraDataList_GetSavedActiveButReleasedSubgraphHandles(arActor.spExtraList_pPtr, &savedArray))
    {
        BSAnimationGraphManager* graphManager = nullptr;
        BSAnimationGraphManager* v2 = graphManager;
        if (savedArray.base.size != 0)
        {
            bool gotManager = ((GetGraphMgrImplFn*)arActor.IAnimationGraphManagerHolder.vtable)[4](
                &arActor.IAnimationGraphManagerHolder, &graphManager);
            v2 = graphManager;
            if (gotManager)
            {
                SubBehaviorReleaseFunctor releaseFunctor;
                VisithkbGraphFunctor visitFunctor;
                releaseFunctor.actor = &arActor;
                releaseFunctor.savedArray = &savedArray;
                releaseFunctor.flag = 1;
                visitFunctor.rFunctor = &releaseFunctor;
                BSAnimationGraphManager_ForEachAnimationGraph_2(graphManager, &visitFunctor);
                v2 = graphManager;
            }
        }
        BSAnimationGraphManager* finalManager = graphManager;
        if (finalManager != nullptr && _InterlockedDecrement(&finalManager->refCount) == 0)
            ((ManagerDtorFn*)finalManager->vtable)[0](finalManager, 1);
        ExtraDataList_ClearUnrecoverableSubgraphs(arActor.spExtraList_pPtr);
    }
    if (savedArray.ExtendedBuffer.uiUsingInternalBuffer != 0 || savedArray.ExtendedBuffer.Buffer.pExternal != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&savedArray.ExtendedBuffer);
        savedArray.base.size = 0;
    }
    BSTArrayBase_dtor(&savedArray.base);
}

}  // namespace BGSAnimationSystemUtils
}   // namespace f4m_140f915c0

// @f4 0x140f916a0
// BGSAnimationSystemUtils::RequestAnimationSubGraph   bgsanimationsystemutils.cpp:540
namespace f4m_140f916b0 {
class Actor;                           // src: PDB 1.10.155
class IKeywordFormBase;                // src: PDB 1.10.155
class ScrapHeap;                       // src: PDB 1.10.155

struct SubgraphHandle {                // src: PDB 1.10.155
    char pad[16];
};

struct BSTSmallArray_SubgraphHandle_2; // src: PDB 1.10.155

enum class BGSAnimationSubGraphDataSingleton_Role : int8_t {};  // src: PDB 1.10.155
enum class IO_TASK_PRIORITY : int8_t {};                         // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // +0x00
    void* pBuffer;           // +0x08
    uint32_t uiAllocSize;    // +0x10
};

// BSScrapArray<IKeywordFormBase const*>  // src: PDB 1.10.155
struct BSScrapArray_IKeywordFormBase {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;
};

extern "C" const unsigned char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);                       // BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
extern "C" void BSTArrayBase_InitialReserve(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);  // BSTArrayBase::InitialReserve  // src: PDB 1.10.155
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);                       // BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);         // BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155

// BGSAnimationSystemUtils::RequestAnimationSubGraph (overload)  // src: PDB 1.10.155
extern "C" bool BGSAnimationSystemUtils_RequestAnimationSubGraph(
    const Actor* arActorC,
    const BGSAnimationSubGraphDataSingleton_Role* areRole,
    BSScrapArray_IKeywordFormBase* arTargetA,
    const IO_TASK_PRIORITY* arePriorityC,
    BSTSmallArray_SubgraphHandle_2* arSubGraphHandleA);

// BGSAnimationSystemUtils::RequestAnimationSubGraph  // src: PC_PDB_2019 0x140f916b0
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_2(
    const Actor* arActorC,
    const BGSAnimationSubGraphDataSingleton_Role* areRole,
    const IKeywordFormBase* arTarget,
    const IO_TASK_PRIORITY* arePriorityC,
    BSTSmallArray_SubgraphHandle_2* arSubGraphHandleA)
{
    BSScrapArray_IKeywordFormBase targetA;
    targetA.allocator.pScrapHeap = nullptr;
    targetA.allocator.pBuffer = nullptr;
    targetA.allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&targetA.base);

    ScrapAllocatorFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.pAllocator = &targetA.allocator;
    BSTArrayBase_InitialReserve(&targetA.base, &functor, 1u, 8u);

    functor.pAllocator = &targetA.allocator;
    functor.vftable = DAT_142c49db8;
    uint32_t index = BSTArrayBase_AddUninitialized(&targetA.base, &functor, targetA.allocator.uiAllocSize, 8u);

    IKeywordFormBase const** pSlot =
        reinterpret_cast<IKeywordFormBase const**>(targetA.allocator.pBuffer) + index;
    if (pSlot != nullptr) {
        *pSlot = arTarget;
    }

    bool result = BGSAnimationSystemUtils_RequestAnimationSubGraph(arActorC, areRole, &targetA, arePriorityC, arSubGraphHandleA);

    if (targetA.allocator.pBuffer != nullptr) {
        BSScrapArrayAllocator_Deallocate(&targetA.allocator);
        targetA.base.size = 0;
    }
    BSTArrayBase_dtor(&targetA.base);
    return result;
}
}   // namespace f4m_140f916b0

// @f4 0x140f91b70
// BGSAnimationSystemUtils::RequestAnimationSubGraph   bgsanimationsystemutils.cpp:585
namespace f4m_140f91b80 {
// src: reasoned 0x140f91b80
class TESRace;
class IKeywordFormBase;
class BSFixedString;
struct SubgraphHandle;
struct SubgraphIdentifier;
enum IO_TASK_PRIORITY { IO_DUMMY };
class BSAnimationGraphManager;
template <class T> class BSScrapArray;
template <int N, class T> class BSTSmallArrayX;
template <class T, int N> class BSTSmallArray;
template <class A, class B> struct BSTTuple;
struct BSTObjectArenaHeapAlloc;
template <class T, class A, int N> class BSTObjectArena;
struct BGSAnimationSubGraphDataSingleton { enum Role { R_DUMMY }; };
class Actor {
public:
    TESRace* GetRace() const { return ((TESRace*(*)(const Actor*))(*(void***)this)[0x488 / 8])(this); }
};
typedef BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> Arena;
namespace BGSAnimationSystemUtils {
    bool RequestAnimationSubGraph(const Actor&, const TESRace&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&, const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&, Arena*);
    bool RequestAnimationSubGraph(const Actor&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&, const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&);
}
bool BGSAnimationSystemUtils::RequestAnimationSubGraph(const Actor& a, const BSAnimationGraphManager& m, const BGSAnimationSubGraphDataSingleton::Role& r, const BSScrapArray<const IKeywordFormBase*>& t, const IO_TASK_PRIORITY& p, BSTSmallArray<SubgraphHandle, 2>& h, BSTSmallArray<SubgraphIdentifier, 2>& i) {
    TESRace* race = a.GetRace();
    if (!race) return false;
    return RequestAnimationSubGraph(a, *race, m, r, t, p, h, i, 0);
}
}   // namespace f4m_140f91b80

// @f4 0x140f91c00
// BGSAnimationSystemUtils::RequestAnimationSubGraph   bgsanimationsystemutils.cpp:707
namespace f4m_140f91c10 {
struct ChunkQueue_140f96e60 {
    void* head;
    ~ChunkQueue_140f96e60() throw();
};

struct Owner_140f91c10 {
    char pad[0x300];
    void* fallback;
};

struct Pending_140f91c10 {
    void* a;
    void* self;
    void* c;
    void* d[2];
    void* e;
    unsigned int f;
    void init() { a = 0; self = &a; c = 0; d[0] = 0; d[1] = 0; e = 0; f = 0; }
};

struct Context_140f91c10 {
    ChunkQueue_140f96e60* queue;
    void* p1;
    unsigned int v1;
    Owner_140f91c10* owner;
    void* p2;
    unsigned int v2;
    void* p3;
    void* p4;
    bool flag;
    bool result;
};

struct Frame_140f91c10 {
    ChunkQueue_140f96e60 queue;
    Pending_140f91c10 pend;
    Context_140f91c10 ctx;
};

void BSTObjectArenaScrapAllocBase_ctor(ChunkQueue_140f96e60* q) throw();
void BSAnimationGraphManager_ForEachAnimationGraph_3(void* a, Context_140f91c10** f) throw();
void BSTObjectArena_CopyTo(ChunkQueue_140f96e60* q, void* p) throw();
void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess(ChunkQueue_140f96e60* q, void* p) throw();

bool BGSAnimationSystemUtils_RequestAnimationSubGraph_3(Owner_140f91c10* self, void* p1, void* target, unsigned int* v1,
                   Context_140f91c10* p2, unsigned int* v2, void* p3, void* p4, void* extra)
{
    Frame_140f91c10 fr;
    ChunkQueue_140f96e60& queue = fr.queue;
    Context_140f91c10& ctx = fr.ctx;
    BSTObjectArenaScrapAllocBase_ctor(&queue);
    fr.pend.d[0] = 0;
    fr.pend.d[1] = 0;
    fr.pend.self = &fr.pend.a;
    fr.pend.a = 0;
    ctx.queue = &queue;
    ctx.p1 = p1;
    fr.pend.c = 0;
    ctx.v1 = *v1;
    fr.pend.e = 0;
    ctx.p2 = p2;
    fr.pend.f = 0;
    ctx.v2 = *v2;
    ctx.p3 = p3;
    ctx.p4 = p4;
    ctx.owner = self;
    ctx.flag = true;
    ctx.result = false;
    p2 = &ctx;
    BSAnimationGraphManager_ForEachAnimationGraph_3(target, &p2);
    bool ok = ctx.result;
    if (ok) {
        if (extra)
            BSTObjectArena_CopyTo(&queue, extra);
        else if (self->fallback)
            BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess(&queue, self->fallback);
    }
    return ok;
}
}   // namespace f4m_140f91c10

// @f4 0x140f92180
// BGSAnimationSystemUtils::RunActionOnActor   bgsanimationsystemutils.cpp:1053
namespace f4m_140f92190 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void BSFixedString_ctor_2(FixedString* string, const char* text) throw();
void BSFixedString_dtor(FixedString* string) throw();

// Owns an interned string for the lifetime of a scope.
struct ScopedFixedString : FixedString
{
    explicit ScopedFixedString(const char* text) { BSFixedString_ctor_2(this, text); }
    ~ScopedFixedString() { BSFixedString_dtor(this); }
};

struct NamedLookup
{
    bool BGSAnimationSystemUtils_RunActionOnActor(const char* name, bool flag);
};

bool BGSAnimationSystemUtils_RunActionOnActorGetFile(NamedLookup* lookup, const char* name, const FixedString& internedName, bool flag) throw();

// Interns the name, then looks it up with both forms.
bool NamedLookup::BGSAnimationSystemUtils_RunActionOnActor(const char* name, bool flag)
{
    ScopedFixedString internedName(name);
    return BGSAnimationSystemUtils_RunActionOnActorGetFile(this, name, internedName, flag);
}
}   // namespace f4m_140f92190

// @f4 0x140f92440
// BGSAnimationSystemUtils::RunActionOnActor   bgsanimationsystemutils.cpp:1095
namespace f4m_140f92450 {
extern "C" bool RunActionOnActorHelper_f(void* out, void* a, void* b);

struct Cls_140f92450 {
    uint8_t unk00[0x48];
    void* vtable;
};

struct RefCounted_140f92450 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool BGSAnimationSystemUtils_RunActionOnActor_2(Cls_140f92450* self, void* a, void* b)
{
    void* vtbl = self->vtable;
    void** slot = &self->vtable;
    void* result;
    bool ok = false;
    typedef bool (*Fn)(void*, void**);
    result = nullptr;
    if (reinterpret_cast<Fn>(reinterpret_cast<void**>(vtbl)[4])(slot, &result)) {
        ok = RunActionOnActorHelper_f(&result, a, b);
    }
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted_140f92450* rc = reinterpret_cast<RefCounted_140f92450*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    return ok;
}
}   // namespace f4m_140f92450

// @f4 0x140f924c0
// BGSAnimationSystemUtils::IsIdleLoading   bgsanimationsystemutils.cpp:1108
namespace f4m_140f924d0 {
extern "C" int BSFixedString_QLength(void* self);
extern "C" bool AnimationFileManagerSingleton_IsLoading(void* self, void* a, void* b);
extern "C" void* DAT_1459db6a8;

struct RefCounted_140f924d0 {
    void* vtable;
    volatile long refCount;
};

struct Obj_140f924d0 {
    uint64_t unk00[9];
    void* vtable48;
};

extern "C" bool BGSAnimationSystemUtils_IsIdleLoading(Obj_140f924d0* self, void* arg)
{
    bool result = false;
    void* local = nullptr;
    if (BSFixedString_QLength(arg)) {
        void* vtbl = self->vtable48;
        typedef bool (*Func)(void*, void**);
        if (reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x20))(reinterpret_cast<uint8_t*>(self) + 0x48, &local)) {
            result = AnimationFileManagerSingleton_IsLoading(DAT_1459db6a8, arg, &local);
        }
    }
    RefCounted_140f924d0* rc = static_cast<RefCounted_140f924d0*>(local);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            typedef void (*Dtor)(void*, int);
            reinterpret_cast<Dtor>(*reinterpret_cast<void**>(rc->vtable))(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_140f924d0

// @f4 0x140f92550
// BGSAnimationSystemUtils::CancelLoadingIdle   bgsanimationsystemutils.cpp:1124
namespace f4m_140f92560 {
extern "C" int BSFixedString_QLength(void* self);
extern "C" bool AnimationFileManagerSingleton_CancelIdle(void* self, void* a, void* b);
extern "C" void* DAT_1459db6a8;

struct RefCounted_140f924d0 {
    void* vtable;
    volatile long refCount;
};

struct Obj_140f924d0 {
    uint64_t unk00[9];
    void* vtable48;
};

extern "C" bool BGSAnimationSystemUtils_CancelLoadingIdle(Obj_140f924d0* self, void* arg)
{
    bool result = false;
    void* local = nullptr;
    if (BSFixedString_QLength(arg)) {
        void* vtbl = self->vtable48;
        typedef bool (*Func)(void*, void**);
        if (reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 0x20))(reinterpret_cast<uint8_t*>(self) + 0x48, &local)) {
            result = AnimationFileManagerSingleton_CancelIdle(DAT_1459db6a8, arg, &local);
        }
    }
    RefCounted_140f924d0* rc = static_cast<RefCounted_140f924d0*>(local);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            typedef void (*Dtor)(void*, int);
            reinterpret_cast<Dtor>(*reinterpret_cast<void**>(rc->vtable))(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_140f92560

// @f4 0x140f92980
// BGSAnimationSystemUtils::GetProjectForActor   bgsanimationsystemutils.cpp:1219
namespace f4m_140f92990 {
class Slot_140f92990
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* Apply();           // slot 7 (+0x38)
    char pad08[0x30 - 0x8];
};

struct Data_140f92990
{
    char pad00[0x2e8];
    Slot_140f92990 slots[1];        // 0x2e8
};

class Owner_140f92990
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
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual Data_140f92990* GetData();    // slot 145 (+0x488)

    void* BGSAnimationSystemUtils_GetProjectForActor();
};

int Actor_GetAnimationSex(Owner_140f92990* self);

void* Owner_140f92990::BGSAnimationSystemUtils_GetProjectForActor()
{
    Data_140f92990* data = GetData();
    if (data)
        return data->slots[Actor_GetAnimationSex(this)].Apply();
    return 0;
}
}   // namespace f4m_140f92990

// @f4 0x140f929e0
// BGSAnimationSystemUtils::UseSpeedContoursForMovementCalculations   bgsanimationsystemutils.cpp:1228
namespace f4m_140f929f0 {
extern uint8_t DAT_1437b0250;

uint8_t Actor_IsGraphSetGraphDriven();

bool BGSAnimationSystemUtils_UseSpeedContoursForMovementCalculations()
{
    if (DAT_1437b0250 != 0) {
        if (Actor_IsGraphSetGraphDriven() != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f929f0

// @f4 0x140f92b80
// BGSAnimationSystemUtils::TransformTargetLocationToCharacterWorldSpaceHelper   bgsanimationsystemutils.cpp:1290
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_140f92b90 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace DirectX {
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
} // namespace DirectX

class NiMatrix3 {
public:
  __m128 entry[3];
};

class NiQuaternion {
public:
  float w, x, y, z;
  void FromRotation(const NiMatrix3 &rot);
};

class NiTransform {
public:
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform() : scale(1.0f) {}
};

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
  };
  struct TrackMasterHeader {
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
  };
  struct Tracks {
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  hkQsTransformf &accessWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                               m_tracks->m_trackHeaders[0].m_dataOffset);
  }
};

class TESObjectREFR;
struct TESObjectREFRVtbl {
  void *pad[146];
  void (*GetTransform)(const TESObjectREFR *, NiTransform &);
};
class TESObjectREFR {
public:
  TESObjectREFRVtbl *vtbl;
  char pad08[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
public:
  void GetActorTransform(NiTransform &arOutTransform) const;
};

class BShkbAnimationGraph {
public:
  char pad000[0x380];
  TESObjectREFR *pRefr;
};

class hkbBehaviorGraph {
public:
  char pad000[0x30];
  BShkbAnimationGraph *m_userData;
};

class hkbCharacter {
public:
  char pad00[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad38[0x80 - 0x38];
  hkbBehaviorGraph *m_behaviorGraph;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbCharacter *getCharacter() const { return m_character; }
  hkbBehaviorGraph *getRootBehavior() const;
};
inline hkbBehaviorGraph *hkbContext::getRootBehavior() const {
  return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
}

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f92b90
void TransformTargetLocationToCharacterWorldSpaceHelper(const hkbContext &arContext, hkVector4f &arLocation) {
  hkbCharacter *pCharacter = arContext.getCharacter();
  if (!pCharacter)
    return;
  hkbBehaviorGraph *pBehavior = arContext.getRootBehavior();
  if (!pBehavior || !pBehavior->m_userData || !pBehavior->m_userData->pRefr)
    return;
  TESObjectREFR *pRefr = pBehavior->m_userData->pRefr;
  Actor *pActor = pRefr->formType == 0x41 ? static_cast<Actor *>(pRefr) : 0;
  NiTransform kTransform;
  if (pActor)
    pActor->GetActorTransform(kTransform);
  else
    pRefr->vtbl->GetTransform(pRefr, kTransform);
  NiQuaternion quat;
  quat.FromRotation(kTransform.rotate);
  hkQsTransformf characterhkTransform;
  characterhkTransform.m_rotation.m_vec(0) = quat.x;
  characterhkTransform.m_rotation.m_vec(1) = quat.y;
  characterhkTransform.m_rotation.m_vec(2) = quat.z;
  characterhkTransform.m_rotation.m_vec(3) = quat.w;
  characterhkTransform.m_rotation.normalize();
  __m128 translateAndScale = _mm_load_ps(&kTransform.translate.x);
  characterhkTransform.m_translation.m_quad = _mm_and_ps(DirectX::g_XMMask3, translateAndScale);
  characterhkTransform.m_scale.m_quad = _mm_shuffle_ps(translateAndScale, translateAndScale, 255);
  arLocation.setTransformedInversePos(characterhkTransform, arLocation);
  arLocation.setTransformedPos(arContext.getCharacter()->m_generatorOutput->accessWorldFromModel(), arLocation);
}
} // namespace BGSAnimationSystemUtils
}   // namespace f4m_140f92b90
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140f92d00
// BGSAnimationSystemUtils::TransformWorldSpacePoseToCharacterWorldSpace   bgsanimationsystemutils.cpp:1305
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140f92d10 {
// Bind the shared Havok inlines to this unit's constant tables.
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo
#undef g_vectorfConstants

extern const hkQuadFloat32 DirectX_g_XMMask3; // XYZ lane mask

class __declspec(align(16)) NiMatrix3
{
public:
    float rows[3][4];
};

class NiTransform
{
public:
    NiTransform() : scale(1.0f) {}

    NiMatrix3 rotate;
    float translate[3];
    float scale;
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float w;
    float x;
    float y;
    float z;
};

class TESObjectREFR
{
public:
    enum FormType
    {
        kActorCharacter = 0x41
    };

    struct VirtualFunctions
    {
        void* precedingSlots[0x490 / sizeof(void*)];
        void (*getPhysicsTransform)(const TESObjectREFR*, NiTransform&);
    };

    const VirtualFunctions* virtualFunctions;
    char precedingFormFields[0x12];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
public:
    void GetActorTransform(NiTransform& transform) const;
};

class BShkbAnimationGraph
{
public:
    char precedingGraphFields[0x380];
    const TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    char precedingNodeFields[0x30];
    const BShkbAnimationGraph* userData;
};

class hkbGeneratorOutput
{
public:
    const hkQsTransformf& getWorldFromModel() const
    {
        const char* data = reinterpret_cast<const char*>(tracks);
        return *reinterpret_cast<const hkQsTransformf*>(data + tracks->worldFromModelOffset);
    }

    struct TrackData
    {
        char precedingHeaderFields[0x14];
        short worldFromModelOffset;
    };

    const TrackData* tracks;
};

class hkbCharacter
{
public:
    char precedingCharacterFields[0x30];
    const hkbGeneratorOutput* generatorOutput;
    char interveningCharacterFields[0x48];
    const hkbBehaviorGraph* behaviorGraph;
};

class hkbContext
{
public:
    const hkbCharacter* character;
    const hkbBehaviorGraph* behavior;
};

namespace BGSAnimationSystemUtils
{
// src: PC_PDB_2019 0x140f92d10
void TransformWorldSpacePoseToCharacterWorldSpace(const hkbContext& context, hkQsTransformf* pose,
                                                 unsigned int numTransforms)
{
    if (!context.character) {
        return;
    }

    const hkbBehaviorGraph* behavior = context.behavior;
    if (!behavior) {
        behavior = context.character->behaviorGraph;
        if (!behavior) {
            return;
        }
    }

    const BShkbAnimationGraph* graph = behavior->userData;
    if (!graph) {
        return;
    }

    const TESObjectREFR* holder = graph->holder;
    if (!holder) {
        return;
    }

    const Actor* actor = holder->formType == TESObjectREFR::kActorCharacter ? static_cast<const Actor*>(holder) : nullptr;
    hkQsTransformf referenceWorldFromModel;
    {
        NiTransform referenceTransform;
        if (actor) {
            actor->GetActorTransform(referenceTransform);
        } else {
            holder->virtualFunctions->getPhysicsTransform(holder, referenceTransform);
        }

        NiQuaternion rotation;
        rotation.FromRotation(referenceTransform.rotate);
        hkVector4f& components = referenceWorldFromModel.m_rotation.m_vec;
        components(0) = rotation.x;
        components(1) = rotation.y;
        components(2) = rotation.z;
        components(3) = rotation.w;
        referenceWorldFromModel.m_rotation.normalize();

        const hkQuadFloat32 translationAndScale = _mm_load_ps(referenceTransform.translate);
        referenceWorldFromModel.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translationAndScale);
        referenceWorldFromModel.m_scale.m_quad =
            _mm_shuffle_ps(translationAndScale, translationAndScale, _MM_SHUFFLE(3, 3, 3, 3));
    }

    const hkQsTransformf& characterWorldFromModel = context.character->generatorOutput->getWorldFromModel();
    for (unsigned int bone = 0; bone < numTransforms; ++bone) {
        hkQsTransformf inverseReferenceWorldFromModel;
        inverseReferenceWorldFromModel.m_translation.setRotatedInverseDir(referenceWorldFromModel.m_rotation,
                                                                         referenceWorldFromModel.m_translation);
        inverseReferenceWorldFromModel.m_translation.setNeg<4>(inverseReferenceWorldFromModel.m_translation);
        inverseReferenceWorldFromModel.m_rotation.setInverse(referenceWorldFromModel.m_rotation);
        hkVector4f referenceScale;
        referenceScale.load4a(&referenceWorldFromModel.m_scale(0));
        inverseReferenceWorldFromModel.m_scale.setReciprocal(referenceScale);
        inverseReferenceWorldFromModel.m_scale.zeroComponent<3>();
        pose[bone].setMul(inverseReferenceWorldFromModel, pose[bone]);
        pose[bone].setMul(characterWorldFromModel, pose[bone]);
        pose[bone].fastRenormalize();
    }
}
}
}   // namespace f4m_140f92d10
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140f93160
// BGSAnimationSystemUtils::TransformCharacterWorldSpacePoseToWorldSpace   bgsanimationsystemutils.cpp:1328
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140f93170 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" const __m128 DirectX_g_XMMask3;  // Mask for the three translation components.

class NiMatrix3
{
public:
    float entry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 rotate;
    float translate[3];
    float scale;
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float w;
    float x;
    float y;
    float z;
};

class TESObjectREFR
{
public:
    enum FormType : unsigned char { kActor = 0x41 };

    struct VirtualFunctions
    {
        void (*precedingSlots[0x490 / sizeof(void*)])();
        void (*getPhysicsTransform)(const TESObjectREFR*, NiTransform&);
    };

    const VirtualFunctions* vtable;
    unsigned char precedingFormFields[0x12];
    FormType formType;
};

class Actor : public TESObjectREFR
{
public:
    void GetActorTransform(NiTransform& transform) const;
};

class BShkbAnimationGraph
{
public:
    unsigned char graphState[0x380];
    const TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    unsigned char generatorState[0x30];
    BShkbAnimationGraph* m_userData;
};

class hkbGeneratorOutput
{
public:
    struct Tracks
    {
        unsigned char header[0x14];
        short m_worldFromModelOffset;
    };

    const hkQsTransformf& getWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf*>(
            reinterpret_cast<const char*>(m_tracks) + m_tracks->m_worldFromModelOffset);
    }

    Tracks* m_tracks;
};

class hkbCharacter
{
public:
    unsigned char characterState[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    unsigned char animationState[0x48];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

namespace BGSAnimationSystemUtils
{
// src: PC_PDB_2019 0x140f93170
void TransformCharacterWorldSpacePoseToWorldSpace(const hkbContext& context, hkQsTransformf* pose, unsigned int boneCount)
{
    if (!context.m_character) {
        return;
    }
    const hkbBehaviorGraph* behavior = context.m_behavior ? context.m_behavior : context.m_character->m_behaviorGraph;
    if (!behavior) {
        return;
    }
    const BShkbAnimationGraph* graph = behavior->m_userData;
    if (!graph) {
        return;
    }
    const TESObjectREFR* holder = graph->holder;
    if (!holder) {
        return;
    }

    hkQsTransformf worldFromReference;
    {
        __declspec(align(16)) NiTransform referenceTransform;
        referenceTransform.scale = 1.0f;
        const Actor* actor = holder->formType == TESObjectREFR::kActor ? static_cast<const Actor*>(holder) : nullptr;
        if (actor) {
            actor->GetActorTransform(referenceTransform);
        } else {
            holder->vtable->getPhysicsTransform(holder, referenceTransform);
        }

        NiQuaternion referenceRotation;
        referenceRotation.FromRotation(referenceTransform.rotate);
        worldFromReference.m_rotation.m_vec(0) = referenceRotation.x;
        worldFromReference.m_rotation.m_vec(1) = referenceRotation.y;
        worldFromReference.m_rotation.m_vec(2) = referenceRotation.z;
        worldFromReference.m_rotation.m_vec(3) = referenceRotation.w;
        worldFromReference.m_rotation.normalize();
        hkVector4f translationAndScale;
        translationAndScale.load<4>(referenceTransform.translate);
        worldFromReference.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translationAndScale.m_quad);
        worldFromReference.m_scale.setAll(translationAndScale.getComponent<3>());
    }

    const hkQsTransformf& characterWorldFromModel = context.m_character->m_generatorOutput->getWorldFromModel();
    for (unsigned int bone = 0; bone < boneCount; ++bone) {
        pose[bone].setMulInverseMul(characterWorldFromModel, pose[bone]);
        pose[bone].setMul(worldFromReference, pose[bone]);
    }
}
}
}   // namespace f4m_140f93170
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140f93600
// <lambda_27d4e7fb9be0718920ea53d511d4b782>::operator()   bgsanimationsystemutils.cpp:247
namespace f4m_140f93610 {
struct TaskContext;
struct TaskOwner;
struct TaskQueue;
struct TaskEntry;
struct TaskPayload;

TaskOwner* BShkbAnimationGraph_GetProjectNameImpl(TaskContext* context);
void BSFixedString_op_assign(TaskEntry* entry, TaskOwner* owner);
void BShkbUtils_GetActiveDynamicIdlesForCharacter(TaskQueue* queue, TaskPayload* payload);

struct TaskContext
{
    struct
    {
        void* owner;
        void* state;
    } taskSlots[28];
    void* queueOwner;
    TaskQueue* queueHead;
};

struct TaskCallback
{
    TaskEntry* entry;
    TaskPayload* payload;

    int lambda_27d4e7fb_op_call(TaskContext* context);
};

int TaskCallback::lambda_27d4e7fb_op_call(TaskContext* context)
{
    TaskOwner* owner = BShkbAnimationGraph_GetProjectNameImpl(context);
    BSFixedString_op_assign(entry, owner);
    BShkbUtils_GetActiveDynamicIdlesForCharacter(reinterpret_cast<TaskQueue*>(&context->queueHead), payload);
    return 0;
}
}   // namespace f4m_140f93610

// @f4 0x140f93670
// <lambda_c2acaa92c1a4ac83ec74d6d876828af1>::operator()   bgsanimationsystemutils.cpp:300
namespace f4m_140f93680 {
class ScrapHeap;
struct BSTObjectArenaScrapAlloc { ScrapHeap *pScrapHeap; };

template<class T, class Allocator, unsigned PageSize>
class BSTObjectArena : private Allocator {
    struct Page { T entries[PageSize]; Page *pNext; };
    Page *pHead, **ppNext, *pTail, *pFree;
    T *pEnd, *pBegin;
    unsigned uiSize;

public:
    struct const_iterator {
        const T *pPos;
        const Page *pPage;
        const_iterator(const T *pos, const Page *page) : pPos(pos), pPage(page) {}
        const_iterator(const const_iterator &other) : pPos(other.pPos), pPage(other.pPage) {}
        const T &operator*() const { return *pPos; }
        bool operator!=(const const_iterator &other) const { return pPos != other.pPos; }
        const_iterator &operator++() {
            ++pPos;
            if (pPos >= pPage->entries + PageSize) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->entries;
            }
            return *this;
        }
    };

    const_iterator end() const {
        const T *pos = pEnd;
        if (pTail && pos >= pTail->entries + PageSize && pTail->pNext)
            pos = pTail->pNext->entries;
        return const_iterator(pos, 0);
    }
    const_iterator begin() const {
        return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
    }
};

class BShkbAnimationGraph;
class AnimationFileManagerSingleton;
extern BSFixedString const &BShkbAnimationGraph_GetProjectNameImpl(BShkbAnimationGraph const *self);
extern bool AnimationFileManagerSingleton_LoadSavedIdle(AnimationFileManagerSingleton const *self, BSFixedString const &arAnimationFilename,
                   unsigned __int64 auiAnimationGraph);
extern AnimationFileManagerSingleton *DAT_1459db6a8;

struct LoadSavedIdleCaptures {
    const BSFixedString &arProjectNameC;
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arSavedIdleFilenameAC;
};

// The closure arrives as the first argument and the animation graph as the second.
// src: PC_PDB_2019 0x140f93680
int lambda_c2acaa92_op_call(const LoadSavedIdleCaptures *captures, const BShkbAnimationGraph &arhkbAnimationGraphC) {
    int result = 1;
    if (BShkbAnimationGraph_GetProjectNameImpl(&arhkbAnimationGraphC).pData == captures->arProjectNameC.pData) {
        for (const BSFixedString &filename : captures->arSavedIdleFilenameAC)
            AnimationFileManagerSingleton_LoadSavedIdle(DAT_1459db6a8, filename, reinterpret_cast<unsigned __int64>(&arhkbAnimationGraphC));
        result = 0;
    }
    return result;
}
}   // namespace f4m_140f93680

// @f4 0x140f93be0
// `anonymous namespace'::GetAnimationEventForAction   bgsanimationsystemutils.cpp:459
namespace f4m_140f93bf0 {
extern const void* const DAT_142c4a2a8[];
extern const void* const DAT_142c4a270[];

union DelayBits_140f93bf0 {
    float value;                     
    uint32_t bits;                   
};

struct ActionString_140f93bf0 {
    void* unk00;                     
};

struct ActionData_140f93bf0 {
    const void* vtable;              
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    ActionString_140f93bf0 unk28;    
    ActionString_140f93bf0 unk30;    
    uint32_t unk38;                  
    __m128i unk40;                   
    uint32_t unk50;                  
    uint32_t unk54;                  
    uint32_t unk58;                  
};

struct ActionTable_140f93bf0 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    void* firstItem;                 
};

ActionTable_140f93bf0* BSTSingletonImplicit_QInstance(void* context, int32_t* indexPtr, void* target);
void ActionInput_ctor(ActionData_140f93bf0* action, int32_t mode, void* context, void* element, uint64_t handle, uint32_t delayBits);
void BSFixedString_ctor_2(ActionString_140f93bf0* str);
bool ActionInterpreter_InterpretAction(ActionData_140f93bf0* action);
void BSFixedString_op_assign(void* target, ActionString_140f93bf0* str);
void BSFixedString_dtor(ActionString_140f93bf0* str);
void ActionInput_dtor(ActionData_140f93bf0* action);

bool GetAnimationEventForAction_f(void* context, int32_t* indexPtr, void* target)
{
    int32_t index = *indexPtr;
    ActionTable_140f93bf0* table = BSTSingletonImplicit_QInstance(context, indexPtr, target);
    void* element = (&table->firstItem)[index];

    DelayBits_140f93bf0 delay;
    delay.value = 0.0f;
    ActionData_140f93bf0 action;
    ActionInput_ctor(&action, 2, context, element, 0, delay.bits);
    BSFixedString_ctor_2(&action.unk28);
    BSFixedString_ctor_2(&action.unk30);

    action.unk40 = _mm_castps_si128(_mm_setzero_ps());
    action.vtable = DAT_142c4a2a8;
    action.unk38 = 0;
    action.unk50 = 0;
    action.unk58 = 0;

    bool result = ActionInterpreter_InterpretAction(&action);
    BSFixedString_op_assign(target, &action.unk28);

    action.vtable = DAT_142c4a270;
    BSFixedString_dtor(&action.unk30);
    BSFixedString_dtor(&action.unk28);
    ActionInput_dtor(&action);
    return result;
}
}   // namespace f4m_140f93bf0

// @f4 0x140f93d20
// <lambda_c2df96350d3e2e9b3882fa9528f1991e>::operator()   bgsanimationsystemutils.cpp:744
namespace f4m_140f93d30 {
// Array block with room for N bytes of items inside the object; bit 31 of the capacity word marks the local buffer.
// src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void* heapData;
        char localData[N];
    };  // 0x08

    uint32_t Capacity() const { return capacityAndFlags & 0x7fffffff; }
    void* Data() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

namespace BSContainer
{
    // Whether a container walk goes on.  src: RTTI
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

struct ObjectHandle
{
    void* value;
};

// BSTSmallArray<ObjectHandle, 16>.
struct HandleArray : BSTSmallArrayHeapAllocator<16>, BSTArrayBase
{
    // push_back: grows the array by one slot and stores the handle in it.
    void PushBack(const ObjectHandle& handle)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(this);
        uint32_t index = AddUninitialized(allocator, Capacity(), sizeof(ObjectHandle));
        if (index != (uint32_t)-1)
            new (&static_cast<ObjectHandle*>(Data())[index]) ObjectHandle(handle);
    }
};

struct TypeInfo
{
    uint8_t unk00[0x14];
    uint32_t typeID;  // 0x14
};

struct ResourceObject
{
    uint8_t unk000[0x3a0];
    void* resource;  // 0x3a0
};

struct ResourceOwner
{
    uint8_t unk00[0x50];
    uint8_t data[8];  // 0x50
};

struct ResourceManager;

extern ResourceManager* DAT_1458ced70;

void SubgraphIdentifier_ctor(ObjectHandle* handle, ResourceObject* object);
bool BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(ResourceManager* manager, uint32_t typeID, void* context, void* ownerData, void* arg4, bool flag,
                   ObjectHandle* handle, void* arg7, void* arg8);

// Visitor state: what each object is checked against and where matches are collected.
struct ResourceCollector
{
    TypeInfo** type;        // 0x00
    void* context;          // 0x08
    ResourceOwner* owner;   // 0x10
    void* arg18;            // 0x18
    bool* visited;          // 0x20
    void* arg28;            // 0x28
    void* arg30;            // 0x30
    HandleArray* matches;   // 0x38

    BSContainer::ForEachResult lambda_c2df9635_op_call(ResourceObject* object);
};

// Collects the object's handle when it has a resource the manager accepts; marks the visit and goes on.
BSContainer::ForEachResult ResourceCollector::lambda_c2df9635_op_call(ResourceObject* object)
{
    ObjectHandle handle;
    SubgraphIdentifier_ctor(&handle, object);
    if (object->resource) {
        void* ownerData = owner ? owner->data : 0;
        uint32_t typeID = (*type)->typeID;
        if (BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(DAT_1458ced70, typeID, context, ownerData, arg18, *visited, &handle, arg28, arg30))
            matches->PushBack(handle);
    }
    *visited = true;
    return BSContainer::kContinue;
}
}   // namespace f4m_140f93d30

// @f4 0x140f93e20
// `anonymous namespace'::StripPrefix   bgsanimationsystemutils.cpp:854
namespace f4m_140f93e30 {
// src: PC_PDB_2019 0x140f93e30

struct BSFixedString
{
    void* pData;

    uint32_t BSFixedString_QLength() const;
    const char* BSFixedString_QString() const;
};

const char* BSstristr(const char* string, const char* search);

extern const char DAT_142c4bb83[];

struct BSStaticString260
{
    char buffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStaticString260() : pString(0), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : DAT_142c4bb83; }
    uint32_t GetLength() const { return sLen == 0xffff ? static_cast<uint32_t>(strlen(pString)) : sLen; }

    bool BSStringT_Set(const char* string, size_t maxLength);
};

void StripPrefix_f(BSStaticString260& arFilePathString, const BSFixedString& arPrefixC)
{
    BSStaticString260 snewKeyword;
    const char* empty = DAT_142c4bb83;
    if ((arPrefixC.BSFixedString_QLength()) && (arFilePathString.GetLength() > arPrefixC.BSFixedString_QLength())) {
            const char* prefix = arPrefixC.BSFixedString_QString();
            const char* found = BSstristr(arFilePathString.c_str(), prefix);
            if (found)
            {
                const char* path = arFilePathString.c_str();
                snewKeyword.BSStringT_Set(
                    path + (found - arFilePathString.c_str()) + arPrefixC.BSFixedString_QLength(), 0);
            }
        }
    if (snewKeyword.GetLength())
        arFilePathString.BSStringT_Set(snewKeyword.c_str(), 0);
    (void)empty;
}
}   // namespace f4m_140f93e30

// @f4 0x140f94a70
// `anonymous namespace'::RunActionOnActorHelper   bgsanimationsystemutils.cpp:1033
namespace f4m_140f94a80 {
class BSAnimationGraphManager;
class NiRefObject;

class BSStringPoolEntry;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BGSActionData
{
public:
    uint8_t data[0x28];
    BSFixedString actionName;
};

class TESActionData : public BGSActionData
{
};

struct NiRefObject_1416a7500
{
    virtual void DeleteThis(int flags) = 0;
    long refCount;
};

struct Entry_1416a7500
{
    BSFixedString first;
    BSFixedString second;
    NiRefObject_1416a7500* object;
    bool found;
};

extern "C" uint32_t BSFixedString_QLength(const BSFixedString* str);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void RequestIdleFunctor_ctor(Entry_1416a7500* request, const BSFixedString* key, const BSFixedString* tag, BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>* manager);
extern "C" void BSAnimationGraphManager_VisitActiveGraph(BSAnimationGraphManager* manager, const Entry_1416a7500* request);

namespace
{
    // src: PC_PDB_2019 0x140f94a80
    bool RunActionOnActorHelper(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspManager, TESActionData& arActionData, BSFixedString const& arDynamicAnimationFilenameC)
    {
        bool result = false;
        if (aspManager.pPtr != 0)
        {
            if (BSFixedString_QLength(&arActionData.actionName) != 0)
            {
                if (BSFixedString_QLength(&arDynamicAnimationFilenameC) != 0)
                {
                    Entry_1416a7500 request;
                    RequestIdleFunctor_ctor(&request, &arActionData.actionName, &arDynamicAnimationFilenameC, &aspManager);
                    BSAnimationGraphManager_VisitActiveGraph(aspManager.pPtr, &request);

                    NiRefObject_1416a7500* object = request.object;
                    result = request.found;
                    if (object != 0)
                    {
                        if (_InterlockedDecrement(&object->refCount) == 0)
                            object->DeleteThis(1);
                    }
                    BSFixedString_dtor(&request.second);
                    BSFixedString_dtor(&request.first);
                }
                else if (BSFixedString_QLength(&arDynamicAnimationFilenameC) == 0)
                {
                    uintptr_t* vtable = *(uintptr_t**)&arActionData;
                    result = ((bool (__fastcall *)(TESActionData*))vtable[5])(&arActionData);
                }
            }
        }
        return result;
    }
}
}   // namespace f4m_140f94a80

// @f4 0x140f94b70
// <lambda_b74c0df3a8d335c8fce5a305515ea033>::operator()   bgsanimationsystemutils.cpp:1199
namespace f4m_140f94b80 {
struct Arg1;
struct Object;
struct Type2_0;

struct Member1c8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1c8];
	Member1c8_Arg1 k1c8;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned char u0;
};

unsigned char BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(void*);

unsigned int lambda_b74c0df3_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(&apArg1->k1c8);
	apThis->p0->u0 = (unsigned char)r0;
	return 1;
}
}   // namespace f4m_140f94b80

// @f4 0x140f94ba0
// `anonymous namespace'::GetReferenceTransformFromContext   bgsanimationsystemutils.cpp:1261
namespace f4m_140f94bb0 {
struct FUN_140f94bb0_Info {
    char unknown0[0x3c];
    float value;
};

class FUN_140f94bb0_Reference {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void Slot08B();
    virtual void Slot08C();
    virtual void Slot08D();
    virtual void Slot08E();
    virtual void Slot08F();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Describe(FUN_140f94bb0_Info* info);

    char unknown8[0x12];
    uint8_t formType;
};

struct FUN_140f94bb0_Node {
    char unknown0[0x380];
    FUN_140f94bb0_Reference* reference;
};

struct FUN_140f94bb0_Holder {
    char unknown0[0x30];
    FUN_140f94bb0_Node* node;
};

struct FUN_140f94bb0_Owner {
    char unknown0[0x80];
    FUN_140f94bb0_Holder* holder;
};

struct FUN_140f94bb0_Source {
    FUN_140f94bb0_Owner* owner;
    FUN_140f94bb0_Holder* holder;

    bool GetReferenceTransformFromContext_f(void* output);
};

void Actor_GetActorTransform(FUN_140f94bb0_Reference* reference, FUN_140f94bb0_Info* info);
void NI2HKNS(void* output, FUN_140f94bb0_Info* info);

extern float DAT_142c48d60;

// Builds the info for the source's reference and copies it to the output; false when no reference is available.
bool FUN_140f94bb0_Source::GetReferenceTransformFromContext_f(void* output)
{
    FUN_140f94bb0_Holder* current = holder;
    if (!current) {
        current = owner->holder;
    }
    if (current && current->node) {
        FUN_140f94bb0_Reference* reference = current->node->reference;
        if (reference) {
            FUN_140f94bb0_Info info;
            info.value = DAT_142c48d60;
            FUN_140f94bb0_Reference* typed = reference->formType == 0x41 ? reference : 0;
            if (typed) {
                Actor_GetActorTransform(typed, &info);
                NI2HKNS(output, &info);
                return true;
            }
            reference->Describe(&info);
            NI2HKNS(output, &info);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f94bb0

// @f4 0x140f94c60
// <lambda_1e8539caa8d98138373d027863a7eb53>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f94c70 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1e8539ca_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f94c70

// @f4 0x140f94ce0
// <lambda_6c67acd58c8b9949851286db0d80a19d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f94cf0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6c67acd5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f94cf0

// @f4 0x140f94d70
// <lambda_cbe5b9941b2372fb9e8707f54720d605>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f94d80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cbe5b994_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f94d80

// @f4 0x140f94dc0
// <lambda_cbe5b9941b2372fb9e8707f54720d605>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f94dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cbe5b994(ManagedObject* const& object)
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
}   // namespace f4m_140f94dd0

// @f4 0x140f94e40
// <lambda_8e3da3d680887944496b320a435335a7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f94e50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8e3da3d6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f94e50

// @f4 0x140f94e60
// <lambda_8e3da3d680887944496b320a435335a7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f94e70 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_8e3da3d6(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f94e70

// @f4 0x140f94ed0
// <lambda_d422b52ed021f5c872874269264782fa>::operator()   aiprocess.h:1441
namespace f4m_140f94ee0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_d422b52e_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f94ee0

// @f4 0x140f94f10
// <lambda_e679f39265bc7d99413a1dd9495cbd9c>::operator()   aiprocess.h:1453
namespace f4m_140f94f20 {
void BSTArray_Add_2(void* apArg1);

int lambda_e679f392_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f94f20

// @f4 0x140f94f40
// <lambda_cb91ed30469c96f3f33c725cad7b8b61>::operator()   bgsanimationsystemutils.cpp:603
namespace f4m_140f94f50 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Object
{
	unsigned __int64 u0;
};

void AIProcess_AddSubGraphIdleManagerRoot(unsigned __int64, Arg1*, unsigned int, void*);

unsigned int lambda_cb91ed30_op_call(Object* apThis, Arg1* apArg1)
{
	AIProcess_AddSubGraphIdleManagerRoot(apThis->u0, apArg1, apArg1->u8, &apArg1->k10);
	return 1;
}
}   // namespace f4m_140f94f50

// @f4 0x140f94f80
// <lambda_34fecfe62a277523a8d42a220041e5a4>::operator()   bgsanimationsystemutils.cpp:603
namespace f4m_140f94f90 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Object
{
	unsigned __int64 u0;
};

void AIProcess_AddSubGraphIdleManagerRoot(unsigned __int64, Arg1*, unsigned int, void*);

unsigned int lambda_34fecfe6_op_call(Object* apThis, Arg1* apArg1)
{
	AIProcess_AddSubGraphIdleManagerRoot(apThis->u0, apArg1, apArg1->u8, &apArg1->k10);
	return 1;
}
}   // namespace f4m_140f94f90

// @f4 0x140f94fd0
// <lambda_3d08b84067d29c3e05617ec1da1083a9>::operator()   aiprocess.h:1441
namespace f4m_140f94fe0 {
struct Form_140f94fe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f94fe0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f94fe0** form);

struct Functor_140f94fe0
{
    const uint8_t* formType;
    Collector_140f94fe0** collector;

    uint32_t operator()(Form_140f94fe0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_3d08b840_op_call(Functor_140f94fe0* self, Form_140f94fe0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f94fe0

// @f4 0x140f95000
// BGSAnimationSystemUtils::AddSubgraphIdleManagerRootsToProcess<BSTObjectArenaHeapAlloc>   bgsanimationsystemutils.cpp:601
namespace f4m_140f95010 {
extern void AIProcess_AddSubGraphIdleManagerRoot(uint64_t, uint64_t, uint64_t, uint64_t);

void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_2(uint64_t *argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t value2;
  int value3;
  uint64_t value4;

  value2 = *argument1;
  value3 = (int)argument1[6];
  value1 = value2 + 0x300;
  value4 = argument1[5];
  while (value3 != 0) {
    value3 = value3 + -1;
    AIProcess_AddSubGraphIdleManagerRoot((uint64_t)(argument2), (uint64_t)(value4), (uint64_t)(*(uint8_t *)(value4 + 8)), (uint64_t)(value4 + 0x10));
    value4 = value4 + 0x18;
    if ((value4 >= value1) && (value2 = *(uint64_t *)(value2 + 0x300), value2 != 0)) {
      value4 = value2;
      value1 = value2 + 0x300;
    }
  }
  return;
}
}   // namespace f4m_140f95010

// @f4 0x140f950a0
// BGSAnimationSystemUtils::AddSubgraphIdleManagerRootsToProcess<BSTObjectArenaScrapAlloc>   bgsanimationsystemutils.cpp:601
namespace f4m_140f950b0 {
struct Elem18 {
    uint64_t val00;
    uint8_t flag08;
    uint8_t unk09[7];
    uint64_t val10;
};

struct Chunk300 {
    Elem18 items[0x20];
    Chunk300* next300;
};

struct ChunkIter {
    uint8_t unk00[8];
    Chunk300* curChunk;
    uint8_t unk10[0x20];
    Elem18* cur;
    uint32_t rem;
};

extern "C" void AIProcess_AddSubGraphIdleManagerRoot(void* a, Elem18* e, uint8_t flag, uint64_t* pVal);

void target_140f950b0(ChunkIter* it, void* ctx) {
    Chunk300* chunk = it->curChunk;
    uint32_t rem = it->rem;
    Elem18* cur = it->cur;
    Elem18* end = (Elem18*)((char*)chunk + 0x300);
    while (rem) {
        --rem;
        AIProcess_AddSubGraphIdleManagerRoot(ctx, cur, cur->flag08, &cur->val10);
        ++cur;
        if (cur >= end) {
            chunk = chunk->next300;
            if (chunk) {
                cur = chunk->items;
                end = (Elem18*)((char*)chunk + 0x300);
            }
        }
    }
}
}   // namespace f4m_140f950b0

// @f4 0x140f95150
// BSCRC32::CRC<short>   bscrc32.h:107
namespace f4m_140f95160 {
// BSCRC32_CRC: combines this 16-bit id with a value into a 32-bit key.

struct CombinedKey
{
    unsigned int value;
};

void BSCRC32_GenerateCRC(CombinedKey* a_out, unsigned short a_id, unsigned int a_value);

struct ShortId
{
    unsigned int BSCRC32_CRC(unsigned int a_value) const;

    unsigned short id;
};

unsigned int ShortId::BSCRC32_CRC(unsigned int a_value) const
{
    CombinedKey key;
    BSCRC32_GenerateCRC(&key, id, a_value);
    return key.value;
}
}   // namespace f4m_140f95160

// @f4 0x140f95170
// BSCRC32::CRC<short>   bscrc32.h:79
namespace f4m_140f95180 {
// BSCRC32_CRC_2: hashes a 16-bit key with a given seed through the engine's hash of a 32-bit value. The key is a
// private stand-in in own words.

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

struct ShortKey
{
    uint32_t BSCRC32_CRC_2(uint32_t seed) const;

    uint16_t value;
};

uint32_t ShortKey::BSCRC32_CRC_2(uint32_t seed) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, value, seed);
    return hash;
}
}   // namespace f4m_140f95180

// @f4 0x140f95190
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTObjectArenaHeapAlloc,32>   bstobjectarena.h:299
namespace f4m_140f951a0 {
struct FixedString { const char *text; };
extern FixedString *BSFixedString_ctor_3(FixedString *, const FixedString &) throw();
extern void BSFixedString_dtor(FixedString *) throw();
struct Entry {
  FixedString name;
  unsigned char kind;
  void *payload;
  Entry(const Entry &other) {
    BSFixedString_ctor_3(&name, other.name);
    kind = other.kind;
    payload = other.payload;
  }
  ~Entry() { BSFixedString_dtor(&name); }
};

struct QueueBlock {
  Entry entries[32];
  QueueBlock *next;
};

struct QueueIterator {
  Entry *entry;
  QueueBlock *block;
  QueueIterator(Entry *p, QueueBlock *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->entries + 32) {
      block = block->next;
      if (block)
        entry = block->entries;
    }
  }
};

struct BlockQueue {
  QueueBlock *head, **tailLink, *tail, *freeBlocks;
  Entry *write, *read;
  unsigned count;

  void recycle() {
    QueueBlock *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = next->entries;
    }
    head->next = freeBlocks;
    QueueBlock *old = head;
    head = next;
    freeBlocks = old;
  }

  QueueIterator end() const {
    Entry *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return QueueIterator(limit, 0);
  }

  QueueIterator begin() const {
    return read == write ? end() : QueueIterator(head ? read : 0, head);
  }
};

extern QueueBlock *BSTObjectArenaHeapAlloc_Allocate(BlockQueue *, unsigned);

struct SourceQueue { void *allocator; BlockQueue entries; };

void BSTObjectArena_CopyTo(const SourceQueue &source, BlockQueue &destination) {
  while (destination.count) {
    destination.read->~Entry();
    if (++destination.read >= destination.head->entries + 32)
      destination.recycle();
    --destination.count;
  }
  while (destination.head)
    destination.recycle();
  destination.tailLink = &destination.head;
  destination.tail = 0;
  destination.write = 0;
  destination.read = 0;
  QueueIterator it = source.entries.begin();
  QueueIterator end = source.entries.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!destination.tail ||
        destination.write == destination.tail->entries + 32) {
      QueueBlock *block = destination.freeBlocks;
      if (block)
        destination.freeBlocks = block->next;
      else
        block = BSTObjectArenaHeapAlloc_Allocate(&destination, sizeof(QueueBlock));
      if (block) {
        block->next = 0;
        *destination.tailLink = block;
        destination.tailLink = &block->next;
      } else {
        block = 0;
      }
      destination.tail = block;
      destination.write = reinterpret_cast<Entry *>(block);
      if (!destination.read)
        destination.read = destination.write;
    }
    ++destination.count;
    new (destination.write++) Entry(*it.entry);
  }
}
}   // namespace f4m_140f951a0

// @f4 0x140f953d0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::CopyTo<BSFixedString,BSTObjectArenaScrapAlloc,32>   bstarray.inl:208
namespace f4m_140f953e0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;   // 00
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;   // 00
};

// src: PC_PDB_2019 (BSTObjectArena<T,Allocator,PAGE_SIZE>): a list of pages of PAGE_SIZE objects; emptied pages go
// to the pAvail list for reuse.
template <class T, class Allocator, unsigned int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[PAGE_SIZE];   // 000
        Page* pNext;          // PAGE_SIZE * sizeof(T)
    };

    void FreeHeadPage()
    {
        Page* pNextPage = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNextPage;
        }
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = pNextPage;
    }

    void PopFront()
    {
        ((T*)pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= (char*)(pHead->Items + PAGE_SIZE))
            FreeHeadPage();
        --Size;
    }

    __forceinline void Clear()
    {
        while (Size)
            PopFront();
        while (pHead)
            FreeHeadPage();
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    Page* pHead;            // 08
    Page** ppTail;          // 10
    Page* pCurr;            // 18
    Page* pAvail;           // 20
    char* pCurrAddPos;      // 28
    char* pCurrHeadPos;     // 30
    unsigned int Size;      // 38
};

// src: RTTI (class key)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity;   // 00
    void* pData;               // 08
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class ArenaAllocator, unsigned int PAGE_SIZE>
    bool CopyTo(BSTObjectArena<U, ArenaAllocator, PAGE_SIZE>& arDestObjectArena) const;

    template <class U, class ArenaAllocator, unsigned int PAGE_SIZE>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, PAGE_SIZE>& arDestObjectArena) const;
};

// src: PC_PDB_2019 0x140f953e0
// Empties the arena, then appends every element of the array to it.
template <class T, class Allocator>
template <class U, class ArenaAllocator, unsigned int PAGE_SIZE>
bool BSTArray<T, Allocator>::CopyTo(BSTObjectArena<U, ArenaAllocator, PAGE_SIZE>& arDestObjectArena) const
{
    arDestObjectArena.Clear();
    return AppendTo(arDestObjectArena);
}

template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDestObjectArena) const;
}   // namespace f4m_140f953e0

// @f4 0x140f954d0
// Find<BGSBehaviorRootData,<lambda_ed189eb0bf67dc2be3817feb61c756b4>,BSScrapArrayAllocator,bool>   bstarrayalg.h:197
namespace f4m_140f954e0 {
struct SearchEntry
{
    uint8_t unknown000[0x18];
    uint8_t key;
    uint8_t unknown019[0x7];
};

struct SearchObject
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int Find_f(SearchObject* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140f954e0

// @f4 0x140f95760
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_34fecfe62a277523a8d42a220041e5a4> >   bstobjectarena.h:401
namespace f4m_140f95770 {
extern void AIProcess_AddSubGraphIdleManagerRoot(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSTObjectArena_ForEach(int64_t argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint64_t value2;
  int value3;
  uint64_t value4;

  value2 = *(uint64_t *)(argument1 + 8);
  value3 = *(int *)(argument1 + 0x38);
  value4 = *(uint64_t *)(argument1 + 0x30);
  value1 = value2 + 0x300;
  while (value3 != 0) {
    value3 = value3 + -1;
    AIProcess_AddSubGraphIdleManagerRoot((uint64_t)(*argument2), (uint64_t)(value4), (uint64_t)(*(uint8_t *)(value4 + 8)), (uint64_t)(value4 + 0x10));
    value4 = value4 + 0x18;
    if ((value4 >= value1) && (value2 = *(uint64_t *)(value2 + 0x300), value2 != 0)) {
      value4 = value2;
      value1 = value2 + 0x300;
    }
  }
  return 1;
}
}   // namespace f4m_140f95770

// @f4 0x140f95800
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaHeapAlloc,32>::ForEach<<lambda_cb91ed30469c96f3f33c725cad7b8b61> >   bstobjectarena.h:401
namespace f4m_140f95810 {
struct Elem18 {
    uint64_t val00;
    uint8_t flag08;
    uint8_t unk09[7];
    uint64_t val10;
};

struct Chunk300 {
    Elem18 items[0x20];
    Chunk300* next300;
};

struct ChunkIter {
    Chunk300* curChunk;
    uint8_t unk08[0x20];
    Elem18* cur;
    uint32_t rem;
};

struct Ctx {
    void* ptr0;
};

extern "C" void AIProcess_AddSubGraphIdleManagerRoot(void* a, Elem18* e, uint8_t flag, uint64_t* pVal);

// src: PC_PDB_2019 0x140f95810
uint32_t target_140f95810(ChunkIter* it, Ctx* ctx) {
    Chunk300* chunk = it->curChunk;
    uint32_t rem = it->rem;
    Elem18* cur = it->cur;
    Elem18* end = (Elem18*)((char*)chunk + 0x300);
    while (rem) {
        --rem;
        AIProcess_AddSubGraphIdleManagerRoot(ctx->ptr0, cur, cur->flag08, &cur->val10);
        ++cur;
        if (cur >= end) {
            chunk = chunk->next300;
            if (chunk) {
                cur = chunk->items;
                end = (Elem18*)((char*)chunk + 0x300);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f95810

// @f4 0x140f95b20
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubgraphDataLoadingFunctor<BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32> >   bsanimationgraphmanager.h:170
namespace f4m_140f95b30 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubgraphDataLoadingFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140f95b30
{
    explicit ContextSave_FUN_140f95b30(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140f95b30
{
    explicit LockGuard_FUN_140f95b30(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140f95b30
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_4(Owner_FUN_140f95b30* owner, void** visitor)
{
    ContextSave_FUN_140f95b30 save(0x73);
    LockGuard_FUN_140f95b30 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubgraphDataLoadingFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140f95b30

// @f4 0x140f95c40
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubgraphDataLoadingFunctor<BSTSmallArray<SubgraphHandle,2> > > >   bsanimationgraphmanager.h:170
namespace f4m_140f95c50 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubgraphDataLoadingFunctor_op_call_2(void* visitor, void* element);

struct ContextSave_FUN_140f95c50
{
    explicit ContextSave_FUN_140f95c50(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140f95c50
{
    explicit LockGuard_FUN_140f95c50(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140f95c50
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_5(Owner_FUN_140f95c50* owner, void** visitor)
{
    ContextSave_FUN_140f95c50 save(0x73);
    LockGuard_FUN_140f95c50 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubgraphDataLoadingFunctor_op_call_2(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140f95c50

// @f4 0x140f95d60
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubBehaviorLoadingFunctor> >   bsanimationgraphmanager.h:170
namespace f4m_140f95d70 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorLoadingFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140f95d70
{
    explicit ContextSave_FUN_140f95d70(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140f95d70
{
    explicit LockGuard_FUN_140f95d70(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140f95d70
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_3(Owner_FUN_140f95d70* owner, void** visitor)
{
    ContextSave_FUN_140f95d70 save(0x73);
    LockGuard_FUN_140f95d70 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorLoadingFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140f95d70

// @f4 0x140f95e80
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubBehaviorReleaseFunctor> >   bsanimationgraphmanager.h:157
namespace f4m_140f95e90 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorReleaseFunctor_op_call(void* visitor, void* element);

struct ContextSave_FUN_140f95e90
{
    explicit ContextSave_FUN_140f95e90(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140f95e90
{
    explicit LockGuard_FUN_140f95e90(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140f95e90
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_2(Owner_FUN_140f95e90* owner, void** visitor)
{
    ContextSave_FUN_140f95e90 save(0x73);
    LockGuard_FUN_140f95e90 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorReleaseFunctor_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140f95e90

// @f4 0x140f95fa0
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<<lambda_c2acaa92c1a4ac83ec74d6d876828af1> > >   bsanimationgraphmanager.h:170
namespace f4m_140f95fb0 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int lambda_c2acaa92_op_call(void* visitor, void* element);

struct ContextSave_FUN_140f95fb0
{
    explicit ContextSave_FUN_140f95fb0(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140f95fb0
{
    explicit LockGuard_FUN_140f95fb0(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140f95fb0
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph(Owner_FUN_140f95fb0* owner, void** visitor)
{
    ContextSave_FUN_140f95fb0 save(0x73);
    LockGuard_FUN_140f95fb0 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = lambda_c2acaa92_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140f95fb0

// @f4 0x140f960c0
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<<lambda_c2df96350d3e2e9b3882fa9528f1991e> > >   bsanimationgraphmanager.h:157
namespace f4m_140f960d0 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int lambda_c2df9635_op_call(void* visitor, void* element);

struct ContextSave_FUN_140f960d0
{
    explicit ContextSave_FUN_140f960d0(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_140f960d0
{
    explicit LockGuard_FUN_140f960d0(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140f960d0
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_6(Owner_FUN_140f960d0* owner, void** visitor)
{
    ContextSave_FUN_140f960d0 save(0x73);
    LockGuard_FUN_140f960d0 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = lambda_c2df9635_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140f960d0

// @f4 0x140f96250
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultK   bstscattertable.h:962
namespace f4m_140f96260 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr_140f96260
{
    RefCountedObject* object;

    ~RefCountedPtr_140f96260()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr_140f96260 value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr_140f96260* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_140f96260

// @f4 0x140f96340
// BGSAnimationSystemUtils::RequestAnimationSubGraph<BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32> >   bgsanimationsystemutils.cpp:679
namespace f4m_140f96350 {
struct SubGraphData;
struct SubgraphHandle;
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned ChunkSize> class BSTObjectArena {
public:
    bool empty() const { return size == 0; }

private:
    char beforeSize[0x38];
    uint32_t size;
};

typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphDataArena;
typedef BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32> SubgraphHandleArena;

class AIProcess;
class TESRace;

class Actor {
public:
    TESRace* GetRace() const
    {
        return dispatch->getRace(this);
    }

    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    struct Dispatch {
        const void* precedingEntries[145];
        TESRace* (*getRace)(const Actor*);
    };

    const Dispatch* dispatch;
    char beforeCurrentProcess[0x300 - sizeof(const Dispatch*)];
    AIProcess* pCurrentProcess;
};

enum IO_TASK_PRIORITY;
class BSAnimationGraphManager;

namespace BGSAnimationSystemUtils {
    template <class Handles>
    bool RequestAnimationSubGraph(const Actor& actor, const BSAnimationGraphManager& manager,
        const SubgraphDataArena& subgraphs, const IO_TASK_PRIORITY& priority, Handles& handles);
}

struct SubgraphRequest {
    const SubgraphDataArena& subgraphs;
    AIProcess* process;
    SubgraphHandleArena& handles;
    IO_TASK_PRIORITY priority;
    bool visitedGraph;
    bool attachedSubgraph;
};

struct SubgraphGraphVisitor {
    SubgraphRequest& request;
};

extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_4(const BSAnimationGraphManager* manager, const SubgraphGraphVisitor& visitor);

// src: PC_PDB_2019 0x140f96350
template <>
bool BGSAnimationSystemUtils::RequestAnimationSubGraph<SubgraphHandleArena>(const Actor& actor,
    const BSAnimationGraphManager& manager, const SubgraphDataArena& subgraphs,
    const IO_TASK_PRIORITY& priority, SubgraphHandleArena& handles)
{
    if (!actor.GetRace() || subgraphs.empty())
        return false;

    SubgraphRequest request = { subgraphs, actor.GetCurrentProcess(), handles, priority, false, false };
    const SubgraphGraphVisitor visitor = { request };
    BSAnimationGraphManager_ForEachAnimationGraph_4(&manager, visitor);
    return request.attachedSubgraph;
}
}   // namespace f4m_140f96350

// @f4 0x140f963e0
// BGSAnimationSystemUtils::RequestAnimationSubGraph<BSTSmallArray<SubgraphHandle,2> >   bgsanimationsystemutils.cpp:679
namespace f4m_140f963f0 {
struct SearchList
{
	uint8_t  unk00[0x38];
	uint32_t count;  // 38
};

struct SearchContext
{
	SearchList* list;     // 00
	void*       owner;    // 08
	void*       extra;    // 10
	uint32_t    handle;   // 18
	bool        visited;  // 1C
	bool        found;    // 1D
};

struct SearchFunctor
{
	SearchContext* context;
};

void BSAnimationGraphManager_ForEachAnimationGraph_5(void* a_root, SearchFunctor& a_functor);

class SearchOwner
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void* Unk091();  // 488

	bool BGSAnimationSystemUtils_RequestAnimationSubGraph_4(void* a_root, SearchList* a_list, const uint32_t* a_handle, void* a_extra);

	uint8_t unk008[0x2F8];
	void*   unk300;  // 300
};

bool SearchOwner::BGSAnimationSystemUtils_RequestAnimationSubGraph_4(void* a_root, SearchList* a_list, const uint32_t* a_handle, void* a_extra)
{
	if (!Unk091() || !a_list->count)
		return false;
	SearchContext context = { a_list, unk300, a_extra, *a_handle, false, false };
	SearchFunctor functor = { &context };
	BSAnimationGraphManager_ForEachAnimationGraph_5(a_root, functor);
	return context.found;
}
}   // namespace f4m_140f963f0

// @f4 0x140f966c0
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc   bstobjectarena.h:145
namespace f4m_140f966d0 {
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
}   // namespace f4m_140f966d0

// @f4 0x140f96700
// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140f96710 {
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

void* BSTObjectArena_ctor_2(void* apArg1)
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
}   // namespace f4m_140f96710

// @f4 0x140f96740
// BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140f96750 {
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

void* BSTObjectArena_ctor_3(void* apArg1)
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
}   // namespace f4m_140f96750

// @f4 0x140f96a20
// BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>::BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>   bsttuple.h:35
namespace f4m_140f96a30 {
void BSFixedString_ctor_4(void* dest, const void* source); // copies a fixed string

// src: reasoned
struct Entry_140f96a30
{
    Entry_140f96a30(const Entry_140f96a30& other);

    uint8_t name[8]; // 0x00
    bool    flag;    // 0x08
    void*   data;    // 0x10
};

// Copy constructor.
Entry_140f96a30::Entry_140f96a30(const Entry_140f96a30& other)
{
    BSFixedString_ctor_4(name, other.name);
    flag = other.flag;
    data = other.data;
}
}   // namespace f4m_140f96a30

// @f4 0x140f96a60
// BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>::BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>   bsttuple.h:31
namespace f4m_140f96a70 {
extern "C" void BSFixedString_ctor_3(void* self, const void* other);

struct BSFixedString_140f96a70 {
    void* unk00;
    uint8_t unk08;
    uint64_t unk10;
};

extern "C" BSFixedString_140f96a70* BSTTuple_ctor(BSFixedString_140f96a70* self, const BSFixedString_140f96a70* other)
{
    BSFixedString_ctor_3(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_140f96a70

// @f4 0x140f96aa0
// BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>::BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>   bsttuple.h:30
namespace f4m_140f96ab0 {
struct Part_141b41d70
{
    void* a;
};

Part_141b41d70* BSFixedString_ctor_3(Part_141b41d70* self, const Part_141b41d70* src);

struct Entry_140f96ab0
{
    Part_141b41d70 name;    // 0x00
    uint8_t flag;           // 0x08
    uint64_t value;         // 0x10
};

Entry_140f96ab0* BSTTuple_ctor_2(Entry_140f96ab0* self, const Entry_140f96ab0* src, const uint64_t* value)
{
    BSFixedString_ctor_3(&self->name, &src->name);
    self->flag = src->flag;
    self->value = *value;
    return self;
}
}   // namespace f4m_140f96ab0

// @f4 0x140f96ae0
// BSTTuple<BSFixedString,bool>::BSTTuple<BSFixedString,bool>   bsttuple.h:35
namespace f4m_140f96af0 {
extern "C" {
    void BSFixedString_ctor_4(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

TargetObject* BSTTuple_ctor_3(TargetObject* self, SourceObject* src) {
    BSFixedString_ctor_4(self);
    uint8_t val = src->unk_field_8;
    self->unk_field_8 = val;
    return self;
}
}   // namespace f4m_140f96af0

// @f4 0x140f96b10
// BSTTuple<BSFixedString,bool>::BSTTuple<BSFixedString,bool>   bsttuple.h:31
namespace f4m_140f96b20 {
uint64_t BSFixedString_ctor_3();

uint64_t BSTTuple_ctor_4(uint64_t arg1, uint64_t arg2)
{
    BSFixedString_ctor_3();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return arg1;
}
}   // namespace f4m_140f96b20

// @f4 0x140f96b40
// BSTTuple<BSFixedString,bool>::BSTTuple<BSFixedString,bool>   bsttuple.h:30
namespace f4m_140f96b50 {
extern "C" {
    void BSFixedString_ctor_3(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTTuple_ctor_5(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    BSFixedString_ctor_3(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace f4m_140f96b50

// @f4 0x140f96c70
// BSAnimationGraphEvent::BSAnimationGraphEvent   bsanimationgraphevent.h:40
namespace f4m_140f96c80 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint64_t BSAnimationGraphEvent_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg4;
    BSFixedString_ctor_3((arg1 + 8), arg2);
    BSFixedString_ctor_3(arg1 + 0x10, arg3);
    return arg1;
}
}   // namespace f4m_140f96c80

// @f4 0x140f96cb0
// `anonymous namespace'::BSRagdollDriverInterface::BSRagdollDriverInterface   bgsanimationsystemutils.cpp:73
namespace f4m_140f96cc0 {
// The limb IK modifier utility's virtual table.
extern const void* const DAT_142d51528[];

struct UtilityBase
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct LimbIKUtility_140f96cc0
{
    UtilityBase base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern LimbIKUtility_140f96cc0* DAT_145ad6910;

void BSIRagdollDriverSingleton_ctor(UtilityBase* base);

LimbIKUtility_140f96cc0* BSRagdollDriverInterface_ctor(LimbIKUtility_140f96cc0* object)
{
    BSIRagdollDriverSingleton_ctor(&object->base);
    UtilityPart* part = &object->part;
    DAT_145ad6910 = part ? (LimbIKUtility_140f96cc0*)(part - 1) : 0;
    object->base.vtable = DAT_142d51528;
    return object;
}
}   // namespace f4m_140f96cc0

// @f4 0x140f96e50
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAllo   bstobjectarena.h:149
namespace f4m_140f96e60 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_140f96e60 { void* str; uint64_t pad08[2]; ~Item_140f96e60() { BSFixedString_dtor(this); } };
struct Page_140f96e60 { Item_140f96e60 items[32]; Page_140f96e60* next; };
struct ChunkQueue_140f96e60 {
    uint64_t unk00; Page_140f96e60* head; Page_140f96e60** tailNext; Page_140f96e60* tail;
    Page_140f96e60* freeList; Item_140f96e60* headPtr; Item_140f96e60* curItem; uint32_t count;
    void PopFrontPage(Page_140f96e60* cur, Page_140f96e60* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue_140f96e60();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140f96e60::~ChunkQueue_140f96e60() {
    while (count != 0) { curItem->~Item_140f96e60(); Page_140f96e60* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_140f96e60* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140f96e60

// @f4 0x140f96f70
// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140f96f80 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr_140f96f80 { void* s; ~FixedStr_140f96f80() { BSFixedString_dtor(this); } };
struct Item_140f96f80 { FixedStr_140f96f80 a; FixedStr_140f96f80 b; uint64_t pad[2]; };
struct Page_140f96f80 { Item_140f96f80 items[32]; Page_140f96f80* next; };
struct ChunkQueue_140f96f80 {
    uint64_t unk00; Page_140f96f80* head; Page_140f96f80** tailNext; Page_140f96f80* tail;
    Page_140f96f80* freeList; Item_140f96f80* headPtr; Item_140f96f80* curItem; uint32_t count;
    void PopFrontPage(Page_140f96f80* cur, Page_140f96f80* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue_140f96f80();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_140f96f80::~ChunkQueue_140f96f80() {
    while (count != 0) { curItem->~Item_140f96f80(); Page_140f96f80* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_140f96f80* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140f96f80

// @f4 0x140f970a0
// BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140f970b0 {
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
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_2(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140f970b0

// @f4 0x140f971c0
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponses
namespace f4m_140f971d0 {
extern "C" void BSTScatterTableBase_KillTable(void* self, const void* param, uint8_t flag);
extern "C" void* DAT_142d51788;
extern "C" void* DAT_142d51778;
extern "C" void* BSTScatterTableKernel_NoOpFunctor;
extern "C" uint64_t DAT_145ac6b68;

extern "C" void BSTObjectDictionary_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_KillTable(p + 0x20, &BSTScatterTableKernel_NoOpFunctor, 1);
    *reinterpret_cast<void**>(p + 8) = &DAT_142d51788;
    *reinterpret_cast<void**>(p) = &DAT_142d51778;
    DAT_145ac6b68 = 0;
}
}   // namespace f4m_140f971d0

// @f4 0x140f97210
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>::~BSTObjectDictionary<BSTSmar
namespace f4m_140f97220 {
struct HandlerFunctor;
struct CreatorFactory;

struct HandlerEntryTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    void* allocator;
    void* entries;
};

struct HandlerRegistry
{
    const void* const* missPolicyVtable;
    const void* const* initializationPolicyVtable;
    CreatorFactory* factory;
    void* policyContext;
    HandlerEntryTable entries;
};

typedef void (*EntryCleanup)(const char* const& name, HandlerFunctor*& handler);

extern const void* const DAT_142d51738[];
extern const void* const DAT_142d51748[];
extern HandlerRegistry* DAT_145ad6210;

void BSTScatterTableKernel_NoOpFunctor_2(const char* const& name, HandlerFunctor*& handler);
void BSTScatterTableBase_KillTable_2(HandlerEntryTable* table, EntryCleanup cleanup, bool releaseStorage);

void BSTObjectDictionary_dtor_2(HandlerRegistry* registry)
{
    BSTScatterTableBase_KillTable_2(&registry->entries, BSTScatterTableKernel_NoOpFunctor_2, true);
    registry->initializationPolicyVtable = DAT_142d51748;
    registry->missPolicyVtable = DAT_142d51738;
    DAT_145ad6210 = 0;
}
}   // namespace f4m_140f97220

// @f4 0x140f97280
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatte   bstscattertable.h:73
namespace f4m_140f97290 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableEntry_dtor(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_140f97290

// @f4 0x140f974a0
// `anonymous namespace'::SubgraphDataLoadingFunctor<BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32> >::operator()   bgsanimationsystemutils.cpp:627
namespace f4m_140f974b0 {
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena() throw();

  void *BSTObjectArena_Reserve() throw();
  void push(const T &value) {
    void *slot = BSTObjectArena_Reserve();
    if (slot)
      new (slot) T(value);
  }
  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pPos) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
    FilenameArena;

struct SubgraphHandle {
  uint64_t ulHandle;
  SubgraphHandle() throw() { SubgraphHandle_ctor(); }
  void SubgraphHandle_ctor() throw();
};
struct SubgraphIdentifier {
  uint64_t ulIdentifier;
  SubgraphIdentifier() throw() { SubgraphIdentifier_ctor(); }
  void SubgraphIdentifier_ctor() throw();
};
class BGSKeyword;
template <class T>
struct SubGraphArray : BSTArray<T, BSTSmallArrayHeapAllocator<8>> {};
struct SubGraphData {
  SubgraphIdentifier Identifier;
  SubGraphArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SubGraphArray<BSFixedString> AnimationPathA;
  unsigned eRole;
  BSFixedString GraphName;
  unsigned uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};
typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>
    SubGraphArena;
class BShkbAnimationGraph {
public:
  char graphState[0x3a0];
  void *pSwapData;
};
class AIProcess {
public:
  bool AddSubGraphIdleManagerRoot(const BSFixedString &, bool,
                                  const SubgraphIdentifier &) throw();
};
enum IO_TASK_PRIORITY { priorityNormal };
class BSBehaviorGraphSwapSingleton {
public:
  bool InitializeSubGraph(BShkbAnimationGraph &, const BSFixedString &,
                          const FilenameArena &, const FilenameArena &,
                          const IO_TASK_PRIORITY &, SubgraphHandle &) throw();
};
extern BSBehaviorGraphSwapSingleton *DAT_145a58600;
namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle &,
                                   SubgraphIdentifier &) throw();
}
extern bool BSTArray_CopyTo(const SubGraphArray<BSFixedString> *,
                          FilenameArena &) throw();
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
template <class Arena> struct SubgraphDataLoadingFunctor {
  const SubGraphArena &subgraphs;
  AIProcess *process;
  Arena &handles;
  IO_TASK_PRIORITY priority;
  bool first, loaded;
  BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
};
// src: PC_PDB_2019 0x140f974b0
template <class Arena>
BSContainer::ForEachResult SubgraphDataLoadingFunctor<Arena>::operator()(
    BShkbAnimationGraph &arAnimGraph) {
  if (arAnimGraph.pSwapData) {
    for (const auto &graph : subgraphs) {
      SubgraphHandle subgraphHandle;
      FilenameArena unusedDynamicAnimationsToLoadA;
      if (graph.bFirst == first) {
        FilenameArena animationPathA;
        BSTArray_CopyTo(&graph.AnimationPathA, animationPathA);
        if (DAT_145a58600->InitializeSubGraph(
                arAnimGraph, graph.GraphName, animationPathA,
                unusedDynamicAnimationsToLoadA, priority, subgraphHandle)) {
          loaded = true;
          handles.push(subgraphHandle);
          if (process) {
            SubgraphIdentifier identifierForProcess;
            BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(
                subgraphHandle, identifierForProcess);
            process->AddSubGraphIdleManagerRoot(graph.GraphName, first,
                                                identifierForProcess);
          }
        }
      }
    }
  }
  first = true;
  return BSContainer::Continue;
}
template BSContainer::ForEachResult SubgraphDataLoadingFunctor<
    BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc,
                   32>>::operator()(BShkbAnimationGraph &);
} // namespace
}   // namespace f4m_140f974b0

// @f4 0x140f979a0
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubgraphDataLoadingFunctor<BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32> > >::operator()   animationsystemutils_visitor.h:38
namespace f4m_140f979b0 {
struct UnkTyped_140f979b0
{
    void* type;  // 00
};

struct UnkOwner_140f979b0
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140f979b0* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubgraphDataLoadingFunctor_op_call(void* handler, void* object, UnkTyped_140f979b0* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call(UnkOwner_140f979b0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f979b0* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubgraphDataLoadingFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f979b0

// @f4 0x140f97a00
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubgraphDataLoadingFunctor<BSTSmallArray<SubgraphHandle,2> > >::operator()   animationsystemutils_visitor.h:38
namespace f4m_140f97a10 {
struct UnkTyped_140f97a10
{
    void* type;  // 00
};

struct UnkOwner_140f97a10
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140f97a10* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubgraphDataLoadingFunctor_op_call_2(void* handler, void* object, UnkTyped_140f97a10* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_2(UnkOwner_140f97a10* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97a10* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubgraphDataLoadingFunctor_op_call_2(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97a10

// @f4 0x140f97a60
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubBehaviorLoadingFunctor>::operator()   animationsystemutils_visitor.h:38
namespace f4m_140f97a70 {
struct UnkTyped_140f97a70
{
    void* type;  // 00
};

struct UnkOwner_140f97a70
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140f97a70* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorLoadingFunctor_op_call(void* handler, void* object, UnkTyped_140f97a70* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_3(UnkOwner_140f97a70* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97a70* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorLoadingFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97a70

// @f4 0x140f97ac0
// AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::SubBehaviorReleaseFunctor>::operator()   animationsystemutils_visitor.h:28
namespace f4m_140f97ad0 {
struct UnkTyped_140f97ad0
{
    void* type;  // 00
};

struct UnkOwner_140f97ad0
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140f97ad0* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorReleaseFunctor_op_call(void* handler, void* object, UnkTyped_140f97ad0* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_4(UnkOwner_140f97ad0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97ad0* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorReleaseFunctor_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97ad0

// @f4 0x140f97b20
// AnimationSystemUtils::VisithkbGraphFunctor<<lambda_27d4e7fb9be0718920ea53d511d4b782> >::operator()   animationsystemutils_visitor.h:38
namespace f4m_140f97b30 {
struct ActionString_140f93bf0;
struct Graph_140f97b30 {
    char pad[0x1c8];
    char character[8];
};
struct GraphPtr_140f97b30 {
    Graph_140f97b30* pPtr;
};

extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(Graph_140f97b30*);
extern "C" ActionString_140f93bf0* BShkbAnimationGraph_GetProjectNameImpl(Graph_140f97b30*);
extern "C" bool BShkbUtils_GetActiveDynamicIdlesForCharacter(void*, void*);
extern "C" void BSFixedString_op_assign(void*, ActionString_140f93bf0*);
extern void* BShkbAnimationGraph_GraphTypeName;

struct Captures_140f97b30 {
    void* name;
    void* idles;
};

struct Functor_140f97b30 {
    Captures_140f97b30* pCaptures;
    int operator()(const GraphPtr_140f97b30& aspGraph) const;
};

// src: PC_PDB_2019 0x140f97b30
int Functor_140f97b30::operator()(const GraphPtr_140f97b30& aspGraph) const
{
    int result = 1;
    if (aspGraph.pPtr) {
        void* r8 = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph.pPtr);
        void* rax = BShkbAnimationGraph_GraphTypeName;
        if (*(void**)r8 == rax) {
            Graph_140f97b30* graph = aspGraph.pPtr;
            Captures_140f97b30* captures = pCaptures;
            BSFixedString_op_assign(captures->name, BShkbAnimationGraph_GetProjectNameImpl(graph));
            BShkbUtils_GetActiveDynamicIdlesForCharacter((char*)graph + 0x1c8, captures->idles);
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_140f97b30

// @f4 0x140f97ba0
// AnimationSystemUtils::VisithkbGraphFunctor<<lambda_b74c0df3a8d335c8fce5a305515ea033> >::operator()   animationsystemutils_visitor.h:38
namespace f4m_140f97bb0 {
extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(void* self);
extern "C" char BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(void* self);
extern "C" void* BShkbAnimationGraph_GraphTypeName;

extern "C" int AnimationSystemUtils_VisithkbGraphFunctor_op_call_5(void** self, void** arg)
{
    void* p = *arg;
    if (p != nullptr) {
        void* r = BShkbAnimationGraph_GetGraphTypeImpl(p);
        if (*reinterpret_cast<void**>(r) == BShkbAnimationGraph_GraphTypeName) {
            void* a = *arg;
            void* b = *self;
            char result = BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState(reinterpret_cast<uint8_t*>(a) + 0x1C8);
            *reinterpret_cast<char*>(*reinterpret_cast<void**>(b)) = result;
        }
    }
    return 1;
}
}   // namespace f4m_140f97bb0

// @f4 0x140f97bf0
// AnimationSystemUtils::VisithkbGraphFunctor<<lambda_c2acaa92c1a4ac83ec74d6d876828af1> >::operator()   animationsystemutils_visitor.h:38
namespace f4m_140f97c00 {
struct UnkTyped_140f97c00
{
    void* type;  // 00
};

struct UnkOwner_140f97c00
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140f97c00* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int lambda_c2acaa92_op_call(void* handler, void* object, UnkTyped_140f97c00* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_6(UnkOwner_140f97c00* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97c00* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = lambda_c2acaa92_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97c00

// @f4 0x140f97c50
// AnimationSystemUtils::VisithkbGraphFunctor<<lambda_c2df96350d3e2e9b3882fa9528f1991e> >::operator()   animationsystemutils_visitor.h:28
namespace f4m_140f97c60 {
struct UnkTyped_140f97c60
{
    void* type;  // 00
};

struct UnkOwner_140f97c60
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_140f97c60* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int lambda_c2df9635_op_call(void* handler, void* object, UnkTyped_140f97c60* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call_7(UnkOwner_140f97c60* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97c60* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = lambda_c2df9635_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97c60

// @f4 0x140f97fa0
// `anonymous namespace'::SubBehaviorReleaseFunctor::operator()   bgsanimationsystemutils.cpp:813
namespace f4m_140f97fb0 {
// `anonymous namespace'::SubBehaviorReleaseFunctor::operator() (src: PC_PDB_2019 0x140f97fb0), bound by address
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SubgraphIdentifier
{
    void SubgraphIdentifier_ctor(); // SubgraphIdentifier::SubgraphIdentifier
    unsigned __int64 uiIdentifier;
};
struct SubgraphHandle { unsigned __int64 uiHandle; };

class BShkbAnimationGraph;
class BSBehaviorGraphSwapSingleton
{
public:
    bool ReleaseSubGraph(BShkbAnimationGraph& arGraph, const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier, bool abFlag);
};
extern BSBehaviorGraphSwapSingleton* DAT_145a58600; // BSBehaviorGraphSwapSingleton::pinstance

class AIProcess
{
public:
    bool RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier& arIdentifier);
};
class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;   // +0x300
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union { void* pHeap; char cBuffer[N]; };
};

template <class T, class A> class HandleArray_140f97fb0 : public A, public BSTArrayBase
{
public:
    T* Data() { return (T*)A::GetData(); }
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiRest = size - auiIndex - auiCount;
        unsigned int uiMove = auiCount;
        if (uiRest < uiMove)
            uiMove = uiRest;
        unsigned int uiSrc = size - uiMove;
        MoveItems(A::GetData(), auiIndex, uiSrc, uiMove, sizeof(T));
        size -= auiCount;
    }
};

struct SubBehaviorReleaseFunctor_140f97fb0
{
    BSContainer::ForEachResult SubBehaviorReleaseFunctor_op_call(BShkbAnimationGraph& arAnimGraphC);
    HandleArray_140f97fb0<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >* pHandles;  // +0x00
    Actor* pActor;                                                                    // +0x08
    bool bFlag;                                                                       // +0x10
};

BSContainer::ForEachResult SubBehaviorReleaseFunctor_140f97fb0::SubBehaviorReleaseFunctor_op_call(BShkbAnimationGraph& arAnimGraphC)
{
    SubgraphIdentifier identifier;
    identifier.SubgraphIdentifier_ctor();
    unsigned int i = 0;
    while (i < pHandles->size && identifier.uiIdentifier == 0)
    {
        if (DAT_145a58600->ReleaseSubGraph(arAnimGraphC, pHandles->Data()[i], identifier, bFlag))
        {
            pHandles->RemoveFast(i, 1);
            if (pActor->pCurrentProcess)
                pActor->pCurrentProcess->RemoveSubGraphIdleManagerRoot(identifier);
        }
        else
            ++i;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f97fb0

// @f4 0x140f980c0
// BSStaticStringT<260>::operator+=   bsstring.h:980
namespace f4m_140f980d0 {
uint64_t BSStringT_op_add(uint64_t, uint64_t);

extern unsigned char DAT_142c4bb83[];

uint64_t BSStaticStringT_op_add(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x108);
    BSStringT_op_add(arg1, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
    return arg1;
}
}   // namespace f4m_140f980d0

// @f4 0x140f98110
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponses
namespace f4m_140f98120 {
extern "C" void BSTScatterTableBase_KillTable(void* self, void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* self, void* param);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d51788;
extern "C" void* DAT_142d51778;
extern "C" uint64_t DAT_145ac6b68;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t BSTScatterTableKernel_NoOpFunctor;

struct FUN_140f98120_Struct
{
    void* vtable0;
    void* vtable8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" FUN_140f98120_Struct* BSTObjectDictionary_scalar_deleting_destructor(FUN_140f98120_Struct* self, uint32_t flags)
{
    BSTScatterTableBase_KillTable(reinterpret_cast<uint8_t*>(self) + 0x20, &BSTScatterTableKernel_NoOpFunctor, 1);
    self->vtable8 = &DAT_142d51788;
    self->vtable0 = &DAT_142d51778;
    DAT_145ac6b68 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140f98120

// @f4 0x140f981a0
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>::`scalar deleting destructor'
namespace f4m_140f981b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d51738[];
extern unsigned char DAT_142d51748[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145ad6210;
void* BSTScatterTableBase_KillTable_2(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_2();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTObjectDictionary_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_KillTable_2(&apArg1->m20, BSTScatterTableKernel_NoOpFunctor_2, 1);
    apArg1->m8 = DAT_142d51748;
    apArg1->m0 = DAT_142d51738;
    DAT_145ad6210 = 0;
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
}   // namespace f4m_140f981b0

// @f4 0x140f98230
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar de
namespace f4m_140f98240 {
// A reference-counted object whose first vtable slot releases it.  src: reasoned name
struct IRefCounted {
    virtual void Release(int32_t mode) = 0;
    long refCount;      // 0x08
};

// The head of the owning object.  src: reasoned name
struct RefHolder {
    void* field00;         // 0x00
    IRefCounted* ref;      // 0x08
    void* field10;         // 0x10
};

extern "C" unsigned char DAT_1438cc980[];
extern int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* heapLock, int32_t* heapState);
extern "C" void MemoryManager_Deallocate(void* heapLock, void* block, int32_t mode);
extern "C" void BSFixedString_dtor(void* object);

// Scalar deleting destructor: drop the reference, destroy the base and free the
// object through the engine heap when the deleting flag is set.  src: reasoned name
RefHolder* RefHolder_dtor(RefHolder* holder, int32_t flags)
{
    holder->field10 = 0;
    IRefCounted* ref = holder->ref;
    if (ref != 0) {
        if (_InterlockedDecrement(&ref->refCount) == 0)
            ref->Release(1);
    }
    BSFixedString_dtor(holder);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, holder, 0);
    }
    return holder;
}
}   // namespace f4m_140f98240

// @f4 0x140f982b0
// HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString>::`scalar deleting destructor'
namespace f4m_140f982c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class HandlerCreationMissPolicy;

template <class T0, class T1> class IHandlerFunctor;

// src: RTTI (.?AV?$HandlerCreationMissPolicy@V?$BSTSmartPointer@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~HandlerCreationMissPolicy() {}
};

// src: RTTI (slot 0 of HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~HandlerCreationMissPolicy();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f982c0

// @f4 0x140f98300
// NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString>::`scalar deleting destructor'
namespace f4m_140f98310 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class IHandlerFunctor;

template <class T0, class T1> class NoInitializationPolicy;

// src: RTTI (.?AV?$NoInitializationPolicy@V?$BSTSmartPointer@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~NoInitializationPolicy() {}
};

// src: RTTI (slot 0 of NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->NoInitializationPolicy<BSTSmartPointer<IHandlerFunctor<Actor, BSFixedString>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~NoInitializationPolicy();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f98310

// @f4 0x140f98350
// PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString>::`scalar deleting destructo
namespace f4m_140f98360 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

class DoNothingUnhandledPolicy;

template <class T0, class T1, class T2, class T3> class BSResponse;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class PreloadResponsesInitializationPolicy;

// src: RTTI (.?AV?$PreloadResponsesInitializationPolicy@V?$BSTSmartPointer@V?$BSResponse@VBSFixedString@@VActor@@V1@VDoNothingUnhandledPolicy@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~PreloadResponsesInitializationPolicy() {}
};

// src: RTTI (slot 0 of PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~PreloadResponsesInitializationPolicy();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f98360

// @f4 0x140f983a0
// ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString>::`scalar deleting destructor'
namespace f4m_140f983b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

class BSFixedString;

struct BSTSmartPointerIntrusiveRefCount;

class DoNothingUnhandledPolicy;

template <class T0, class T1, class T2, class T3> class BSResponse;

template <class T0, class T1> class BSTSmartPointer;

template <class T0, class T1> class ResponseDefinitionMissPolicy;

// src: RTTI (.?AV?$ResponseDefinitionMissPolicy@V?$BSTSmartPointer@V?$BSResponse@VBSFixedString@@VActor@@V1@VDoNothingUnhandledPolicy@@@@UBSTSmartPointerIntrusiveRefCount@@@@VBSFixedString@@@@)
template <>
class ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString> {
public:
    virtual ~ResponseDefinitionMissPolicy() {}
};

// src: RTTI (slot 0 of ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>* object, unsigned int flags)
{
    object->ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>, BSTSmartPointerIntrusiveRefCount>, BSFixedString>::~ResponseDefinitionMissPolicy();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f983b0

// @f4 0x140f983f0
// AnimationGraph::`scalar deleting destructor'
namespace f4m_140f98400 {
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void AnimationGraph_dtor(void* object);
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
// src: reasoned name; destructor clears a singleton and optionally frees its allocation.
void* DeleteSingletonOwner(void* object, unsigned int flags)
{
    AnimationGraph_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140f98400

// @f4 0x140f98450
// `anonymous namespace'::BSRagdollDriverInterface::`scalar deleting destructor'
namespace f4m_140f98460 {
struct MemoryManager;

struct RagdollDriver
{
    const void* vtable;
};

extern const void* DAT_142d51528[];
extern RagdollDriver* DAT_145ad6910;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSIRagdollDriverSingleton_dtor(RagdollDriver* driver);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

RagdollDriver* BSRagdollDriverInterface_scalar_deleting_destructor(RagdollDriver* driver, uint32_t deleteFlags)
{
    driver->vtable = DAT_142d51528;
    DAT_145ad6910 = 0;
    BSIRagdollDriverSingleton_dtor(driver);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, driver, false);
    }
    return driver;
}
}   // namespace f4m_140f98460

// @f4 0x140f984c0
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaHeapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140f984d0 {
extern "C" void* BSTObjectArena_Reserve_2(void* self);
extern "C" void BSFixedString_ctor_3(void* dst, void* src);

struct Cls_140f984d0 {
    uint8_t unk00[0x30];
    uint32_t count;
};

struct Node_140f984d0 {
    uint8_t unk00[8];
    uint8_t flag08;
    uint8_t unk09[7];
    void* ptr10;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_140f984d0* self, Node_140f984d0* src)
{
    Node_140f984d0* node = static_cast<Node_140f984d0*>(BSTObjectArena_Reserve_2(self));
    if (node != nullptr) {
        BSFixedString_ctor_3(node, src);
        node->flag08 = src->flag08;
        node->ptr10 = src->ptr10;
    }
    return self->count - 1;
}
}   // namespace f4m_140f984d0

// @f4 0x140f98520
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_140f98530 {
uint64_t BSTObjectArena_Reserve_3();
uint64_t BSFixedString_ctor_4(uint64_t, uint64_t);

uint32_t BSTObjectArena_Add_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_3();
    if (!(callResult1 == 0)) {
        BSFixedString_ctor_4(callResult1, arg2);
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value7 - 1);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value2 - 1);
}
}   // namespace f4m_140f98530

// @f4 0x140f98580
// BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140f98590 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_3(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140f98590

// @f4 0x140f985b0
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140f985c0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_140f985c0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140f985c0

// @f4 0x140f98620
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140f98630 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr_140f98630 { void* s; ~FixedStr_140f98630() { BSFixedString_dtor(this); } };
struct Item_140f98630 { FixedStr_140f98630 str; uint8_t pad[16]; };
struct Page_140f98630 { Item_140f98630 items[32]; Page_140f98630* next; };
struct ChunkQueue_140f98630 {
    uint64_t unk00; Page_140f98630* head; Page_140f98630** tailNext; Page_140f98630* tail;
    Page_140f98630* freeList; Item_140f98630* headPtr; Item_140f98630* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_140f98630* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue_140f98630::Clear(bool freePages) {
    while (count != 0) { curItem->~Item_140f98630(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_140f98630* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_140f98630

// @f4 0x140f98770
// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140f98780 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr_140f98780 { void* s; ~FixedStr_140f98780() { BSFixedString_dtor(this); } };
struct Item_140f98780 { FixedStr_140f98780 a; FixedStr_140f98780 b; uint8_t pad[16]; };
struct Page_140f98780 { Item_140f98780 items[32]; Page_140f98780* next; };
struct ChunkQueue_140f98780 {
    uint64_t unk00; Page_140f98780* head; Page_140f98780** tailNext; Page_140f98780* tail;
    Page_140f98780* freeList; Item_140f98780* headPtr; Item_140f98780* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_140f98780* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue_140f98780::Clear(bool freePages) {
    while (count != 0) { curItem->~Item_140f98780(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_140f98780* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_140f98780

// @f4 0x140f988d0
// BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140f988e0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140f988e0

// @f4 0x140f98a20
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140f98a30 {
struct BumpPool {
    uint64_t field_0x0;
    uint8_t* blockStart;
    uint64_t field_0x10;
    uint64_t field_0x18;
    uint64_t field_0x20;
    uint64_t field_0x28;
    uint8_t* cursor;
    int32_t nesting;
};

void BSFixedString_dtor(uint8_t* cursor);
void BSTObjectArena_RemoveHeadPage(BumpPool* object, bool flag);

void BSTObjectArena_ClearFront(BumpPool* object, bool flag)
{
    BSFixedString_dtor(object->cursor);
    object->cursor += 0x18;
    if (object->cursor >= object->blockStart + 0x300) {
        BSTObjectArena_RemoveHeadPage(object, flag);
    }
    --object->nesting;
}
}   // namespace f4m_140f98a30

// @f4 0x140f98a70
// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140f98a80 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_2(void* self, uint8_t flag);

struct FUN_140f98a80_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_2(FUN_140f98a80_Struct* self, uint8_t flag)
{
    uint64_t* entry = reinterpret_cast<uint64_t*>(self->unk30);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(entry) + 8);
    BSFixedString_dtor(entry);
    self->unk30 += 0x20;
    if (self->unk30 >= self->unk08 + 0x400) {
        BSTObjectArena_RemoveHeadPage_2(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_140f98a80

// @f4 0x140f98ad0
// BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140f98ae0 {
// BSTObjectArena_ClearFront_3: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_3(bool releaseBlock);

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

void SlotPool::BSTObjectArena_ClearFront_3(bool releaseBlock)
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
}   // namespace f4m_140f98ae0

// @f4 0x140f98b60
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140f98b70 {
void BSFixedString_ctor_2(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructDefaultItems(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_2(current);
        ++current;
    }
}
}   // namespace f4m_140f98b70

// @f4 0x140f98cb0
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BSRagdollDriverInterface>::Create   bstsingleton.h:217
namespace f4m_140f98cc0 {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* DAT_142d51528;
extern "C" void* DAT_145ad6990;
extern "C" void* DAT_145ad6910;

extern "C" void* BSTSingletonSDMOpStaticBuffer_Create()
{
    void* obj = &DAT_145ad6990;
    BSIRagdollDriverSingleton_ctor(obj);
    DAT_145ad6910 = obj;
    DAT_145ad6990 = &DAT_142d51528;
    return obj;
}
}   // namespace f4m_140f98cc0

// @f4 0x140f98d70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaul   bstscattertable.h:211
namespace f4m_140f98d80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_140f98d80

// @f4 0x140f98e50
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTa   bstscattertable.h:1133
namespace f4m_140f98e60 {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace f4m_140f98e60

// @f4 0x140f98ee0
// `anonymous namespace'::BSRagdollDriverInterface::GetRagdollBoneIndexImpl   bgsanimationsystemutils.cpp:111
namespace f4m_140f98ef0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, static_cast<unsigned short>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140cfdbd0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject {
public:
    BSTHashMap<short, short, BSTDefaultScatterTable> RagdollSkeletonRemapper;
};

extern const hkClass hkbnpRagdollSkeletonRemapDataClass_sInstance;

class hknpRagdollData : public hkReferencedObject {
public:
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
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> unk60;
};

class hkbRagdollInterface;

class hkbnpRagdollInterface {
public:
    hknpRagdollData* getRagdollData() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

namespace BSRagdollUtils {
hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apInterface);
}

class hkbCharacter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hkbRagdollInterface* m_ragdollInterface;
};

class hkbContext {
public:
    hkbCharacter* m_character;
};

namespace {
class BSRagdollDriverInterface {
public:
    virtual short GetRagdollBoneIndexImpl(const hkbContext& arContext, short aBehaviorRagdollBoneIdx);
};
}

// src: PC_PDB_2019 0x140f98ef0
short BSRagdollDriverInterface::GetRagdollBoneIndexImpl(const hkbContext& arContext, short aBehaviorRagdollBoneIdx)
{
    short iindex = aBehaviorRagdollBoneIdx;
    hkbRagdollInterface* pinterface = arContext.m_character->m_ragdollInterface;
    hkbnpRagdollInterface* pragdoll = BSRagdollUtils::GetNPRagdollInterface(pinterface);
    if (pragdoll && pragdoll->unk18) {
        hkbnpRagdollSkeletonRemapData* premap = 0;
        const hkArray<hkReferencedObject*, hkContainerHeapAllocator>& objects = pragdoll->getRagdollData()->unk60;
        for (int i = 0; i < objects.getSize() && !premap; ++i) {
            hkReferencedObject* pobject = objects[i];
            if (pobject && pobject->getClassType() == &hkbnpRagdollSkeletonRemapDataClass_sInstance)
                premap = static_cast<hkbnpRagdollSkeletonRemapData*>(objects[i]);
        }
        if (premap)
            premap->RagdollSkeletonRemapper.GetAt(aBehaviorRagdollBoneIdx, iindex);
    }
    return iindex;
}
}   // namespace f4m_140f98ef0

// @f4 0x140f99000
// BSTScatterTableDefaultHashPolicy<short>::Hash   bstscattertable.h:1634
namespace f4m_140f99010 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value1), 0);
    const uint32_t value3 = outputValue1;
    return value3;
}
}   // namespace f4m_140f99010

// @f4 0x140f99050
// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,   bstsingleton.h:184
namespace f4m_140f99060 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac6b68;
extern SingletonSource DAT_145ad69f0;
Singleton* BSTObjectDictionary_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145ac6b68)
        DAT_145ac6b68 = BSTObjectDictionary_ctor(&DAT_145ad69f0);
}
}   // namespace f4m_140f99060

// @f4 0x140f99090
// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f990a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459db6a8;
extern SingletonSource DAT_145ad6920;
Singleton* AnimationFileManagerSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_2()
{
    if (!DAT_1459db6a8)
        DAT_1459db6a8 = AnimationFileManagerSingleton_ctor(&DAT_145ad6920);
}
}   // namespace f4m_140f990a0

// @f4 0x140f990c0
// BSTSingletonSDM<AnimationGraph,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f990d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac72f8;
extern SingletonSource DAT_145ad6930;
Singleton* AnimationGraph_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_3()
{
    if (!DAT_145ac72f8)
        DAT_145ac72f8 = AnimationGraph_ctor(&DAT_145ad6930);
}
}   // namespace f4m_140f990d0

// @f4 0x140f990f0
// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f99100 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59060;
extern SingletonSource DAT_145ad6950;
Singleton* BSAlignBoneModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_4()
{
    if (!DAT_145a59060)
        DAT_145a59060 = BSAlignBoneModifierInterface_ctor(&DAT_145ad6950);
}
}   // namespace f4m_140f99100

// @f4 0x140f99120
// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f99130 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6900;
extern SingletonSource DAT_145ad6940;
Singleton* BSDirectAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_5()
{
    if (!DAT_145ad6900)
        DAT_145ad6900 = BSDirectAtModifierInterface_ctor(&DAT_145ad6940);
}
}   // namespace f4m_140f99130

// @f4 0x140f99150
// BSTSingletonSDM<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f99160 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a590b0;
extern SingletonSource DAT_145ad6960;
Singleton* BSLookAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_6()
{
    if (!DAT_145a590b0)
        DAT_145a590b0 = BSLookAtModifierInterface_ctor(&DAT_145ad6960);
}
}   // namespace f4m_140f99160

// @f4 0x140f99180
// BSTSingletonSDM<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f99190 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6908;
extern SingletonSource DAT_145ad6970;
Singleton* BSPassByTargetTriggerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_7()
{
    if (!DAT_145ad6908)
        DAT_145ad6908 = BSPassByTargetTriggerModifierInterface_ctor(&DAT_145ad6970);
}
}   // namespace f4m_140f99190

// @f4 0x140f991b0
// BSTSingletonSDM<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f991c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d6e08;
extern SingletonSource DAT_145ad6980;
Singleton* BSRagdollContactListenerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_8()
{
    if (!DAT_1459d6e08)
        DAT_1459d6e08 = BSRagdollContactListenerModifierInterface_ctor(&DAT_145ad6980);
}
}   // namespace f4m_140f991c0

// @f4 0x140f991e0
// BSTSingletonSDM<`anonymous namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f991f0 {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* DAT_142d51528;
extern "C" void* DAT_145ad6910;
extern "C" void* DAT_145ad6990;

extern "C" void BSTSingletonSDM_InitSDM_9()
{
    if (DAT_145ad6910 == nullptr) {
        void* obj = &DAT_145ad6990;
        BSIRagdollDriverSingleton_ctor(obj);
        DAT_145ad6910 = obj;
        DAT_145ad6990 = &DAT_142d51528;
    }
}
}   // namespace f4m_140f991f0

// @f4 0x140f99230
// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefi   bstsingleton.h:101
namespace f4m_140f99240 {
struct FormRegistry;
struct Form;

extern FormRegistry DAT_145ad69f0;
extern Form* DAT_145ac6b68;
extern Form* BSTObjectDictionary_ctor(FormRegistry* registry);

void BSTSingletonSDMBase_InitSDM() {
    if (!DAT_145ac6b68) {
        DAT_145ac6b68 = BSTObjectDictionary_ctor(&DAT_145ad69f0);
    }
}
}   // namespace f4m_140f99240

// @f4 0x140f99260
// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPoli   bstsingleton.h:101
namespace f4m_140f99270 {
union State
{
    volatile __int64 value;
    uint32_t halves[2];
};

extern void* DAT_145ad6210;
extern unsigned char DAT_142d51758[];
extern unsigned char DAT_142d51768[];
extern unsigned char DAT_14379b72c[];
extern void* DAT_145ad69a0;
extern void* DAT_145ad69a8;
extern void* DAT_145ad69c4;
extern uint32_t DAT_145ad69cc;
extern volatile uint32_t DAT_145ad69ec;
extern void* DAT_145ad69d0;
extern void* DAT_145ad69e0;
extern State DAT_145ad69e8;

void BSTSingletonSDMBase_InitSDM_2(void)
{
    if (DAT_145ad6210 == nullptr) {
        __int64 zero = 0;
        void* v1 = DAT_142d51758;
        void* v2 = &DAT_145ad69a0;
        void* v4 = DAT_14379b72c;
        DAT_145ad69a0 = v1;
        DAT_145ad6210 = v2;
        DAT_145ad69a8 = DAT_142d51768;
        DAT_145ad69e8.halves[0] = (uint32_t)zero;
        DAT_145ad69d0 = v4;
        DAT_145ad69c4 = (void*)zero;
        DAT_145ad69cc = (uint32_t)zero;
        DAT_145ad69e0 = (void*)zero;
        DAT_145ad69ec = (uint32_t)zero;
        DAT_145ad69e8.value;
        DAT_145ad6210 = v2;
    }
}
}   // namespace f4m_140f99270

// @f4 0x140f992e0
// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f992f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459db6a8;
extern SingletonSource DAT_145ad6920;
Singleton* AnimationFileManagerSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_1459db6a8)
        DAT_1459db6a8 = AnimationFileManagerSingleton_ctor(&DAT_145ad6920);
}
}   // namespace f4m_140f992f0

// @f4 0x140f99310
// BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph,BSTSingletonSDMOpStaticBuffer<AnimationGraph> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f99320 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac72f8;
extern SingletonSource DAT_145ad6930;
Singleton* AnimationGraph_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_4()
{
    if (!DAT_145ac72f8)
        DAT_145ac72f8 = AnimationGraph_ctor(&DAT_145ad6930);
}
}   // namespace f4m_140f99320

// @f4 0x140f99340
// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f99350 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59060;
extern SingletonSource DAT_145ad6950;
Singleton* BSAlignBoneModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_5()
{
    if (!DAT_145a59060)
        DAT_145a59060 = BSAlignBoneModifierInterface_ctor(&DAT_145ad6950);
}
}   // namespace f4m_140f99350

// @f4 0x140f99370
// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f99380 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6900;
extern SingletonSource DAT_145ad6940;
Singleton* BSDirectAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_6()
{
    if (!DAT_145ad6900)
        DAT_145ad6900 = BSDirectAtModifierInterface_ctor(&DAT_145ad6940);
}
}   // namespace f4m_140f99380

// @f4 0x140f993a0
// BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f993b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a590b0;
extern SingletonSource DAT_145ad6960;
Singleton* BSLookAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_7()
{
    if (!DAT_145a590b0)
        DAT_145a590b0 = BSLookAtModifierInterface_ctor(&DAT_145ad6960);
}
}   // namespace f4m_140f993b0

// @f4 0x140f993d0
// BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f993e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6908;
extern SingletonSource DAT_145ad6970;
Singleton* BSPassByTargetTriggerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_8()
{
    if (!DAT_145ad6908)
        DAT_145ad6908 = BSPassByTargetTriggerModifierInterface_ctor(&DAT_145ad6970);
}
}   // namespace f4m_140f993e0

// @f4 0x140f99400
// BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f99410 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d6e08;
extern SingletonSource DAT_145ad6980;
Singleton* BSRagdollContactListenerModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_9()
{
    if (!DAT_1459d6e08)
        DAT_1459d6e08 = BSRagdollContactListenerModifierInterface_ctor(&DAT_145ad6980);
}
}   // namespace f4m_140f99410

// @f4 0x140f99430
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BSRagdollDriverInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f99440 {
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);
extern "C" void* DAT_142d51528;
extern "C" void* DAT_145ad6910;
extern "C" void* DAT_145ad6990;

extern "C" void BSTSingletonSDMBase_InitSDM_10()
{
    if (DAT_145ad6910 == nullptr) {
        void* obj = &DAT_145ad6990;
        BSIRagdollDriverSingleton_ctor(obj);
        DAT_145ad6910 = obj;
        DAT_145ad6990 = &DAT_142d51528;
    }
}
}   // namespace f4m_140f99440

// @f4 0x140f99480
// AnimationFileManagerSingleton::InitSDM   animationfilemanagersingleton.h:106
namespace f4m_140f99490 {
extern void* DAT_1459db6a8;
extern void* DAT_145ad6920;
extern void* IAnimationClipLoaderSingleton_pInstance;

void* AnimationFileManagerSingleton_ctor(void* aManager);

void AnimationFileManagerSingleton_InitSDM()
{
    if (DAT_1459db6a8 == 0)
    {
        DAT_1459db6a8 = AnimationFileManagerSingleton_ctor(&DAT_145ad6920);
    }
    IAnimationClipLoaderSingleton_pInstance = DAT_1459db6a8;
}
}   // namespace f4m_140f99490

// @f4 0x140f994b0
// BSAlignBoneModifierInterface::InitSDM   bsalignbonemodifierinterface.h:62
namespace f4m_140f994c0 {
extern void* DAT_145a59060;
extern void* DAT_145ad6950;
extern void* BSIAlignBoneModifierSingleton_pInstanceS;

void* BSAlignBoneModifierInterface_ctor(void* aManager);

void BSAlignBoneModifierInterface_InitSDM()
{
    if (DAT_145a59060 == 0)
    {
        DAT_145a59060 = BSAlignBoneModifierInterface_ctor(&DAT_145ad6950);
    }
    BSIAlignBoneModifierSingleton_pInstanceS = DAT_145a59060;
}
}   // namespace f4m_140f994c0

// @f4 0x140f994e0
// BSDirectAtModifierInterface::InitSDM   bsdirectatmodifierinterface.h:59
namespace f4m_140f994f0 {
extern unsigned char DAT_145ad6940[];
extern void* DAT_145ad6900;
extern void* BSIDirectAtModifierSingleton_pInstanceS;

void* BSDirectAtModifierInterface_ctor(const void* source);

void BSDirectAtModifierInterface_InitSDM()
{
    void* instance = DAT_145ad6900;
    if (instance == 0)
    {
        instance = BSDirectAtModifierInterface_ctor(&DAT_145ad6940);
        DAT_145ad6900 = instance;
    }
    BSIDirectAtModifierSingleton_pInstanceS = instance;
}
}   // namespace f4m_140f994f0

// @f4 0x140f99510
// BSLookAtModifierInterface::InitSDM   bslookatmodifierinterface.h:72
namespace f4m_140f99520 {
extern void* DAT_145a590b0;
extern void* DAT_145ad6960;
extern void* BSILookAtModifierSingleton_pInstanceS;

void* BSLookAtModifierInterface_ctor(void* aManager);

void BSLookAtModifierInterface_InitSDM()
{
    if (DAT_145a590b0 == 0)
    {
        DAT_145a590b0 = BSLookAtModifierInterface_ctor(&DAT_145ad6960);
    }
    BSILookAtModifierSingleton_pInstanceS = DAT_145a590b0;
}
}   // namespace f4m_140f99520

// @f4 0x140f99540
// BSPassByTargetTriggerModifierInterface::InitSDM   bspassbytargettriggermodifierinterface.h:60
namespace f4m_140f99550 {
extern void* DAT_145ad6908;
extern void* DAT_145ad6970;
extern void* BSIPassByTargetTriggerModifierSingleton_pInstanceS;

void* BSPassByTargetTriggerModifierInterface_ctor(void* aManager);

void BSPassByTargetTriggerModifierInterface_InitSDM()
{
    if (DAT_145ad6908 == 0)
    {
        DAT_145ad6908 = BSPassByTargetTriggerModifierInterface_ctor(&DAT_145ad6970);
    }
    BSIPassByTargetTriggerModifierSingleton_pInstanceS = DAT_145ad6908;
}
}   // namespace f4m_140f99550

// @f4 0x140f99570
// BSRagdollContactListenerModifierInterface::InitSDM   bsragdollcontactlistenermodifierinterface.h:67
namespace f4m_140f99580 {
extern void* DAT_1459d6e08;
extern void* DAT_145ad6980;
extern void* BSIRagdollContactListenerModifierSingleton_pInstanceS;

void* BSRagdollContactListenerModifierInterface_ctor(void* aManager);

void BSRagdollContactListenerModifierInterface_InitSDM()
{
    if (DAT_1459d6e08 == 0)
    {
        DAT_1459d6e08 = BSRagdollContactListenerModifierInterface_ctor(&DAT_145ad6980);
    }
    BSIRagdollContactListenerModifierSingleton_pInstanceS = DAT_1459d6e08;
}
}   // namespace f4m_140f99580

// @f4 0x140f995a0
// `anonymous namespace'::BSRagdollDriverInterface::InitSDM   bgsanimationsystemutils.cpp:136
namespace f4m_140f995b0 {
extern "C" void* DAT_142d51528;
extern "C" void* DAT_145ad6910;
extern "C" void* BSIRagdollDriverSingleton_pInstanceS;
extern "C" char DAT_145ad6990;
extern "C" void BSIRagdollDriverSingleton_ctor(void* self);

extern "C" void BSRagdollDriverInterface_InitSDM()
{
    void* p = DAT_145ad6910;
    if (p == nullptr) {
        char* obj = &DAT_145ad6990;
        BSIRagdollDriverSingleton_ctor(obj);
        *reinterpret_cast<void**>(obj) = &DAT_142d51528;
        DAT_145ad6910 = obj;
        BSIRagdollDriverSingleton_pInstanceS = obj;
        return;
    }
    BSIRagdollDriverSingleton_pInstanceS = p;
}
}   // namespace f4m_140f995b0

// @f4 0x140f99610
// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,   bstsingleton.h:197
namespace f4m_140f99620 {
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy* g_145ac6b68;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>,BSTSingletonSDMOpStaticBuffer>
struct BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDM::KillSDM()
{
    if (g_145ac6b68) {
        g_145ac6b68->~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
        g_145ac6b68 = nullptr;
    }
}
}   // namespace f4m_140f99620

// @f4 0x140f99640
// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonS   bstsingleton.h:197
namespace f4m_140f99650 {
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy* g_145ad6210;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonSDMOpStaticBuffer>
struct BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDM::KillSDM()
{
    if (g_145ad6210) {
        g_145ad6210->~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
        g_145ad6210 = nullptr;
    }
}
}   // namespace f4m_140f99650

// @f4 0x140f99670
// BSTSingletonSDM<AnimationGraph,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f99680 {
extern void* DAT_145ac72f8;
void AnimationGraph_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145ac72f8 != 0)
    {
        AnimationGraph_dtor(DAT_145ac72f8);
        DAT_145ac72f8 = 0;
    }
}
}   // namespace f4m_140f99680

// @f4 0x140f996a0
// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f996b0 {
// BSAlignBoneModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSAlignBoneModifierInterface {
public:
    virtual ~BSAlignBoneModifierInterface();
};

extern BSAlignBoneModifierInterface* g_145a59060;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSAlignBoneModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDM::KillSDM()
{
    if (g_145a59060) {
        g_145a59060->~BSAlignBoneModifierInterface();
        g_145a59060 = nullptr;
    }
}
}   // namespace f4m_140f996b0

// @f4 0x140f996d0
// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f996e0 {
// BSDirectAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSDirectAtModifierInterface {
public:
    virtual ~BSDirectAtModifierInterface();
};

extern BSDirectAtModifierInterface* g_145ad6900;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSDirectAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDM::KillSDM()
{
    if (g_145ad6900) {
        g_145ad6900->~BSDirectAtModifierInterface();
        g_145ad6900 = nullptr;
    }
}
}   // namespace f4m_140f996e0

// @f4 0x140f99700
// BSTSingletonSDM<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f99710 {
// BSLookAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSLookAtModifierInterface {
public:
    virtual ~BSLookAtModifierInterface();
};

extern BSLookAtModifierInterface* g_145a590b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSLookAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLookAtModifierInterfaceSDM::KillSDM()
{
    if (g_145a590b0) {
        g_145a590b0->~BSLookAtModifierInterface();
        g_145a590b0 = nullptr;
    }
}
}   // namespace f4m_140f99710

// @f4 0x140f99730
// BSTSingletonSDM<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f99740 {
// BSPassByTargetTriggerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSPassByTargetTriggerModifierInterface {
public:
    virtual ~BSPassByTargetTriggerModifierInterface();
};

extern BSPassByTargetTriggerModifierInterface* g_145ad6908;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSPassByTargetTriggerModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPassByTargetTriggerModifierInterfaceSDM::KillSDM()
{
    if (g_145ad6908) {
        g_145ad6908->~BSPassByTargetTriggerModifierInterface();
        g_145ad6908 = nullptr;
    }
}
}   // namespace f4m_140f99740

// @f4 0x140f99760
// BSTSingletonSDM<`anonymous namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f99770 {
// `anonymous_namespace'::BSRagdollDriverInterface: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSRagdollDriverInterface {
public:
    virtual ~Anonymous_namespace_BSRagdollDriverInterface();
};

extern Anonymous_namespace_BSRagdollDriverInterface* g_145ad6910;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BSRagdollDriverInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSRagdollDriverInterfaceSDM::KillSDM()
{
    if (g_145ad6910) {
        g_145ad6910->~Anonymous_namespace_BSRagdollDriverInterface();
        g_145ad6910 = nullptr;
    }
}
}   // namespace f4m_140f99770

// @f4 0x140f99790
// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefi   bstsingleton.h:128
namespace f4m_140f997a0 {
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy* g_145ac6b68;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>,BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,ResponseDefinitionMissPolicy,PreloadResponsesInitializationPolicy>>>>
struct BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicySDMBase::KillSDM()
{
    if (g_145ac6b68) {
        g_145ac6b68->~BSTObjectDictionaryBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountBSFixedStringResponseDefinitionMissPolicyPreloadResponsesInitializationPolicy();
        g_145ac6b68 = nullptr;
    }
}
}   // namespace f4m_140f997a0

// @f4 0x140f997c0
// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPoli   bstsingleton.h:128
namespace f4m_140f997d0 {
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>: the singleton object (destroyed through its virtual destructor).
class BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy {
public:
    virtual ~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
};

extern BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy* g_145ad6210;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>,BSTSingletonSDMOpStaticBuffer<BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>>>>
struct BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicySDMBase::KillSDM()
{
    if (g_145ad6210) {
        g_145ad6210->~BSTObjectDictionaryBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountBSFixedStringHandlerCreationMissPolicyNoInitializationPolicy();
        g_145ad6210 = nullptr;
    }
}
}   // namespace f4m_140f997d0

// @f4 0x140f997f0
// BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph,BSTSingletonSDMOpStaticBuffer<AnimationGraph> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f99800 {
extern void* DAT_145ac72f8;
void AnimationGraph_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145ac72f8 != 0)
    {
        AnimationGraph_dtor(DAT_145ac72f8);
        DAT_145ac72f8 = 0;
    }
}
}   // namespace f4m_140f99800

// @f4 0x140f99820
// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f99830 {
// BSAlignBoneModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSAlignBoneModifierInterface {
public:
    virtual ~BSAlignBoneModifierInterface();
};

extern BSAlignBoneModifierInterface* g_145a59060;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>
struct BSAlignBoneModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDMBase::KillSDM()
{
    if (g_145a59060) {
        g_145a59060->~BSAlignBoneModifierInterface();
        g_145a59060 = nullptr;
    }
}
}   // namespace f4m_140f99830

// @f4 0x140f99850
// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f99860 {
// BSDirectAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSDirectAtModifierInterface {
public:
    virtual ~BSDirectAtModifierInterface();
};

extern BSDirectAtModifierInterface* g_145ad6900;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>
struct BSDirectAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDMBase::KillSDM()
{
    if (g_145ad6900) {
        g_145ad6900->~BSDirectAtModifierInterface();
        g_145ad6900 = nullptr;
    }
}
}   // namespace f4m_140f99860

// @f4 0x140f99880
// BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f99890 {
// BSLookAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSLookAtModifierInterface {
public:
    virtual ~BSLookAtModifierInterface();
};

extern BSLookAtModifierInterface* g_145a590b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>
struct BSLookAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLookAtModifierInterfaceSDMBase::KillSDM()
{
    if (g_145a590b0) {
        g_145a590b0->~BSLookAtModifierInterface();
        g_145a590b0 = nullptr;
    }
}
}   // namespace f4m_140f99890

// @f4 0x140f998b0
// BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f998c0 {
// BSPassByTargetTriggerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSPassByTargetTriggerModifierInterface {
public:
    virtual ~BSPassByTargetTriggerModifierInterface();
};

extern BSPassByTargetTriggerModifierInterface* g_145ad6908;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>
struct BSPassByTargetTriggerModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPassByTargetTriggerModifierInterfaceSDMBase::KillSDM()
{
    if (g_145ad6908) {
        g_145ad6908->~BSPassByTargetTriggerModifierInterface();
        g_145ad6908 = nullptr;
    }
}
}   // namespace f4m_140f998c0

// @f4 0x140f998e0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BSRagdollDriverInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f998f0 {
// `anonymous_namespace'::BSRagdollDriverInterface: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSRagdollDriverInterface {
public:
    virtual ~Anonymous_namespace_BSRagdollDriverInterface();
};

extern Anonymous_namespace_BSRagdollDriverInterface* g_145ad6910;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BSRagdollDriverInterface,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BSRagdollDriverInterface>>>
struct Anonymous_namespace_BSRagdollDriverInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSRagdollDriverInterfaceSDMBase::KillSDM()
{
    if (g_145ad6910) {
        g_145ad6910->~Anonymous_namespace_BSRagdollDriverInterface();
        g_145ad6910 = nullptr;
    }
}
}   // namespace f4m_140f998f0

// @f4 0x140f99910
// BSAlignBoneModifierInterface::KillSDM   bsalignbonemodifierinterface.h:71
namespace f4m_140f99920 {
extern "C" void* DAT_145a59060;
extern "C" uint64_t BSIAlignBoneModifierSingleton_pInstanceS;

extern "C" void BSAlignBoneModifierInterface_KillSDM()
{
    void* obj = DAT_145a59060;
    BSIAlignBoneModifierSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145a59060 = nullptr;
    }
}
}   // namespace f4m_140f99920

// @f4 0x140f99950
// BSDirectAtModifierInterface::KillSDM   bsdirectatmodifierinterface.h:66
namespace f4m_140f99960 {
extern unsigned __int64 DAT_145ad6900; // static buffer instance pointer
extern unsigned __int64 BSIDirectAtModifierSingleton_pInstanceS; // singleton instance pointer

// src: PDB 1.10.155 — BSIDirectAtModifierSingleton
struct BSIDirectAtModifierSingleton
{
    virtual ~BSIDirectAtModifierSingleton() {}
};

void BSDirectAtModifierInterface_KillSDM()
{
    BSIDirectAtModifierSingleton* instance = (BSIDirectAtModifierSingleton*)DAT_145ad6900;
    BSIDirectAtModifierSingleton_pInstanceS = 0;
    if (instance != nullptr)
    {
        instance->~BSIDirectAtModifierSingleton();
        DAT_145ad6900 = 0;
    }
}
}   // namespace f4m_140f99960

// @f4 0x140f99990
// BSLookAtModifierInterface::KillSDM   bslookatmodifierinterface.h:79
namespace f4m_140f999a0 {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* DAT_145a590b0;  // the cached result
extern void* BSILookAtModifierSingleton_pInstanceS;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// DAT_145a590b0). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BSLookAtModifierInterface_KillSDM()
{
    LazyResult* result = DAT_145a590b0;
    BSILookAtModifierSingleton_pInstanceS = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        DAT_145a590b0 = 0;
    }
}
}   // namespace f4m_140f999a0

// @f4 0x140f999d0
// BSPassByTargetTriggerModifierInterface::KillSDM   bspassbytargettriggermodifierinterface.h:67
namespace f4m_140f999e0 {
extern "C" void* DAT_145ad6908;
extern "C" uint64_t BSIPassByTargetTriggerModifierSingleton_pInstanceS;

extern "C" void BSPassByTargetTriggerModifierInterface_KillSDM()
{
    void* obj = DAT_145ad6908;
    BSIPassByTargetTriggerModifierSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145ad6908 = nullptr;
    }
}
}   // namespace f4m_140f999e0

// @f4 0x140f99a10
// `anonymous namespace'::BSRagdollDriverInterface::KillSDM   bgsanimationsystemutils.cpp:145
namespace f4m_140f99a20 {
extern "C" void* DAT_145ad6910;
extern "C" uint64_t BSIRagdollDriverSingleton_pInstanceS;

extern "C" void BSRagdollDriverInterface_KillSDM()
{
    void* obj = DAT_145ad6910;
    BSIRagdollDriverSingleton_pInstanceS = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145ad6910 = nullptr;
    }
}
}   // namespace f4m_140f99a20

// @f4 0x140f99a50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaul   bstscattertable.h:148
namespace f4m_140f99a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140f99a60

// @f4 0x140f99d30
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140f99d40 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140f99d40

// @f4 0x140f99db0
// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140f99dc0 {
struct QueueBlock
{
    uint8_t payload[0x400];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_2(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace f4m_140f99dc0

// @f4 0x140f99e30
// BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140f99e40 {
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
void BSTObjectArena_RemoveHeadPage_3(NodeQueue* queue, bool release)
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
}   // namespace f4m_140f99e40

// @f4 0x140f99ec0
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaHeapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140f99ed0 {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_2(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 768) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 768);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 776);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 768) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 768;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 24;
    return res;
}
}   // namespace f4m_140f99ed0

// @f4 0x140f99f50
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140f99f60 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x300];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_3(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x300) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x308);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x18;
    return slot;
}
}   // namespace f4m_140f99f60

// @f4 0x140f99fe0
// BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140f99ff0 {
struct PoolBlock_140f99ff0
{
    void* items[32];
    PoolBlock_140f99ff0* next;
};

struct BlockPool_140f99ff0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140f99ff0** tailLink;
    PoolBlock_140f99ff0* current;
    PoolBlock_140f99ff0* freeList;
    void** cursor;
    PoolBlock_140f99ff0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140f99ff0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_140f99ff0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140f99ff0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140f99ff0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140f99ff0));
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
}   // namespace f4m_140f99ff0

// @f4 0x140f9a0e0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::SetSize   bstarray.inl:380
namespace f4m_140f9a0f0 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct StringArray {
    uint32_t capacity;   // 00, top bit set: items stored inline
    uint32_t unk04;
    BSFixedString* data; // 08
    uint32_t size;       // 10
    uint32_t IsInline() const { return capacity >> 31; }
    BSFixedString* Data() { return IsInline() ? (BSFixedString*)&data : data; }
};

bool BSTSmallArrayHeapAllocatorCore_Allocate(StringArray* array, uint32_t newSize, uint32_t itemSize, uint32_t alignment);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(StringArray* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t back, uint32_t itemSize);
void BSTArray_ConstructDefaultItems(StringArray* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems(StringArray* array, uint32_t first, uint32_t count);

bool BSTArray_SetSize(StringArray* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (array->Data()) {
            uint32_t count = array->size;
            BSFixedString* p = array->Data();
            if (count) {
                size_t n = count;
                do {
                    p->~BSFixedString();
                    ++p;
                    --n;
                } while (n);
            }
            array->size = 0;
        }
    } else {
        uint32_t size = array->size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->capacity & 0x7fffffff;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = BSTSmallArrayHeapAllocatorCore_Allocate(array, newSize, 8, 8);
                else
                    ok = BSTSmallArrayHeapAllocatorCore_Reallocate(array, newSize, size, 0, 0, 8, 8);
                if (ok)
                    BSTArray_ConstructDefaultItems(array, array->size, newSize - array->size);
            } else if (newSize < size) {
                BSTArray_DestructItems(array, newSize, size - newSize);
            } else {
                BSTArray_ConstructDefaultItems(array, array->size, newSize - array->size);
            }
        }
    }
    if (ok)
        array->size = newSize;
    return ok;
}
}   // namespace f4m_140f9a0f0

// @f4 0x140f9a1f0
// `anonymous namespace'::BSRagdollDriverInterface::TransformCharacterWorldSpacePoseToWorldSpaceImpl   bgsanimationsystemutils.cpp:101
namespace f4m_140f9a200 {
void BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace(void* first, void* second, uint32_t third);

// Forwards to BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace without the object pointer.
void BSRagdollDriverInterface_TransformCharacterWorldSpacePoseToWorldSpaceImpl(void* self, void* first, void* second, uint32_t third)
{
    BGSAnimationSystemUtils_TransformCharacterWorldSpacePoseToWorldSpace(first, second, third);
}
}   // namespace f4m_140f9a200

// @f4 0x140f9a210
// `anonymous namespace'::BSRagdollDriverInterface::TransformWorldSpacePoseToCharacterWorldSpaceImpl   bgsanimationsystemutils.cpp:91
namespace f4m_140f9a220 {
void BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace(unsigned __int64, unsigned __int64, unsigned int);

void BSRagdollDriverInterface_TransformWorldSpacePoseToCharacterWorldSpaceImpl(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	BGSAnimationSystemUtils_TransformWorldSpacePoseToCharacterWorldSpace(auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_140f9a220

// @f4 0x140f9a230
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::begin   bstarray.inl:286
namespace f4m_140f9a240 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint32_t unknown010;
};

uint64_t* BSTArray_begin(Object* object, uint64_t* result)
{
    if (object->unknown010 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140f9a240

// @f4 0x140f9a260
// BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140f9a270 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_140f9a270(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140f9a270

// @f4 0x140f9a3e0
// hkQsTransformf::setInverse   hkqstransformf.inl:113
namespace f4m_140f9a3f0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkQsTransformf::*force_emit)(const hkQsTransformf&) = &hkQsTransformf::setInverse;
}   // namespace f4m_140f9a3f0

// @f4 0x140f9a490
// hkQsTransformf::setMulInverseMul   hkqstransformf.inl:308
namespace f4m_140f9a4a0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkQsTransformf::*force_emit)(const hkQsTransformf&, const hkQsTransformf&) = &hkQsTransformf::setMulInverseMul;
}   // namespace f4m_140f9a4a0

// @f4 0x142ab38f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab3900 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab3900

// @f4 0x142ab3920
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab3930 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab3930

// @f4 0x142ab3930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab3940 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab3940

// @f4 0x142ab3940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab3950 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab3950

// @f4 0x142ab3950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab3960 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab3960

// @f4 0x142ab3960
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab3970 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab3970

// @f4 0x142ab3970
// `anonymous namespace'::`dynamic initializer for 'AnimationVariableIDNames''   bgsanimationsystemutils.cpp:151
namespace f4m_142ab3980 {
struct FixedString { const char* value; };

extern FixedString AnimationVariableIDNames_f[36];
extern FixedString* BSFixedString_ctor(FixedString* result, const char* name);
extern void destroy_AnimationVariableIDNames();
extern int atexit_f(void (*callback)());

void init_AnimationVariableIDNames()
{
    BSFixedString_ctor(&AnimationVariableIDNames_f[0], "bAllowRotation");
    BSFixedString_ctor(&AnimationVariableIDNames_f[1], "bAnimationDriven");
    BSFixedString_ctor(&AnimationVariableIDNames_f[2], "bFreezeDirectionUpdate");
    BSFixedString_ctor(&AnimationVariableIDNames_f[3], "bFreezeRotationUpdate");
    BSFixedString_ctor(&AnimationVariableIDNames_f[4], "bFreezeSpeedUpdate");
    BSFixedString_ctor(&AnimationVariableIDNames_f[5], "bGraphDriven");
    BSFixedString_ctor(&AnimationVariableIDNames_f[6], "bGraphDrivenRotation");
    BSFixedString_ctor(&AnimationVariableIDNames_f[7], "bIsSynced");
    BSFixedString_ctor(&AnimationVariableIDNames_f[8], "bPathingInterruptibleIdle");
    BSFixedString_ctor(&AnimationVariableIDNames_f[9], "bSpeedSynced");
    BSFixedString_ctor(&AnimationVariableIDNames_f[10], "bWantFullRagdoll");
    BSFixedString_ctor(&AnimationVariableIDNames_f[11], "IsSprinting");
    BSFixedString_ctor(&AnimationVariableIDNames_f[12], "IsBlocking");
    BSFixedString_ctor(&AnimationVariableIDNames_f[13], "iSyncForwardState");
    BSFixedString_ctor(&AnimationVariableIDNames_f[14], "iSyncSprintState");
    BSFixedString_ctor(&AnimationVariableIDNames_f[15], "pipboyUp");
    BSFixedString_ctor(&AnimationVariableIDNames_f[16], "bAdjust1stPersonFOV");
    BSFixedString_ctor(&AnimationVariableIDNames_f[17], "bRenderFirstPersonInWorld");
    BSFixedString_ctor(&AnimationVariableIDNames_f[18], "bBlockPOVSwitch");
    BSFixedString_ctor(&AnimationVariableIDNames_f[19], "bForceIdleStop");
    BSFixedString_ctor(&AnimationVariableIDNames_f[20], "bEquipOk");
    BSFixedString_ctor(&AnimationVariableIDNames_f[21], "IsBusy");
    BSFixedString_ctor(&AnimationVariableIDNames_f[22], "AimHeadingCurrent");
    BSFixedString_ctor(&AnimationVariableIDNames_f[23], "AimPitchCurrent");
    BSFixedString_ctor(&AnimationVariableIDNames_f[24], "iSyncGunDown");
    BSFixedString_ctor(&AnimationVariableIDNames_f[25], "iSyncReadyAlertRelaxed");
    BSFixedString_ctor(&AnimationVariableIDNames_f[26], "IsAttackReady");
    BSFixedString_ctor(&AnimationVariableIDNames_f[27], "bDisableAttackReady");
    BSFixedString_ctor(&AnimationVariableIDNames_f[28], "bIsInFlavor");
    BSFixedString_ctor(&AnimationVariableIDNames_f[29], "AimHeadingMaxCCW");
    BSFixedString_ctor(&AnimationVariableIDNames_f[30], "AimHeadingMaxCW");
    BSFixedString_ctor(&AnimationVariableIDNames_f[31], "bAimActive");
    BSFixedString_ctor(&AnimationVariableIDNames_f[32], "bAimEnabled");
    BSFixedString_ctor(&AnimationVariableIDNames_f[33], "bSupportedDeathAnim");
    BSFixedString_ctor(&AnimationVariableIDNames_f[34], "isMirrored");
    BSFixedString_ctor(&AnimationVariableIDNames_f[35], "bDisableInterp");
    atexit_f(destroy_AnimationVariableIDNames);
}
}   // namespace f4m_142ab3980

// @f4 0x142ab3c30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab3c40 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab3c40

// @f4 0x142ab3c50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab3c60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab3c60

// @f4 0x142ab3c70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab3c80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor_2(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor_2(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab3c80

// @f4 0x142ab3c80
// `anonymous namespace'::`dynamic initializer for 'bUseContoursToControlSpeedS''   bgsanimationsystemutils.cpp:150
namespace f4m_142ab3c90 {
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
extern Setting DAT_1437b0248;   // INISetting "bUseContoursToControlSpeeds:Animation"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseContoursToControlSpeedS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseContoursToControlSpeeds:Animation": registers it with the INISettingCollection.
// src: STRING "bUseContoursToControlSpeeds:Animation" (the key of the setting at DAT_1437b0248)
void InitINISetting_bUseContoursToControlSpeeds_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1437b0248);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseContoursToControlSpeedS);
}
}   // namespace f4m_142ab3c90

// @f4 0x142ab3ce0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab3cf0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab3cf0

// @f4 0x142ab3d00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab3d10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab3d10

// @f4 0x142ab3d20
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab3d30 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab3d30

// @f4 0x142ab3d40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab3d50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab3d50

// @f4 0x142ab3d60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab3d70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab3d70

// @f4 0x142ab3d80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab3d90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad68e4;
extern float DAT_145ad68e8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad68e4 = fBS2HkScaleSC_f;
    DAT_145ad68e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab3d90

// @f4 0x142ab3db0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab3dc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad68d4;
extern float DAT_145ad68d8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad68d4 = fHk2BSScaleSC;
    DAT_145ad68d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab3dc0

// @f4 0x142be7e20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be7e30 {
// Exit-time teardown of the global handle table (0x200000 entries): releases each entry's reference, last entry
// first, deleting objects whose handle reference count drops to zero.

class BSHandleRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08 (low 10 bits: references)
};

struct HandleEntry
{
	void Release()
	{
		BSHandleRefObject* held = object;
		if (held && (_InterlockedDecrement(&held->refCount) & 0x3FF) == 0)
			held->DeleteThis();
	}

	BSHandleRefObject* object;  // 00
	uint64_t unk08;             // 08
};

extern HandleEntry DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
	int32_t i = 0x1FFFFF;
	HandleEntry* entry = &DAT_1438cd038[0x200000];
	for (; i >= 0; --i) {
		--entry;
		entry->Release();
	}
}
}   // namespace f4m_142be7e30

// @f4 0x142be7e80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be7e90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be7e90

// @f4 0x142be7e90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be7ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be7ea0

// @f4 0x142be7ea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be7eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be7eb0

// @f4 0x142be7eb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be7ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be7ec0

// @f4 0x142be7ec0
// `anonymous namespace'::`dynamic atexit destructor for 'AnimationVariableIDNames''
namespace f4m_142be7ed0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

extern BSFixedString AnimationVariableIDNames_f[36];

void destroy_AnimationVariableIDNames()
{
    BSFixedString* p = AnimationVariableIDNames_f + 36;
    for (int i = 35; i >= 0; --i)
    {
        --p;
        p->~BSFixedString();
    }
}
}   // namespace f4m_142be7ed0

// @f4 0x142be7f00
// `anonymous namespace'::`dynamic atexit destructor for 'bUseContoursToControlSpeedS''
namespace f4m_142be7f10 {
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
extern void* DAT_1437b0248;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseContoursToControlSpeeds:Animation" (the key of the setting at DAT_1437b0248)
void DestroyINISetting_bUseContoursToControlSpeeds_Animation()
{
	DAT_1437b0248 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1437b0248));
	Setting_dtor(&DAT_1437b0248);
}
}   // namespace f4m_142be7f10

// @f4 0x142be7f40
// `BGSAnimationSystemUtils::InitializeActorInstant'::`2'::`dynamic atexit destructor for 'randomClipStartTimePercentageSC''
namespace f4m_142be7f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char randomClipStartTimePercentageSC_f;
void BSFixedString_dtor(void *object);

void InitializeActorInstant_2_destroy_randomClipStartTimePercentageSC() { BSFixedString_dtor(&randomClipStartTimePercentageSC_f); }
}   // namespace f4m_142be7f50
