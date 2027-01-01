#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1418a1210
// hkLocalPointerMap<hkbStateMachine::TransitionInfo *,int,hkContainerHeapAllocator>::hkLocalPointerMap<hkbStateMachine::TransitionInfo *,int,hkContainerHeapAllocator>   hklocalpointermap.h:21
namespace f4m_1418a1220 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void* blockAlloc(int numBytes)
	{
		char* cur = static_cast<char*>(m_cur);
		char* next = cur + numBytes;
		if (numBytes <= m_slabSize && next <= m_end) {
			m_cur = next;
			return cur;
		}
		return allocateFromNewSlab(numBytes);
	}

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	int m_slabSize;   // 10
	int pad14;
	void* m_cur;      // 18
	char* m_end;      // 20

protected:
	void* allocateFromNewSlab(int nbytes);
};

struct hkMemoryRouter
{
	static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
	hkLifoAllocator& stack() { return m_stack; }
	hkLifoAllocator m_stack;
};

template <class T> T* hkAllocateStack(int n)
{
	hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
	const int bytes = (n * static_cast<int>(sizeof(T)) + 127) & ~127;
	return static_cast<T*>(stack.blockAlloc(bytes));
}

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
	static int getSizeInBytesFor(int numElements);
	void init(void* mem, int sizeInBytes);
	void* m_elem;
	int m_numElems;
	int m_hashMod;
};

struct hkContainerHeapAllocator;
class hkbStateMachine { public: struct TransitionInfo; };

template <class K, class V, class Allocator>
class hkLocalPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
	hkLocalPointerMap(int numKeys);
	char* m_mem;     // 10
	int m_memSize;   // 18
};

// src: PC_PDB_2019 0x1418a1220
template <>
hkLocalPointerMap<hkbStateMachine::TransitionInfo*, int, hkContainerHeapAllocator>::hkLocalPointerMap(int numKeys)
{
	m_memSize = getSizeInBytesFor(numKeys);
	m_mem = hkAllocateStack<char>(m_memSize);
	init(m_mem, m_memSize);
}
}   // namespace f4m_1418a1220

// @f4 0x1418a15f0
// hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator>::~hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418a1600 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418a1600)

struct hkMemoryAllocator_1418a1600 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418a1600 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418a1600 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418a1600*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418a1600<Elem_1418a1600>;
}   // namespace f4m_1418a1600

// @f4 0x1418a1650
// hkArray<hkbBindable *,hkContainerHeapAllocator>::~hkArray<hkbBindable *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418a1660 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418a1660)

struct hkMemoryAllocator_1418a1660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418a1660 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418a1660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418a1660*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418a1660<Elem_1418a1660>;
}   // namespace f4m_1418a1660

// @f4 0x1418a16b0
// hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>::~hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418a16c0 {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkbStateMachine
{
public:
	struct ActiveTransitionInfo
	{
		~ActiveTransitionInfo();

		uint64_t unk00;
		uint64_t unk08;
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
	};
};

template <class T>
class hkArrayBase
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
	~hkArray();
};

// src: PC_PDB_2019 0x1418a16c0
template <>
hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::~hkArray()
{
	hkbStateMachine::ActiveTransitionInfo* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		data[i].~ActiveTransitionInfo();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkMemoryAllocator* alloc = &hkContainerHeapAllocator::get();
		alloc->bufFree(m_data, getCapacity() * static_cast<int>(sizeof(hkbStateMachine::ActiveTransitionInfo)));
	}
	m_data = 0;
	m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace f4m_1418a16c0

// @f4 0x1418a1730
// hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>::~hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418a1740 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418a1740)

struct hkMemoryAllocator_1418a1740 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418a1740 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418a1740 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418a1740() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418a1740*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418a1740<Elem_1418a1740>;
}   // namespace f4m_1418a1740

// @f4 0x1418a17f0
// hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator>::~hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418a1800 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418a1800)

struct hkMemoryAllocator_1418a1800 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418a1800 {
    uint64_t f[9];
};

template <typename T>
struct hkArray_1418a1800 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418a1800() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418a1800*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418a1800<Elem_1418a1800>;
}   // namespace f4m_1418a1800

// @f4 0x1418a1990
// hkLocalPointerMap<hkbStateMachine::TransitionInfo *,int,hkContainerHeapAllocator>::~hkLocalPointerMap<hkbStateMachine::TransitionInfo *,int,hkContainerHeapAllocator>   hklocalpointermap.h:28
namespace f4m_1418a19a0 {
// src: PC_PDB_2019 0x1418a19a0
extern "C" void hkMapBase_clearAndDeallocate(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
namespace hkbStateMachine { class TransitionInfo; }
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<hkbStateMachine::TransitionInfo*, int, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(this);
}
}   // namespace f4m_1418a19a0

