#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>

// @f4 0x1425f10f0
// ??0?$checked_array_iterator@PEAVBNetErrorResult@bnet@@@stdext@@QEAA@PEAVBNetErrorResult@bnet@@_K1@Z
namespace f4m_1425f1100 {
struct Triplet {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

Triplet* stdext_checked_array_iterator_ctor(Triplet* result, uint64_t first, uint64_t second, uint64_t third)
{
    result->first = first;
    result->second = second;
    result->third = third;

    if (third > second)
        _invalid_parameter_noinfo_noreturn();

    return result;
}
}   // namespace f4m_1425f1100

// @f4 0x1425f1150
// ??0?$shared_ptr@PEAUHINSTANCE__@@@std@@QEAA@$$T@Z
namespace f4m_1425f1160 {
extern "C" {
    void std_shared_ptr_Resetp(void* self, uint32_t param);
}

struct TargetObject_1425edb90 {
    uint64_t field_0;
    uint64_t field_8;
};

void* std_shared_ptr_ctor(void* self) {
    TargetObject_1425edb90* obj = (TargetObject_1425edb90*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    std_shared_ptr_Resetp(self, 0);
    return self;
}
}   // namespace f4m_1425f1160

// @f4 0x1425f1210
// ??0BNetErrorResult@bnet@@QEAA@AEBV01@@Z
namespace f4m_1425f1220 {
extern "C" void detail_FixedString_Append(void* self, void* src, void* arg);

struct Src_1425f1220 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dst_1425f1220 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" Dst_1425f1220* bnet_BNetErrorResult_ctor(Dst_1425f1220* self, Src_1425f1220* src)
{
    self->unk00 = src->unk00;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    *reinterpret_cast<uint64_t*>(p + 8) = 0;
    *reinterpret_cast<uint8_t*>(p + 0x10) = 0;
    detail_FixedString_Append(p, reinterpret_cast<uint8_t*>(src) + 0x18, reinterpret_cast<void*>(src->unk10));
    return self;
}
}   // namespace f4m_1425f1220

// @f4 0x1425f1250
// ??0BNetErrorResult@bnet@@QEAA@W4BNetError@1@PEBD@Z
namespace f4m_1425f1260 {
extern "C" void detail_FixedString_Append_2(void* self, void* arg);

struct Cls_1425f1260 {
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18;
};

extern "C" Cls_1425f1260* bnet_BNetErrorResult_ctor_2(Cls_1425f1260* self, void* a, void* b)
{
    self->unk00 = a;
    void* p = &self->unk08;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8) = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x10) = 0;
    void* arg = b;
    detail_FixedString_Append_2(p, arg);
    return self;
}
}   // namespace f4m_1425f1260

// @f4 0x1425f16c0
// ??0NetworkLoopArrayAllocator@Network@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425f16d0 {
struct ResourceSlot
{
    uint8_t storage[0xa68];
};

struct ResourceSlots
{
    ResourceSlot slots[20];
};

struct ResourceSet
{
    ResourceSlots resources;
    uint64_t runtimeState;
    uint32_t activeCount;
    uint32_t nextSlot;
    void* owner;
    void* resourceTable;
    void* fallbackResource;
};

ResourceSlots* bnet_ConnectionInfo_ctor(ResourceSlots* destination, const ResourceSlots* source);

ResourceSet* Network_NetworkLoopArrayAllocator_ctor(ResourceSet* destination, const ResourceSet* source)
{
    bnet_ConnectionInfo_ctor(&destination->resources, &source->resources);
    destination->activeCount = source->activeCount;
    destination->nextSlot = source->nextSlot;
    destination->owner = source->owner;
    destination->resourceTable = source->resourceTable;
    destination->fallbackResource = source->fallbackResource;
    return destination;
}
}   // namespace f4m_1425f16d0

// @f4 0x1425f1730
// ??0NetworkLoopArrayAllocator@Network@bnet@@QEAA@AEBVConnectionInfo@2@AEBVBNetOption@2@PEAV?$IDispenser@VJob@bnet@@@2@AEBVOnInternalError@2@AEBVOnInternalTermination@2@@Z
namespace f4m_1425f1740 {
struct Arg2;
struct Object;
struct Arg5;
struct Arg4;

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x1b0];
	unsigned int u1c8;
};

struct Object
{
	char pad00[0xd028];
	unsigned int ud028;
	unsigned int ud02c;
	unsigned __int64 ud030;
	unsigned __int64 ud038;
	unsigned __int64 ud040;
};

struct Arg5
{
	unsigned __int64 u0;
};

struct Arg4
{
	unsigned __int64 u0;
};

void bnet_ConnectionInfo_ctor();

