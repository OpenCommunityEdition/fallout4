#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <stdexcept>
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142667540
// ??$CopyTo@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_142667550 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        detail_FixedString_Append(output, &value, 1);
    }
}
}   // namespace f4m_142667550

// @f4 0x142667680
// ??$SetData@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAAX$$QEA
namespace f4m_142667690 {
// A text buffer with 2000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer667690
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}
};

// Takes over the other buffer's heap block.
void std_vector_op_assign(TextBuffer667690* a_buffer, TextBuffer667690* a_other);
// Appends a_length bytes of text.
void detail_FixedString_Append(TextBuffer667690* a_buffer, const char* a_text, unsigned long long a_length);

// An object with a flag at +0x10 and a text buffer at +0x18.
struct TextHolder667690
{
	void*             unk00;   // 00
	void*             unk08;   // 08
	bool              m_set;   // 10
	TextBuffer667690  m_text;  // 18

	void bnet_Callback_SetData(TextBuffer667690* a_other);
};

// Marks the holder set and moves the other buffer's text into its own: a heap block is taken over (with the length),
// inline text is copied; the other buffer is left empty.
void TextHolder667690::bnet_Callback_SetData(TextBuffer667690* a_other)
{
	m_set = true;
	TextBuffer667690& text = m_text;
	text.Clear();
	if (a_other->HeapCapacity()) {
		std_vector_op_assign(&text, a_other);
		text.m_length = a_other->m_length;
	} else {
		detail_FixedString_Append(&text, a_other->m_inline, a_other->m_length);
	}
	a_other->Clear();
}
}   // namespace f4m_142667690

// @f4 0x1426676f0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@2@@?$UniquePtr@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAll
namespace f4m_142667700 {
namespace bnet {

class BaseTarget_142667700 {};
class DerivedSource_142667700 : public BaseTarget_142667700 {};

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
bnet::UniquePtr<bnet::BaseTarget_142667700> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142667700>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142667700*))
{
    bnet::UniquePtr<bnet::DerivedSource_142667700> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142667700>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142667700>(static_cast<bnet::BaseTarget_142667700*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142667700

// @f4 0x142667720
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@
namespace f4m_142667730 {
extern const char impl_Memory_Deleter[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter, key, 0);
    return self;
}
}   // namespace f4m_142667730

// @f4 0x142667910
// ??$str@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_142667920 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<2000, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor
{
public:
    impl_FixedString_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~impl_FixedString_dtor();

    TextStorage storage;
    uint64_t length;
    char local[2000];
};
typedef impl_FixedString_dtor FixedString2000;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo(FixedString2000& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x142667920
template <>
FixedString2000 bnet::JsonSubString::str<FixedString2000>() const
{
    FixedString2000 result;
    bnet_JsonSubString_CopyTo(result);
    return result;
}
}   // namespace f4m_142667920

// @f4 0x142667960
// ??0?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_142667970 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142667970

// @f4 0x142667980
// ??0?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_142667990 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void detail_FixedString_Append(void* self, const char* s, size_t n);

struct FixedString_142667990 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_142667990(FixedString_142667990&& other);
};

FixedString_142667990::FixedString_142667990(FixedString_142667990&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_142667990

// @f4 0x142667a10
// ??0?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callb
namespace f4m_142667a20 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142667a20;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142667a20* self, size_t cap);
void std_vector_push_back(SmallVec_142667a20* self, const char* const* val);

struct SmallVec_142667a20 {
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

struct CbSlot_142667a20 {
    uint8_t unk00[0x18];
    ~CbSlot_142667a20();
};

struct CbBase_142667a20 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142667a20 Clone() const;
};

struct Member215d8_142667a20;
void impl_JsonBuilder_ctor(Member215d8_142667a20* self);
struct Member215d8_142667a20 {
    uint8_t unk00[0x1070];
    Member215d8_142667a20() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142667a20();
};

struct HttpRequestBase_142667a20;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142667a20* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142667a20 {
    virtual ~HttpRequestBase_142667a20();
    uint8_t unk08[0x1158];
    SmallVec_142667a20 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142667a20(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426680d0 { void AddUserAgentHeader(const void* globalInfo); };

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

template <class Cb>
class HttpRequest : public HttpRequestBase_142667a20 {
public:
    Member215d8_142667a20 m_215d8;
    CbSlot_142667a20 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142667a20& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<2000, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142667a20& cb, bool a7)
    : HttpRequestBase_142667a20(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426680d0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142667a20

// @f4 0x142667dc0
// ??1?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142667dd0 {
struct Member_142667dd0 {
    ~Member_142667dd0();   // 0x14260c2a0
};

struct Base_142667dd0 {
    virtual ~Base_142667dd0();   // 0x14260c030
};

struct HttpRequest_142667dd0 : public Base_142667dd0 {
    char unk08[0x215d0];
    Member_142667dd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142667dd0();
};

// src: PDB 1.10.155
HttpRequest_142667dd0::~HttpRequest_142667dd0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142667dd0

// @f4 0x142667e20
// ??1?$UniquePtr@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142667e30 {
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
}   // namespace f4m_142667e30

// @f4 0x142667e60
// ??1AccountUpgradeAnonymousToQuickRequest@bnet@@UEAA@XZ
namespace f4m_142667e70 {
struct Member_142667e70 {
    ~Member_142667e70();   // 0x14260c2a0
};

struct Base_142667e70 {
    virtual ~Base_142667e70();   // 0x14260c030
};

struct HttpRequest_142667e70 : public Base_142667e70 {
    char unk08[0x215d0];
    Member_142667e70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142667e70();
};

// src: PDB 1.10.155
HttpRequest_142667e70::~HttpRequest_142667e70() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142667e70

// @f4 0x142667ec0
// ??4?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_142667ed0 {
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
}   // namespace f4m_142667ed0

// @f4 0x142667f30
// ??4?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142667f40 {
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
}   // namespace f4m_142667f40

// @f4 0x142667fc0
// ??_G?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142667fd0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142667fd0 {
    ~Member_142667fd0();   // 0x14260c2a0
};

