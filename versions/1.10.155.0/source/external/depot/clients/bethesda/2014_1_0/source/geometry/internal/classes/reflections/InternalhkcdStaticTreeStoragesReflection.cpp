#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141a83b10
// finishLoadedObjecthkcdStaticTreeDynamicStorage32   internalhkcdstatictreestoragesreflection.cpp:80
namespace f4m_141a83b20 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage32_f()
{
}
}   // namespace f4m_141a83b20

// @f4 0x141a83b20
// cleanupLoadedObjecthkcdStaticTreeDynamicStorage32   internalhkcdstatictreestoragesreflection.cpp:86
namespace f4m_141a83b30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a83b30)

struct hkMemoryAllocator_141a83b30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a83b30 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a83b30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a83b30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a83b30<Elem_141a83b30>;
}   // namespace f4m_141a83b30

// @f4 0x141a83b90
// finishLoadedObjecthkcdStaticTreeDynamicStorage4   internalhkcdstatictreestoragesreflection.cpp:130
namespace f4m_141a83ba0 {
// src: PC_PDB_2019 0x141a83ba0
void finishLoadedObjecthkcdStaticTreeDynamicStorage4(void*, int) {}
}   // namespace f4m_141a83ba0

// @f4 0x141a83ba0
// cleanupLoadedObjecthkcdStaticTreeDynamicStorage4   internalhkcdstatictreestoragesreflection.cpp:136
namespace f4m_141a83bb0 {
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
void cleanupLoadedObjecthkcdStaticTreeDynamicStorage4_f(ValueBuffer* buffer)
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
}   // namespace f4m_141a83bb0

// @f4 0x141a83c10
// finishLoadedObjecthkcdStaticTreeDynamicStorage5   internalhkcdstatictreestoragesreflection.cpp:180
namespace f4m_141a83c20 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage5_f()
{
}
}   // namespace f4m_141a83c20

// @f4 0x141a83c20
// cleanupLoadedObjecthkcdStaticTreeDynamicStorage5   internalhkcdstatictreestoragesreflection.cpp:186
namespace f4m_141a83c30 {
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

void cleanupLoadedObjecthkcdStaticTreeDynamicStorage5_f(Buffer_1415d7160* buffer)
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
}   // namespace f4m_141a83c30

// @f4 0x141a83c90
// finishLoadedObjecthkcdStaticTreeDynamicStorage6   internalhkcdstatictreestoragesreflection.cpp:230
namespace f4m_141a83ca0 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage6_f()
{
}
}   // namespace f4m_141a83ca0

// @f4 0x141a83ca0
// cleanupLoadedObjecthkcdStaticTreeDynamicStorage6   internalhkcdstatictreestoragesreflection.cpp:236
namespace f4m_141a83cb0 {
// src: PC_PDB_2019 0x141a83cb0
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

struct Elem_141a83cb0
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

// src: PC_PDB_2019 0x141a83cb0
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

template hkArray<Elem_141a83cb0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a83cb0

// @f4 0x141a83d10
// finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4   internalhkcdstatictreestoragesreflection.cpp:281
namespace f4m_141a83d20 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_f()
{
}
}   // namespace f4m_141a83d20

