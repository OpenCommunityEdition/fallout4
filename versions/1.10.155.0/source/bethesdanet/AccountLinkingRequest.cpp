#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14264fa40
// ??$CopyTo@V?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_14264fa50 {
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
}   // namespace f4m_14264fa50

// @f4 0x14264faf0
// ??$CopyTo@V?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_14264fb00 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_2(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_2(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_2(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_2(current - 1, 6, output);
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
        detail_FixedString_Append_2(output, &value, 1);
    }
}
}   // namespace f4m_14264fb00

// @f4 0x14264fba0
// ??$Create@VAccountLinkingResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VAccountLinkingResult@bnet@@@2@PEAVAccountLinkingResult@2@@Z
namespace f4m_14264fbb0 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void impl_Memory_Deleter(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr_14264fbb0(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, impl_Memory_Deleter);
}
}   // namespace f4m_14264fbb0

// @f4 0x14264fc60
// ??$New@VAccountLinkingResult@bnet@@VAccessToken@2@V?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Memory@_impl@bnet@@SAPEAVAccountLinkingResult@2@$$QEAVAccessToken@2@$$QEAV?$FixedSt
namespace f4m_14264fc70 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);



struct FixedString_1426501b0 {
    FixedString_1426501b0(FixedString_1426501b0&&);
    unsigned char m_pad[0x470];
};

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {


template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&&);
    unsigned char m_pad[0x420];
};
}}}

typedef bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> > FS1024;




// The first string together with the number behind it.
struct MsgHead {
    FixedString_1426501b0 m_text;
    unsigned int          m_field;

    MsgHead(MsgHead&& other)
      : m_text(static_cast<FixedString_1426501b0&&>(other.m_text)),
        m_field(other.m_field) {}
    ~MsgHead();
};

struct Msg {
    MsgHead m_head;
    unsigned int m_pad;
    FS1024  m_str;

    Msg(MsgHead&& a, FS1024&& b)
      : m_head(static_cast<MsgHead&&>(a)),
        m_str(static_cast<FS1024&&>(b)) {}
};


// src: reasoned
Msg* impl_Memory_New(MsgHead&& a, FS1024&& b)
{
    return new (impl_Memory_s_allocator(0x898)) Msg(static_cast<MsgHead&&>(a), static_cast<FS1024&&>(b));
}
}

// @f4 0x14264fce0
// ??$SetData@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VAccountLinkingResult@bnet@@@1@
namespace f4m_14264fcf0 {
struct MovePair_14264fcf0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14264fcf0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14264fcf0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14264fcf0 pair;

