#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>
#include <cstdint>
#include <new>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <vector>

// @f4 0x142620c30
// ??$Create@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$St
namespace f4m_142620c40 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_142620c40

// @f4 0x142620c60
// ??$Create@VUgcPagedContentListResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUgcPagedContentListResult@bnet@@@2@PEAVUgcPagedContentListResult@2@@Z
namespace f4m_142620c70 {
struct CallbackRecord;
void impl_Memory_Deleter_2(CallbackRecord* record);

typedef std::unique_ptr<CallbackRecord, void (*)(CallbackRecord*)> CallbackRecordPtr;

CallbackRecordPtr impl_UniquePtrFactory_Create_2(CallbackRecord* record)
{
    return CallbackRecordPtr(record, impl_Memory_Deleter_2);
}
}   // namespace f4m_142620c70

// @f4 0x142620cb0
// ??$Delete@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcConten
namespace f4m_142620cc0 {
struct Resource;

void impl_FixedVector_dtor(Resource* resource);

// Imported memory release routine.
extern void (*DAT_1465a34c0)(void* memory);

// Releases what the resource holds, then frees the resource itself.
void impl_Memory_Delete(Resource* resource)
{
    if (resource)
    {
        impl_FixedVector_dtor(resource);
        DAT_1465a34c0(resource);
    }
}
}   // namespace f4m_142620cc0