// @f4 0x141a83d20
// cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4   internalhkcdstatictreestoragesreflection.cpp:287
namespace f4m_141a83d30 {
// src: PC_PDB_2019 0x141a83d30

// Havok's container heap allocator. Only the block release entry (vtable +0x20)
// is used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, unsigned int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A growable array of 4-byte nodes; the top bit of the capacity word marks
// storage the array does not own.
struct hkArrayNode
{
    void* m_data;              // +0x00
    int m_size;                // +0x08
    int m_capacityAndFlags;    // +0x0c
};

void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4(void* p)
{
    hkArrayNode* nodes = (hkArrayNode*)p;
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;

    nodes->m_size = 0;
    if (nodes->m_capacityAndFlags >= 0)
        allocator.blockFree(nodes->m_data, (nodes->m_capacityAndFlags & 0x3fffffff) * 4);
    nodes->m_data = 0;
    nodes->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141a83d30

// @f4 0x141a83d90
// finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5   internalhkcdstatictreestoragesreflection.cpp:332
namespace f4m_141a83da0 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_f()
{
}
}   // namespace f4m_141a83da0

// @f4 0x141a83da0
// cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5   internalhkcdstatictreestoragesreflection.cpp:338
namespace f4m_141a83db0 {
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

void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_f(Buffer_1415d7160* buffer)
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
}   // namespace f4m_141a83db0

// @f4 0x141a83e10
// finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6   internalhkcdstatictreestoragesreflection.cpp:383
namespace f4m_141a83e20 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_f()
{
}
}   // namespace f4m_141a83e20

// @f4 0x141a83e20
// cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6   internalhkcdstatictreestoragesreflection.cpp:389
namespace f4m_141a83e30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkcdStaticTreeCodec3Axis6 {
    uint8_t m_xyz[3];    // 0
    uint8_t m_hiData;    // 3
    uint16_t m_loData;   // 4
};

template <typename T>
class hkArray {
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

namespace hkcdStaticTree {

template <typename Codec>
struct DynamicStorage {
    hkArray<Codec> m_nodes;  // 00
};

}

// cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6 (src: PC_PDB_2019 0x141a83e30):
// the reflection cleanup callback, which runs the object's destructor in place.
void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_f(void* p)
{
    static_cast<hkcdStaticTree::DynamicStorage<hkcdStaticTreeCodec3Axis6>*>(p)->~DynamicStorage();
}
}   // namespace f4m_141a83e30

// @f4 0x141a83e90
// finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw   internalhkcdstatictreestoragesreflection.cpp:434
namespace f4m_141a83ea0 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_f()
{
}
}   // namespace f4m_141a83ea0

// @f4 0x141a83ea0
// cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw   internalhkcdstatictreestoragesreflection.cpp:440
namespace f4m_141a83eb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a83eb0)

struct hkMemoryAllocator_141a83eb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a83eb0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a83eb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a83eb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a83eb0<Elem_141a83eb0>;
}   // namespace f4m_141a83eb0

// @f4 0x141a83fc0
// hkcdStaticTree::DynamicStorage32::operator delete   hkcdstatictreestorages.h:116
namespace f4m_141a83fd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkcdStaticTree_DynamicStorage32_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a83fd0

// @f4 0x141a84000
// hkcdStaticTree::DynamicStorage4::operator delete   hkcdstatictreestorages.h:85
namespace f4m_141a84010 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkcdStaticTree_DynamicStorage4_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a84010

// @f4 0x141a84040
// hkcdStaticTree::DynamicStorage5::operator delete   hkcdstatictreestorages.h:95
namespace f4m_141a84050 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkcdStaticTree_DynamicStorage5_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a84050

// @f4 0x141a84080
// hkcdStaticTree::DynamicStorage6::operator delete   hkcdstatictreestorages.h:105
namespace f4m_141a84090 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkcdStaticTree_DynamicStorage6_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a84090