Object* Network_NetworkLoopArrayAllocator_ctor_2(Object* apThis, void*, Arg2* apArg2, unsigned __int64 auiArg3, Arg4* apArg4, Arg5* apArg5)
{
	bnet_ConnectionInfo_ctor();
	apThis->ud028 = apArg2->u14;
	apThis->ud02c = apArg2->u1c8;
	apThis->ud030 = auiArg3;
	apThis->ud038 = apArg5->u0;
	apThis->ud040 = apArg4->u0;
	return apThis;
}
}   // namespace f4m_1425f1740

// @f4 0x1425f18b0
// ??0ThreadAllocator@ThreadContainer@Network@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425f18c0 {
extern "C" void ThreadContainer_ThreadOptions_ctor(void* self, void* src);

extern "C" void* ThreadContainer_ThreadAllocator_ctor(void* self, void* src)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<uint64_t*>(s);
    *reinterpret_cast<uint64_t*>(dst + 8) = *reinterpret_cast<uint64_t*>(s + 8);
    ThreadContainer_ThreadOptions_ctor(dst + 0x10, s + 0x10);
    *reinterpret_cast<uint64_t*>(dst + 0x80) = *reinterpret_cast<uint64_t*>(s + 0x80);
    return self;
}
}   // namespace f4m_1425f18c0

// @f4 0x1425f1900
// ??0ThreadAllocator@ThreadContainer@Network@bnet@@QEAA@P6AXPEAVNetworkLoop@3@@ZPEAV?$Array@VNetworkLoop@bnet@@VNetworkLoopArrayAllocator@Network@2@@_impl@3@AEBVThreadOptions@123@@Z
namespace f4m_1425f1910 {
struct Object;

struct Member10_Object
{
	char data[0x70];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned __int64 u80;
};

void ThreadContainer_ThreadOptions_ctor(void*, unsigned __int64);

Object* ThreadContainer_ThreadAllocator_ctor_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	ThreadContainer_ThreadOptions_ctor(&apThis->k10, auiArg3);
	apThis->u80 = 0;
	return apThis;
}
}   // namespace f4m_1425f1910

// @f4 0x1425f1a10
// ??0ThreadOptions@ThreadContainer@Network@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425f1a20 {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}
}

// bnet::_impl::FixedVector<T, 4, 1, StdAllocator<T> > with 8-byte elements (layout from the PDB of other
// FixedVector instantiations: std::vector base, m_size at 0x18, inline m_buffer at 0x20); operator= is
// named by address.
class FixedVector8_1425f2700 : public std::vector<unsigned __int64, bnet::_impl::StdAllocator<unsigned __int64> >
{
public:
    FixedVector8_1425f2700(const FixedVector8_1425f2700& that) : m_size(0) { impl_FixedVector_op_assign(that); }
    FixedVector8_1425f2700& impl_FixedVector_op_assign(const FixedVector8_1425f2700& that);   // operator=

    unsigned __int64 m_size;                // 0x18
    unsigned char m_buffer[4 * 8];          // 0x20
};

// the same with 4-byte elements
class FixedVector4_1425f2680 : public std::vector<unsigned int, bnet::_impl::StdAllocator<unsigned int> >
{
public:
    FixedVector4_1425f2680(const FixedVector4_1425f2680& that) : m_size(0) { impl_FixedVector_op_assign_2(that); }
    FixedVector4_1425f2680& impl_FixedVector_op_assign_2(const FixedVector4_1425f2680& that);   // operator=

    unsigned __int64 m_size;                // 0x18
    unsigned char m_buffer[4 * 4];          // 0x20
};

struct Pair_1425f1a20
{
    Pair_1425f1a20(const Pair_1425f1a20& src);

    FixedVector8_1425f2700 first;           // 0x00
    FixedVector4_1425f2680 second;          // 0x40
};

Pair_1425f1a20::Pair_1425f1a20(const Pair_1425f1a20& src)
    : first(src.first), second(src.second)
{
}
}   // namespace f4m_1425f1a20

// @f4 0x1425f1ae0
// ??0__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425f1af0 {
extern "C" {
    void impl_Mutex_ctor(void* self);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    uint64_t field_0x38;
};

void* ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor(void* self) {
    TargetObject* obj = (TargetObject*)self;
    impl_Mutex_ctor(self);
    obj->field_0x28 = 0;
    obj->field_0x30 = 0;
    obj->field_0x38 = 0;
    return self;
}
}   // namespace f4m_1425f1af0

// @f4 0x1425f1b10
// ??0__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425f1b20 {
extern "C" {
    void impl_Mutex_ctor(void* self);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    uint64_t field_0x38;
};

void* ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_2(void* self) {
    TargetObject* obj = (TargetObject*)self;
    impl_Mutex_ctor(self);
    obj->field_0x28 = 0;
    obj->field_0x30 = 0;
    obj->field_0x38 = 0;
    return self;
}
}   // namespace f4m_1425f1b20

