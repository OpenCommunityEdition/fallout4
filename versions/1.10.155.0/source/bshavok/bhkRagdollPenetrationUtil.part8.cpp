#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"

// @f4 0x141db6fc0
// Find<bhkRagdollPenetrationUtil::ConstrainedSystem *,ArrayEqualFunctor<bhkRagdollPenetrationUtil::ConstrainedSystem *,bhkRagdollPenetrationUtil::ConstrainedSystem *>,BSTObjectArenaScrapAlloc,bhkRagdoll   bstarrayalg.h:226
namespace f4m_141db6fd0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock141db6fd0 {
    void* items[32];
    PointerBlock141db6fd0* next;
};

struct SegmentIterator141db6fd0 {
    void** current;
    PointerBlock141db6fd0* block;

    SegmentIterator141db6fd0(void** position, PointerBlock141db6fd0* owner) : current(position), block(owner) {}
    SegmentIterator141db6fd0(const SegmentIterator141db6fd0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray141db6fd0 {
    void* unk00;
    PointerBlock141db6fd0* readBlock;
    void* unk10;
    PointerBlock141db6fd0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock141db6fd0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator141db6fd0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator141db6fd0(Normalize(writeCursor), 0)
                                         : SegmentIterator141db6fd0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_141db6fd0(SegmentedPointerArray141db6fd0* array, void* const* value)
{
    int index = 0;
    SegmentIterator141db6fd0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock141db6fd0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_141db6fd0

// @f4 0x141db75f0
// hkArrayUtil::destruct<hkaNpRagdollPenetrationDetector::BonePenetration>   hkarrayutil.inl:66
namespace f4m_141db7600 {
// src: PC_PDB_2019 0x0x141db7600
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x141db7600
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}
namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

struct Elem_141db7600
{
	hkaNpRagdollPenetrationDetector::BonePenetration m_data;
};

template void hkArrayUtil::destruct<Elem_141db7600>(Elem_141db7600* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141db7600

// @f4 0x141db7640
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141db7650 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141db7650

// @f4 0x141db7660
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141db7670 {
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
}   // namespace f4m_141db7670

// @f4 0x141db78f0
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::~BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141db7900 {
struct BhkRagdollPenetrationUtil_ConstrainedSystem;  // bhkRagdollPenetrationUtil::ConstrainedSystem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>
struct BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141db7900

// @f4 0x141db7930
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_141db7940 {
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
void BSTObjectArena_dtor(ObjectArena* arena)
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
}   // namespace f4m_141db7940

// @f4 0x141db7b90
// hkArray<hkaNpRagdollPenetrationDetector::BonePenetration,hkContainerHeapAllocator>::~hkArray<hkaNpRagdollPenetrationDetector::BonePenetration,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141db7ba0 {
// src: PC_PDB_2019 0x141db7ba0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArrayOut_141db7ba0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141db7ba0();
};

// src: PC_PDB_2019 0x141db7ba0
template <typename T, typename A>
hkArrayOut_141db7ba0<T, A>::~hkArrayOut_141db7ba0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141db7ba0<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArrayOut_141db7ba0();
}   // namespace f4m_141db7ba0

// @f4 0x141db7ce0
// hkaNpRagdollPenetrationDetector::operator new   hkanpragdollpenetrationdetector.h:40
namespace f4m_141db7cf0 {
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
void* hkaNpRagdollPenetrationDetector_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141db7cf0

// @f4 0x141db7d10
// hkaNpRagdollPenetrationDetector::BonePenetration::operator delete   hkanpragdollpenetrationdetector.h:64
namespace f4m_141db7d20 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaNpRagdollPenetrationDetector_BonePenetration_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x30);
    }
}
}   // namespace f4m_141db7d20

// @f4 0x141db7d50
// bhkRagdollPenetrationUtil::operator delete   bhkragdollpenetrationutil.h:56
namespace f4m_141db7d60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkRagdollPenetrationUtil_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141db7d60

// @f4 0x141db7d90
// hkaNpRagdollRaycastInterface::operator delete   hkanpragdollpenetrationdetector.h:18
namespace f4m_141db7da0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaNpRagdollRaycastInterface_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_141db7da0

// @f4 0x141db7f80
// hkaNpRagdollPenetrationDetector::BonePenetration::`scalar deleting destructor'
namespace f4m_141db7f90 {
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
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkaNpRagdollPenetrationDetector_BonePenetration_scalar_deleting_destructor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkaNpRagdollPenetrationDetector_BonePenetration_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(auiArg0, 0x30);
	}
	}
	return auiArg0;
}
}   // namespace f4m_141db7f90

// @f4 0x141db8160
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141db8170 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

namespace bhkRagdollPenetrationUtil {
    struct ConstrainedSystem;
}

// src: PC_PDB_2019 0x141db8170
template uint32_t BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>::Add(bhkRagdollPenetrationUtil::ConstrainedSystem* const&);
}   // namespace f4m_141db8170

// @f4 0x141db81c0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141db81d0 {
extern uint64_t BSTObjectArena_Reserve(void);

