#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

// @f4 0x14262ed40
// ??$AllocateInstance@VUgcListCategoriesResult@bnet@@@Memory@_impl@bnet@@CAPEAXXZ
namespace f4m_14262ed50 {
// impl_Memory_AllocateInstance: calls the function the global impl_Memory_s_allocator points to with 0xf20.
// src: reasoned (name unknown)
extern void (*impl_Memory_s_allocator)(uint32_t a_value);

void impl_Memory_AllocateInstance()
{
    impl_Memory_s_allocator(0xf20);
}
}   // namespace f4m_14262ed50

// @f4 0x14262ed50
// ??$CopyTo@VJsonSubString@bnet@@@?$BasicSubString@D@bnet@@QEBAXAEAVJsonSubString@1@@Z
namespace f4m_14262ed60 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



void bnet_BasicSubString_CopyTo(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	unsigned __int64 v1 = apThis->u0;
	apArg1->u0 = v1;
	apArg1->u8 = v0;
}
}   // namespace f4m_14262ed60

// @f4 0x14262ed60
// ??$Create@VUgcListCategoriesResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUgcListCategoriesResult@bnet@@@2@PEAVUgcListCategoriesResult@2@@Z
namespace f4m_14262ed70 {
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
}   // namespace f4m_14262ed70

// @f4 0x14262eda0
// ??$Delete@VUgcListCategoriesResult@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcListCategoriesResult@2@@Z
namespace f4m_14262edb0 {

// The heap block and its two ends; giving it back also frees the object itself.
struct StateStorage {
    ~StateStorage();

    void* unk00;                     // 00
    void* unk08;                     // 08
    uint64_t unk10;                  // 10
};

struct ObjectState_14262ee00 : StateStorage {
    ~ObjectState_14262ee00();

    void* unk18;                     // 18
};

void impl_FixedVector_ClearStaticBuffer(ObjectState_14262ee00* state);
void std_vector_clear(ObjectState_14262ee00* state);
void std_vector_Tidy(StateStorage* state);
extern void (*DAT_1465a34c0)(void* block);

inline StateStorage::~StateStorage()
{
    std_vector_Tidy(this);
    DAT_1465a34c0(this);
}

inline ObjectState_14262ee00::~ObjectState_14262ee00()
{
    if (unk00 == unk08)
        impl_FixedVector_ClearStaticBuffer(this);
    else
        std_vector_clear(this);
    unk18 = 0;
}

void impl_Memory_Deleter(ObjectState_14262ee00* state)
{
    if (state == 0)
        return;
    ObjectState_14262ee00* object = state;
    object->~ObjectState_14262ee00();
}
}   // namespace f4m_14262edb0

// @f4 0x14262edf0
// ??$Deleter@VUgcListCategoriesResult@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcListCategoriesResult@2@@Z
namespace f4m_14262ee00 {

// The heap block and its two ends; giving it back also frees the object itself.
struct StateStorage {
    ~StateStorage();

    void* unk00;                     // 00
    void* unk08;                     // 08
    uint64_t unk10;                  // 10
};

struct ObjectState_14262ee00 : StateStorage {
    ~ObjectState_14262ee00();

    void* unk18;                     // 18
};

void impl_FixedVector_ClearStaticBuffer(ObjectState_14262ee00* state);
void std_vector_clear(ObjectState_14262ee00* state);
void std_vector_Tidy(StateStorage* state);
extern void (*DAT_1465a34c0)(void* block);

inline StateStorage::~StateStorage()
{
    std_vector_Tidy(this);
    DAT_1465a34c0(this);
}

inline ObjectState_14262ee00::~ObjectState_14262ee00()
{
    if (unk00 == unk08)
        impl_FixedVector_ClearStaticBuffer(this);
    else
        std_vector_clear(this);
    unk18 = 0;
}

void impl_Memory_Deleter(ObjectState_14262ee00* state)
{
    if (state == 0)
        return;
    ObjectState_14262ee00* object = state;
    object->~ObjectState_14262ee00();
}
}   // namespace f4m_14262ee00

