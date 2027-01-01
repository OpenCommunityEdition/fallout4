#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>

// @f4 0x14187cc20
// hkArray<hkbHandIkDriver::InternalHandData,hkContainerHeapAllocator>::~hkArray<hkbHandIkDriver::InternalHandData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14187cc30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray();
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbHandIkDriver {
public:
    struct InternalHandData {
        ~InternalHandData();
        uint64_t m_data[30];
    };
};

// src: PC_PDB_2019 0x14187cc30
template <>
hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace f4m_14187cc30

// @f4 0x14187ccc0
// hkbHandIkDriver::InternalHandData::~InternalHandData
namespace f4m_14187ccd0 {
struct Object
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    uint8_t pad20[0x10];
    void* m30;
    uint8_t pad38[0x10];
    void* m48;
};

extern unsigned char DAT_142c4a7c0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkReleaseSlot(void** slot)
{
    void* p = *slot;
    if (p != 0)
    {
        HkReferencedObject* o = (HkReferencedObject*)p;
        if (((o->m8 >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&o->m8;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                o->vf3();
            }
        }
    }
    *slot = 0;
}

void hkbHandIkDriver_InternalHandData_dtor(Object* apArg1)
{
    HkReleaseSlot(&apArg1->m48);
    ((void**)apArg1)[6] = DAT_142c4a7c0;
    HkReleaseSlot(&apArg1->m18);
    ((void**)apArg1)[0] = DAT_142c4a7c0;
}
}   // namespace f4m_14187ccd0

// @f4 0x14187ce70
// hkbHandIkDriver::InternalHandData::operator delete   hkbhandikdriver.h:53
namespace f4m_14187ce80 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext_14187ce80
{
    uint8_t unk00[0x58];
    void* context;
};

struct Dispatcher_14187ce80
{
    virtual void unk00();
    virtual void unk08();
    virtual void dispatch(void* object, uint32_t size);
};

void hkbHandIkDriver_InternalHandData_op_delete(void* object)
{
    if (object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext_14187ce80* threadContext = (ThreadContext_14187ce80*)tls;
        Dispatcher_14187ce80* dispatcher = (Dispatcher_14187ce80*)threadContext->context;
        dispatcher->dispatch(object, 0xf0);
    }
}
}   // namespace f4m_14187ce80

// @f4 0x14187ceb0
// hkbHandIkDriver::operator delete   hkbhandikdriver.h:32
namespace f4m_14187cec0 {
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

void hkbHandIkDriver_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14187cec0

// @f4 0x14187d0d0
// hkbHandIkDriver::InternalHandData::`scalar deleting destructor'
namespace f4m_14187d0e0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkbHandIkDriver_InternalHandData_dtor(void* object, uint32_t flags);

struct Worker_14187d0e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData_14187d0e0
{
    uint64_t unk00; 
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
    void* unk58; 
};

void* hkbHandIkDriver_InternalHandData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkbHandIkDriver_InternalHandData_dtor(object, flags);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsData_14187d0e0* tls = (TlsData_14187d0e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((Worker_14187d0e0*)tls->unk58)->unk10(object, 0xf0);
    }

    return object;
}
}   // namespace f4m_14187d0e0

// @f4 0x14187d230
// hkArrayBase<hkbHandIkDriver::InternalHandData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14187d240 {
// src: PC_PDB_2019 0x0x14187d240
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkbHandIkDriver
{
	class InternalHandData
	{
	public:
		~InternalHandData();

		char m_pad[240];
	};
}

template <typename T>
class hkArrayBase_14187d240
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x0x14187d240
template <typename T>
void hkArrayBase_14187d240<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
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
template class hkArrayBase_14187d240<hkbHandIkDriver::InternalHandData>;
}   // namespace f4m_14187d240

// @f4 0x14187d420
// hkArrayBase<hkbHandIkDriver::InternalHandData>::clear   hkarray.inl:90
namespace f4m_14187d430 {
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
    // src: PC_PDB_2019 0x14187d430
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkbHandIkDriver { struct InternalHandData
{
    ~InternalHandData();

    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};
} 

template void hkArrayBase<hkbHandIkDriver::InternalHandData>::clear();
}   // namespace f4m_14187d430

// @f4 0x14187d4f0
// hkArray<hkbHandIkDriver::InternalHandData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14187d500 {
// src: PC_PDB_2019 0x14187d500

class hkbHandIkDriver
{
public:
    struct InternalHandData
    {
        char bytes[0xf0];
        ~InternalHandData();
    };
};

class hkMemoryAllocator
{
public:
    virtual void* bufAllocate();
    virtual void bufRelease();
    virtual void* bufResize();
    virtual void* blockAllocate();
    virtual void blockFree(void* block, int numBytes);
};

struct hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    T* data = this->m_data;
    int i = this->m_size - 1;
    for (; i >= 0; i--)
    {
        data[i].~T();
    }
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.blockFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}

template void hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14187d500