    void bnet_Callback_SetData(MovePair_14264fcf0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14264fcf0::bnet_Callback_SetData(MovePair_14264fcf0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14264fcf0

// @f4 0x14264fd30
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpRespo
namespace f4m_14264fd40 {
namespace bnet {

class BaseTarget_14264fd40 {};
class DerivedSource_14264fd40 : public BaseTarget_14264fd40 {};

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
bnet::UniquePtr<bnet::BaseTarget_14264fd40> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14264fd40>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14264fd40*))
{
    bnet::UniquePtr<bnet::DerivedSource_14264fd40> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14264fd40>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14264fd40>(static_cast<bnet::BaseTarget_14264fd40*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14264fd40

// @f4 0x14264fd60
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$Uniqu
namespace f4m_14264fd70 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14264fd70

// @f4 0x1426500e0
// ??$str@V?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_1426500f0 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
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
    char local[1024];
};
typedef impl_FixedString_dtor FixedString1024;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo(FixedString1024& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426500f0
template <>
FixedString1024 bnet::JsonSubString::str<FixedString1024>() const
{
    FixedString1024 result;
    bnet_JsonSubString_CopyTo(result);
    return result;
}
}   // namespace f4m_1426500f0

// @f4 0x142650130
// ??$str@V?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_142650140 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1100, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor_2
{
public:
    impl_FixedString_dtor_2() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~impl_FixedString_dtor_2();

    TextStorage storage;
    uint64_t length;
    char local[1100];
};
typedef impl_FixedString_dtor_2 FixedString1100;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_2(FixedString1100& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x142650140
template <>
FixedString1100 bnet::JsonSubString::str<FixedString1100>() const
{
    FixedString1100 result;
    bnet_JsonSubString_CopyTo_2(result);
    return result;
}
}   // namespace f4m_142650140

// @f4 0x142650180
// ??0?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_142650190 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142650190

// @f4 0x1426501a0
// ??0?$FixedString@D$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_1426501b0 {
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

void detail_FixedString_Append_2(void* self, const char* s, size_t n);

struct FixedString_1426501b0 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426501b0(FixedString_1426501b0&& other);
};

FixedString_1426501b0::FixedString_1426501b0(FixedString_1426501b0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append_2(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426501b0

// @f4 0x142650230
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VAcco
namespace f4m_142650240 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142650240;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142650240* self, size_t cap);
void std_vector_push_back(SmallVec_142650240* self, const char* const* val);

struct SmallVec_142650240 {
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

struct CbSlot_142650240 {
    uint8_t unk00[0x18];
    ~CbSlot_142650240();
};

struct CbBase_142650240 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142650240 Clone() const;
};

struct Member215d8_142650240;
void impl_JsonBuilder_ctor(Member215d8_142650240* self);
struct Member215d8_142650240 {
    uint8_t unk00[0x1070];
    Member215d8_142650240() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142650240();
};

struct HttpRequestBase_142650240;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142650240* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142650240 {
    virtual ~HttpRequestBase_142650240();
    uint8_t unk08[0x1158];
    SmallVec_142650240 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142650240(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426508a0 { void AddUserAgentHeader(const void* globalInfo); };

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
class AccountLinkingResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_142650240 {
public:
    Member215d8_142650240 m_215d8;
    CbSlot_142650240 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142650240& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142650240& cb, bool a7)
    : HttpRequestBase_142650240(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426508a0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142650240

// @f4 0x142650340
// ??0AccessToken@bnet@@AEAA@$$QEAV?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@H@Z
namespace f4m_142650350 {
struct Codec {
    void detail_FixedString_ctor(void* source, uint32_t kind);
    Codec* bnet_AccessToken_ctor(void* source, uint32_t kind);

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint32_t mode;
};

// Sets the object up through the shared step, then picks its mode from the kind code: 0x4F4C gives 5, 0x4F4D gives
// 4, 0x4F4E gives 3 and anything else 0. Returns the object.
Codec* Codec::bnet_AccessToken_ctor(void* source, uint32_t kind)
{
    detail_FixedString_ctor(source, kind);
    switch (kind) {
    case 0x4F4C:
        mode = 5;
        break;
    case 0x4F4D:
        mode = 4;
        break;
    case 0x4F4E:
        mode = 3;
        break;
    default:
        mode = 0;
        break;
    }
    return this;
}
}   // namespace f4m_142650350

// @f4 0x1426503d0
// ??0AccessToken@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426503e0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x470];
	unsigned int u470;
};

struct Object
{
	char pad00[0x470];
	unsigned int u470;
};

void detail_FixedString_ctor();

Object* bnet_AccessToken_ctor_2(Object* apThis, Arg1* apArg1)
{
	detail_FixedString_ctor();
	apThis->u470 = apArg1->u470;
	return apThis;
}
}   // namespace f4m_1426503e0

// @f4 0x142650570
// ??0AccountLinkingResult@bnet@@AEAA@$$QEAVAccessToken@1@$$QEAV?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_142650580 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    ~FixedString();
    void* buf[0x80];
};
}}}

typedef bnet::_impl::_detail::FixedString<char, 1024, 1, 1, bnet::_impl::StdAllocator<char> > Str;

struct Base_FUN_1426501b0
{
    Base_FUN_1426501b0(const Base_FUN_1426501b0& o);
    ~Base_FUN_1426501b0();
    char pad[0x470];
};

struct MsgHeader_142650580 : Base_FUN_1426501b0
{
    uint32_t value;
};

struct Msg_142650580 : MsgHeader_142650580
{
    Msg_142650580(const Msg_142650580& other, Str&& s);
    Str str;
};

Msg_142650580::Msg_142650580(const Msg_142650580& other, Str&& s)
    : MsgHeader_142650580(other), str((Str&&)s)
{
}
}   // namespace f4m_142650580

// @f4 0x1426505d0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426505e0 {
struct Member_1426505e0 {
    ~Member_1426505e0();   // 0x14260c2a0
};

struct Base_1426505e0 {
    virtual ~Base_1426505e0();   // 0x14260c030
};

struct HttpRequest_1426505e0 : public Base_1426505e0 {
    char unk08[0x215d0];
    Member_1426505e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426505e0();
};

// src: PDB 1.10.155
HttpRequest_1426505e0::~HttpRequest_1426505e0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426505e0