int BSTObjectArena_Add(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141db81d0

// @f4 0x141db8250
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141db8260 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_141db8260

// @f4 0x141db8290
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141db82a0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141db82a0

// @f4 0x141db8370
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141db8380 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_141db8380

// @f4 0x141db83a0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_141db83b0 {
// Empties a paged object arena: drops every item, returns every page to the free list (or frees it), and when asked
// also frees the free list.

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* memory) const;

    void* unk00;
};

namespace bhkRagdollPenetrationUtil
{
    struct ConstrainedSystem;
}

// Paged FIFO; each page holds PageSize items followed by the next-page link.  src: PC_PDB_2019 (class name)
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

    void RemoveHeadPage(bool freePage)
    {
        Page* next = head->next;
        Page* page = head;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            head->next = freePages;
            freePages = head;
            head = next;
        }
    }

    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    void Clear(bool abFreeMemory);

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// src: PC_PDB_2019 0x141db83b0
template <class T, class Allocator, unsigned int PageSize>
void BSTObjectArena<T, Allocator, PageSize>::Clear(bool abFreeMemory)
{
    while (count != 0) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        RemoveHeadPage(abFreeMemory);
    }
    tail = 0;
    writeCursor = 0;
    readCursor = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }
}

template void BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
}   // namespace f4m_141db83b0

// @f4 0x141db88b0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141db88c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ConstrainedSystem
{
    uint8_t unknown000[0x100];
    ConstrainedSystem* unknown100;
};

struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* pointer) const;
};

struct Arena
{
    uint8_t unknown000[0x08];
    ConstrainedSystem* head;
    ConstrainedSystem** headLink;
    ConstrainedSystem* tail;
    ConstrainedSystem* unknown020;
    ConstrainedSystem* unknown028;
    ConstrainedSystem* unknown030;
};

void BSTObjectArena_RemoveHeadPage(Arena* arena, bool removeNow)
{
    ConstrainedSystem** headLink = &arena->head;
    ConstrainedSystem* head = *headLink;
    ConstrainedSystem* next = head->unknown100;
    if (head == arena->tail)
    {
        arena->headLink = headLink;
        arena->unknown028 = NULL;
        arena->unknown030 = NULL;
        arena->tail = NULL;
    }
    else
    {
        arena->unknown030 = next;
    }
    if (removeNow)
    {
        static_cast<const BSTObjectArenaScrapAlloc*>(static_cast<const void*>(arena))->Deallocate(head);
        *headLink = next;
    }
    else
    {
        head->unknown100 = arena->unknown020;
        ConstrainedSystem* previousHead = *headLink;
        *headLink = next;
        arena->unknown020 = previousHead;
    }
}
}   // namespace f4m_141db88c0

// @f4 0x141db89b0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141db89c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_Reserve(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m100)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m100;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m100;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x108, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m100;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace f4m_141db89c0

// @f4 0x141db8ad0
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141db8ae0 {
// src: PC_PDB_2019 0x141db8ae0

namespace bhkRagdollPenetrationUtil {
struct ConstrainedSystem;
}

bool BSTArrayBase_SetAllocSize(void* self, BSTArrayBase::IAllocatorFunctor const& functor,
                   uint32_t capacity, uint32_t allocSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetAllocSize(uint32_t aiAllocSize);
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetAllocSize(uint32_t aiAllocSize) {
    Allocator* allocator = this;
    uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(allocator);
    return BSTArrayBase_SetAllocSize((char*)this + 0x10, functor, capacity, aiAllocSize, sizeof(T*));
}

template class BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>;
}   // namespace f4m_141db8ae0

// @f4 0x141db8b10
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141db8b20 {
class hkbVariableValue;

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                              uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x141722490
template <>
bool BSTArray<hkbVariableValue*, BSTArrayHeapAllocator>::BSTArray_SetSize(uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
            success = true;
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                success = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(hkbVariableValue*));
            else
                success = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, sizeof(hkbVariableValue*));
        }
    }

    return CommitSize(aiNewSize, success);
}
}   // namespace f4m_141db8b20

// @f4 0x141db8ba0
// hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141db8bb0 {
// src: PC_PDB_2019 0x141db8bb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T>
class hkArrayBase_141db8bb0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141db8bb0
template <typename T>
void hkArrayBase_141db8bb0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_141db8bb0<hkaNpRagdollPenetrationDetector::BonePenetration>;
}   // namespace f4m_141db8bb0

// @f4 0x141db8ca0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141db8cb0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141db8cb0

// @f4 0x141db8d80
// hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::clear   hkarray.inl:90
namespace f4m_141db8d90 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141db8d90
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkaNpRagdollPenetrationDetector { struct BonePenetration
{
    ~BonePenetration();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
} 

template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::clear();
}   // namespace f4m_141db8d90

// @f4 0x141db8de0
// hkArray<hkaNpRagdollPenetrationDetector::BonePenetration,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141db8df0 {
// src: PC_PDB_2019 0x141db8df0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArrayOut_141db8df0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141db8df0();
};

// src: PC_PDB_2019 0x141db8df0
template <typename T, typename A>
hkArrayOut_141db8df0<T, A>::~hkArrayOut_141db8df0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141db8df0<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArrayOut_141db8df0();
}   // namespace f4m_141db8df0
