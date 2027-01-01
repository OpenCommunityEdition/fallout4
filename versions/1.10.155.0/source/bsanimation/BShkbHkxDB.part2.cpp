#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1414aa2a0
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry,2>::~BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEnt
namespace f4m_1414aa2b0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_1414aa2b0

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

// @f4 0x1414aa500
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs,BSResource::DAP,64> >::~REntr   bsresourceentrycache.h:346
namespace f4m_1414aa510 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1414aa510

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

// @f4 0x1414aa650
// hkRefPtr<hkbAnimationBindingSet>::~hkRefPtr<hkbAnimationBindingSet>   hkrefptr.inl:61
namespace f4m_1414aa660 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;
};

// Releases the pointer: drops one reference (deleting the object on the last) and clears it.
void hkRefPtr_dtor(PackedRefPointer* pointer)
{
    PackedRefObject* object = pointer->object;
    if (object && object->ownerCount)
    {
        long* word = reinterpret_cast<long*>(&object->refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            object->DeleteThis();
    }
    pointer->object = 0;
}
}   // namespace f4m_1414aa660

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

// @f4 0x1414aa8b0
// BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTrait   bsresourceentrydb.h:353
namespace f4m_1414aa8c0 {
class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<HkxEntry> aQueues[32];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

// src: PC_PDB_2019 0x1414aa8c0
template <>
BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >&
BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::operator=(HkxEntry* apRhs) {
    HkxEntry* pOld = this->pEntry;
    if (apRhs != pOld) {
        this->pEntry = apRhs;
        if (pOld) {
            BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDB = DAT_1438ccfd0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld)) {
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 31;
                pDB->aQueues[ruiPrev & 31].Push(pOld);
            }
        }
    }
    return *this;
}
}   // namespace f4m_1414aa8c0

// @f4 0x1414aaaa0
// AutoRegisterCreator<BShkbHkxDB::ProjectDBData,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_1414aaab0 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BShkbHkxDB::ProjectDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* AutoRegisterCreator_BShkbHkxDBProjectDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1414aaab0

// @f4 0x1414aaaf0
// AutoRegisterCreator<BShkbHkxDB::hkxDBData,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_1414aab00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414aab00

// @f4 0x1414aab40
// AutoRegisterFactory<BSTDerivedCreator<BShkbHkxDB::ProjectDBData,BSAnimationDBData>,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_1414aab50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414aab50

// @f4 0x1414aab90
// AutoRegisterFactory<BSTDerivedCreator<BShkbHkxDB::hkxDBData,BSAnimationDBData>,BSTCreateFactoryManager<BSFixedString,BSAnimationDBData,32> >::`scalar deleting destructor'
namespace f4m_1414aaba0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414aaba0

// @f4 0x1414aabe0
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::`scalar deleting destructor'
namespace f4m_1414aabf0 {
// src: PC_PDB_2019 0x1414aabf0
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::scalar deleting destructor

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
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
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA, a two-slot small array of handle entries
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>
struct BehaviorQueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~BehaviorQueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

// Destroys the queued behavior collection and, when asked, returns its memory to the heap.
BehaviorQueuedCollection* BSQueuedResourceCollection_scalar_deleting_destructor(BehaviorQueuedCollection* self, unsigned int flags) {
    self->~BehaviorQueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_1414aabf0

// @f4 0x1414aac70
// BSTDerivedCreator<BShkbHkxDB::ProjectDBData,BSAnimationDBData>::`scalar deleting destructor'
namespace f4m_1414aac80 {
class BSAnimationDBData;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_destructor(uint32_t flags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, this, false);
        }
        return this;
    }
};

template class IBSTCreator<BSAnimationDBData>;
}   // namespace f4m_1414aac80

// @f4 0x1414aacc0
// BSTDerivedCreator<BShkbHkxDB::hkxDBData,BSAnimationDBData>::`scalar deleting destructor'
namespace f4m_1414aacd0 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BShkbHkxDB::hkxDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_BShkbHkxDBhkxDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1414aacd0

// @f4 0x1414aae20
// BSResource::EntryDB<BShkbHkxDB::DBTraits>::`scalar deleting destructor'
namespace f4m_1414aae30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSResource_EntryDB_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSResource_EntryDB_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_dtor(apArg1, apArg2);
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
}   // namespace f4m_1414aae30

// @f4 0x1414aae80
// IBSTCreator<BSAnimationDBData>::`scalar deleting destructor'
namespace f4m_1414aae90 {
class BSAnimationDBData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BSAnimationDBData> vtable slot 0, the
// scalar deleting destructor)
IBSTCreator<BSAnimationDBData>* BSAnimationDBDataCreator_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1414aae90

// @f4 0x1414aaed0
// BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTrait
namespace f4m_1414aaee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1438ccfd0;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
void BSResource_EntryQueue_Push(void*, void*);

struct Tuple {
    void* entry;
};

struct DB {
    uint8_t pad0[0x22700];
    uint8_t queues[1];
    uint8_t pad22701[0x2ff];
    uint32_t counter;
};

void* BSResource_RHandleType_scalar_deleting_destructor(Tuple* apArg1, uint32_t apArg2)
{
    void* entry = apArg1->entry;
    if (entry != 0)
    {
        DB* db = (DB*)DAT_1438ccfd0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry) != 0)
        {
            uint32_t c = db->counter;
            const uint32_t& q = c + 0x1f;
            uint64_t idx = q % 32;
            uint64_t offset = (idx + idx * 2) * 8;
            BSResource_EntryQueue_Push((uint8_t*)db + 0x22700 + offset, entry);
        }
    }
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
}   // namespace f4m_1414aaee0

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
