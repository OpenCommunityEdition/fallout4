#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1414aa2c0
// BSTSmallArray<LoadedBehavior,1>::~BSTSmallArray<LoadedBehavior,1>
namespace f4m_1414aa2d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void BSTArray_Clear_2(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSTSmallArray_dtor_2(Object* object)
{
    BSTArray_Clear_2(object, true);
    BSTArrayBase_dtor(&object->unknown010);
}
}   // namespace f4m_1414aa2d0

// @f4 0x1414aa460
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BS   bsresourceentrydb.h:488
namespace f4m_1414aa470 {
void BSResource_REntryCache_Clear(uint64_t);
void BSFixedString_dtor(uint64_t);
void BSResource_DAP_Deallocate(uint64_t);

void BSResource_EntryDBBase_dtor(int64_t arg1)
{
    int count = 0x3ff;
    uint64_t* entry = (uint64_t*)(arg1 + 0x22508);
    do {
        entry -= 3;
        BSFixedString_dtor((uint64_t)&entry[1]);
        BSFixedString_dtor((uint64_t)&entry[0]);
        --count;
    } while (count >= 0);
    BSResource_REntryCache_Clear((uint64_t)(arg1 + 0x80));
    BSResource_DAP_Deallocate((uint64_t)(*(uint64_t *)(arg1 + 0x88)));
}
}   // namespace f4m_1414aa470

// @f4 0x1414aa530
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:449
namespace f4m_1414aa540 {
void BSFixedString_dtor(void* fixedString);

struct Table_1414aa540 {
    uint8_t unk00[0x22408];
};

void BSResource_Streamer_dtor(Table_1414aa540* table)
{
    int i = 0x3ff;
    char* cursor = (char*)table + 0x22408;
    do {
        cursor -= 0x18;
        BSFixedString_dtor(cursor + 8);
        BSFixedString_dtor(cursor);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_1414aa540

// @f4 0x1414aa760
// BShkbHkxDB::StreamAdaptor::~StreamAdaptor   bshkbhkxdb.cpp:150
namespace f4m_1414aa770 {
// A Havok reference-counted object: the refcount sits at +0x0C and its low bits
// carry the access lock.  src: modding community (Havok)
struct HkObject
{
    virtual void DeleteThis(int flag);
    virtual void Lock();
    virtual void Unlock();

    uint32_t m_uFlags08;          // 0x08
    volatile long m_iRefCount;    // 0x0C
};

// The adaptor's reference to one such object.  src: modding community (Havok)
struct HkRefPtr
{
    HkObject* m_pObject;  // 0x00

    ~HkRefPtr() throw()
    {
        HkObject* object = m_pObject;
        if (object != NULL)
        {
            long oldValue = object->m_iRefCount;
            long expected;
            long newValue;
            do
            {
                expected = oldValue;
                newValue = oldValue - 0x1000;
            } while ((oldValue = _InterlockedCompareExchange(&object->m_iRefCount, newValue, oldValue)) != expected);

            if ((newValue & 0xfffff000) == 0)
                object->DeleteThis(1);
        }
    }
};

extern "C" uint8_t DAT_142db9c28[];  // src: RTTI - ??_7StreamAdaptor@BShkbHkxDB@@6B@
extern "C" uint8_t DAT_142c4a7c0[];  // src: RTTI - ??_7hkBaseObject@@6B@

// The base object whose destructor restores the base vtable.  src: modding community (Havok)
struct HkBaseObject
{
    void* m_pVtable;  // 0x00

    ~HkBaseObject() throw()
    {
        m_pVtable = DAT_142c4a7c0;
    }
};

// The animation database stream adaptor.  src: RTTI (??_7StreamAdaptor@BShkbHkxDB@@6B@)
struct StreamAdaptor : HkBaseObject
{
    uint32_t m_uFlags08;      // 0x08
    uint32_t m_uGap0C;        // 0x0C
    HkRefPtr m_kObject;       // 0x10
    void* m_pField18;         // 0x18

    ~StreamAdaptor() throw();
};

// Unlocks the referenced object and releases it.  src: RTTI (StreamAdaptor)
StreamAdaptor::~StreamAdaptor() throw()
{
    this->m_pVtable = DAT_142db9c28;

    HkObject* object = this->m_kObject.m_pObject;
    long oldValue;
    do
    {
        oldValue = object->m_iRefCount;
    } while (_InterlockedCompareExchange(&object->m_iRefCount, oldValue & 0xfffffff1, oldValue) != oldValue);

    object->Unlock();
}
}   // namespace f4m_1414aa770

// @f4 0x1414aa810
// hkbBehaviorGraph::GlobalTransitionData::operator delete   hkbbehaviorgraph.h:248
namespace f4m_1414aa820 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbBehaviorGraph_GlobalTransitionData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414aa820

// @f4 0x1414aaf80
// BSAnimationDBData::`scalar deleting destructor'
namespace f4m_1414aaf90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationDBData, vtable slot 0 is its scalar deleting destructor)
class BSAnimationDBData
{
public:
	virtual ~BSAnimationDBData() {}

	void* BSAnimationDBData_scalar_deleting_destructor(unsigned int flags);
};

void* BSAnimationDBData::BSAnimationDBData_scalar_deleting_destructor(unsigned int flags)
{
	this->BSAnimationDBData::~BSAnimationDBData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414aaf90

// @f4 0x1414aafd0
// BShkbGlobalTransitionData::`scalar deleting destructor'
namespace f4m_1414aafe0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// Stand-in base whose destructor is hkbBehaviorGraph_GlobalTransitionData_dtor.
class hkReferencedObject_FUN_14173bce0
{
public:
    virtual ~hkReferencedObject_FUN_14173bce0();

    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_referenceCount;          // 0x0a
};

class BShkbGlobalTransitionData : public hkReferencedObject_FUN_14173bce0
{
public:
    virtual ~BShkbGlobalTransitionData() throw() {}

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        BShkbGlobalTransitionData* object = static_cast<BShkbGlobalTransitionData*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_referenceCount == 0xFFFF ? (int)nbytes : object->m_referenceCount);
    }

    void* BShkbGlobalTransitionData_scalar_deleting_destructor(uint32_t flags);

    char pad10[0x60 - 0x10];
};

void* BShkbGlobalTransitionData::BShkbGlobalTransitionData_scalar_deleting_destructor(uint32_t flags)
{
    this->BShkbGlobalTransitionData::~BShkbGlobalTransitionData();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1414aafe0