// @f4 0x1418a1a20
// hkPointerMap<hkbStateMachine::TransitionInfo *,int,hkContainerHeapAllocator>::~hkPointerMap<hkbStateMachine::TransitionInfo *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1418a1a30 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1418a1a30

// @f4 0x1418a1a50
// hkRefPtr<hkbStateMachine::EventPropertyArray>::~hkRefPtr<hkbStateMachine::EventPropertyArray>   hkrefptr.inl:61
namespace f4m_1418a1a60 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void deleteThisReferencedObject();

    union {
        volatile long m_refAndMem;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            hkReferencedObject* self = const_cast<hkReferencedObject*>(this);
            long oldVal;
            long newVal;
            do {
                oldVal = self->m_refAndMem;
                long dec = oldVal - 1;
                newVal = oldVal ^ ((dec ^ oldVal) & 0xffff);
            } while (_InterlockedCompareExchange(&self->m_refAndMem, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                self->deleteThisReferencedObject();
            }
        }
    }
};

class hkbStateMachine {
public:
    class EventPropertyArray : public hkReferencedObject {};
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    ~hkRefPtr();
};

// src: PC_PDB_2019 0x1418a1a60
template <>
hkRefPtr<hkbStateMachine::EventPropertyArray>::~hkRefPtr() {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = 0;
}
}   // namespace f4m_1418a1a60

// @f4 0x1418a1ab0
// hkRefPtr<hkbStateMachine::TransitionInfoArray>::~hkRefPtr<hkbStateMachine::TransitionInfoArray>   hkrefptr.inl:61
namespace f4m_1418a1ac0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418a1ac0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418a1ac0();
};

hkRefPtr_1418a1ac0::~hkRefPtr_1418a1ac0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418a1ac0

// @f4 0x1418a1b10
// hkRefPtr<hkbCustomIdSelector>::~hkRefPtr<hkbCustomIdSelector>   hkrefptr.inl:61
namespace f4m_1418a1b20 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418a1b20 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418a1b20();
};

hkRefPtr_1418a1b20::~hkRefPtr_1418a1b20() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418a1b20

// @f4 0x1418a1ff0
// hkRefPtr<hkbStateMachine::EventPropertyArray>::operator=   hkrefptr.inl:73
namespace f4m_1418a2000 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a2000)

struct hkRefObj_1418a2000 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418a2000*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1418a2000 {
    const hkRefObj_1418a2000* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_1418a2000& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1418a2000(hkRefPtr_1418a2000* a, const hkRefPtr_1418a2000& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_1418a2000

// @f4 0x1418a2090
// hkRefPtr<hkbStateMachine::TransitionInfoArray>::operator=   hkrefptr.inl:73
namespace f4m_1418a20a0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a20a0)

struct hkRefObj_1418a20a0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418a20a0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1418a20a0 {
    const hkRefObj_1418a20a0* m_pntr;

    void hkRefPtr_op_assign_2(const hkRefPtr_1418a20a0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1418a20a0(hkRefPtr_1418a20a0* a, const hkRefPtr_1418a20a0& b) {
    a->hkRefPtr_op_assign_2(b);
}
}   // namespace f4m_1418a20a0

// @f4 0x1418a2130
// hkRefPtr<hkbCustomIdSelector>::operator=   hkrefptr.inl:73
namespace f4m_1418a2140 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418a2140)

struct hkRefObj_1418a2140 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418a2140*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1418a2140 {
    const hkRefObj_1418a2140* m_pntr;

    void hkRefPtr_op_assign_3(const hkRefPtr_1418a2140& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1418a2140(hkRefPtr_1418a2140* a, const hkRefPtr_1418a2140& b) {
    a->hkRefPtr_op_assign_3(b);
}
}   // namespace f4m_1418a2140

// @f4 0x1418a2570
// hkArrayBase<hkbStateMachine::StateInfo *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418a2580 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1418a2580

// @f4 0x1418a25d0
// hkArrayBase<hkbBindable *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418a25e0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1418a25e0

// @f4 0x1418a2630
// hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418a2640 {
class hkMemoryAllocator_1418a2640 {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

struct Element_1418a2640 { char data[0x28]; };

void hkbStateMachine_ActiveTransitionInfo_dtor(Element_1418a2640* e);

struct hkArray_1418a2640 {
    Element_1418a2640* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator_1418a2640* allocator);
};

void hkArray_1418a2640::hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator_1418a2640* allocator) {
    Element_1418a2640* base = data;
    for (int i = size - 1; i >= 0; --i)
        hkbStateMachine_ActiveTransitionInfo_dtor(&base[i]);
    size = 0;
    if (capacityAndFlags >= 0)
        allocator->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_1418a2640));
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1418a2640

// @f4 0x1418a26c0
// hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418a26d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 24-byte array element; its fields are not used here.
struct hkArrayElement1418a26d0 {
    void* first;
    void* second;
    void* third;
};

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate_1418a26d0(hkArray<hkArrayElement1418a26d0>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}
}   // namespace f4m_1418a26d0

