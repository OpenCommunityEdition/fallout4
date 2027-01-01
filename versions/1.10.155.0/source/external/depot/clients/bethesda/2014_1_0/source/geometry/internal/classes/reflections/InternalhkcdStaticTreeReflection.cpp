#include "f4_common.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a5f770
// finishLoadedObjecthkcdStaticTreeDefaultTreeStorage32   internalhkcdstatictreereflection.cpp:77
namespace f4m_141a5f780 {
void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage32_f()
{
}
}   // namespace f4m_141a5f780

// @f4 0x141a5f780
// cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage32   internalhkcdstatictreereflection.cpp:83
namespace f4m_141a5f790 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f790)

struct hkMemoryAllocator_141a5f790 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5f790 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f790 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f790*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f790<Elem_141a5f790>;
}   // namespace f4m_141a5f790

// @f4 0x141a5f7f0
// finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4   internalhkcdstatictreereflection.cpp:127
namespace f4m_141a5f800 {
class FinishLoadedStub {
public:
    virtual void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4();
};

// src: PC_PDB_2019 0x141a5f800
void FinishLoadedStub::finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4() {}
}   // namespace f4m_141a5f800

// @f4 0x141a5f800
// cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage4   internalhkcdstatictreereflection.cpp:133
namespace f4m_141a5f810 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage4_f(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a5f810

// @f4 0x141a5f870
// finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5   internalhkcdstatictreereflection.cpp:177
namespace f4m_141a5f880 {
// A minimal virtual dispatch stub: the virtual table entry needs no work, so the
// function body is empty and exists only to satisfy the vtable slot.
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5();
};

// src: PC_PDB_2019 0x141a5f880
void hkBaseObject::finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5() {}
}   // namespace f4m_141a5f880

// @f4 0x141a5f880
// cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage5   internalhkcdstatictreereflection.cpp:183
namespace f4m_141a5f890 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 hkContainerHeapAllocator_s_alloc;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage5_f(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a5f890

// @f4 0x141a5f8f0
// finishLoadedObjecthkcdStaticTreeDefaultTreeStorage6   internalhkcdstatictreereflection.cpp:227
namespace f4m_141a5f900 {
void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage6_f()
{
}
}   // namespace f4m_141a5f900

// @f4 0x141a5f900
// cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6   internalhkcdstatictreereflection.cpp:233
namespace f4m_141a5f910 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// A six-byte element (three 16-bit values); its real type is not known yet.
struct Element6 {
    uint16_t m_values[3];
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An array whose buffer comes from the container heap.
template <typename T>
class hkArray : public hkArrayBase<T> {
public:
    void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6_f();
};

// Empties the array and frees its buffer unless the buffer is not the array's to free (clearAndDeallocate).
template <typename T>
void hkArray<T>::cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6_f()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}

template void hkArray<Element6>::cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6_f();
}   // namespace f4m_141a5f910

// @f4 0x141a5f970
// finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32   internalhkcdstatictreereflection.cpp:280
namespace f4m_141a5f980 {
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32_f()
{
}
}   // namespace f4m_141a5f980

// @f4 0x141a5f980
// cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32   internalhkcdstatictreereflection.cpp:286
namespace f4m_141a5f990 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f990)

struct hkMemoryAllocator_141a5f990 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5f990 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f990 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f990*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f990<Elem_141a5f990>;
}   // namespace f4m_141a5f990

// @f4 0x141a5f9f0
// finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4   internalhkcdstatictreereflection.cpp:333
namespace f4m_141a5fa00 {
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4_f()
{
}
}   // namespace f4m_141a5fa00

// @f4 0x141a5fa00
// cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4   internalhkcdstatictreereflection.cpp:339
namespace f4m_141a5fa10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fa10)

struct hkMemoryAllocator_141a5fa10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5fa10 {
    uint32_t f;
};

template <typename T>
struct hkArray_141a5fa10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fa10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fa10<Elem_141a5fa10>;
}   // namespace f4m_141a5fa10

// @f4 0x141a5fa70
// finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5   internalhkcdstatictreereflection.cpp:386
namespace f4m_141a5fa80 {
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5_f()
{
}
}   // namespace f4m_141a5fa80

// @f4 0x141a5fa80
// cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5   internalhkcdstatictreereflection.cpp:392
namespace f4m_141a5fa90 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 hkContainerHeapAllocator_s_alloc;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5_f(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a5fa90

// @f4 0x141a5faf0
// finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6   internalhkcdstatictreereflection.cpp:439
namespace f4m_141a5fb00 {
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6_f()
{
}
}   // namespace f4m_141a5fb00

// @f4 0x141a5fb00
// cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6   internalhkcdstatictreereflection.cpp:445
namespace f4m_141a5fb10 {
// src: PC_PDB_2019 0x141a5fb10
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

struct Elem_141a5fb10
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a5fb10
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141a5fb10, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a5fb10

// @f4 0x141a5fc40
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::CodecRaw>::~DynamicStorage<hkcdStaticTree::CodecRaw>   hkcdstatictreestorages.h:32
namespace f4m_141a5fc50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fc50)

struct hkMemoryAllocator_141a5fc50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5fc50 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fc50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fc50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fc50<Elem_141a5fc50>;
}   // namespace f4m_141a5fc50

// @f4 0x141a5fca0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage32>::~Tree<hkcdStaticTree::DynamicStorage32>   hkcdstatictree.h:64
namespace f4m_141a5fcb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fcb0)

struct hkMemoryAllocator_141a5fcb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5fcb0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fcb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fcb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fcb0<Elem_141a5fcb0>;
}   // namespace f4m_141a5fcb0

// @f4 0x141a5fd00
// hkArray<hkcdStaticTree::CodecRaw,hkContainerHeapAllocator>::~hkArray<hkcdStaticTree::CodecRaw,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a5fd10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd10)

struct hkMemoryAllocator_141a5fd10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5fd10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fd10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fd10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fd10<Elem_141a5fd10>;
}   // namespace f4m_141a5fd10

// @f4 0x141a5fd70
// hkcdStaticTree::DefaultTreeStorage32::~DefaultTreeStorage32
namespace f4m_141a5fd80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd80)

struct hkMemoryAllocator_141a5fd80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5fd80 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fd80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fd80*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fd80<Elem_141a5fd80>;
}   // namespace f4m_141a5fd80

// @f4 0x141a5fdd0
// hkcdStaticTree::DefaultTreeStorage4::~DefaultTreeStorage4
namespace f4m_141a5fde0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fde0)

struct hkMemoryAllocator_141a5fde0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5fde0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141a5fde0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fde0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fde0<Elem_141a5fde0>;
}   // namespace f4m_141a5fde0

// @f4 0x141a5fe30
// hkcdStaticTree::DefaultTreeStorage5::~DefaultTreeStorage5
namespace f4m_141a5fe40 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 hkContainerHeapAllocator_s_alloc;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkcdStaticTree_DefaultTreeStorage5_dtor(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a5fe40

// @f4 0x141a5fe90
// hkcdStaticTree::DynamicStorage32::~DynamicStorage32
namespace f4m_141a5fea0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fea0)

struct hkMemoryAllocator_141a5fea0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5fea0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fea0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fea0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fea0<Elem_141a5fea0>;
}   // namespace f4m_141a5fea0

// @f4 0x141a5ffb0
// hkcdStaticTree::DefaultTreeStorage32::operator delete   hkcdstatictree.h:316
namespace f4m_141a5ffc0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkcdStaticTree_DefaultTreeStorage32_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141a5ffc0