// @f4 0x1425f1b40
// ??0bad_weak_ptr@std@@QEAA@AEBV01@@Z
namespace f4m_1425f1b50 {
extern "C" __declspec(dllimport) void FUN_142c17e88(void* self, const void* other);
extern "C" uint8_t DAT_14304ca80[];

struct Cls_1425f1b50 {
    void* vftable;
};

extern "C" Cls_1425f1b50* std_bad_weak_ptr_ctor(Cls_1425f1b50* self, const void* other)
{
    FUN_142c17e88(self, other);
    self->vftable = DAT_14304ca80;
    return self;
}
}   // namespace f4m_1425f1b50

// @f4 0x1425f1b70
// ??0bad_weak_ptr@std@@QEAA@PEBD@Z
namespace f4m_1425f1b80 {
extern "C" {
    extern void* DAT_142c17b08;
    extern void* DAT_14304ca80;
}

struct BadWeakPtr_1425f1b80 {
    void* vtable;
};

extern "C" BadWeakPtr_1425f1b80* std_bad_weak_ptr_ctor_2(BadWeakPtr_1425f1b80* self)
{
    typedef void (__stdcall *ExceptionCtor)();
    ExceptionCtor ctor = (ExceptionCtor)DAT_142c17b08;
    ctor();
    self->vtable = &DAT_14304ca80;
    return self;
}
}   // namespace f4m_1425f1b80

// @f4 0x1425f1bb0
// ??1?$Array@VNetworkLoop@bnet@@VNetworkLoopArrayAllocator@Network@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1bc0 {
struct NetworkLoop {
    virtual ~NetworkLoop();
    char m_pad[0xa60];
};

void ConnectionInfo_Server_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

extern void (*DAT_1465a34c0)(void*);

struct NetworkLoopArray {
    char m_storage[0xd048];
    unsigned __int64 m_count;
    NetworkLoop* m_ptr;
    ~NetworkLoopArray()
    {
        eh_vector_destructor_iterator(this, 0xa68, 0x14, ConnectionInfo_Server_dtor);
    }
};

void impl_Array_dtor(NetworkLoopArray self)
{
    NetworkLoop* base = self.m_ptr;
    if (base != 0) {
        unsigned __int64 n = self.m_count;
        if (n != 0) {
            NetworkLoop* p = base;
            do {
                if (p != 0)
                    p->~NetworkLoop();
                p = (NetworkLoop*)((char*)p + 0xd590);
            } while (--n != 0);
        }
        DAT_1465a34c0(base);
    }
    self.m_ptr = 0;
    self.m_count = 0;
}
}   // namespace f4m_1425f1bc0

// @f4 0x1425f1c50
// ??1?$Array@VThread@bnet@@VThreadAllocator@ThreadContainer@Network@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1c60 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_FUN_1425ed7e0
{
    char bytes[0x20];
    ~Elem_FUN_1425ed7e0();
};

struct Base_FUN_1425f25c0
{
    char bytes[0x78];
    ~Base_FUN_1425f25c0();
};

struct EntryBase_1425f1c60
{
    char pad00[0x10];
    Base_FUN_1425f25c0 base;        // 0x10
    ~EntryBase_1425f1c60() {}
};

struct Holder_1425f1c60 : EntryBase_1425f1c60
{
    uint64_t count;                 // 0x88
    Elem_FUN_1425ed7e0* items;      // 0x90

    ~Holder_1425f1c60();
};

Holder_1425f1c60::~Holder_1425f1c60()
{
    Elem_FUN_1425ed7e0* p = items;
    if (p)
    {
        uint64_t n = count;
        if (n)
        {
            Elem_FUN_1425ed7e0* it = p;
            do
            {
                if (it)
                    it->~Elem_FUN_1425ed7e0();
                ++it;
                --n;
            } while (n);
        }
        DAT_1465a34c0(p);
    }
    items = 0;
    count = 0;
}
}   // namespace f4m_1425f1c60

// @f4 0x1425f1ce0
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_9399aef1f3d23d97f9f1ddcffcd7a809>@@@bnet@@UEAA@XZ
namespace f4m_1425f1cf0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f1cf0

