#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <memory>
#include <string.h>
#include "BSPointerHandle.h"
#include <windows.h>
#include <atomic>
#include <cstdint>
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "OBJ_REFR.h"
#include "NiTransform.h"

// @f4 0x1403e8970
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::QueuedCellAttachManager>::Destroy   bstsingleton.h:225
namespace f4m_1403e8980 {
class TESObjectREFR;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t value;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

struct BSTScatterTableDefaultKVStorage {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        RefHandle,
        uint32_t,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<RefHandle>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<RefHandle, uint32_t, BSTScatterTableDefaultKVStorage>
        >,
        8
    >
> MapBase;

struct Map : public MapBase {
    ~Map() {}
};

extern "C" void BSTArray_Clear(void*, bool);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSTArrayBase_dtor(void*);

extern uint64_t DAT_1459d6e70;

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ~ArrWrap() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

struct SingletonBase {
    ~SingletonBase() {
        DAT_1459d6e70 = 0;
    }
};

struct RefTracker2 : public SingletonBase {
    uint64_t pad00;
    ArrWrap arr;
    uint8_t pad20[8];
    Map map;

    ~RefTracker2();
};

RefTracker2::~RefTracker2() {}
}   // namespace f4m_1403e8980
