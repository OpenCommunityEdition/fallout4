#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de64e0
// hkBitField::staticClass   hkbitfieldreflection.cpp:56
namespace f4m_141de64f0 {
extern unsigned char hkBitFieldClass_f[];

void* hkBitField_staticClass()
{
    return hkBitFieldClass_f;
}
}   // namespace f4m_141de64f0

// @f4 0x141de64f0
// hkOffsetBitField::staticClass   hkbitfieldreflection.cpp:267
namespace f4m_141de6500 {
extern unsigned char hkOffsetBitFieldClass_f[];

void* hkOffsetBitField_staticClass()
{
    return hkOffsetBitFieldClass_f;
}
}   // namespace f4m_141de6500

// @f4 0x141de6500
// finishLoadedObjecthkBitField   hkbitfieldreflection.cpp:63
namespace f4m_141de6510 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitField_f() {
}
}   // namespace f4m_141de6510

// @f4 0x141de6510
// cleanupLoadedObjecthkBitField   hkbitfieldreflection.cpp:69
namespace f4m_141de6520 {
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
void cleanupLoadedObjecthkBitField_f(ValueBuffer* buffer)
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
}   // namespace f4m_141de6520

// @f4 0x141de6580
// finishLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:117
namespace f4m_141de6590 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocato() {
}
}   // namespace f4m_141de6590

// @f4 0x141de6590
// cleanupLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:123
namespace f4m_141de65a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de65a0)

struct hkMemoryAllocator_141de65a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de65a0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de65a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de65a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de65a0<Elem_141de65a0>;
}   // namespace f4m_141de65a0

// @f4 0x141de6600
// finishLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:172
namespace f4m_141de6610 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAl() {
}
}   // namespace f4m_141de6610

// @f4 0x141de6610
// cleanupLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:178
namespace f4m_141de6620 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6620)

struct hkMemoryAllocator_141de6620 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de6620 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6620 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6620*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6620<Elem_141de6620>;
}   // namespace f4m_141de6620

// @f4 0x141de6680
// finishLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:225
namespace f4m_141de6690 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_f() {
}
}   // namespace f4m_141de6690

// @f4 0x141de6690
// cleanupLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:231
namespace f4m_141de66a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de66a0)

struct hkMemoryAllocator_141de66a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de66a0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de66a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de66a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de66a0<Elem_141de66a0>;
}   // namespace f4m_141de66a0

// @f4 0x141de6700
// finishLoadedObjecthkOffsetBitField   hkbitfieldreflection.cpp:274
namespace f4m_141de6710 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkOffsetBitField_f() {
}
}   // namespace f4m_141de6710

// @f4 0x141de6710
// cleanupLoadedObjecthkOffsetBitField   hkbitfieldreflection.cpp:280
namespace f4m_141de6720 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6720)

struct hkMemoryAllocator_141de6720 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de6720 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6720 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6720*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6720<Elem_141de6720>;
}   // namespace f4m_141de6720

// @f4 0x141de6780
// finishLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:327
namespace f4m_141de6790 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_f() {
}
}   // namespace f4m_141de6790

// @f4 0x141de6790
// cleanupLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:333
namespace f4m_141de67a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de67a0)

struct hkMemoryAllocator_141de67a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de67a0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de67a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de67a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de67a0<Elem_141de67a0>;
}   // namespace f4m_141de67a0

// @f4 0x141de6850
// hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::~hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >   hkbitfield.inl:69
namespace f4m_141de6860 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6860)

struct hkMemoryAllocator_141de6860 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de6860 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6860 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6860*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6860<Elem_141de6860>;
}   // namespace f4m_141de6860

// @f4 0x141de68b0
// hkOffsetBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >::~hkOffsetBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
namespace f4m_141de68c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de68c0)

struct hkMemoryAllocator_141de68c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de68c0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de68c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de68c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de68c0<Elem_141de68c0>;
}   // namespace f4m_141de68c0

// @f4 0x141de6910
// hkOffsetBitField::~hkOffsetBitField
namespace f4m_141de6920 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6920)

struct hkMemoryAllocator_141de6920 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de6920 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6920 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6920*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6920<Elem_141de6920>;
}   // namespace f4m_141de6920

