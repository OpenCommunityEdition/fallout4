#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ac2630
// hkAllocateStack<hkMeshVertexBuffer *>   hkmemoryrouter.h:372
namespace f4m_141ac2640 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141ac2640)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141ac2640 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_141ac2640* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_141ac2640* s = reinterpret_cast<StackAlloc_141ac2640*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_141ac2640

// @f4 0x141ac2680
// hkDeallocateStack<hkMeshVertexBuffer *>   hkmemoryrouter.h:385
namespace f4m_141ac2690 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks freed in reverse order of allocation just move the top back.
class hkLifoAllocator {
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void slowBlockFree(void* p, int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkMeshVertexBuffer;

// src: PC_PDB_2019 0x141ac2690
template <typename TYPE>
void hkDeallocateStack(TYPE* ptr, int n)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    a.stack().fastBlockFree(ptr, (n * static_cast<int>(sizeof(TYPE)) + 127) & ~127);
}

template void hkDeallocateStack<hkMeshVertexBuffer*>(hkMeshVertexBuffer** ptr, int n);
}   // namespace f4m_141ac2690

// @f4 0x141ac2870
// hkArray<hkMeshVertexBuffer *,hkContainerHeapAllocator>::~hkArray<hkMeshVertexBuffer *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ac2880 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac2880)

struct hkMemoryAllocator_141ac2880 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ac2880 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ac2880 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac2880*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac2880<Elem_141ac2880>;
}   // namespace f4m_141ac2880

// @f4 0x141ac29a0
// hkRefPtr<hkMeshShape const >::~hkRefPtr<hkMeshShape const >   hkrefptr.inl:61
namespace f4m_141ac29b0 {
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

struct hkRefPtr_141ac29b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ac29b0();
};

hkRefPtr_141ac29b0::~hkRefPtr_141ac29b0() {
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
}   // namespace f4m_141ac29b0

// @f4 0x141ac2a00
// hkRefPtr<hkIndexedTransformSet>::~hkRefPtr<hkIndexedTransformSet>   hkrefptr.inl:61
namespace f4m_141ac2a10 {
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

struct hkRefPtr_141ac2a10 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ac2a10();
};

hkRefPtr_141ac2a10::~hkRefPtr_141ac2a10() {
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
}   // namespace f4m_141ac2a10

// @f4 0x141ac2a70
// hkIndexedTransformSet::operator new   hkindexedtransformset.h:96
namespace f4m_141ac2a80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkIndexedTransformSet : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ac2a80 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkIndexedTransformSet::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ac2a80

// @f4 0x141ac2aa0
// hkMemoryMeshBody::operator delete   hkmemorymeshbody.h:30
namespace f4m_141ac2ab0 {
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

void hkMemoryMeshBody_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ac2ab0

// @f4 0x141ac2af0
// hkMeshBody::operator delete   hkmeshbody.h:60
namespace f4m_141ac2b00 {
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

void hkMeshBody_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ac2b00

// @f4 0x141ac2b40
// hkRefPtr<hkMeshShape const >::operator=   hkrefptr.inl:109
namespace f4m_141ac2b50 {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141ac2b50 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ac2b50
template <>
void hkRefPtr<Obj_141ac2b50>::operator=(Obj_141ac2b50* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ac2b50

// @f4 0x141ac2bd0
// hkRefPtr<hkIndexedTransformSet>::operator=   hkrefptr.inl:109
namespace f4m_141ac2be0 {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141ac2be0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ac2be0
template <>
void hkRefPtr<Obj_141ac2be0>::operator=(Obj_141ac2be0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ac2be0

// @f4 0x141ac2ca0
// hkMemoryMeshBody::`scalar deleting destructor'
namespace f4m_141ac2cb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshBody_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac2cb0(hkObj* self, uint32_t flags) {
    hkMemoryMeshBody_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac2cb0

// @f4 0x141ac2d00
// hkMeshBody::`scalar deleting destructor'
namespace f4m_141ac2d10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac2d10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac2d10

// @f4 0x141ac2d60
// hkArrayBase<hkMeshVertexBuffer *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ac2d70 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ac2d70

// @f4 0x141ac2dc0
// hkArrayBase<hkMeshVertexBuffer *>::_pushBack   hkarray.inl:274
namespace f4m_141ac2dd0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkMeshVertexBuffer;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ac2dd0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkMeshVertexBuffer*>::_pushBack(hkMemoryAllocator& alloc, hkMeshVertexBuffer* const& t);
}   // namespace f4m_141ac2dd0

// @f4 0x141ac2e10
// hkArrayBase<hkMeshVertexBuffer *>::_reserve   hkarray.inl:76
namespace f4m_141ac2e20 {
struct HashSlot_141ac0730;
struct HashTable_141ac0730;

struct HashSlot_141ac2e20
{
    uint32_t value;
};

struct HashTable_141ac2e20
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ac0730*,void*,HashTable_141ac0730*,int,int);

HashSlot_141ac2e20* hkArrayBase_reserve(HashTable_141ac2e20* table, HashSlot_141ac2e20* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ac0730*)slot, key, (HashTable_141ac0730*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ac2e20

// @f4 0x141ac2e60
// hkArrayBase<hkMeshVertexBuffer *>::_setSize   hkarray.inl:310
namespace f4m_141ac2e70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ac2e70 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ac2e70
template <>
void hkArrayBase<Elem_141ac2e70>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ac2e70)));
    }
    m_size = n;
}
}   // namespace f4m_141ac2e70

// @f4 0x141ac2ef0
// hkArray<hkMeshVertexBuffer *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ac2f00 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac2f00)

struct hkMemoryAllocator_141ac2f00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ac2f00 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ac2f00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ac2f00*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ac2f00<Elem_141ac2f00>;
}   // namespace f4m_141ac2f00

