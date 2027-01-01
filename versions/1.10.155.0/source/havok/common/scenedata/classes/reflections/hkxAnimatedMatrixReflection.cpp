#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9890
// finishLoadedObjecthkxAnimatedMatrix   hkxanimatedmatrixreflection.cpp:71
namespace f4m_141ab98a0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e075f8;

void finishLoadedObjecthkxAnimatedMatrix_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e075f8;
    }
}
}   // namespace f4m_141ab98a0

// @f4 0x141ab98b0
// cleanupLoadedObjecthkxAnimatedMatrix   hkxanimatedmatrixreflection.cpp:77
namespace f4m_141ab98c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedMatrix_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab98c0

// @f4 0x141ab98c0
// getVtablehkxAnimatedMatrix   hkxanimatedmatrixreflection.cpp:81
namespace f4m_141ab98d0 {
extern unsigned char DAT_142e075f8[];

void* getVtablehkxAnimatedMatrix_f()
{
    return DAT_142e075f8;
}
}   // namespace f4m_141ab98d0

// @f4 0x141ab98d0
// hkxAnimatedMatrix::hkxAnimatedMatrix   hkxanimatedmatrix.h:27
namespace f4m_141ab98e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e075f8[];

Object* hkxAnimatedMatrix_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e075f8;
    return apArg1;
}
}   // namespace f4m_141ab98e0

// @f4 0x141ab98e0
// hkxAnimatedMatrix::~hkxAnimatedMatrix
namespace f4m_141ab98f0 {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class Allocator1415d86a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator1415d86a0 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct IntBuffer1415d86a0 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkxAnimatedMatrix_dtor(IntBuffer1415d86a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator1415d86a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141ab98f0

// @f4 0x141ab9950
// hkxAnimatedMatrix::operator delete   hkxanimatedmatrix.h:23
namespace f4m_141ab9960 {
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

void hkxAnimatedMatrix_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab9960

// @f4 0x141ab99a0
// hkxAnimatedMatrix::`scalar deleting destructor'
namespace f4m_141ab99b0 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


enum Hint_hkxAttribute { HINT_NONE = 0 };

class hkxAnimatedMatrix : public hkReferencedObject
{
public:

    void operator delete(void* p, size_t nbytes)
    {
        hkxAnimatedMatrix* object = static_cast<hkxAnimatedMatrix*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkxAnimatedMatrix_scalar_deleting_destructor(uint32_t flags);

    hkArray<float> m_matrices;      // 0x10
    uint8_t m_hint;                 // 0x20
};

// src: PC_PDB_2019 0x141ab99b0
void* hkxAnimatedMatrix::hkxAnimatedMatrix_scalar_deleting_destructor(uint32_t flags)
{
    this->hkxAnimatedMatrix::~hkxAnimatedMatrix();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141ab99b0

// @f4 0x142aead70
// `dynamic initializer for 'hkxAnimatedMatrixClass''   hkxanimatedmatrixreflection.cpp:61
namespace f4m_142aead80 {
extern unsigned char hkxAnimatedMatrixClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxAnimatedMatrixClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedMatrixClass()
{
    hkClass_ctor(hkxAnimatedMatrixClass_f, "hkxAnimatedMatrix", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkxAnimatedMatrixClass_Members_f, 2, 0, 0, 0, 2);
}
}   // namespace f4m_142aead80

// @f4 0x142aeade0
// `dynamic initializer for 'hkxAnimatedMatrixClass_Members''   hkxanimatedmatrixreflection.cpp:44
namespace f4m_142aeadf0 {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t DAT_143841068;

void init_hkxAnimatedMatrixClass_Members()
{
    DAT_143841068 = hkxAttributeHintEnum;
}
}   // namespace f4m_142aeadf0

// @f4 0x142aeadf0
// `dynamic initializer for 'hkxAnimatedMatrixTypeInfo''   hkxanimatedmatrixreflection.cpp:103
namespace f4m_142aeae00 {

extern uint64_t DAT_145b0ce38;
extern const char* hkxAnimatedMatrixTypeInfo_f;
extern void* DAT_145b0ce30;
extern const char* DAT_145b0ce18;
extern void (*DAT_145b0ce20)();
extern void (*DAT_145b0ce28)();

void* getVtablehkxAnimatedMatrix_f();
void finishLoadedObjecthkxAnimatedMatrix_2();
void cleanupLoadedObjecthkxAnimatedMatrix_2();

// Fills a global class descriptor record.
void init_hkxAnimatedMatrixTypeInfo()
{
    void* parent = getVtablehkxAnimatedMatrix_f();
    DAT_145b0ce38 = 0x28;
    hkxAnimatedMatrixTypeInfo_f = "hkxAnimatedMatrix";
    DAT_145b0ce18 = "!hkxAnimatedMatrix";
    DAT_145b0ce20 = finishLoadedObjecthkxAnimatedMatrix_2;
    DAT_145b0ce28 = cleanupLoadedObjecthkxAnimatedMatrix_2;
    DAT_145b0ce30 = parent;
}

}   // namespace f4m_142aeae00