// @f4 0x14262ee40
// ??$GetSubStringArray@V?$FixedVector@VJsonSubString@bnet@@$0CI@$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@VJsonSubString
namespace f4m_14262ee50 {
struct StringView {
  const char *text;
  size_t length;
};
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int bnet_ElementNode_GetNodeReference(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct ResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[40];
  void std_vector_Reallocate(size_t capacity);
  void std_vector_Reserve(size_t additional);
  void impl_FixedVector_CopyStaticToDynamic(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 40) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        std_vector_Reserve(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 40) {
        impl_FixedVector_CopyStaticToDynamic(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int bnet_ElementNode_GetSubStringArray(const ResponseNode *root, const char *key,
                  ResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace f4m_14262ee50

// @f4 0x14262f050
// ??$New@VUgcListCategoriesResult@bnet@@@Memory@_impl@bnet@@SAPEAVUgcListCategoriesResult@2@XZ
namespace f4m_14262f060 {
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

// Allocates a 0xf20-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0xf20);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_14262f060

// @f4 0x14262f110
// ??$SetData@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VUgcListCategoriesResult@
namespace f4m_14262f120 {
struct MovePair_14262f120 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14262f120& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14262f120 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14262f120 pair;

    void bnet_Callback_SetData(MovePair_14262f120* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14262f120::bnet_Callback_SetData(MovePair_14262f120* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14262f120

// @f4 0x14262f160
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHtt
namespace f4m_14262f170 {
namespace bnet {

class BaseTarget_14262f170 {};
class DerivedSource_14262f170 : public BaseTarget_14262f170 {};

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
bnet::UniquePtr<bnet::BaseTarget_14262f170> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14262f170>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14262f170*))
{
    bnet::UniquePtr<bnet::DerivedSource_14262f170> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14262f170>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14262f170>(static_cast<bnet::BaseTarget_14262f170*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14262f170

// @f4 0x14262f190
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$Un
namespace f4m_14262f1a0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14262f1a0

// @f4 0x14262f390
// ??$_Umove@PEAVJsonSubString@bnet@@@?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@IEAAPEAVJsonSubString@bnet@@PEAV23@00@Z
namespace f4m_14262f3a0 {
struct Entry;
struct EntryAllocator {};
struct CopyCategory {};
struct EntryStorage;

Entry* std_Uninit_move(const Entry* first, const Entry* last, Entry* destination,
                     EntryAllocator& allocator, Entry* entryType, CopyCategory category);

Entry* std_vector_Umove(EntryStorage*, const Entry* first, const Entry* last, Entry* destination)
{
    EntryAllocator allocator;
    CopyCategory category;
    return std_Uninit_move(first, last, destination, allocator, nullptr, category);
}
}   // namespace f4m_14262f3a0

// @f4 0x14262f3d0
// ??$_Uninit_def_fill_n@PEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_KV?$StdAllocator@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@V123@@std@@YAXP
namespace f4m_14262f3e0 {
extern "C" void std_Wrap_alloc_destroy(void*, void*);

struct Buffer_14262f3e0
{
    void* first;
    void* last;
    void* end;
    Buffer_14262f3e0() : first(0), last(0), end(0) {}
    ~Buffer_14262f3e0();
};

struct String_14262f3e0
{
    Buffer_14262f3e0 buffer;
    void* extra;
    char flags;
    char storage[0x3f];
    String_14262f3e0() : extra(0), flags(0) { buffer.last = buffer.first; }
};

struct Allocator_14262f3e0
{
    void construct(String_14262f3e0* p) { ::new ((void*)p) String_14262f3e0(); }
    void destroy(String_14262f3e0* p) { std_Wrap_alloc_destroy(this, p); }
};

void std_Uninit_def_fill_n(String_14262f3e0* first, unsigned __int64 count, Allocator_14262f3e0& allocator)
{
    String_14262f3e0* next = first;
    try
    {
        for (; 0 < count; --count, ++first)
            allocator.construct(first);
    }
    catch (...)
    {
        for (; next != first; ++next)
            allocator.destroy(next);
        throw;
    }
}
}   // namespace f4m_14262f3e0

// @f4 0x14262f430
// ??$_Uninit_move@PEAVJsonSubString@bnet@@PEAV12@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@V12@@std@@YAPEAVJsonSubString@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@VJsonSubString@bnet@@@_impl@
namespace f4m_14262f440 {
struct Elem16_14262f440
{
    uint64_t a;
    uint64_t b;
};

struct Alloc_14262f440 { int unk; };

Elem16_14262f440* std_Uninit_move(Elem16_14262f440* first, Elem16_14262f440* last, Elem16_14262f440* dest, Alloc_14262f440& al)
{
    Elem16_14262f440* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            if (dest)
                *dest = *first;
        }
    }
    catch (...)
    {
        for (; start != dest; ++start)
            ;
        throw;
    }
    return dest;
}
}   // namespace f4m_14262f440

// @f4 0x14262f470
// ??$_Uninitialized_default_fill_n@PEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_KU?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl
namespace f4m_14262f480 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_14262f480

// @f4 0x14262f490
// ??$_Uninitialized_move@PEAVJsonSubString@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@VJsonSubString@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVJsonSubString@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@
namespace f4m_14262f4a0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14262f4a0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14262f4a0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14262f4a0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14262f4a0

// @f4 0x14262f670
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VU
namespace f4m_14262f680 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14262f680;
void impl_FixedVector_CopyStaticToDynamic_2(SmallVec_14262f680* self, size_t cap);
void std_vector_push_back(SmallVec_14262f680* self, const char* const* val);

struct SmallVec_14262f680 {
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
                impl_FixedVector_CopyStaticToDynamic_2(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_14262f680 {
    uint8_t unk00[0x18];
    ~CbSlot_14262f680();
};

struct CbBase_14262f680 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14262f680 Clone() const;
};

struct Member215d8_14262f680;
void impl_JsonBuilder_ctor(Member215d8_14262f680* self);
struct Member215d8_14262f680 {
    uint8_t unk00[0x1070];
    Member215d8_14262f680() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14262f680();
};

struct HttpRequestBase_14262f680;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14262f680* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14262f680 {
    virtual ~HttpRequestBase_14262f680();
    uint8_t unk08[0x1158];
    SmallVec_14262f680 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14262f680(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262fde0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class UgcListCategoriesResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14262f680 {
public:
    Member215d8_14262f680 m_215d8;
    CbSlot_14262f680 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262f680& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262f680& cb, bool a7)
    : HttpRequestBase_14262f680(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262fde0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14262f680

// @f4 0x14262f920
// ??1?$FixedVector@VJsonSubString@bnet@@$0CI@$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_14262f930 {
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
}   // namespace f4m_14262f930

// @f4 0x14262f970
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14262f980 {
struct Member_14262f980 {
    ~Member_14262f980();   // 0x14260c2a0
};

struct Base_14262f980 {
    virtual ~Base_14262f980();   // 0x14260c030
};

struct HttpRequest_14262f980 : public Base_14262f980 {
    char unk08[0x215d0];
    Member_14262f980 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262f980();
};

// src: PDB 1.10.155
HttpRequest_14262f980::~HttpRequest_14262f980() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262f980

// @f4 0x14262f9d0
// ??1?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_14262f9e0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14262f9e0

// @f4 0x14262fa00
// ??1UgcListCategoriesRequest@bnet@@UEAA@XZ
namespace f4m_14262fa10 {
struct Member_14262fa10 {
    ~Member_14262fa10();   // 0x14260c2a0
};

struct Base_14262fa10 {
    virtual ~Base_14262fa10();   // 0x14260c030
};

struct HttpRequest_14262fa10 : public Base_14262fa10 {
    char unk08[0x215d0];
    Member_14262fa10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262fa10();
};

// src: PDB 1.10.155
HttpRequest_14262fa10::~HttpRequest_14262fa10() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262fa10

// @f4 0x14262fa60
// ??1UgcListCategoriesResult@bnet@@QEAA@XZ
namespace f4m_14262fa70 {
void impl_FixedVector_ClearStaticBuffer(void* self);
void std_vector_clear(void* self);
void std_vector_Tidy(void* self);

namespace bnet {

namespace _impl {

class VectorBase {
public:
    ~VectorBase()
    {
        std_vector_Tidy(this);
    }

    void* m_begin;
    void* m_end;
    void* m_capacity;
};

class FixedVector : public VectorBase {
public:
    ~FixedVector()
    {
        if (m_begin == m_end)
            impl_FixedVector_ClearStaticBuffer(this);
        else
            std_vector_clear(this);
        m_pStaticBuffer = 0;
    }

    void* m_pStaticBuffer;
    char m_pad[3872 - 0x20];
};

}  // namespace _impl

class UgcListCategoriesResult {
public:
    ~UgcListCategoriesResult();

    _impl::FixedVector m_categories;
};

}  // namespace bnet

// src: PC_PDB_2019 0x14262fa70
bnet::UgcListCategoriesResult::~UgcListCategoriesResult()
{
}
}   // namespace f4m_14262fa70

// @f4 0x14262fab0
// ??4?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_14262fac0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* impl_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_14262fac0

// @f4 0x14262fb20
// ??4?$FixedString@D$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_14262fb30 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_14262fb30

// @f4 0x14262fc70
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14262fc80 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14262fc80 {
    ~Member_14262fc80();   // 0x14260c2a0
};

struct Base_14262fc80 {
    virtual ~Base_14262fc80();   // 0x14260c030
};

struct HttpRequest_14262fc80 : public Base_14262fc80 {
    char unk08[0x215d0];
    Member_14262fc80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262fc80() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262fc80(HttpRequest_14262fc80* p, unsigned int flags) {
    p->HttpRequest_14262fc80::~HttpRequest_14262fc80();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14262fc80

// @f4 0x14262fcf0
// ??_GUgcListCategoriesRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14262fd00 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14262fd00 {
    ~Member_14262fd00();   // 0x14260c2a0
};

struct Base_14262fd00 {
    virtual ~Base_14262fd00();   // 0x14260c030
};

struct HttpRequest_14262fd00 : public Base_14262fd00 {
    char unk08[0x215d0];
    Member_14262fd00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262fd00() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262fd00(HttpRequest_14262fd00* p, unsigned int flags) {
    p->HttpRequest_14262fd00::~HttpRequest_14262fd00();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14262fd00

// @f4 0x14262fd70
// ??_GUgcListCategoriesResult@bnet@@QEAAPEAXI@Z
namespace f4m_14262fd80 {
// src: reasoned. Scalar deleting destructor of the Bethesda.net library's
// bnet::_impl::FixedVector<FixedString<64>, 40> (callee names from the PDB): empties the vector (dropping the static
// buffer when nothing is in use), destroys the std::vector base and frees the object when asked to.

void FreeDefaultAlignedAllocation(void* apMemory);   // operator delete
void std_vector_Tidy(void* apVector);                  // std::vector<...>::_Tidy (shared COMDAT)

namespace std
{
    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector
    {
    public:
        ~vector() { std_vector_Tidy(this); }

        bool empty() const { return _Myfirst == _Mylast; }
        void clear();

        T* _Myfirst;   // 00
        T* _Mylast;    // 08
        T* _Myend;     // 10
    };
}

namespace bnet
{
namespace _impl
{
    // src: PC_PDB_2019 (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedString<N, ?, ?, Alloc>, reduced)
    template <int N, int A, int B, class Alloc>
    class FixedString
    {
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedVector<T, N, ?, Alloc>, reduced)
    template <class T, int N, int A, class Alloc>
    class FixedVector : public std::vector<T, Alloc>
    {
    public:
        ~FixedVector() { Clear(); }

        void Clear()
        {
            if (this->empty())
                ClearStaticBuffer();
            else
                this->clear();
            m_staticCount = 0;
        }

        FixedVector* FUN_14262fd70(unsigned int auiFlags)
        {
            FixedVector* self = this;
            self->~FixedVector();
            if (auiFlags & 1)
                FreeDefaultAlignedAllocation(self);
            return self;
        }

    private:
        void ClearStaticBuffer();

        unsigned __int64 m_staticCount;   // 18
    };

    typedef FixedString<64, 1, 1, StdAllocator<char> > FixedString64;
    template FixedVector<FixedString64, 40, 1, StdAllocator<FixedString64> >*
        FixedVector<FixedString64, 40, 1, StdAllocator<FixedString64> >::FUN_14262fd70(unsigned int);
}
}
}   // namespace f4m_14262fd80

// @f4 0x142630220
// ?GenerateUrl@UgcListCategoriesRequest@bnet@@CA?AVUrl@2@AEBVGlobalInfo@2@_N@Z
namespace f4m_142630230 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);
extern const char* bnet_UgcListCategoriesRequest_ENDPOINT;

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class GlobalInfo;
}

const char* bnet_GlobalInfo_GetProduct(const bnet::GlobalInfo& info);

namespace bnet
{
class UgcListCategoriesRequest
{
private:
    static Url GenerateUrl(const GlobalInfo& info, bool ccMod);
};
}

// src: PDB 1.10.155 0x142630230
Url bnet::UgcListCategoriesRequest::GenerateUrl(const GlobalInfo& info, bool ccMod)
{
    Url url(bnet_UgcListCategoriesRequest_ENDPOINT);
    bnet_Url_AppendQuery(&url, "product", bnet_GlobalInfo_GetProduct(info));
    if (ccMod)
        bnet_Url_AppendQuery(&url, "cc_mod", "true");
    return url;
}
}   // namespace f4m_142630230

// @f4 0x142630660
// ?_Reallocate@?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_142630670 {
struct Elem_142630670
{
    uint64_t lo;
    uint64_t hi;
};

struct Alloc_142630670
{
};

struct Vec_142630670
{
    Elem_142630670* begin;
    Elem_142630670* end;
    Elem_142630670* capacityEnd;
};

extern void* (*impl_Memory_s_allocator)(uint64_t);
extern void (*DAT_1465a34c0)(void*);

void std_Uninit_move(Elem_142630670* first, Elem_142630670* last, Elem_142630670* dest, Alloc_142630670& al,
                   Elem_142630670* valType, Alloc_142630670 tag);

void std_vector_Reallocate(Vec_142630670* vec, uint64_t count)
{
    Elem_142630670* newData = static_cast<Elem_142630670*>(impl_Memory_s_allocator(count << 4));
    try
    {
        Alloc_142630670 al;
        std_Uninit_move(vec->begin, vec->end, newData, al, nullptr, al);
    }
    catch (...)
    {
        DAT_1465a34c0(newData);
        throw;
    }
    Elem_142630670* oldData = vec->begin;
    uint64_t oldBytes = reinterpret_cast<uint8_t*>(vec->end) - reinterpret_cast<uint8_t*>(oldData);
    if (oldData)
        DAT_1465a34c0(oldData);
    vec->capacityEnd = reinterpret_cast<Elem_142630670*>(reinterpret_cast<uint8_t*>(newData) + (count << 4));
    vec->end = reinterpret_cast<Elem_142630670*>(reinterpret_cast<uint8_t*>(newData) + (oldBytes & 0xfffffffffffffff0));
    vec->begin = newData;
}
}   // namespace f4m_142630670

// @f4 0x142630700
// ?_Reserve@?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_142630710 {
struct VectorElem { char data[16]; };

namespace std {
    __declspec(noreturn) __declspec(dllimport) void _Xlength_error(const char* message);
}

extern "C" void std_vector_Reallocate(void* self, size_t capacity);

struct Vector {
    VectorElem* _Myfirst;   // +0x00
    VectorElem* _Mylast;    // +0x08
    VectorElem* _Myend;     // +0x10

    size_t size() const { return _Mylast - _Myfirst; }
    size_t capacity() const { return _Myend - _Myfirst; }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t max_size() const { return ((size_t)-1) / sizeof(VectorElem); }

    size_t _Grow_to(size_t count) const
    {
        size_t cap = capacity();
        cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count)
            cap = count;
        return cap;
    }

    void _Reserve(size_t count);
};

void Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(this, _Grow_to(size() + count));
    }
}
}   // namespace f4m_142630710

// @f4 0x142630790
// ?_Tidy@?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_1426307a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426307a0

// @f4 0x1426307d0
// ?_Xlen@?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426307e0 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426307e0

// @f4 0x142630a30
// ?push_back@?$FixedVector@VJsonSubString@bnet@@$0CI@$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAAXAEBVJsonSubString@3@@Z
namespace f4m_142630a40 {
struct Element_142630a40
{
    uint64_t a;
    uint64_t b;
};

class SmallVector_142630a40
{
public:
    void impl_FixedVector_push_back(const Element_142630a40* value);
    void impl_FixedVector_CopyStaticToDynamic(uint64_t newCount) throw();
    void std_vector_push_back_2(const Element_142630a40* value) throw();

    Element_142630a40* first;       // 0x00
    Element_142630a40* last;        // 0x08
    Element_142630a40* end;         // 0x10
    uint64_t count;                 // 0x18
    Element_142630a40 inlineData[0x28];     // 0x20
};

void SmallVector_142630a40::impl_FixedVector_push_back(const Element_142630a40* value)
{
    if (first == last)
    {
        uint64_t newCount = count + 1;
        if (newCount > 0x28)
        {
            impl_FixedVector_CopyStaticToDynamic(newCount);
            std_vector_push_back_2(value);
            count = last - first;
        }
        else
        {
            new (&inlineData[newCount - 1]) Element_142630a40(*value);
            ++count;
        }
    }
    else
    {
        std_vector_push_back_2(value);
        count = last - first;
    }
}
}   // namespace f4m_142630a40

// @f4 0x142630ab0
// ?push_back@?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@QEAAX$$QEAVJsonSubString@bnet@@@Z
namespace f4m_142630ac0 {
struct Pair_FUN_142630ac0 {
    uint64_t first;
    uint64_t second;
};

struct Vector {
    Pair_FUN_142630ac0* first;
    Pair_FUN_142630ac0* last;
    Pair_FUN_142630ac0* end;
    void _Reserve(size_t count);
    void std_vector_push_back_3(const Pair_FUN_142630ac0* value);
};

void Vector::std_vector_push_back_3(const Pair_FUN_142630ac0* value)
{
    if (value < last && first <= value) {
        size_t index = value - first;
        if (last == end)
            _Reserve(1);
        value = first + index;
    } else {
        if (last == end)
            _Reserve(1);
    }
    Pair_FUN_142630ac0* slot = last;
    if (slot) {
        slot->first = value->first;
        slot->second = value->second;
    }
    ++last;
}
}   // namespace f4m_142630ac0

// @f4 0x142630b30
// ?push_back@?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@QEAAXAEBVJsonSubString@bnet@@@Z
namespace f4m_142630b40 {
struct Item_142630b40
{
    uint64_t a;
    uint64_t b;
};

struct Vector_142630b40
{
    Item_142630b40* first;      // 0x00
    Item_142630b40* last;       // 0x08
    Item_142630b40* end;        // 0x10

    bool Inside(const Item_142630b40* p) const { return p < last && first <= p; }
    void std_vector_Reserve(size_t count);
    void std_vector_push_back_2(const Item_142630b40* value);
};

void Vector_142630b40::std_vector_push_back_2(const Item_142630b40* value)
{
    if (Inside(value))
    {
        size_t index = value - first;
        if (last == end)
            std_vector_Reserve(1);
        value = first + index;
    }
    else if (last == end)
    {
        std_vector_Reserve(1);
    }
    new (last) Item_142630b40(*value);
    ++last;
}
}   // namespace f4m_142630b40

// @f4 0x142630bb0
// ?reserve@?$FixedVector@VJsonSubString@bnet@@$0CI@$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_142630bc0 {
extern const char DAT_142c67f50[]; // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Element stored by the fixed-capacity substring vector (16 bytes).  // src: PDB 1.10.155
struct JsonSubString
{
    const char* text; // 0x00
    size_t length;    // 0x08
};

// bnet::_impl::FixedVector<bnet::JsonSubString,40,1,bnet::_impl::StdAllocator<bnet::JsonSubString>>  // src: PDB 1.10.155
struct FixedVector
{
    JsonSubString* first;       // 0x00
    JsonSubString* last;        // 0x08
    JsonSubString* capacityEnd; // 0x10
};

// Grows the vector's storage to hold the requested element count.  // src: PDB 1.10.155
size_t std_vector_Reallocate(FixedVector* self, size_t count);

// reserve(count) for the fixed-capacity substring vector.  // src: PDB 1.10.155
size_t impl_FixedVector_reserve(FixedVector* self, size_t count)
{
    JsonSubString* first = self->first;
    size_t capacity;
    if (first != self->last)
        capacity = self->capacityEnd - first;
    else
        capacity = 40;

    if (count > capacity)
    {
        capacity = self->capacityEnd - first;
        if (capacity < count)
        {
            if (count > 0x0FFFFFFFFFFFFFFFULL)
            {
                std::_Xlength_error(DAT_142c67f50);
                __debugbreak();
            }
            return std_vector_Reallocate(self, count);
        }
    }
    return capacity;
}
}   // namespace f4m_142630bc0

// @f4 0x142630c10
// ?reserve@?$vector@VJsonSubString@bnet@@V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_142630c20 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426a0a60 {
    char data[0x10];
};
struct Vector_1426a0a60 {
    Element_1426a0a60* first;
    Element_1426a0a60* last;
    Element_1426a0a60* end;
};
void std_vector_Reallocate(Vector_1426a0a60* vector, size_t count);

// Reserves room for count 16-byte elements.
void std_vector_reserve(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xFFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_142630c20

// @f4 0x142630c50
// ?resize@?$FixedVector@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0CI@$00V?$StdAllocator@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@
namespace f4m_142630c60 {
namespace bnet
{
namespace _impl
{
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

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};
}

typedef std::vector<bnet::FixedString64, bnet::_impl::StdAllocator<bnet::FixedString64> > StringVec;

struct StringVector : StringVec
{
    void std_vector_clear();
    void std_vector_Destroy(bnet::FixedString64* first, bnet::FixedString64* last);
    void std_vector_Reserve_2(size_t count);
    void std_vector_resize(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString64Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];

    FixedString64Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedStringVector40 : StringVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[3840];

    void impl_FixedVector_CopyStaticToDynamic_3(size_t count);
    void impl_FixedVector_resize(size_t _Newsize);
};

void FixedStringVector40::impl_FixedVector_resize(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 40)
        {
            impl_FixedVector_CopyStaticToDynamic_3(_Newsize);
            std_vector_resize(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString64Slot*)m_buffer)[i]) FixedString64Slot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString64Slot*)m_buffer)[i].~FixedString64Slot();
        m_size = _Newsize;
    }
}
}   // namespace f4m_142630c60

// @f4 0x142630dc0
// ?resize@?$vector@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX_K@Z
namespace f4m_142630dd0 {
// src: PDB 1.10.155

namespace bnet
{
namespace _impl
{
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

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <size_t Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};
}

typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > FixedString64;
}

typedef std::vector<bnet::FixedString64, bnet::_impl::StdAllocator<bnet::FixedString64> > StringVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::FixedString64> > StringAlloc;

bnet::FixedString64* std_Move(bnet::FixedString64* first, bnet::FixedString64* last, bnet::FixedString64* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void std_Uninit_def_fill_n(bnet::FixedString64* first, size_t count, StringAlloc& al, bnet::FixedString64* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::FixedString64* first, size_t count, StringAlloc& al)
{
    std_Uninit_def_fill_n(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

// src: PDB 1.10.155 vector operations clear, _Destroy and _Reserve
void std_vector_clear(StringVec* strings);
void std_vector_Destroy(StringVec* strings, bnet::FixedString64* first, bnet::FixedString64* last);
void std_vector_Reserve_2(StringVec* strings, size_t count);

// src: reasoned from the vector cleanup on failed construction
void std_vector_Tidy(StringVec* strings);

// src: PDB 1.10.155 std::vector::resize
struct StringVector : StringVec
{
    void std_vector_resize(size_t _Newsize);
};

void StringVector::std_vector_resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::FixedString64* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            std_vector_clear(this);
        else if (newLast != this->_Mylast)
        {
            bnet::FixedString64* ptr = std_Move(
                this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            std_vector_Destroy(this, ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        std_vector_Reserve_2(this, _Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy(this);
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_142630dd0