// @f4 0x141ac2f50
// hkMemoryMeshBody::completeUpdate   hkmemorymeshbody.h:73
namespace f4m_141ac2f60 {
// Empty stub: returns immediately without touching any state.
void hkMemoryMeshBody_completeUpdate() {
}
}   // namespace f4m_141ac2f60

// @f4 0x141ac2f60
// hkMemoryMeshBody::completeUpdate   hkmemorymeshbody.h:72
namespace f4m_141ac2f70 {
// Empty stub: returns immediately without touching any state.
void hkMemoryMeshBody_completeUpdate_2() {
}
}   // namespace f4m_141ac2f70

// @f4 0x141ac2f70
// hkArrayBase<hkMeshVertexBuffer *>::getCapacity   hkarray.inl:47
namespace f4m_141ac2f80 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141ac2f80

// @f4 0x141ac2f80
// hkIndexedTransformSet::getIndexMappings   hkindexedtransformset.h:126
namespace f4m_141ac2f90 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* hkIndexedTransformSet_getIndexMappings(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_141ac2f90

// @f4 0x141ac2f90
// hkMemoryMeshBody::getIndexMappings   hkmemorymeshbody.h:67
namespace f4m_141ac2fa0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};


void* hkMemoryMeshBody_getIndexMappings(Object* apArg1)
{
    return apArg1->m50->m50;
}
}   // namespace f4m_141ac2fa0

// @f4 0x141ac2fa0
// hkMeshBody::getIndexMappings   hkmeshbody.h:105
namespace f4m_141ac2fb0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexMappings();
};

int BGSActionData::hkMeshBody_getIndexMappings() {
    return 0;
}
}   // namespace f4m_141ac2fb0

// @f4 0x141ac2fb0
// hkMemoryMeshBody::getIndexTransformNames   hkmemorymeshbody.h:65
namespace f4m_141ac2fc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* hkMemoryMeshBody_getIndexTransformNames(Object* apArg1)
{
    return apArg1->m50->m40;
}
}   // namespace f4m_141ac2fc0

// @f4 0x141ac2fc0
// hkMeshBody::getIndexTransformNames   hkmeshbody.h:103
namespace f4m_141ac2fd0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexTransformNames();
};

int BGSActionData::hkMeshBody_getIndexTransformNames() {
    return 0;
}
}   // namespace f4m_141ac2fd0

// @f4 0x141ac2fd0
// hkMemoryMeshBody::getIndexTransformsOrder   hkmemorymeshbody.h:63
namespace f4m_141ac2fe0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* hkMemoryMeshBody_getIndexTransformsOrder(Object* apArg1)
{
    return apArg1->m50->m30;
}
}   // namespace f4m_141ac2fe0

// @f4 0x141ac2fe0
// hkMeshBody::getIndexTransformsOrder   hkmeshbody.h:101
namespace f4m_141ac2ff0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getIndexTransformsOrder();
};

int BGSActionData::hkMeshBody_getIndexTransformsOrder() {
    return 0;
}
}   // namespace f4m_141ac2ff0

// @f4 0x141ac2ff0
// hkMemoryMeshBody::getIndexedInverseTransforms   hkmemorymeshbody.h:60
namespace f4m_141ac3000 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void hkIndexedTransformSet_getInverseMatrices(void*);

void hkMemoryMeshBody_getIndexedInverseTransforms(Object* apArg1)
{
    hkIndexedTransformSet_getInverseMatrices(apArg1->m50);
}
}   // namespace f4m_141ac3000