struct Base_142667fd0 {
    virtual ~Base_142667fd0();   // 0x14260c030
};

struct HttpRequest_142667fd0 : public Base_142667fd0 {
    char unk08[0x215d0];
    Member_142667fd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142667fd0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142667fd0(HttpRequest_142667fd0* p, unsigned int flags) {
    p->HttpRequest_142667fd0::~HttpRequest_142667fd0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142667fd0

// @f4 0x142668040
// ??_GAccountUpgradeAnonymousToQuickRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142668050 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142668050 {
    ~Member_142668050();   // 0x14260c2a0
};

struct Base_142668050 {
    virtual ~Base_142668050();   // 0x14260c030
};

struct HttpRequest_142668050 : public Base_142668050 {
    char unk08[0x215d0];
    Member_142668050 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142668050() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142668050(HttpRequest_142668050* p, unsigned int flags) {
    p->HttpRequest_142668050::~HttpRequest_142668050();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142668050

// @f4 0x1426682f0
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_142668300 {
struct TargetObject
{
    uint8_t unk00[0x22648];
    void* unk_22648;
};

struct SubObject
{
    uint8_t unk00[0xa38];
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(TargetObject* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo(TargetObject* self)
{
    void* ptr = self->unk_22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0xa38);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace f4m_142668300

// @f4 0x142668310
// ?GetBody@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_142668320 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142668320

// @f4 0x142668330
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_142668340 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142668340

// @f4 0x142668340
// ?GetOperationId@?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEBA_KXZ
namespace f4m_142668350 {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId(void** block)
{
    return block[1];
}
}   // namespace f4m_142668350

// @f4 0x142668350
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_142668360 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142668360

// @f4 0x142668360
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_142668370 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142668370

// @f4 0x142668370
// ?GetStatus@?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAAAEAVHttpResponseInfo@2@XZ
namespace f4m_142668380 {
struct Obj { char m_pad[1]; };
Obj* bnet_Callback_GetStatus(Obj* self) { return (Obj*)((char*)self + 0x810); }
}   // namespace f4m_142668380

// @f4 0x142668380
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_142668390 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace f4m_142668390

// @f4 0x142668390
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426683a0 {
extern "C" void detail_FixedString_Append_2(void* self);

struct Cls_1426683a0 {
    uint8_t unk00[0x22648];
    uint8_t* unk22648;
};

extern "C" void bnet_HttpRequest_SetAdditionalInfo(Cls_1426683a0* self)
{
    uint8_t* rcx = self->unk22648;
    if (*reinterpret_cast<uint64_t*>(rcx + 0xa30) != 0) {
        return;
    }
    rcx += 0xa28;
    *reinterpret_cast<uint64_t*>(rcx + 8) = 0;
    *reinterpret_cast<uint8_t*>(rcx + 0x10) = 0;
    detail_FixedString_Append_2(rcx);
}
}   // namespace f4m_1426683a0

// @f4 0x1426683c0
// ?SetError@?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_1426683d0 {
struct Obj {
    char m_pad_0x0[0x808];
    void* m_value;
};

void bnet_Callback_SetError(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426683d0

// @f4 0x1426683d0
// ?SetError@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426683e0 {
uint64_t impl_UniquePtrFactory_StaticCast(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x808) = arg3;
    impl_UniquePtrFactory_StaticCast(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_1426683e0

// @f4 0x142668580
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_142668590 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142668590

// @f4 0x142668590
// ?SetStatus@?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426685a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x810];
    unsigned char m810; // +0x810
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m810);
}
}   // namespace f4m_1426685a0

// @f4 0x1426685a0
// ?StaticBuffer@?$FixedVector@H$0BA@$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@AEBAPEBH_K@Z
namespace f4m_1426685b0 {
struct Object_1426685b0
{
    uint32_t* impl_FixedVector_StaticBuffer(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_1426685b0::impl_FixedVector_StaticBuffer(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_1426685b0

// @f4 0x1426685b0
// ?append@?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426685c0 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_1426685c0

// @f4 0x142668630
// ?reset@?$UniquePtr@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142668640 {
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
}   // namespace f4m_142668640