// @f4 0x142650630
// ??1AccountLinkingRequest@bnet@@UEAA@XZ
namespace f4m_142650640 {
struct Member_142650640 {
    ~Member_142650640();   // 0x14260c2a0
};

struct Base_142650640 {
    virtual ~Base_142650640();   // 0x14260c030
};

struct HttpRequest_142650640 : public Base_142650640 {
    char unk08[0x215d0];
    Member_142650640 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142650640();
};

// src: PDB 1.10.155
HttpRequest_142650640::~HttpRequest_142650640() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142650640

// @f4 0x142650690
// ??1AccountLinkingResult@bnet@@QEAA@XZ
namespace f4m_1426506a0 {
extern void (*DAT_1465a34c0)(void* allocation);

struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    ~Buffer()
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

struct WorkBuffers
{
    Buffer primary;
    Buffer& SecondaryBuffer()
    {
        const size_t secondaryBufferOffset = 0x478;
        return *reinterpret_cast<Buffer*>(reinterpret_cast<char*>(this) + secondaryBufferOffset);
    }

    void bnet_AccountLinkingResult_dtor();
};

void WorkBuffers::bnet_AccountLinkingResult_dtor()
{
    SecondaryBuffer().Buffer::~Buffer();
    primary.Buffer::~Buffer();
}
}   // namespace f4m_1426506a0

// @f4 0x142650710
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142650720 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142650720 {
    ~Member_142650720();   // 0x14260c2a0
};

struct Base_142650720 {
    virtual ~Base_142650720();   // 0x14260c030
};

struct HttpRequest_142650720 : public Base_142650720 {
    char unk08[0x215d0];
    Member_142650720 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142650720() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142650720(HttpRequest_142650720* p, unsigned int flags) {
    p->HttpRequest_142650720::~HttpRequest_142650720();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142650720

// @f4 0x142650790
// ??_GAccountLinkingRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426507a0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426507a0 {
    ~Member_1426507a0();   // 0x14260c2a0
};

struct Base_1426507a0 {
    virtual ~Base_1426507a0();   // 0x14260c030
};

struct HttpRequest_1426507a0 : public Base_1426507a0 {
    char unk08[0x215d0];
    Member_1426507a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426507a0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426507a0(HttpRequest_1426507a0* p, unsigned int flags) {
    p->HttpRequest_1426507a0::~HttpRequest_1426507a0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426507a0

// @f4 0x142650810
// ??_GAccountLinkingResult@bnet@@QEAAPEAXI@Z
namespace f4m_142650820 {
extern void (*DAT_1465a34c0)(void* allocation);
void op_delete(void* allocation);

struct Buffer
{
    void* storage;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (storage)
        {
            DAT_1465a34c0(storage);
            storage = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Workspace
{
    Buffer primary;
    uint8_t workspaceState[0x460];
    Buffer scratch;

    Workspace* FUN_142650810(uint32_t deletionFlags);
};

Workspace* Workspace::FUN_142650810(uint32_t deletionFlags)
{
    scratch.Release();
    primary.Release();
    if (deletionFlags & 1)
        op_delete(this);
    return this;
}
}   // namespace f4m_142650820

// @f4 0x142650970
// ?Append@?$FixedString@D$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_142650980 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1099;
    }

    void detail_FixedString_Append_2(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1100];
};

void FixedString::detail_FixedString_Append_2(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142650980

// @f4 0x142650f80
// ?SetBody@AccountLinkingRequest@bnet@@AEAAXPEBD@Z
namespace f4m_142650f90 {
struct Writer_142650f90
{
    void impl_JsonBuilder_ObjectBegin() throw();
    void impl_JsonBuilder_ObjectBegin_2(const char* name) throw();
    void impl_JsonBuilder_AddKeyValue(const char* name, void* value) throw();
    void impl_JsonBuilder_ObjectEnd() throw();
};

struct Owner_142650f90
{
    char pad[0x215d8];
    Writer_142650f90 writer;    // 0x215d8

    void bnet_AccountLinkingRequest_SetBody(void* token);
};

void Owner_142650f90::bnet_AccountLinkingRequest_SetBody(void* token)
{
    writer.impl_JsonBuilder_ObjectBegin();
    writer.impl_JsonBuilder_ObjectBegin_2("payload");
    writer.impl_JsonBuilder_AddKeyValue("token", token);
    writer.impl_JsonBuilder_ObjectEnd();
    writer.impl_JsonBuilder_ObjectEnd();
}
}   // namespace f4m_142650f90

// @f4 0x142650ff0
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_142651000 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void impl_UniquePtrFactory_StaticCast(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    impl_UniquePtrFactory_StaticCast(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142651000

// @f4 0x142651190
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426511a0 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426511a0

// @f4 0x1426511a0
// ?SetStatus@?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426511b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m30);
}
}   // namespace f4m_1426511b0

// @f4 0x1426511b0
// ?append@?$FixedString@D$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426511c0 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426511c0