// @f4 0x141ac3000
// hkMemoryMeshBody::getIndexedTransforms   hkmemorymeshbody.h:58
namespace f4m_141ac3010 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void hkIndexedTransformSet_getMatrices(void*);

void hkMemoryMeshBody_getIndexedTransforms(Object* apArg1)
{
    hkIndexedTransformSet_getMatrices(apArg1->m50);
}
}   // namespace f4m_141ac3010

// @f4 0x141ac3010
// hkMemoryMeshBody::getMeshShape   hkmemorymeshbody.h:39
namespace f4m_141ac3020 {
struct Obj_141ac3020
{
    char pad[88];
    void* f;
    void* hkMemoryMeshBody_getMeshShape();
};

void* Obj_141ac3020::hkMemoryMeshBody_getMeshShape()
{
    return f;
}
}   // namespace f4m_141ac3020

// @f4 0x141ac3020
// hkMemoryMeshBody::getName   hkmemorymeshbody.h:75
namespace f4m_141ac3030 {
struct UnkObject_141ac3030 {
    uint8_t unk00[0x70];
    uint64_t unk70;
};

uint64_t hkMemoryMeshBody_getName(UnkObject_141ac3030* obj)
{
    return obj->unk70 & ~1ull;
}
}   // namespace f4m_141ac3030

// @f4 0x141ac3030
// hkMeshBody::getName   hkmeshbody.h:122
namespace f4m_141ac3040 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getName();
};

int BGSActionData::hkMeshBody_getName() {
    return 0;
}
}   // namespace f4m_141ac3040

// @f4 0x141ac3040
// hkMemoryMeshBody::getNumIndexMappings   hkmemorymeshbody.h:69
namespace f4m_141ac3050 {
struct Inner_141ac3050 {
    char pad00[0x58];
    uint32_t value;
};

struct Outer_141ac3050 {
    char pad00[0x50];
    Inner_141ac3050* inner;
};

uint32_t hkMemoryMeshBody_getNumIndexMappings(Outer_141ac3050* object)
{
    Inner_141ac3050* inner = object->inner;
    if (inner == 0)
        return 0;
    return inner->value;
}
}   // namespace f4m_141ac3050

// @f4 0x141ac3050
// hkMeshBody::getNumIndexMappings   hkmeshbody.h:107
namespace f4m_141ac3060 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshBody_getNumIndexMappings();
};

int BGSActionData::hkMeshBody_getNumIndexMappings() {
    return 0;
}
}   // namespace f4m_141ac3060

// @f4 0x141ac3060
// hkMemoryMeshBody::getNumIndexedTransforms   hkmemorymeshbody.h:54
namespace f4m_141ac3070 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkIndexedTransformSet
{
    uint8_t unknown000[0x18];
    uint32_t count;
};

struct hkMemoryMeshBody
{
    uint8_t unknown000[0x50];
    hkIndexedTransformSet* transformSet;
};

int hkMemoryMeshBody_getNumIndexedTransforms(hkMemoryMeshBody* const object)
{
    hkIndexedTransformSet* transformSet = object->transformSet;
    if (transformSet != nullptr)
    {
        return transformSet->count;
    }
    return 0;
}
}   // namespace f4m_141ac3070

// @f4 0x141ac3070
// hkArrayBase<hkMeshVertexBuffer *>::getSize   hkarray.inl:41
namespace f4m_141ac3080 {
// src: PC_PDB_2019 0x141ac3080  int hkArrayBase<hkMeshVertexBuffer*>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_141ac3080

// @f4 0x141ac3080
// hkMemoryMeshBody::getTransform   hkmemorymeshbody.h:42
namespace f4m_141ac3090 {
struct SourceData {
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
};

void hkMemoryMeshBody_getTransform(SourceData* source, __m128* destination)
{
    destination[0] = source->unknown010;
    destination[1] = source->unknown020;
    destination[2] = source->unknown030;
    destination[3] = source->unknown040;
}
}   // namespace f4m_141ac3090

// @f4 0x141ac30a0
// hkMemoryMeshBody::getVertexBuffer   hkmemorymeshbody.h:51
namespace f4m_141ac30b0 {
// src: PC_PDB_2019 0x141ac30b0
// hkMemoryMeshBody::getVertexBuffer

class hkMeshVertexBuffer;
class hkIndexedTransformSet;
class hkMeshShape;

struct hkMatrix4f
{
    float m_values[16];
};

template <class T>
class hkRefPtr
{
private:
    T* m_p;
};

template <class T, class A>
class hkArray
{
public:
    T& operator[](int index)
    {
        return m_data[index];
    }

private:
    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

struct hkContainerHeapAllocator
{
};

class hkMeshBody
{
public:
    virtual ~hkMeshBody();

private:
    void* m_userData;           // 0x08
};

class hkMemoryMeshBody : public hkMeshBody
{
public:
    virtual void reservedSlot();
    virtual hkMeshVertexBuffer* getVertexBuffer(int sectionIndex);

private:
    hkMatrix4f m_transform;                                                 // 0x10
    hkRefPtr<hkIndexedTransformSet> m_transformSet;                         // 0x50
    hkRefPtr<const hkMeshShape> m_shape;                                    // 0x58
    hkArray<hkMeshVertexBuffer*, hkContainerHeapAllocator> m_vertexBuffers; // 0x60
};

hkMeshVertexBuffer* hkMemoryMeshBody::getVertexBuffer(int sectionIndex)
{
    return m_vertexBuffers[sectionIndex];
}
}   // namespace f4m_141ac30b0

// @f4 0x141ac30b0
// hkArrayBase<hkMeshVertexBuffer *>::indexOf   hkarray.inl:236
namespace f4m_141ac30c0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int hkArrayBase_indexOf(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& value, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == value)
            return i;
    }
    return -1;
}
}   // namespace f4m_141ac30c0