// @f4 0x1425f1cf0
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_d7c73fab7dc6a0b97bfa0a1cf0071488>@@@bnet@@UEAA@XZ
namespace f4m_1425f1d00 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor_2(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f1d00

// @f4 0x1425f1d00
// ??1?$Caller@P6AXPEAVNetworkLoop@bnet@@@ZPEAV12@@bnet@@UEAA@XZ
namespace f4m_1425f1d10 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_Caller_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f1d10

// @f4 0x1425f1d10
// ??1?$ConfigurationVariable@H@bnet@@UEAA@XZ
namespace f4m_1425f1d20 {
void impl_OneToManyObserver_dtor();

void bnet_ConfigurationVariable_dtor(void)
{
    impl_OneToManyObserver_dtor();
    return;
}
}   // namespace f4m_1425f1d20

// @f4 0x1425f1d20
// ??1?$FixedString@$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1d30 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1d30

// @f4 0x1425f1d50
// ??1?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1d60 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1d60

// @f4 0x1425f1d80
// ??1?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1d90 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1d90

// @f4 0x1425f1db0
// ??1?$FixedVector@H$03$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1dc0 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void impl_FixedVector_dtor(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1425f1dc0

// @f4 0x1425f1e00
// ??1?$FixedVector@VBNetErrorResult@bnet@@$02$00V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1e10 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_2(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1425f1e10

// @f4 0x1425f1e50
// ??1?$FixedVector@_K$03$00V?$StdAllocator@_K@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1e60 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_3(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1425f1e60

// @f4 0x1425f1ea0
// ??1?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f1eb0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedWString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1eb0

// @f4 0x1425f1ed0
// ??1?$IDispenser@VJob@bnet@@@bnet@@IEAA@XZ
namespace f4m_1425f1ee0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304cbf8[];
}

void bnet_IDispenser_dtor(void* self)
{
    *(void**)self = DAT_14304cbf8;
}
}   // namespace f4m_1425f1ee0

// @f4 0x1425f1ee0
// ??1?$IProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@bnet@@IEAA@XZ
namespace f4m_1425f1ef0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304cb50[];
}

void bnet_IProducerConsumerQueue_dtor(void* self)
{
    *(void**)self = DAT_14304cb50;
}
}   // namespace f4m_1425f1ef0

// @f4 0x1425f1ef0
// ??1?$NetString@$0IA@$00$00@bnet@@QEAA@XZ
namespace f4m_1425f1f00 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425f1f00

// @f4 0x1425f1f20
// ??1?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@MEAA@XZ
namespace f4m_1425f1f30 {
extern void (*DAT_1465a34c0)(void*);
void impl_Mutex_lock(void* lock);
void impl_Mutex_unlock(void* lock);
void impl_OneToManyObservable_RemoveObserver(void* observable, void* observer);

namespace bnet {
class ConfigurationEntry;
namespace _impl {

struct SharedState_1425f1f30 {
    virtual void Destroy(int flags) = 0;
    volatile long refCount;
    int unk0C;
    void* lock;
};

struct LockGuard_1425f1f30 {
    SharedState_1425f1f30* state;
    LockGuard_1425f1f30(SharedState_1425f1f30* s) : state(s) {
        impl_Mutex_lock(&state->lock);
    }
    ~LockGuard_1425f1f30() {
        impl_Mutex_unlock(&state->lock);
    }
};

// src: RTTI 0x1425f1f30
template <typename T>
class OneToManyObserver {
public:
    virtual ~OneToManyObserver() {
        if (state) {
            {
                LockGuard_1425f1f30 guard(state);
                impl_OneToManyObservable_RemoveObserver(observable, this);
            }
            SharedState_1425f1f30* s = state;
            if (_InterlockedDecrement(&s->refCount) <= 0 && s) {
                s->Destroy(0);
                DAT_1465a34c0(s);
            }
        }
    }

    void* observable;
    SharedState_1425f1f30* state;
};

template class OneToManyObserver<ConfigurationEntry>;

} // namespace _impl
} // namespace bnet
}   // namespace f4m_1425f1f30

// @f4 0x1425f1fa0
// ??1?$Optional@K$00@bnet@@QEAA@XZ
namespace f4m_1425f1fb0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425f1fb0

// @f4 0x1425f1fb0
// ??1?$Optional@K@detail@bnet@@QEAA@XZ
namespace f4m_1425f1fc0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void detail_Optional_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425f1fc0

// @f4 0x1425f1fc0
// ??1?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425f1fd0 {
extern char DAT_14304cb50[];
extern void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement_1425f1fd0 { unsigned __int64 fields[8]; };
struct QueueBase_1425f1fd0 { void* vtable; unsigned __int64 field08; ~QueueBase_1425f1fd0() { vtable = DAT_14304cb50; } };
class bnet_ProducerConsumerQueue_dtor : public QueueBase_1425f1fd0 { public: QueueElement_1425f1fd0 elements[2]; ~bnet_ProducerConsumerQueue_dtor(); };
bnet_ProducerConsumerQueue_dtor::~bnet_ProducerConsumerQueue_dtor() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement_1425f1fd0), 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor);
}
}   // namespace f4m_1425f1fd0
