#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include <stdexcept>
#include <intrin.h>
#include <xutility>
#include <stdint.h>

// @f4 0x142633300
// ??$Create@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAlloca
namespace f4m_142633310 {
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
}   // namespace f4m_142633310

// @f4 0x1426333e0
// ??$GetSubStringArray@V?$FixedVector@VJsonSubString@bnet@@$07$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@@ElementNode@bnet@@QEBA?AW4ErrorCode@01@PEBDAEAV?$FixedVector@VJsonSubString@b
namespace f4m_1426333f0 {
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

struct SmallResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[8];
  void std_vector_Reallocate(size_t capacity);
  void std_vector_Reserve(size_t additional);
  void impl_FixedVector_CopyStaticToDynamic(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 8) &&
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
      if (next > 8) {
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
                  SmallResponseStrings *output) {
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
}   // namespace f4m_1426333f0

// @f4 0x1426335f0
// ??$New@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@Memory@_impl@bnet@@SAPEAV?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_im
namespace f4m_142633600 {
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

// Allocates a 0x48-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x48);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142633600

// @f4 0x142633650
// ??$SetData@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@@?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocat
namespace f4m_142633660 {
struct MovePair_142633660 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142633660& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142633660 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142633660 pair;

    void bnet_Callback_SetData(MovePair_142633660* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142633660::bnet_Callback_SetData(MovePair_142633660* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142633660

// @f4 0x1426336a0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Ca
namespace f4m_1426336b0 {
namespace bnet {

class BaseTarget_1426336b0 {};
class DerivedSource_1426336b0 : public BaseTarget_1426336b0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426336b0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426336b0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426336b0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426336b0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426336b0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426336b0>(static_cast<bnet::BaseTarget_1426336b0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426336b0

// @f4 0x1426336d0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@
namespace f4m_1426336e0 {
struct Request1426336e0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426336e0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426336e0 {
    Request1426336e0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request1426336e0* Request1426336e0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_1426336e0

// @f4 0x1426337e0
// ??$_Uninit_def_fill_n@PEAW4Platform@bnet@@_KV?$StdAllocator@W4Platform@bnet@@@_impl@2@W412@@std@@YAXPEAW4Platform@bnet@@_KAEAU?$_Wrap_alloc@V?$StdAllocator@W4Platform@bnet@@@_impl@bnet@@@0@0U_Nonscala
namespace f4m_1426337f0 {
// src: PDB 1.10.155 0x1426337f0
void std_Uninit_def_fill_n(unsigned int* first, unsigned __int64 count)
{
    try {
        for (; count != 0; --count, ++first) {
            if (first != 0)
                *first = 0;
        }
    } catch (...) {
        throw;
    }
}
}   // namespace f4m_1426337f0

// @f4 0x142633810
// ??$_Uninit_def_fill_n@PEAW4Platform@bnet@@_KV?$StdAllocator@W4Platform@bnet@@@_impl@2@W412@@std@@YAXPEAW4Platform@bnet@@_KAEAU?$_Wrap_alloc@V?$StdAllocator@W4Platform@bnet@@@_impl@bnet@@@0@0U_Scalar_p
namespace f4m_142633820 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninit_def_fill_n_2(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_142633820

// @f4 0x142633830
// ??$_Uninitialized_default_fill_n@PEAW4Platform@bnet@@_KU?$_Wrap_alloc@V?$StdAllocator@W4Platform@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAW4Platform@bnet@@_KAEAU?$_Wrap_alloc@V?$StdAllocator@W4Platform@bn
namespace f4m_142633840 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_142633840

// @f4 0x142633890
// ??$transform@PEAVJsonSubString@bnet@@PEAW4Platform@2@V<lambda_30ad536352c3d08415553de9a09d2ed2>@@@std@@YAPEAW4Platform@bnet@@PEAVJsonSubString@2@0PEAW412@V<lambda_30ad536352c3d08415553de9a09d2ed2>@@@Z
namespace f4m_1426338a0 {
struct Empty {};

void* std_Transform(void* a, void* b, void* c, Empty d);

void* std_transform(void* a, void* b, void* c, Empty d)
{
    if (a != b)
    {
        return std_Transform(a, b, c, d);
    }
    return c;
}
}   // namespace f4m_1426338a0

// @f4 0x1426338b0
// ??0?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426338c0 {
// src: PC_PDB_2019 0x1426338c0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426338c0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426338c0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1426338c0::FixedVectorImpl2_1426338c0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1426338c0

// @f4 0x1426338f0
// ??0?$FixedString@D$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_142633900 {
// src: PC_PDB_2019 0x142633900
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142633900 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142633900();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_142633900::FixedVectorImpl2_142633900()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_142633900

// @f4 0x142633950
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBV
namespace f4m_142633960 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142633960;
void impl_FixedVector_CopyStaticToDynamic_2(SmallVec_142633960* self, size_t cap);
void std_vector_push_back(SmallVec_142633960* self, const char* const* val);

struct SmallVec_142633960 {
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

struct CbSlot_142633960 {
    uint8_t unk00[0x18];
    ~CbSlot_142633960();
};

struct CbBase_142633960 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142633960 Clone() const;
};

struct Member215d8_142633960;
void impl_JsonBuilder_ctor(Member215d8_142633960* self);
struct Member215d8_142633960 {
    uint8_t unk00[0x1070];
    Member215d8_142633960() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142633960();
};

struct HttpRequestBase_142633960;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142633960* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142633960 {
    virtual ~HttpRequestBase_142633960();
    uint8_t unk08[0x1158];
    SmallVec_142633960 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142633960(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142633f00 { void AddUserAgentHeader(const void* globalInfo); };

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
enum Platform { kZero = 0 };
template <class Cb>
class HttpRequest : public HttpRequestBase_142633960 {
public:
    Member215d8_142633960 m_215d8;
    CbSlot_142633960 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142633960& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142633960& cb, bool a7)
    : HttpRequestBase_142633960(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142633f00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142633960

// @f4 0x142633a60
// ??0ListPlatformsRequest@Ugc@bnet@@QEAA@AEBVGlobalInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInf
namespace f4m_142633a70 {

struct RequestBase
{
    RequestBase(int kind, void* params, const char* path, int flags, void* context, bool retry);
    virtual ~RequestBase();
};

struct ListPlatformsRequest;
void bnet_BaseHttpRequest_AddBNETKey(ListPlatformsRequest* self);
void bnet_BaseHttpRequest_AddFingerprint(ListPlatformsRequest* self);

struct ListPlatformsRequest : RequestBase
{
    __forceinline ListPlatformsRequest(void* params, void* context)
        : RequestBase(6, params, "/ugc-static/list/platforms", 0, context, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
    }
    virtual ~ListPlatformsRequest();
};

// src: RTTI
ListPlatformsRequest* ListPlatformsRequest_ctor(ListPlatformsRequest* self, void* params, void* context)
{
    self->ListPlatformsRequest::ListPlatformsRequest(params, context);
    return self;
}

}   // namespace f4m_142633a70

// @f4 0x142633ad0
// ??1?$FixedVector@VJsonSubString@bnet@@$07$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_142633ae0 {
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
}   // namespace f4m_142633ae0

// @f4 0x142633b20
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142633b30 {
struct Member_142633b30 {
    ~Member_142633b30();   // 0x14260c2a0
};

struct Base_142633b30 {
    virtual ~Base_142633b30();   // 0x14260c030
};

struct HttpRequest_142633b30 : public Base_142633b30 {
    char unk08[0x215d0];
    Member_142633b30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142633b30();
};

// src: PDB 1.10.155
HttpRequest_142633b30::~HttpRequest_142633b30() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142633b30

// @f4 0x142633b80
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142633b90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142633b90

// @f4 0x142633bc0
// ??1?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAA@XZ
namespace f4m_142633bd0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142633bd0

// @f4 0x142633c00
// ??1ListPlatformsRequest@Ugc@bnet@@UEAA@XZ
namespace f4m_142633c10 {
struct Member_142633c10 {
    ~Member_142633c10();   // 0x14260c2a0
};

struct Base_142633c10 {
    virtual ~Base_142633c10();   // 0x14260c030
};

struct HttpRequest_142633c10 : public Base_142633c10 {
    char unk08[0x215d0];
    Member_142633c10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142633c10();
};

// src: PDB 1.10.155
HttpRequest_142633c10::~HttpRequest_142633c10() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142633c10

// @f4 0x142633c60
// ??4?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142633c70 {
struct CallbackOwnedPointer142633c70 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142633c70* MoveCallbackOwnedPointer_142633c70(CallbackOwnedPointer142633c70* destination, CallbackOwnedPointer142633c70* source)
{
    const CallbackOwnedPointer142633c70::Release sourceRelease = source->release;
    const CallbackOwnedPointer142633c70::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142633c70::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142633c70

// @f4 0x142633d90
// ??_G?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEAAPEAXI@Z
namespace f4m_142633da0 {
extern "C" void op_delete(void* ptr);
extern "C" void* DAT_1465a34c0;

struct Cls_142633da0 {
    void* data;
    void* end;
    void* unk10;
    void* unk18;
};

extern "C" Cls_142633da0* FUN_142633d90(Cls_142633da0* self, uint32_t flags)
{
    void* p = self->data;
    if (p != self->end) {
        self->end = p;
    }
    self->unk18 = nullptr;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->data = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_142633da0

// @f4 0x142633df0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142633e00 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142633e00 {
    ~Member_142633e00();   // 0x14260c2a0
};

struct Base_142633e00 {
    virtual ~Base_142633e00();   // 0x14260c030
};

struct HttpRequest_142633e00 : public Base_142633e00 {
    char unk08[0x215d0];
    Member_142633e00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142633e00() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142633e00(HttpRequest_142633e00* p, unsigned int flags) {
    p->HttpRequest_142633e00::~HttpRequest_142633e00();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142633e00

// @f4 0x142633e70
// ??_GListPlatformsRequest@Ugc@bnet@@UEAAPEAXI@Z
namespace f4m_142633e80 {
// HttpRequest vftable installed while the base subobjects are destroyed.  // src: PDB 1.10.155
extern const unsigned char DAT_143055658[];

extern "C" {
// MemoryManager deallocation used by the deleting destructor path.
void op_delete(void* block);
// bnet::BaseHttpRequest::~BaseHttpRequest  // src: PDB 1.10.155
void bnet_BaseHttpRequest_dtor(void* self);
// bnet::_impl::JsonBuilder::~JsonBuilder  // src: PDB 1.10.155
void impl_JsonBuilder_dtor(void* self);
}

// bnet::Ugc::ListPlatformsRequest layout.  // src: PDB 1.10.155
struct ListPlatformsRequest {
    const unsigned char* vftable;                       // 0x0000
    char pad0[0x215d8 - 0x08];                          // 0x0008
    char jsonBuilder[0x22648 - 0x215d8];                // 0x215d8
    void* callbackArgument;                             // 0x22648
    void* callbackFunction;                             // 0x22650
};

// bnet::Ugc::ListPlatformsRequest::`vector_deleting_destructor'  // src: PDB 1.10.155
ListPlatformsRequest* FUN_142633e70(ListPlatformsRequest* self, int flags)
{
    try {
        self->vftable = DAT_143055658;

        void (*callback)(void*) = (void (*)(void*))self->callbackFunction;
        if (callback != nullptr)
            callback(self->callbackArgument);
        self->callbackArgument = nullptr;

        impl_JsonBuilder_dtor(&self->jsonBuilder);
        __nop();
        bnet_BaseHttpRequest_dtor(self);

        if ((flags & 1) != 0)
            op_delete(self);

        return self;
    } catch (...) {
        op_delete(self);
        throw;
    }
}
}   // namespace f4m_142633e80

// @f4 0x142634870
// ?push_back@?$FixedVector@VJsonSubString@bnet@@$07$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAAXAEBVJsonSubString@3@@Z
namespace f4m_142634880 {
struct Element {
    uint64_t unk00;
    uint64_t unk08;
};

struct ElementVector {
    Element* first;
    Element* last;
    Element* end;

    void std_vector_push_back_2(const Element& element);
};

struct ElementList {
    ElementVector heap;
    size_t count;
    Element items[8];

    void impl_FixedVector_CopyStaticToDynamic(size_t capacity);
    void impl_FixedVector_push_back(const Element& element);
};

// Appends an element: into the inline buffer while it fits, otherwise into the heap vector.
void ElementList::impl_FixedVector_push_back(const Element& element)
{
    if (heap.first != heap.last) {
        heap.std_vector_push_back_2(element);
        count = heap.last - heap.first;
    } else {
        size_t required = count + 1;
        if (required > 8) {
            impl_FixedVector_CopyStaticToDynamic(required);
            heap.std_vector_push_back_2(element);
            count = heap.last - heap.first;
        } else {
            new (&items[required - 1]) Element(element);
            ++count;
        }
    }
}
}   // namespace f4m_142634880

// @f4 0x1426348f0
// ?reserve@?$FixedVector@VJsonSubString@bnet@@$07$00V?$StdAllocator@VJsonSubString@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_142634900 {
struct VectorPair
{
    void* key;
    void* value;
};

struct PairVector
{
    VectorPair* first;
    VectorPair* last;
    VectorPair* limit;

    void impl_FixedVector_reserve(size_t requested);
};

void std_vector_Reallocate(PairVector* vector, size_t capacity);

void PairVector::impl_FixedVector_reserve(size_t requested)
{
    const size_t threshold = first != last ? limit - first : 8;
    if (requested > threshold && size_t(limit - first) < requested)
    {
        if (requested > size_t(-1) / sizeof(VectorPair))
            std::_Xlength_error("vector<T> too long");
        return std_vector_Reallocate(this, requested);
    }
}
}   // namespace f4m_142634900

// @f4 0x142634950
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142634960 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142634960

// @f4 0x142634990
// ?reset@?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426349a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426349a0

// @f4 0x1426349d0
// ?resize@?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426349e0 {
// src: reasoned name from the inline storage and heap range
struct SmallUIntArray {
    uint32_t* heapBegin;
    uint32_t* heapEnd;
    uint32_t* heapCapacityEnd;
    size_t size;
    uint32_t inlineItems[10];

    void Resize(size_t newSize);
};

void impl_FixedVector_CopyStaticToDynamic_3(SmallUIntArray* array, size_t newSize);
void std_vector_resize(SmallUIntArray* array, size_t newSize);

// src: reasoned name from changing the size and initializing new elements
void SmallUIntArray::Resize(size_t newSize)
{
    if (heapBegin == heapEnd) {
        const size_t oldSize = size;
        if (newSize > oldSize) {
            if (newSize > 10) {
                impl_FixedVector_CopyStaticToDynamic_3(this, newSize);
            } else {
                if (oldSize < newSize) {
                    uint32_t* item = inlineItems + oldSize;
                    size_t remaining = newSize - oldSize;
                    do {
                        new (item) uint32_t();
                        ++item;
                    } while (--remaining != 0);
                }
                size = newSize;
                return;
            }
        } else {
            size = newSize;
            return;
        }
    } else {
        std_vector_resize(this, newSize);
        size = heapEnd - heapBegin;
        return;
    }

    std_vector_resize(this, newSize);
    size = heapEnd - heapBegin;
}
}   // namespace f4m_1426349e0

// @f4 0x142634a70
// ?resize@?$vector@W4Platform@bnet@@V?$StdAllocator@W4Platform@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_142634a80 {
namespace bnet
{
enum Platform
{
};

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
}

typedef std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > PlatformVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::Platform> > PlatformAlloc;

void std_Uninit_def_fill_n(bnet::Platform* first, size_t count, PlatformAlloc& al, bnet::Platform* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitDefFillN(bnet::Platform* first, size_t count, PlatformAlloc& al, bnet::Platform* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct PlatformVector : PlatformVec
{
    void std_vector_Tidy();
    void std_vector_resize(size_t _Newsize);
};

// src: reasoned (std::vector<bnet::Platform, StdAllocator>::resize with _Tidy std_vector_Tidy on unwind)
void PlatformVector::std_vector_resize(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            std_vector_Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_142634a80

// @f4 0x142634bd0
// ?str@JsonSubString@bnet@@QEBA?AV?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@XZ
namespace f4m_142634be0 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer_142697170
{
    void* first;
    void* last;
    void* end;
    Buffer_142697170() : first(0), last(0), end(0) {}
    ~Buffer_142697170();
};

struct String_142697170
{
    Buffer_142697170 buffer;
    void* extra;
    char flags;
    String_142697170(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        detail_FixedString_Append(text, length);
    }
    void detail_FixedString_Append(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View_142697170
{
    const char* text;
    unsigned __int64 length;
    String_142697170 bnet_JsonSubString_str() const;
};

String_142697170 View_142697170::bnet_JsonSubString_str() const
{
    return String_142697170(text, length);
}
}   // namespace f4m_142634be0