// @f4 0x141ac30f0
// hkArray<hkMeshVertexBuffer *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141ac3100 {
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
}   // namespace f4m_141ac3100

// @f4 0x141ac3150
// hkMemoryMeshBody::setIndexedTransforms   hkmemorymeshbody.h:56
namespace f4m_141ac3160 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void hkIndexedTransformSet_setMatrices(void*);

void hkMemoryMeshBody_setIndexedTransforms(Object* apArg1)
{
    hkIndexedTransformSet_setMatrices(apArg1->m50);
}
}   // namespace f4m_141ac3160

// @f4 0x141ac3160
// hkMemoryMeshBody::setName   hkmemorymeshbody.h:76
namespace f4m_141ac3170 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void hkStringPtr_op_assign(void*);

void hkMemoryMeshBody_setName(Object* apArg1)
{
    hkStringPtr_op_assign(&apArg1->m70);
}
}   // namespace f4m_141ac3170

// @f4 0x141ac3170
// hkMeshBody::setName   hkmeshbody.h:125
namespace f4m_141ac3180 {
// Empty stub: returns immediately without touching any state.
void hkMeshBody_setName() {
}
}   // namespace f4m_141ac3180

// @f4 0x141ac3180
// hkMemoryMeshBody::setPickingData   hkmemorymeshbody.h:48
namespace f4m_141ac3190 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemoryMeshBody_setPickingData(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141ac3190

// @f4 0x141ac3190
// hkMeshBody::setPickingData   hkmeshbody.h:111
namespace f4m_141ac31a0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMeshBody_setPickingData(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141ac31a0

// @f4 0x141ac31a0
// hkArray<hkMeshVertexBuffer *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141ac31b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141ac31b0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141ac31b0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ac31b0
template <>
void hkArray<Elem_141ac31b0, Alloc_141ac31b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ac31b0::get(), this, newCap, static_cast<int>(sizeof(Elem_141ac31b0)));
    }
    m_size = n;
}
}   // namespace f4m_141ac31b0

// @f4 0x141ac3200
// hkMemoryMeshBody::setTransform   hkmemorymeshbody.h:45
namespace f4m_141ac3210 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkTransformf
{
    __m128 data[4];
};

class hkSimpleLocalFrame
{
public:
    uint8_t base[0x10];
    hkTransformf m_transform;
    uint8_t unknown050[0x30];
};

void hkMemoryMeshBody_setTransform(hkSimpleLocalFrame* object, const hkTransformf& transform)
{
    object->m_transform = transform;
}
}   // namespace f4m_141ac3210

// @f4 0x141ac3220
// hkRefPtr<hkMeshShape const >::val   hkrefptr.inl:127
namespace f4m_141ac3230 {
// src: PC_PDB_2019 0x141ac3230  
struct hkRefPtr_val
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkRefPtr_val::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141ac3230

// @f4 0x141ac3230
// hkRefPtr<hkIndexedTransformSet>::val   hkrefptr.inl:127
namespace f4m_141ac3240 {
// src: PC_PDB_2019 0x141ac3240  
struct hkRefPtr_val_2
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkRefPtr_val_2::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141ac3240

// @f4 0x141ac3240
// hkLocalArray<hkMeshVertexBuffer *>::wasReallocated   hklocalarray.h:48
namespace f4m_141ac3250 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkLocalArray_wasReallocated(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace f4m_141ac3250