// @f4 0x141a840c0
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>::`scalar deleting destructor'
namespace f4m_141a840d0 {
extern void* hkContainerHeapAllocator_s_alloc;

struct hkArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct DynStorage {
    hkArray m_nodes;
};

// src: PC_PDB_2019 0x141a840d0
// Scalar deleting destructor: empties the array, frees its storage through the global allocator's virtual slot 4
// when the storage is owned, then resets it. The flags argument is unused. Returns the object.
void* hkcdStaticTree_DynamicStorage_scalar_deleting_destructor(DynStorage* self, unsigned int flags) {
    unsigned int n = self->m_nodes.m_capacityAndFlags;
    self->m_nodes.m_size = 0;
    if ((int)n >= 0) {
        void* data = self->m_nodes.m_data;
        void** vt = (void**)hkContainerHeapAllocator_s_alloc;
        int count = (n & 0x3fffffff) * 4;
        ((void (__fastcall*)(void*, void*, int))vt[4])(&hkContainerHeapAllocator_s_alloc, data, count);
    }
    self->m_nodes.m_data = 0;
    self->m_nodes.m_capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace f4m_141a840d0

// @f4 0x141a84110
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>::`scalar deleting destructor'
namespace f4m_141a84120 {
// hkArray-style header: data pointer at +0, count at +8, capacity at +0xc.
// The high bit of the capacity marks an inline (fixed-capacity) buffer.
struct Element5
{
	unsigned char m_data[5];
};

// Allocator vtable exposed through the global allocator object.
struct AllocVtable
{
	void* pad00[4];
	void (*m_deallocate)(void* a_allocator, void* a_data, unsigned int a_size);
};

extern void* hkContainerHeapAllocator_s_alloc;

struct Storage_141a84120
{
	Element5* m_data;
	unsigned int m_count;
	unsigned int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a84120
void* hkcdStaticTree_DynamicStorage_scalar_deleting_destructor_2(Storage_141a84120* self, unsigned int a_flags)
{
	unsigned int cap = self->m_capacityAndFlags;
	self->m_count = 0;
	if (static_cast<int>(cap) >= 0)
	{
		Element5* data = self->m_data;
		unsigned int size = cap & 0x3fffffffU;
		size += size * 4;
		AllocVtable* vtable = *(AllocVtable**)&hkContainerHeapAllocator_s_alloc;
		vtable->m_deallocate(&hkContainerHeapAllocator_s_alloc, data, size);
	}
	self->m_data = 0;
	self->m_capacityAndFlags = 0x80000000U;
	return self;
}
}   // namespace f4m_141a84120

// @f4 0x141a84160
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>::`scalar deleting destructor'
namespace f4m_141a84170 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
			allocator->bufFree(m_data, (getCapacity() * 3) * 2);
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 12-byte static-tree node.
struct Codec3Axis6_141a84170
{
	uint64_t unk00;
	uint32_t unk08;
};

// The dynamic storage of a static tree: a single node array.
struct DynamicStorage_141a84170
{
	hkArray<Codec3Axis6_141a84170> m_nodes;  // 00

	// src: PC_PDB_2019 0x141a84170
	void* hkcdStaticTree_DynamicStorage_scalar_deleting_destructor_3(unsigned int a_flags);
};

void* DynamicStorage_141a84170::hkcdStaticTree_DynamicStorage_scalar_deleting_destructor_3(unsigned int a_flags)
{
	m_nodes.clearAndDeallocate();
	return this;
}
}   // namespace f4m_141a84170

// @f4 0x141a841b0
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::CodecRaw>::`scalar deleting destructor'
namespace f4m_141a841c0 {
// src: PC_PDB_2019 0x141a841c0
struct AllocObj;
struct AllocVt {
  void* slots[4];
  void (*bufFree)(AllocObj* self, void* p, int n);
};
struct AllocObj { AllocVt* vt; };
extern AllocObj hkContainerHeapAllocator_s_alloc;
struct DynamicStorage {
  void* m_data;
  int m_size;
  int m_capAndFlags;
};
DynamicStorage* hkcdStaticTree_DynamicStorage_scalar_deleting_destructor_4(DynamicStorage* self)
{
  self->m_size = 0;
  if (self->m_capAndFlags >= 0)
    hkContainerHeapAllocator_s_alloc.vt->bufFree(&hkContainerHeapAllocator_s_alloc, self->m_data, (self->m_capAndFlags & 0x3fffffff) * 32);
  self->m_data = 0;
  self->m_capAndFlags = 0x80000000;
  return self;
}
}   // namespace f4m_141a841c0

// @f4 0x141a84200
// hkcdStaticTree::DynamicStorage32::`scalar deleting destructor'
namespace f4m_141a84210 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a84210(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141a84210

// @f4 0x141a84280
// hkcdStaticTree::DynamicStorage4::`scalar deleting destructor'
namespace f4m_141a84290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141a84290(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141a84290

// @f4 0x141a84300
// hkcdStaticTree::DynamicStorage5::`scalar deleting destructor'
namespace f4m_141a84310 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkcdStaticTree_DynamicStorage5_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value & 0x3fffffff) + (value & 0x3fffffff) * 4);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace f4m_141a84310

// @f4 0x141a84380
// hkcdStaticTree::DynamicStorage6::`scalar deleting destructor'
namespace f4m_141a84390 {
class Allocator_141a84390 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
extern DWORD hkMemoryRouter_s_memoryRouter;

struct FreeNode_141a84390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_141a84390 {
    uint8_t unk00[0x58];
    FreeNode_141a84390* freeNode;
};

struct Object_141a84390 {
    void* data;
    uint32_t field08;
    int32_t count;
};

Object_141a84390* hkcdStaticTree_DynamicStorage6_scalar_deleting_destructor(Object_141a84390* buffer, int flags)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 6;
        Allocator_141a84390* allocator = reinterpret_cast<Allocator_141a84390*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        TlsBlock_141a84390* tls = static_cast<TlsBlock_141a84390*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        FreeNode_141a84390* node = tls->freeNode;
        node->unk10(buffer, 0x10);
    }