// @f4 0x141de69c0
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::operator delete   hkbitfield.h:234
namespace f4m_141de69d0 {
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

void hkBitFieldBase_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de69d0

// @f4 0x141de6a00
// hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::operator delete   hkbitfield.h:234
namespace f4m_141de6a10 {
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

void hkBitFieldBase_op_delete_2(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de6a10

// @f4 0x141de6a60
// hkBitField::operator delete   hkbitfield.h:460
namespace f4m_141de6a70 {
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

void hkBitField_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de6a70

// @f4 0x141de6aa0
// hkOffsetBitField::operator delete   hkbitfield.h:482
namespace f4m_141de6ab0 {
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

void hkOffsetBitField_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141de6ab0

// @f4 0x141de6ae0
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::`scalar deleting destructor'
namespace f4m_141de6af0 {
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

hkArr* target_141de6af0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6af0

// @f4 0x141de6b60
// hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::`scalar deleting destructor'
namespace f4m_141de6b70 {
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

hkArr* target_141de6b70(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6b70

// @f4 0x141de6be0
// hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >::`scalar deleting destructor'
namespace f4m_141de6bf0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class Storage>
class hkBitFieldStorage {
public:
    static void operator delete(void*) {}
    void* hkBitFieldStorage_scalar_deleting_destructor(unsigned int flags);   // scalar deleting destructor
    Storage m_words;   // 00
    int m_numBits;     // 10
};
typedef hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > hkBitFieldStorageArr;

// src: PC_PDB_2019 0x141de6bf0 (scalar deleting destructor)
template <>
void* hkBitFieldStorageArr::hkBitFieldStorage_scalar_deleting_destructor(unsigned int flags) {
    this->~hkBitFieldStorage();
    if (flags & 1)
        hkBitFieldStorageArr::operator delete(this);
    return this;
}
}   // namespace f4m_141de6bf0

// @f4 0x141de6c30
// hkOffsetBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >::`scalar deleting destructor'
namespace f4m_141de6c40 {
extern void* hkContainerHeapAllocator_s_alloc;

struct hkArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BitFieldStorage {
    hkArray m_words;
};

// src: PC_PDB_2019 0x141de6c40
// Scalar deleting destructor: empties the array, frees its storage through the global allocator's virtual slot 4
// when the storage is owned, then resets it. The flags argument is unused. Returns the object.
void* hkOffsetBitFieldStorage_scalar_deleting_destructor(BitFieldStorage* self, unsigned int flags) {
    unsigned int n = self->m_words.m_capacityAndFlags;
    self->m_words.m_size = 0;
    if ((int)n >= 0) {
        void* data = self->m_words.m_data;
        void** vt = (void**)hkContainerHeapAllocator_s_alloc;
        int count = (n & 0x3fffffff) * 4;
        ((void (__fastcall*)(void*, void*, int))vt[4])(&hkContainerHeapAllocator_s_alloc, data, count);
    }
    self->m_words.m_data = 0;
    self->m_words.m_capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace f4m_141de6c40

// @f4 0x141de6c80
// hkBitField::`scalar deleting destructor'
namespace f4m_141de6c90 {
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

hkArr* target_141de6c90(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6c90

// @f4 0x141de6d00
// hkOffsetBitField::`scalar deleting destructor'
namespace f4m_141de6d10 {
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

hkArr* target_141de6d10(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6d10

// @f4 0x142afed80
// `dynamic initializer for 'hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass''   hkbitfieldreflection.cpp:111
namespace f4m_142afed90 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f;
extern const hkClassMember hkBitFieldBase_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
                      const hkClassInterface* interfaces, int32_t interfaceCount,
                      const hkClassEnum* enums, int32_t enumCount,
                      const hkClassMember* members, int32_t memberCount,
                      const void* defaults, const hkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass()
{
    hkClass_ctor(&hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f,
                  "hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator",
                  nullptr, 0x18, nullptr, 0, nullptr, 0, hkBitFieldBase_Members, 1, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142afed90

// @f4 0x142afede0
// `dynamic initializer for 'hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass''   hkbitfieldreflection.cpp:166
namespace f4m_142afedf0 {
extern unsigned char hkBitFieldBase_Members_2[];
extern unsigned char hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass()
{
    hkClass_ctor(hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f, "hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, hkBitFieldBase_Members_2, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142afedf0

// @f4 0x142afee40
// `dynamic initializer for 'hkBitFieldClass''   hkbitfieldreflection.cpp:53
namespace f4m_142afee50 {
extern unsigned char hkBitFieldClass_f[];
extern unsigned char hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hkBitFieldClass()
{
    hkClass_ctor(hkBitFieldClass_f, "hkBitField", hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace f4m_142afee50

// @f4 0x142afeea0
// `dynamic initializer for 'hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass''   hkbitfieldreflection.cpp:219
namespace f4m_142afeeb0 {
extern unsigned char hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members[];
extern unsigned char hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass()
{
    hkClass_ctor(hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f, "hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afeeb0

// @f4 0x142afef00
// `dynamic initializer for 'hkOffsetBitFieldClass''   hkbitfieldreflection.cpp:264
namespace f4m_142afef10 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkOffsetBitFieldClass_f;
extern hkClass hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkOffsetBitField"); named like the bound hkClassInit_ siblings
void hkClassInit_hkOffsetBitField()
{
    hkClass_ctor(&hkOffsetBitFieldClass_f, "hkOffsetBitField", &hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142afef10

// @f4 0x142afef60
// `dynamic initializer for 'hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass''   hkbitfieldreflection.cpp:321
namespace f4m_142afef70 {
extern unsigned char hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members[];
extern unsigned char hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass()
{
    hkClass_ctor(hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass_f, "hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142afef70