// @f4 0x1418a2760
// hkArrayBase<hkbStateMachine::TransitionInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418a2770 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct TransitionInfo {
        uint8_t data[0x48];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbStateMachine::TransitionInfo>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbStateMachine::TransitionInfo)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418a2770

// @f4 0x1418a2970
// hkArrayBase<hkbStateMachine::StateInfo *>::_pushBack   hkarray.inl:274
namespace f4m_1418a2980 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1418a2980

// @f4 0x1418a2a30
// hkArrayBase<hkbStateMachine::TransitionInfo>::_pushBack   hkarray.inl:274
namespace f4m_1418a2a40 {
// Reference: saved FNV hkaabbtreequeryutils.cpp pushBack. Target record has nine qword fields, exact stride72; concrete entry type unknown.
struct Entry {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
Entry(const Entry& other):field0(other.field0),field8(other.field8),field10(other.field10),field18(other.field18),field20(other.field20),field28(other.field28),field30(other.field30),field38(other.field38),field40(other.field40){}};
struct Heap;struct Array;extern void hkArrayUtil_reserveMore(Heap*,Array*,int);
struct Array {Entry* data;int count,capacity;void hkArrayBase_pushBack_2(Heap&,const Entry&);};
void Array::hkArrayBase_pushBack_2(Heap& heap,const Entry& entry){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&heap,this,sizeof(Entry));::new(data+count)Entry(entry);++count;}
}   // namespace f4m_1418a2a40

// @f4 0x1418a2bf0
// hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_reserve   hkarray.inl:76
namespace f4m_1418a2c00 {
extern "C" void hkArrayUtil_reserve(void* self, void* a, void* b, uint32_t count, uint32_t itemSize);

struct Cls_1418a2c00 {
    uint8_t unk00[0xc];
    uint32_t flags;
};

extern "C" Cls_1418a2c00* hkArrayBase_reserve_2(Cls_1418a2c00* self, uint32_t* out, void* src, uint32_t count)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (static_cast<int32_t>(cap) < static_cast<int32_t>(count)) {
        uint32_t doubled = cap + cap;
        if (static_cast<int32_t>(count) < static_cast<int32_t>(doubled)) {
            count = doubled;
        }
        hkArrayUtil_reserve(out, src, self, count, 0x28);
        return reinterpret_cast<Cls_1418a2c00*>(out);
    }
    *out = 0;
    return reinterpret_cast<Cls_1418a2c00*>(out);
}
}   // namespace f4m_1418a2c00

// @f4 0x1418a2d30
// hkArrayBase<hkbStateMachine::StateInfo *>::_reserveExactly   hkarray.inl:65
namespace f4m_1418a2d40 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_reserveExactly_2(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1418a2d40

// @f4 0x1418a3170
// hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418a3180 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate();
};

void BufferStub::hkArray_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1418a3180

// @f4 0x1418a31d0
// hkArray<hkbBindable *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418a31e0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_2();
};

void BufferStub::hkArray_clearAndDeallocate_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1418a31e0

// @f4 0x1418a3230
// hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418a3240 {
class MemoryAllocator_1418a3240 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Item_1418a3240 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ListArray_1418a3240 {
    Item_1418a3240* data;   
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkbStateMachine_ActiveTransitionInfo_dtor(Item_1418a3240* item);

void hkArray_clearAndDeallocate_3(ListArray_1418a3240* array)
{
    Item_1418a3240* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkbStateMachine_ActiveTransitionInfo_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        MemoryAllocator_1418a3240* allocator = reinterpret_cast<MemoryAllocator_1418a3240*>(hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, (capacity & 0x3fffffff) * 40);
    }
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_1418a3240

// @f4 0x1418a32b0
// hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418a32c0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_4(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1418a32c0

// @f4 0x1418a3370
// hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418a3380 {
struct _1418a3380_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1418a3380_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1418a3380_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1418a3380_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x48);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1418a3380

// @f4 0x1418a3c00
// hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418a3c10 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_1418a3c10

// @f4 0x1418a3cd0
// hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418a3ce0 {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;struct Element{void* field0;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Element(const Element& e){field0=e.field0;field08=e.field08;field10=e.field10;field18=e.field18;field20=e.field20;field28=e.field28;field30=e.field30;field38=e.field38;field40=e.field40;}};struct Array;void hkArrayUtil_reserveMore(Allocator*,Array*,int);struct Array{Element* data;int count,capacity;void hkArray_pushBack_3(const Element&);};void Array::hkArray_pushBack_3(const Element& e){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc,this,72);new(data+count)Element(e);++count;}
}   // namespace f4m_1418a3ce0

// @f4 0x1418a40c0
// hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1418a40d0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserveExactly_2(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1418a40d0

// @f4 0x1418a4110
// hkRefPtr<hkbStateMachine::EventPropertyArray>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418a4120 {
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
}   // namespace f4m_1418a4120