    return buffer;
}
}   // namespace f4m_141a84390

// @f4 0x142ae8c80
// `dynamic initializer for 'hkcdStaticTreeDynamicStorage32Class''   internalhkcdstatictreestoragesreflection.cpp:70
namespace f4m_142ae8c90 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage32Class_f;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage32"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage32()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage32Class_f, "hkcdStaticTreeDynamicStorage32", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass_f, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8c90

// @f4 0x142ae8ce0
// `dynamic initializer for 'hkcdStaticTreeDynamicStorage4Class''   internalhkcdstatictreestoragesreflection.cpp:120
namespace f4m_142ae8cf0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage4Class_f;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage4()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage4Class_f, "hkcdStaticTreeDynamicStorage4", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class_f, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8cf0

// @f4 0x142ae8d40
// `dynamic initializer for 'hkcdStaticTreeDynamicStorage5Class''   internalhkcdstatictreestoragesreflection.cpp:170
namespace f4m_142ae8d50 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage5Class_f;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage5()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage5Class_f, "hkcdStaticTreeDynamicStorage5", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class_f, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8d50

// @f4 0x142ae8da0
// `dynamic initializer for 'hkcdStaticTreeDynamicStorage6Class''   internalhkcdstatictreestoragesreflection.cpp:220
namespace f4m_142ae8db0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage6Class_f;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage6"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage6()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage6Class_f, "hkcdStaticTreeDynamicStorage6", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class_f, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8db0

// @f4 0x142ae8e00
// `dynamic initializer for 'hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class''   internalhkcdstatictreestoragesreflection.cpp:275
namespace f4m_142ae8e10 {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class_f, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8e10

// @f4 0x142ae8e60
// `dynamic initializer for 'hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class''   internalhkcdstatictreestoragesreflection.cpp:326
namespace f4m_142ae8e70 {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class_f, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8e70

// @f4 0x142ae8ec0
// `dynamic initializer for 'hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class''   internalhkcdstatictreestoragesreflection.cpp:377
namespace f4m_142ae8ed0 {
// init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class: static initialiser for the reflection class record of DAT_142e01920.

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_typenameClass_Members[];
extern const char DAT_142e01920[];
extern hkClassRecord hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class_f;

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class_f, DAT_142e01920, 0, 0x10, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8ed0

// @f4 0x142ae8f20
// `dynamic initializer for 'hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass''   internalhkcdstatictreestoragesreflection.cpp:428
namespace f4m_142ae8f30 {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass_f, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae8f30