// @f4 0x142620ce0
// ??$Delete@VUgcPagedContentListResult@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcPagedContentListResult@2@@Z
namespace f4m_142620cf0 {
extern "C" void* DAT_1465a34c0;

struct FUN_142620cf0_Struct {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" void impl_Memory_Delete_2(FUN_142620cf0_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void (*callback)(void*) = self->unk08;
    if (callback != nullptr) {
        callback(self->unk00);
    }
    self->unk00 = nullptr;
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_142620cf0

// @f4 0x142620d20
// ??$Deleter@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAXPEAV?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcConte
namespace f4m_142620d30 {
extern void* DAT_1465a34c0;

void impl_FixedVector_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        impl_FixedVector_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142620d30

// @f4 0x142620d50
// ??$Deleter@VUgcPagedContentListResult@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcPagedContentListResult@2@@Z
namespace f4m_142620d60 {
extern "C" void* DAT_1465a34c0;

struct FUN_142620cf0_Struct {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" void impl_Memory_Deleter_2(FUN_142620cf0_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void (*callback)(void*) = self->unk08;
    if (callback != nullptr) {
        callback(self->unk00);
    }
    self->unk00 = nullptr;
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_142620d60

// @f4 0x142620d90
// ??$New@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bn
namespace f4m_142620da0 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x12bd00-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x12bd00);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142620da0

// @f4 0x142620dd0
// ??$New@VUgcPagedContentListResult@bnet@@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@2@AEA_KAEA_KAEA_K@Memory@_impl@bnet@@SAPEAVUgcPag
namespace f4m_142620de0 {
extern void* (*impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Pair2 {
    void* a; void* b;
    Pair2(Pair2& o) : a(o.a), b(o.b) { o.a = 0; o.b = 0; }
};

// src: reasoned
class Node28 {
public:
    Pair2 head;
    void* v0;
    void* v1;
    void* v2;
    Node28(Pair2& h, void* x, void* y, void* z) : head(h), v0(x), v1(y), v2(z) {}
    static void* operator new(size_t size) throw() { return impl_Memory_s_allocator(size); }
};

// src: reasoned
Node28* impl_Memory_New_2(Pair2* h, void** x, void** y, void** z) throw() {
    return new Node28(*h, *x, *y, *z);
}
}   // namespace f4m_142620de0

// @f4 0x142620ed0
// ??$PlacementDelete@VMediaImageFile@bnet@@@Memory@_impl@bnet@@SAXPEAVMediaImageFile@2@@Z
namespace f4m_142620ee0 {
struct OwnedBlock_142620ee0
{
    void* data;       
    void* unk08;      
    void* unk10;      
};

extern void (*DAT_1465a34c0)(void*);

void impl_Memory_PlacementDelete(OwnedBlock_142620ee0* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            DAT_1465a34c0(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_142620ee0

// @f4 0x142620fa0
// ??$SetData@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VUgcPagedContentListR
namespace f4m_142620fb0 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142620fb0 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142620fb0 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142620fb0 inner;         // 0x18
};

void bnet_Callback_SetData(Outer142620fb0* self, Inner142620fb0* other)
{
    self->hasValue = true;

    Inner142620fb0& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142620fb0* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_142620fb0

// @f4 0x142620ff0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@
namespace f4m_142621000 {
namespace bnet {

class BaseTarget_142621000 {};
class DerivedSource_142621000 : public BaseTarget_142621000 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142621000> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142621000>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142621000*))
{
    bnet::UniquePtr<bnet::DerivedSource_142621000> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142621000>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142621000>(static_cast<bnet::BaseTarget_142621000*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142621000

// @f4 0x142621020
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$
namespace f4m_142621030 {
extern const char impl_Memory_Deleter_3[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_3, key, 0);
    return self;
}
}   // namespace f4m_142621030

// @f4 0x142621110
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVMediaImage@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VMediaImage@bnet@@@_impl@bnet@@@0@U_Nonscalar_ptr
namespace f4m_142621120 {
extern void (*DAT_1465a34c0)(void*);
void std_vector_Tidy(void* self);
void std_vector_clear(void* self);

struct RawVec142621120
{
	void* m_begin;
	void* m_end;
	void* m_cap;

	__forceinline void Tidy()
	{
		if (m_begin) {
			DAT_1465a34c0(m_begin);
			m_begin = nullptr;
			m_end = nullptr;
			m_cap = nullptr;
		}
	}
};

struct Vec142621120 : RawVec142621120
{
	__forceinline ~Vec142621120() { Tidy(); }
};

struct Entry142621120
{
	RawVec142621120 data;
	char body[0x178 - sizeof(RawVec142621120)];
};

struct TableBase142621120
{
	__forceinline ~TableBase142621120() { std_vector_Tidy(this); }
};

struct Table142621120 : TableBase142621120
{
	void* first;
	void* last;
	char pad10[0x8];
	uint64_t count;
	Entry142621120 entries[1];

	__forceinline ~Table142621120()
	{
		if (first == last) {
			for (uint64_t i = 0; i < count; ++i)
				entries[i].data.Tidy();
		} else {
			std_vector_clear(this);
		}
		count = 0;
	}
};

struct Record142621120
{
	Vec142621120 data;
	char head[0x68 - sizeof(RawVec142621120)];
	Table142621120 table;
	char tail[0x4f0 - 0x68 - sizeof(Table142621120)];
	__forceinline ~Record142621120() {}
};

// src: PC_PDB_2019 0x142621120
void std_Destroy_range(Record142621120* first, Record142621120* last)
{
	for (; first != last; ++first) {
		if (first)
			first->~Record142621120();
	}
}
}   // namespace f4m_142621120

// @f4 0x142621360
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVPrice@VCCS@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@bnet@@@0@U_Nonscalar_ptr
namespace f4m_142621370 {
extern void (*DAT_1465a34c0)(void* allocation);

struct BufferStorage
{
    ~BufferStorage() throw() // Q14: The buffer release is nonthrowing.
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* begin;
    void* end;
    void* capacity;
};

struct InlineItem;
struct InlineItemStorage;
struct ItemStorage;

void impl_FixedVector_ClearStaticBuffer(InlineItemStorage* storage, InlineItem* first, InlineItem* last);
void std_vector_Destroy(ItemStorage* storage, InlineItem* first, InlineItem* last);

struct ItemStorage
{
    ~ItemStorage()
    {
        if (first)
        {
            std_vector_Destroy(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    InlineItem* first;
    InlineItem* last;
    InlineItem* limit;
};

struct InlineItemStorage : ItemStorage
{
    ~InlineItemStorage()
    {
        InlineItem* begin = first;
        InlineItem* end = last;
        if (begin == end)
            impl_FixedVector_ClearStaticBuffer(this, begin, end);
        else
        {
            std_vector_Destroy(this, begin, end);
            last = first;
        }
        inlineCount = 0;
    }

    size_t inlineCount;
    uint64_t inlineStorage[0x4F8 / sizeof(uint64_t)];
};

struct OptionalBuffers
{
    BufferStorage firstBuffer;
    char pad18[0x18];
    BufferStorage secondBuffer;
    char pad48[0x20];
    BufferStorage thirdBuffer;
    char pad80[0x58];
};

template <class T>
struct OptionalStorage
{
    ~OptionalStorage()
    {
        if (engaged)
        {
            reinterpret_cast<T*>(storage)->~T();
            engaged = false;
        }
    }

    uint64_t storage[sizeof(T) / sizeof(uint64_t)];
    bool engaged;
};

struct RangeElement
{
    char pad00[0x20];
    BufferStorage buffer;
    char pad38[0xE0];
    InlineItemStorage items;
    OptionalStorage<OptionalBuffers> optionalBuffers;
};

void std_Destroy_range_2(RangeElement* first, RangeElement* last)
{
    for (; first != last; ++first)
    {
        if (first)
            first->~RangeElement();
    }
}
}   // namespace f4m_142621370

// @f4 0x1426214c0
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcContent@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@@0@@Z
namespace f4m_1426214d0 {
typedef uint8_t SlotStorageBFE0[0xbfe0];
extern void bnet_UgcContent_dtor(SlotStorageBFE0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStrideBFE0(SlotStorageBFE0* begin, SlotStorageBFE0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcContent_dtor(begin);
        }
    }
}
}   // namespace f4m_1426214d0

// @f4 0x142621500
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcContent@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcContent@bnet@@@_impl@bnet@@@0@U_Nonscalar_ptr
namespace f4m_142621510 {
typedef uint8_t SlotStorageBFE0[0xbfe0];
extern void bnet_UgcContent_dtor(SlotStorageBFE0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStrideBFE0_142621510(SlotStorageBFE0* begin, SlotStorageBFE0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcContent_dtor(begin);
        }
    }
}
}   // namespace f4m_142621510

// @f4 0x142621540
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcReleaseNote@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@@0@@Z
namespace f4m_142621550 {
typedef uint8_t SlotStorage330[0x330];
extern void bnet_UgcReleaseNote_dtor(SlotStorage330*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride330(SlotStorage330* begin, SlotStorage330* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcReleaseNote_dtor(begin);
        }
    }
}
}   // namespace f4m_142621550

// @f4 0x142621580
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVUgcReleaseNote@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@bnet@@@0@U_N
namespace f4m_142621590 {
typedef uint8_t SlotStorage330[0x330];
extern void bnet_UgcReleaseNote_dtor(SlotStorage330*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride330_142621590(SlotStorage330* begin, SlotStorage330* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcReleaseNote_dtor(begin);
        }
    }
}
}   // namespace f4m_142621590

// @f4 0x142621640
// ??$_Fn@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@VMediaImageFile@3@@_Alloc_destroy@std@@SAXHAEAV?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@PEAVMediaImageFile@4@@Z
namespace f4m_142621650 {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void std_Alloc_destroy_Fn(void* object, void* context, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace f4m_142621650

// @f4 0x142621870
// ??$destroy@VMediaImageFile@bnet@@@?$_Wrap_alloc@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@@std@@QEAAXPEAVMediaImageFile@bnet@@@Z
namespace f4m_142621880 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_Wrap_alloc_destroy(void* userData, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace f4m_142621880

// @f4 0x1426218a0
// ??$destroy@VMediaImageFile@bnet@@@?$allocator_traits@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@PEAVMediaImageFile@4@@Z
namespace f4m_1426218b0 {
extern void* DAT_1465a34c0;

void std_allocator_traits_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_1426218b0

// @f4 0x142621a30
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@
namespace f4m_142621a40 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142625850;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142625850* self, size_t cap);
void std_vector_push_back(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_push_back(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                impl_FixedVector_CopyStaticToDynamic(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void impl_JsonBuilder_ctor(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142623100 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_142621a40 {};
}
class HttpResponseInfo;
class UgcPagedContentListResult;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_142625850 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcPagedContentListResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142623100*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142621a40

// @f4 0x142621ed0
// ??1?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142621ee0 {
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
}   // namespace f4m_142621ee0

// @f4 0x142621f00
// ??1?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142621f10 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142621f10

// @f4 0x142621f30
// ??1?$FixedString@$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142621f40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor_3(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142621f40

// @f4 0x142621f60
// ??1?$FixedString@$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142621f70 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor_4(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142621f70

// @f4 0x142621f90
// ??1?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142621fa0 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine

struct Buffer_142621fa0
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10
};

// Frees the buffer's memory through the free routine and clears it.
void impl_FixedString_dtor_5(Buffer_142621fa0* buffer)
{
    if (buffer->data)
    {
        DAT_1465a34c0(buffer->data);
        buffer->data = 0;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}
}   // namespace f4m_142621fa0

// @f4 0x142621fc0
// ??1?$FixedString@D$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142621fd0 {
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
}   // namespace f4m_142621fd0

// @f4 0x142621ff0
// ??1?$FixedString@D$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142622000 {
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
}   // namespace f4m_142622000

// @f4 0x142622020
// ??1?$FixedString@D$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142622030 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_3(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142622030

// @f4 0x142622050
// ??1?$FixedString@D$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142622060 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_4(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142622060

// @f4 0x142622080
// ??1?$FixedString@D$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142622090 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_5(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142622090

// @f4 0x1426220b0
// ??1?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAA@XZ
namespace f4m_1426220c0 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
struct Element;
void impl_FixedVector_ClearStaticBuffer(HeapVector* self, Element* first, Element* last);
void std_vector_Destroy(HeapVector* self, Element* first, Element* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            std_vector_Destroy(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Element* first;
    Element* last;
    Element* limit;
};

struct Ctx
{
    __forceinline ~Ctx()
    {
        Element* first = heap.first;
        Element* last = heap.last;
        if (first == last)
            impl_FixedVector_ClearStaticBuffer(&heap, first, last);
        else
        {
            std_vector_Destroy(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void impl_FixedVector_dtor_2(Ctx* self)
{
    self->~Ctx();
}

}   // namespace f4m_1426220c0

// @f4 0x142622130
// ??1?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142622140 {
struct FUN_142622140_State;
struct FUN_142622140_Slot
{
    void* value;
};

struct Alloc_142622140
{
};

void impl_FixedVector_ClearStaticBuffer_2(FUN_142622140_State* state);
void std_Destroy_range(void* first, void* last, void* out, Alloc_142622140 alloc);
extern void (*DAT_1465a34c0)(void* value);

// The block of elements; freed with whatever is still in it.
struct ElementBlock
{
    void* first;
    void* last;
    void* unk10;

    ~ElementBlock()
    {
        if (first != nullptr)
        {
            FUN_142622140_Slot out;
            Alloc_142622140 alloc;
            std_Destroy_range(first, last, &out, alloc);
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            unk10 = nullptr;
        }
    }
};

struct FUN_142622140_State : ElementBlock
{
    void* unk18;

    ~FUN_142622140_State();
};

FUN_142622140_State::~FUN_142622140_State()
{
    if (first == last)
    {
        impl_FixedVector_ClearStaticBuffer_2(this);
    }
    else
    {
        FUN_142622140_Slot out;
        Alloc_142622140 alloc;
        std_Destroy_range(first, last, &out, alloc);
        last = first;
    }
    unk18 = nullptr;
}
}   // namespace f4m_142622140

// @f4 0x1426221c0
// ??1?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1426221d0 {
struct ElementHeapStorage;
void std_vector_Tidy(ElementHeapStorage*);
struct ElementHeapStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~ElementHeapStorage() { std_vector_Tidy(this); }
};

struct ElementContainer {
    ElementHeapStorage heap;
    size_t inlineSize;
    ~ElementContainer();
};
void ClearElementResources(ElementContainer*);
void std_vector_clear(ElementContainer*);

// src: reasoned from inline and heap element destruction followed by storage release
ElementContainer::~ElementContainer() {
    if (heap.begin == heap.end)
        ClearElementResources(this);
    else
        std_vector_clear(this);
    inlineSize = 0;
}
}   // namespace f4m_1426221d0

// @f4 0x142622200
// ??1?$FixedVector@VMediaLink@bnet@@$09$00V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142622210 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
struct _Elem_142623e80;
void impl_FixedVector_ClearStaticBuffer_3(HeapVector* self);
void DestroyRange_142623e80(HeapVector* self, _Elem_142623e80* first, _Elem_142623e80* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DestroyRange_142623e80(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    _Elem_142623e80* first;
    _Elem_142623e80* last;
    _Elem_142623e80* limit;
};

struct FixedVectorMediaLink
{
    __forceinline ~FixedVectorMediaLink()
    {
        _Elem_142623e80* first = heap.first;
        _Elem_142623e80* last = heap.last;
        if (first == last)
            impl_FixedVector_ClearStaticBuffer_3(&heap);
        else
        {
            DestroyRange_142623e80(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void impl_FixedVector_dtor_3(FixedVectorMediaLink* self)
{
    self->~FixedVectorMediaLink();
}

}   // namespace f4m_142622210

// @f4 0x142622280
// ??1?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAA@XZ
namespace f4m_142622290 {
struct FUN_142622140_State;
struct FUN_142622140_Slot
{
    void* value;
};

struct Alloc_142622140
{
};

void impl_FixedVector_ClearStaticBuffer_4(FUN_142622140_State* state);
void std_Destroy_range_2(void* first, void* last, void* out, Alloc_142622140 alloc);
extern void (*DAT_1465a34c0)(void* value);

// The block of elements; freed with whatever is still in it.
struct ElementBlock
{
    void* first;
    void* last;
    void* unk10;

    ~ElementBlock()
    {
        if (first != nullptr)
        {
            FUN_142622140_Slot out;
            Alloc_142622140 alloc;
            std_Destroy_range_2(first, last, &out, alloc);
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            unk10 = nullptr;
        }
    }
};

struct FUN_142622140_State : ElementBlock
{
    void* unk18;

    ~FUN_142622140_State();
};

FUN_142622140_State::~FUN_142622140_State()
{
    if (first == last)
    {
        impl_FixedVector_ClearStaticBuffer_4(this);
    }
    else
    {
        FUN_142622140_Slot out;
        Alloc_142622140 alloc;
        std_Destroy_range_2(first, last, &out, alloc);
        last = first;
    }
    unk18 = nullptr;
}
}   // namespace f4m_142622290

// @f4 0x142622310
// ??1?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142622320 {

extern void (*DAT_1465a34c0)(void*);

struct Record;
void bnet_UgcContent_dtor(Record* element);
struct HeapVector;
void impl_FixedVector_clear(HeapVector* self);

struct Record
{
    ~Record() { bnet_UgcContent_dtor(this); }

    char data[0xbfe0];
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            Record* const end = last;
            for (Record* item = first; item != end; ++item)
            {
                if (item)
                    item->~Record();
            }
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Record* first;
    Record* last;
    Record* limit;
};

struct RecordHolder
{
    __forceinline ~RecordHolder() { impl_FixedVector_clear(&records); }

    HeapVector records;
};

void impl_FixedVector_dtor(RecordHolder* self)
{
    self->~RecordHolder();
}

}   // namespace f4m_142622320

// @f4 0x142622390
// ??1?$FixedVector@VUgcReleaseNote@bnet@@$09$00V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1426223a0 {
extern "C" void impl_FixedVector_clear_2(void* self);
extern "C" void bnet_UgcReleaseNote_dtor(void* self);
extern "C" void (*DAT_1465a34c0)(void*);

struct Container_1426223a0 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void impl_FixedVector_dtor_4(Container_1426223a0* self)
{
    impl_FixedVector_clear_2(self);
    uint8_t* begin = self->begin;
    if (begin != nullptr) {
        uint8_t* end = self->end;
        while (begin != end) {
            if (begin != nullptr) {
                bnet_UgcReleaseNote_dtor(begin);
            }
            begin += 0x330;
        }
        DAT_1465a34c0(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1426223a0

// @f4 0x142622400
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142622410 {
struct Member_142622410 {
    ~Member_142622410();   // 0x14260c2a0
};

struct Base_142622410 {
    virtual ~Base_142622410();   // 0x14260c030
};

struct HttpRequest_142622410 : public Base_142622410 {
    char unk08[0x215d0];
    Member_142622410 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142622410();
};

// src: PDB 1.10.155
HttpRequest_142622410::~HttpRequest_142622410() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142622410

// @f4 0x142622460
// ??1?$Optional@VInfo@Currency@VCCS@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_142622470 {
extern "C" {
    void Currency_Info_dtor(void* self);
}

struct TargetObject {
    uint8_t unk000[0xd8];
    uint8_t flag_d8;
};

void bnet_Optional_dtor(TargetObject* self) {
    if (self->flag_d8 != 0) {
        Currency_Info_dtor(self);
        self->flag_d8 = 0;
    }
}
}   // namespace f4m_142622470

// @f4 0x142622490
// ??1?$Optional@VInfo@Currency@VCCS@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_1426224a0 {
extern "C" {
    void Currency_Info_dtor(void* self);
}

struct TargetObject {
    uint8_t unk000[0xd8];
    uint8_t flag_d8;
};

void detail_Optional_dtor(TargetObject* self) {
    if (self->flag_d8 != 0) {
        Currency_Info_dtor(self);
        self->flag_d8 = 0;
    }
}
}   // namespace f4m_1426224a0

// @f4 0x1426224c0
// ??1?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@QEAA@XZ
namespace f4m_1426224d0 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_1426224d0

// @f4 0x142622500
// ??1?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142622510 {
// Storage whose first pointer is released here.  The three pointers are
// cleared once the block has been handed back.
struct Block
{
    void* data;
    void* end;
    void* capacity;
};

// One-byte value handed to the release helper by address and by value.
struct FlagByte
{
    uint8_t value;
    FlagByte() {}
};

extern void std_Destroy_range(void* data, void* end, uint8_t* flag, uint8_t value);
extern void (*DAT_1465a34c0)(void* data);

void std_vector_dtor_2(Block* block)
{
    if (block->data)
    {
        FlagByte flag;
        std_Destroy_range(block->data, block->end, &flag.value, flag.value);
        DAT_1465a34c0(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}
}   // namespace f4m_142622510

// @f4 0x142622550
// ??1?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142622560 {
void std_vector_Tidy();

void std_vector_dtor_3(void)
{
    std_vector_Tidy();
    return;
}
}   // namespace f4m_142622560

// @f4 0x142622560
// ??1?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142622570 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy_2(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor_4(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_2(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142622570

// @f4 0x1426225a0
// ??1?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QEAA@XZ
namespace f4m_1426225b0 {
extern void (*DAT_1465a34c0)(void* block); // frees vector storage

// The vector's (empty) allocator and the pointer-category tag.
struct Allocator_1426225b0
{
};

struct Tag_1426225b0
{
};

void std_Destroy_range_2(void* first, void* last, Allocator_1426225b0& allocator, Tag_1426225b0 tag); // destroy range

// A std::vector-shaped buffer.
struct Vector_1426225b0
{
    void std_vector_dtor_5(); // tidy

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

void Vector_1426225b0::std_vector_dtor_5()
{
    if (first)
    {
        Allocator_1426225b0 allocator;
        Tag_1426225b0 tag;
        std_Destroy_range_2(first, last, allocator, tag);
        DAT_1465a34c0(first);
        first = NULL;
        last = NULL;
        end = NULL;
    }
}
}   // namespace f4m_1426225b0

// @f4 0x1426225f0
// ??1?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142622600 {
// src: reasoned name -- destroys the elements of a large-object array holder,
// releases its storage through the registered allocator callback, then clears it.
void bnet_UgcContent_dtor(void* object);

typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

struct Element {
    char bytes[0xbfe0];
};

class ObjectArrayHolder {
public:
    void* object;
    void* field08;
    void* field10;

    void release();
};

void ObjectArrayHolder::release()
{
    if (this->object) {
        Element* p = static_cast<Element*>(this->object);
        Element* end = static_cast<Element*>(this->field08);
        for (; p != end; ++p) {
            if (p) bnet_UgcContent_dtor(p);
        }
        DAT_1465a34c0(this->object);
        this->object = nullptr;
        this->field08 = nullptr;
        this->field10 = nullptr;
    }
}
}   // namespace f4m_142622600

// @f4 0x142622660
// ??1?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_142622670 {
struct Record;

struct RecordStorage
{
    unsigned char* begin;
    unsigned char* end;
    unsigned char* capacityEnd;
};

void bnet_UgcReleaseNote_dtor(Record* record);
extern void (*DAT_1465a34c0)(void* buffer);

void std_vector_dtor_6(RecordStorage* storage)
{
    if (storage->begin)
    {
        const size_t recordSize = 0x330;
        unsigned char* end = storage->end;
        for (unsigned char* current = storage->begin; current != end; current += recordSize)
        {
            if (current)
                bnet_UgcReleaseNote_dtor(reinterpret_cast<Record*>(current));
        }

        DAT_1465a34c0(storage->begin);
        storage->begin = 0;
        storage->end = 0;
        storage->capacityEnd = 0;
    }
}
}   // namespace f4m_142622670

// @f4 0x1426226d0
// ??1AssociatedMedia@VCCS@bnet@@QEAA@XZ
namespace f4m_1426226e0 {
extern "C" void* DAT_1465a34c0;

struct Cls_1426226e0 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrF0;
    void* ptrF8;
    void* ptr100;
};

extern "C" void VCCS_AssociatedMedia_dtor(Cls_1426226e0* self)
{
    void* p = self->ptrF0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->ptrF0 = nullptr;
        self->ptrF8 = nullptr;
        self->ptr100 = nullptr;
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
        self->ptr18 = nullptr;
    }
}
}   // namespace f4m_1426226e0

// @f4 0x142622730
// ??1MediaImage@bnet@@QEAA@XZ
namespace f4m_142622740 {

extern void (*DAT_1465a34c0)(void*);

// The elements: the storage part has its own cleanup, which also runs when clearing them fails.
struct ElementStorage;
void ClearElementResources(ElementStorage* range);
void std_vector_clear(ElementStorage* range);
void std_vector_Tidy(ElementStorage* range);

struct ElementStorage
{
    ~ElementStorage() { std_vector_Tidy(this); }

    void* first;
    void* last;
    void* limit;
};

// The element range owned by the holder, plus its bookkeeping field.  src: layout from the executable
struct ElementContainer
{
    __forceinline ~ElementContainer()
    {
        if (storage.first == storage.last)
            ClearElementResources(&storage);
        else
            std_vector_clear(&storage);
        size = 0;
    }

    ElementStorage storage;
    uint64_t size;
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    void* first;
    void* last;
    void* limit;
};

struct Holder
{
    __forceinline ~Holder() {}

    HeapVector block;
    uint64_t unk18[10];
    ElementContainer elements;      // +0x68
};

void bnet_MediaImage_dtor(Holder* self)
{
    self->~Holder();
}

}   // namespace f4m_142622740

// @f4 0x1426227b0
// ??1MediaImageFile@bnet@@QEAA@XZ
namespace f4m_1426227c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_MediaImageFile_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426227c0

// @f4 0x1426227e0
// ??1MediaLink@bnet@@QEAA@XZ
namespace f4m_1426227f0 {
extern void (*DAT_1465a34c0)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedRecord
{
    Buffer input;
    uint8_t recordState[0x58];
    Buffer output;
};

void bnet_MediaLink_dtor(BufferedRecord* record)
{
    record->output.Release();
    record->input.Release();
}
}   // namespace f4m_1426227f0

// @f4 0x142622840
// ??1Price@VCCS@bnet@@QEAA@XZ
namespace f4m_142622850 {
// Destructor of a bnet object: resets an optional member (0x630, engaged flag at 0x708), destroys the member at
// 0x118 (impl_FixedVector_dtor_2) and frees the buffer at 0x20 with the bnet free.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct Buffer_142622850
{
    void* first;
    void* last;
    void* end;
    ~Buffer_142622850()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Member118_142622850
{
    ~Member118_142622850() { impl_FixedVector_dtor_2(this); }
    static void impl_FixedVector_dtor_2(Member118_142622850* self); // destructor body
    char data[0x518];
};

struct Value630_142622850
{
    static void Currency_Info_dtor(Value630_142622850* self) throw(); // destructor body
    char data[0xd8];
};

struct Optional630_142622850
{
    ~Optional630_142622850()
    {
        if (engaged)
        {
            Value630_142622850::Currency_Info_dtor(&value);
            engaged = false;
        }
    }
    Value630_142622850 value;
    bool engaged; // 0x708
};

struct Object_142622850
{
    __forceinline ~Object_142622850() {}
    char pad[0x20];
    Buffer_142622850 buffer;          // 0x20
    char pad38[0xe0];
    Member118_142622850 member;       // 0x118
    Optional630_142622850 optional;   // 0x630
};

void VCCS_Price_dtor(Object_142622850* p)
{
    p->~Object_142622850();
}
}   // namespace f4m_142622850

// @f4 0x1426228b0
// ??1UgcBrowseRequest@bnet@@UEAA@XZ
namespace f4m_1426228c0 {
struct Member_1426228c0 {
    ~Member_1426228c0();   // 0x14260c2a0
};

struct Base_1426228c0 {
    virtual ~Base_1426228c0();   // 0x14260c030
};

struct HttpRequest_1426228c0 : public Base_1426228c0 {
    char unk08[0x215d0];
    Member_1426228c0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426228c0();
};

// src: PDB 1.10.155
HttpRequest_1426228c0::~HttpRequest_1426228c0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426228c0

// @f4 0x142622910
// ??1UgcContent@bnet@@QEAA@XZ
namespace f4m_142622920 {
extern void (*DAT_1465a34c0)(void*);
void impl_FixedVector_ClearStaticBuffer_5(void*);
void impl_FixedVector_ClearStaticBuffer_6(void*);
void impl_FixedVector_ClearStaticBuffer_7(void*);
void std_vector_Tidy_2(void*);
void std_vector_Tidy_3(void*);
void std_vector_Tidy_4(void*);
void std_vector_clear_2(void*);
void std_vector_clear_3(void*);
void std_vector_clear_4(void*);
void impl_FixedVector_dtor_5(void*);
void impl_FixedVector_dtor_3(void*);
void impl_FixedVector_dtor_6(void*);
void impl_FixedVector_dtor_4(void*);

template <int kPart>
struct Vec3
{
    void* first;
    void* last;
    void* end;
    ~Vec3()
    {
        if (first != 0)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Vec4
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~Vec4()
    {
        void* p = first;
        if (p != last)
            last = p;
        extra = 0;
        if (p != 0)
        {
            DAT_1465a34c0(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct VecBase128
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase128() { std_vector_Tidy_4(this); }
};

struct FixedVec128 : VecBase128
{
    ~FixedVec128()
    {
        if (first == last)
            impl_FixedVector_ClearStaticBuffer_7(this);
        else
            std_vector_clear_4(this);
        extra = 0;
    }
};

struct VecBase10
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase10() { std_vector_Tidy_2(this); }
};

struct FixedVec10 : VecBase10
{
    ~FixedVec10()
    {
        if (first == last)
            impl_FixedVector_ClearStaticBuffer_5(this);
        else
            std_vector_clear_2(this);
        extra = 0;
    }
};

struct VecBase64
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase64() { std_vector_Tidy_3(this); }
};

struct FixedVec64 : VecBase64
{
    ~FixedVec64()
    {
        if (first == last)
            impl_FixedVector_ClearStaticBuffer_6(this);
        else
            std_vector_clear_3(this);
        extra = 0;
    }
};

struct Sub2380
{
    uint8_t d;
    ~Sub2380() { impl_FixedVector_dtor_5(this); }
};

struct Sub5500
{
    uint8_t d;
    ~Sub5500() { impl_FixedVector_dtor_3(this); }
};

struct Sub66a0
{
    uint8_t d;
    ~Sub66a0() { impl_FixedVector_dtor_4(this); }
};

struct Sub8738
{
    uint8_t d;
    ~Sub8738() { impl_FixedVector_dtor_6(this); }
};

struct UgcContent
{
    Vec3<0> m0;
    uint8_t pad18[0x18];
    Vec3<1> m30;
    uint8_t pad48[0x88];
    Vec3<2> md0;
    uint8_t pade8[0x208];
    Vec3<3> m2f0;
    uint8_t pad308[0x88];
    Vec3<4> m390;
    uint8_t pad3a8[0x30];
    Vec3<5> m3d8;
    uint8_t pad3f0[0x30];
    FixedVec64 m420;
    uint8_t pad440[0xf00];
    FixedVec10 m1340;
    uint8_t pad1360[0x300];
    FixedVec128 m1660;
    uint8_t pad1680[0xa00];
    Vec3<6> m2080;
    uint8_t pad2098[0x40];
    Vec4 m20d8;
    uint8_t pad20f8[0x30];
    Vec3<7> m2128;
    uint8_t pad2140[0x30];
    Vec3<8> m2170;
    uint8_t pad2188[0x60];
    Vec3<9> m21e8;
    uint8_t pad2200[0x128];
    Vec3<10> m2328;
    uint8_t pad2340[0x40];
    Sub2380 m2380;
    uint8_t pad2381[0x317f];
    Sub5500 m5500;
    uint8_t pad5501[0x119f];
    Sub66a0 m66a0;
    uint8_t pad66a1[0x1fff];
    Vec4 m86a0;
    uint8_t pad86c0[0x28];
    Vec4 m86e8;
    uint8_t pad8708[0x30];
    Sub8738 m8738;

    ~UgcContent();
};

UgcContent::~UgcContent()
{
}
}   // namespace f4m_142622920

// @f4 0x142622c60
// ??1UgcPagedContentListResult@bnet@@QEAA@XZ
namespace f4m_142622c70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UgcPagedContentListResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142622c70

// @f4 0x142622ca0
// ??1UgcReleaseNote@bnet@@QEAA@XZ
namespace f4m_142622cb0 {
struct Block_142622cb0 {
    void* data;
    void* end;
    void* capacity;
};

struct Holder_142622cb0 {
    Block_142622cb0 blockA;           // 0x00
    uint8_t unk18[0x20];
    Block_142622cb0 blockB;           // 0x38
    uint8_t unk50[0x28];
    Block_142622cb0 blockC;           // 0x78
    uint8_t unk90[0x210];
    Block_142622cb0 blockD;           // 0x2a0
    uint8_t unk2B8[0x30];
    Block_142622cb0 blockE;           // 0x2e8
};

extern void (*DAT_1465a34c0)(void*);

static inline void Release_142622cb0(Block_142622cb0* block)
{
    if (block->data != 0) {
        DAT_1465a34c0(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}

void bnet_UgcReleaseNote_dtor(Holder_142622cb0* holder)
{
    Release_142622cb0(&holder->blockE);
    Release_142622cb0(&holder->blockD);
    Release_142622cb0(&holder->blockC);
    Release_142622cb0(&holder->blockB);
    Release_142622cb0(&holder->blockA);
}
}   // namespace f4m_142622cb0

// @f4 0x142622d80
// ??_G?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142622d90 {
void impl_FixedVector_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142622d80(void* apArg1, int apArg2)
{
    impl_FixedVector_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142622d90

// @f4 0x142622db0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142622dc0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142622dc0 {
    ~Member_142622dc0();   // 0x14260c2a0
};

struct Base_142622dc0 {
    virtual ~Base_142622dc0();   // 0x14260c030
};

struct HttpRequest_142622dc0 : public Base_142622dc0 {
    char unk08[0x215d0];
    Member_142622dc0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142622dc0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142622dc0(HttpRequest_142622dc0* p, unsigned int flags) {
    p->HttpRequest_142622dc0::~HttpRequest_142622dc0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142622dc0

// @f4 0x142622e30
// ??_GAssociatedMedia@VCCS@bnet@@QEAAPEAXI@Z
namespace f4m_142622e40 {
extern void (*DAT_1465a34c0)(void* buffer);
void op_delete(void* object);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedRecord
{
    const void* dispatch;
    Buffer source;
    std::aligned_storage<0xd0, 8>::type recordState;
    Buffer output;
};

BufferedRecord* FUN_142622e30(BufferedRecord* record, unsigned flags)
{
    record->output.Release();
    record->source.Release();
    if (flags & 1)
        op_delete(record);
    return record;
}
}   // namespace f4m_142622e40

// @f4 0x142622eb0
// ??_GMediaImage@bnet@@QEAAPEAXI@Z
namespace f4m_142622ec0 {
void bnet_MediaImage_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142622eb0(void* apArg1, int apArg2)
{
    bnet_MediaImage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142622ec0

// @f4 0x142622ee0
// ??_GMediaImageFile@bnet@@QEAAPEAXI@Z
namespace f4m_142622ef0 {
extern "C" void op_delete(void* ptr);
extern "C" void* DAT_1465a34c0;

struct FUN_142622ef0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" FUN_142622ef0_Struct* FUN_142622ee0(FUN_142622ef0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_142622ef0

// @f4 0x142622f30
// ??_GMediaLink@bnet@@QEAAPEAXI@Z
namespace f4m_142622f40 {
uint64_t op_delete(uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);

uint64_t FUN_142622f30(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (!(value181 == 0)) {
        DAT_1465a34c0(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value521 == 0)) {
        DAT_1465a34c0(value521);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        op_delete(arg1);
    }
    return arg1;
}
}   // namespace f4m_142622f40

// @f4 0x142622fa0
// ??_GPrice@VCCS@bnet@@QEAAPEAXI@Z
namespace f4m_142622fb0 {
void VCCS_Price_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142622fa0(void* apArg1, int apArg2)
{
    VCCS_Price_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142622fb0

// @f4 0x142622fd0
// ??_GUgcBrowseRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142622fe0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142622fe0 {
    ~Member_142622fe0();   // 0x14260c2a0
};

struct Base_142622fe0 {
    virtual ~Base_142622fe0();   // 0x14260c030
};

struct HttpRequest_142622fe0 : public Base_142622fe0 {
    char unk08[0x215d0];
    Member_142622fe0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142622fe0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142622fe0(HttpRequest_142622fe0* p, unsigned int flags) {
    p->HttpRequest_142622fe0::~HttpRequest_142622fe0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142622fe0

// @f4 0x142623050
// ??_GUgcContent@bnet@@QEAAPEAXI@Z
namespace f4m_142623060 {
void bnet_UgcContent_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142623050(void* apArg1, int apArg2)
{
    bnet_UgcContent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142623060

// @f4 0x142623080
// ??_GUgcPagedContentListResult@bnet@@QEAAPEAXI@Z
namespace f4m_142623090 {
// VS2012 CRT aligned-allocation free (direct call, C++ mangled).
void FreeDefaultAlignedAllocation(void*);

// Stand-in (Q5 flagged until include/ has the class): object + release callback.
struct Cls142623090 {
    void* f00;              // +0x00 object handed to the callback
    void (*cb)(void*);      // +0x08 release callback (null checked)

    Cls142623090* FUN_142623080(int flags);
};

Cls142623090* Cls142623090::FUN_142623080(int flags)
{
    if (cb) {
        cb(f00);
    }
    f00 = 0;
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_142623090

// @f4 0x1426230c0
// ??_GUgcReleaseNote@bnet@@QEAAPEAXI@Z
namespace f4m_1426230d0 {
void bnet_UgcReleaseNote_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426230c0(void* apArg1, int apArg2)
{
    bnet_UgcReleaseNote_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426230d0

// @f4 0x142623f20
// ?_Destroy@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@IEAAXPEAVUgcContent@bnet@@0@Z
namespace f4m_142623f30 {
extern "C" void bnet_UgcContent_dtor(void* self);

extern "C" void std_vector_Destroy_3(void* unused, uint8_t* begin, uint8_t* end)
{
    if (begin == end) {
        return;
    }
    uint8_t* p = begin;
    do {
        if (p != nullptr) {
            bnet_UgcContent_dtor(p);
        }
        p += 0xBFE0;
    } while (p != end);
}
}   // namespace f4m_142623f30

// @f4 0x142623f60
// ?_Destroy@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@IEAAXPEAVUgcReleaseNote@bnet@@0@Z
namespace f4m_142623f70 {
extern "C" void bnet_UgcReleaseNote_dtor(void* self);

extern "C" void std_vector_Destroy_4(void* self, void* begin, void* end)
{
    if (begin == end) {
        return;
    }
    void* p = begin;
    do {
        if (p != nullptr) {
            bnet_UgcReleaseNote_dtor(p);
        }
        p = reinterpret_cast<uint8_t*>(p) + 0x330;
    } while (p != end);
}
}   // namespace f4m_142623f70

// @f4 0x142624010
// ?_Tidy@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@IEAAXXZ
namespace f4m_142624020 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_5(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142624020

// @f4 0x142624050
// ?_Tidy@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_142624060 {
extern void (*DAT_1465a34c0)(void* block); // frees vector storage

// The vector's (empty) allocator and the pointer-category tag.
struct Allocator_142624060
{
};

struct Tag_142624060
{
};

void std_Destroy_range(void* first, void* last, Allocator_142624060& allocator, Tag_142624060 tag); // destroy range

// A std::vector-shaped buffer.
struct Vector_142624060
{
    void std_vector_Tidy_6(); // tidy

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

void Vector_142624060::std_vector_Tidy_6()
{
    if (first)
    {
        Allocator_142624060 allocator;
        Tag_142624060 tag;
        std_Destroy_range(first, last, allocator, tag);
        DAT_1465a34c0(first);
        first = NULL;
        last = NULL;
        end = NULL;
    }
}
}   // namespace f4m_142624060

// @f4 0x1426240a0
// ?_Tidy@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_1426240b0 {
extern "C" void* DAT_1465a34c0;

struct Cls_1426240b0 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_Tidy(Cls_1426240b0* self)
{
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    void* rcx = *reinterpret_cast<void**>(rbx);
                    if (rcx != nullptr) {
                        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(rcx);
                        *reinterpret_cast<void**>(rbx) = nullptr;
                        *reinterpret_cast<void**>(rbx + 8) = nullptr;
                        *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    }
                }
                rbx += 0x178;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1426240b0

// @f4 0x142624130
// ?_Tidy@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_142624140 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy_2(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_7(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_2(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142624140

// @f4 0x142624170
// ?_Tidy@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@IEAAXXZ
namespace f4m_142624180 {
// Memory release hook used by this allocator.
extern void (*DAT_1465a34c0)(void* memory);

struct Element142624180;

// Stateless allocator that frees through the release hook.
struct Allocator142624180 {
    void deallocate(void* memory) { DAT_1465a34c0(memory); }
};

// Iterator category tag passed to the range destroy.
struct NonscalarTag142624180 {
};


// Destroys every element of [first, last).
void std_Destroy_range_2(Element142624180* first, Element142624180* last, Allocator142624180& allocator, NonscalarTag142624180 tag);

// Vector of elements: first, last and end of storage.
struct Vector142624180 {
    Element142624180* first;
    Element142624180* last;
    Element142624180* end;

    void std_vector_Tidy_8();
};

// Destroys the elements, frees the block and empties the vector.
void Vector142624180::std_vector_Tidy_8()
{
    if (first) {
        Allocator142624180 allocator;
        NonscalarTag142624180 tag;
        std_Destroy_range_2(first, last, allocator, tag);
        allocator.deallocate(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142624180

// @f4 0x1426241c0
// ?_Tidy@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_1426241d0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426241d0 {
    uint64_t raw[0xbfe0 / 8];
};

struct Vec_1426241d0 {
    Elem_1426241d0* first;
    Elem_1426241d0* last;
    Elem_1426241d0* end;

    void std_vector_Tidy_9();
};

void bnet_UgcContent_dtor(Elem_1426241d0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426241d0::std_vector_Tidy_9() {
    Elem_1426241d0* p = first;
    if (p) {
        for (Elem_1426241d0* q = last; p != q; ++p) {
            if (p) {
                bnet_UgcContent_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426241d0

// @f4 0x142624230
// ?_Tidy@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_142624240 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142624240 {
    uint64_t raw[0x330 / 8];
};

struct Vec_142624240 {
    Elem_142624240* first;
    Elem_142624240* last;
    Elem_142624240* end;

    void std_vector_Tidy_10();
};

void bnet_UgcReleaseNote_dtor(Elem_142624240* p);

// src: reasoned name (destroy and free element range)
void Vec_142624240::std_vector_Tidy_10() {
    Elem_142624240* p = first;
    if (p) {
        for (Elem_142624240* q = last; p != q; ++p) {
            if (p) {
                bnet_UgcReleaseNote_dtor(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142624240

// @f4 0x1426242a0
// ?clear@?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAXXZ
namespace f4m_1426242b0 {
struct Vector_14268cf40 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void impl_FixedVector_ClearStaticBuffer(Vector_14268cf40* vector, void* first, void* last);
void std_vector_Destroy(Vector_14268cf40* vector, void* first, void* last);

// Clears the container: impl_FixedVector_ClearStaticBuffer when empty, else std_vector_Destroy and a reset end; +0x18 is cleared.
void impl_FixedVector_clear_3(Vector_14268cf40* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        impl_FixedVector_ClearStaticBuffer(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_1426242b0

// @f4 0x1426242f0
// ?clear@?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_142624300 {
struct Elem_142624300;
struct Q_142624300
{
    Elem_142624300* first;
    Elem_142624300* last;
    void* unk10;
    unsigned long long size;
};

struct Alloc_142624300 { char unk; };

void impl_FixedVector_ClearStaticBuffer_2(Q_142624300* q);
void std_Destroy_range(Elem_142624300* first, Elem_142624300* last, Alloc_142624300* al, Alloc_142624300 tag);

void impl_FixedVector_clear_4(Q_142624300* q)
{
    if (q->first == q->last)
    {
        impl_FixedVector_ClearStaticBuffer_2(q);
        q->size = 0;
        return;
    }
    Alloc_142624300 al;
    std_Destroy_range(q->first, q->last, &al, al);
    q->size = 0;
    q->last = q->first;
}
}   // namespace f4m_142624300

// @f4 0x142624340
// ?clear@?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_142624350 {
void impl_FixedVector_ClearStaticBuffer_8();
void std_vector_clear(void* a1);

void impl_FixedVector_clear_5(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        impl_FixedVector_ClearStaticBuffer_8();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142624350

// @f4 0x142624380
// ?clear@?$FixedVector@VMediaLink@bnet@@$09$00V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_142624390 {
struct Vector_14268cf40 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void impl_FixedVector_ClearStaticBuffer_3(Vector_14268cf40* vector, void* first, void* last);
void std_vector_Destroy_2(Vector_14268cf40* vector, void* first, void* last);

// Clears the container: impl_FixedVector_ClearStaticBuffer_3 when empty, else std_vector_Destroy_2 and a reset end; +0x18 is cleared.
void impl_FixedVector_clear_6(Vector_14268cf40* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        impl_FixedVector_ClearStaticBuffer_3(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy_2(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_142624390

// @f4 0x1426243d0
// ?clear@?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAXXZ
namespace f4m_1426243e0 {
// Stand-in for the object whose active range is being discarded.
struct WorkRange {
    void*    m_first;      // +0x00
    void*    m_last;       // +0x08
    uint64_t m_reserved;   // +0x10
    uint64_t m_count;      // +0x18
};

// One byte of call state handed to the range walker.
struct RangeFlag {
    unsigned char value;
    RangeFlag() {}
};

void std_Destroy_range_2(void* first, void* last, unsigned char* flagOut, unsigned char flag);
void impl_FixedVector_ClearStaticBuffer_4(void* range);

// impl_FixedVector_clear_7: 80 bytes.
void impl_FixedVector_clear_7(WorkRange* self)
{
    RangeFlag flag;
    if (self->m_first == self->m_last) {
        impl_FixedVector_ClearStaticBuffer_4(self);
        self->m_count = 0;
    } else {
        std_Destroy_range_2(self->m_first, self->m_last, &flag.value, flag.value);
        self->m_count = 0;
        self->m_last = self->m_first;
    }
}
}   // namespace f4m_1426243e0

// @f4 0x142624420
// ?clear@?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_142624430 {
struct Item_142624430
{
    char data[0xbfe0];
};

void bnet_UgcContent_dtor(Item_142624430* item);

class Pool_142624430
{
public:
    void impl_FixedVector_clear();
    void std_vector_clear_5();

    void* head;                 // 0x00
    void* tail;                 // 0x08
    char pad10[8];
    uint64_t count;             // 0x18
    Item_142624430 items[1];    // 0x20
};

void Pool_142624430::impl_FixedVector_clear()
{
    if (head == tail)
    {
        for (uint64_t i = 0; i < count; ++i)
            bnet_UgcContent_dtor(&items[i]);
    }
    else
        std_vector_clear_5();
    count = 0;
}
}   // namespace f4m_142624430

// @f4 0x1426244a0
// ?clear@?$FixedVector@VUgcReleaseNote@bnet@@$09$00V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_1426244b0 {
// One stored item; its contents are opaque here.
struct Slot {
    uint64_t storage[0x66];
};

void bnet_UgcReleaseNote_dtor(Slot* slot) throw();

struct Pool;
void std_vector_clear_6(Pool* pool) throw();

struct Pool {
    void impl_FixedVector_clear_2() throw();

    void* first;
    void* second;
    uint64_t unk10;
    uint64_t count;
    Slot slots[1];
};

// Destroys the stored items when the pool still uses its own storage, otherwise lets the helper release it; then empties the pool.
void Pool::impl_FixedVector_clear_2() throw()
{
    if (first == second) {
        for (uint64_t i = 0; i < count; ++i) {
            bnet_UgcReleaseNote_dtor(&slots[i]);
        }
    } else {
        std_vector_clear_6(this);
    }
    count = 0;
}
}   // namespace f4m_1426244b0

// @f4 0x142624520
// ?clear@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_142624530 {
extern "C" {
    void std_vector_Destroy(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_7(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    std_vector_Destroy(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_142624530

// @f4 0x142624550
// ?clear@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_142624560 {
struct ListItem;

// The allocator tag of a std::vector (empty).
struct ItemAllocator {
};

void std_Destroy_range(ListItem* first, ListItem* last, ItemAllocator& allocator, ItemAllocator tag);

// The begin/end pair of a std::vector.
struct ItemVector {
    void std_vector_clear_8();

    ListItem* first;
    ListItem* last;
};

// Destroys every item and empties the vector.
void ItemVector::std_vector_clear_8() {
    ItemAllocator allocator;
    std_Destroy_range(first, last, allocator, allocator);
    last = first;
}
}   // namespace f4m_142624560

// @f4 0x142624580
// ?clear@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_142624590 {
extern void (*DAT_1465a34c0)(void* memory);

struct Record_FUN_142624590 {
    void* data00;
    void* field08;
    void* field10;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
};

struct Records_FUN_142624590 {
    Record_FUN_142624590* first;
    Record_FUN_142624590* last;
    void std_vector_clear();
};

void Records_FUN_142624590::std_vector_clear()
{
    Record_FUN_142624590* end = last;
    Record_FUN_142624590* it = first;
    if (it != end) {
        do {
            if (it && it->data00) {
                DAT_1465a34c0(it->data00);
                it->data00 = 0;
                it->field08 = 0;
                it->field10 = 0;
            }
            ++it;
        } while (it != end);
        last = first;
    } else {
        last = it;
    }
}
}   // namespace f4m_142624590

// @f4 0x142624600
// ?clear@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_142624610 {
extern "C" {
    void std_vector_Destroy_2(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_9(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    std_vector_Destroy_2(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_142624610

// @f4 0x142624630
// ?clear@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_142624640 {
// The object whose two words are compared.  src: reasoned name
struct LinkOwner {
    void* field0;  // 0x00
    void* field8;  // 0x08
};

// Walks the link chain and reports whether the target was reached.
// src: traced callee
extern "C" void std_Destroy_range_2(void* from, void* to, bool* reached, bool flag);

#pragma warning(push)
#pragma warning(disable: 4700)

// Re-points the second word at the first after the walk.
// src: reasoned name
void LinkOwner_Relink(LinkOwner* self)
{
    bool reached;
    std_Destroy_range_2(self->field0, self->field8, &reached, reached);
    self->field8 = self->field0;
}

#pragma warning(pop)
}   // namespace f4m_142624640

// @f4 0x142624660
// ?clear@?$vector@VUgcContent@bnet@@V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_142624670 {
extern "C" void bnet_UgcContent_dtor(void* self);

struct Container_142624670 {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void std_vector_clear_5(Container_142624670* self)
{
    uint8_t* end = self->end;
    uint8_t* begin = self->begin;
    if (begin != end) {
        do {
            if (begin != nullptr) {
                bnet_UgcContent_dtor(begin);
            }
            begin += 0xbfe0;
        } while (begin != end);
        self->end = self->begin;
    } else {
        self->end = begin;
    }
}
}   // namespace f4m_142624670

// @f4 0x1426246d0
// ?clear@?$vector@VUgcReleaseNote@bnet@@V?$StdAllocator@VUgcReleaseNote@bnet@@@_impl@2@@std@@QEAAXXZ
namespace f4m_1426246e0 {
extern "C" void bnet_UgcReleaseNote_dtor(void* self);

struct Cls_1426246e0 {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void std_vector_clear_6(Cls_1426246e0* self)
{
    uint8_t* end = self->end;
    uint8_t* it = self->begin;
    if (it != end) {
        do {
            if (it != nullptr) {
                bnet_UgcReleaseNote_dtor(it);
            }
            it += 0x330;
        } while (it != end);
        self->end = self->begin;
    } else {
        self->end = it;
    }
}
}   // namespace f4m_1426246e0

// @f4 0x1426248a0
// ?destroy@?$StdAllocator@VMediaImageFile@bnet@@@_impl@bnet@@QEAAXPEAVMediaImageFile@3@@Z
namespace f4m_1426248b0 {
extern void* DAT_1465a34c0;

void impl_StdAllocator_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_1426248b0
