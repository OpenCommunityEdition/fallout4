#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426c3be0
// ??$Create@VUpgradeTokenResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUpgradeTokenResult@bnet@@@2@PEAVUpgradeTokenResult@2@@Z
namespace f4m_1426c3bf0 {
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
}   // namespace f4m_1426c3bf0

// @f4 0x1426c3c20
// ??$Delete@VUpgradeTokenResult@bnet@@@Memory@_impl@bnet@@SAXPEAVUpgradeTokenResult@2@@Z
namespace f4m_1426c3c30 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426c3c30_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void impl_Memory_Delete(FUN_1426c3c30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_1426c3c30

// @f4 0x1426c3c60
// ??$Deleter@VUpgradeTokenResult@bnet@@@Memory@_impl@bnet@@SAXPEAVUpgradeTokenResult@2@@Z
namespace f4m_1426c3c70 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426c3c30_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void impl_Memory_Deleter(FUN_1426c3c30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_1426c3c70

// @f4 0x1426c3ca0
// ??$New@VUpgradeTokenResult@bnet@@VAccessToken@2@_N@Memory@_impl@bnet@@SAPEAVUpgradeTokenResult@2@$$QEAVAccessToken@2@$$QEA_N@Z
namespace f4m_1426c3cb0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct FixedString_1426501b0 {
 char* data; char* end; char* capacity; unsigned __int64 length; char local[0x450];
 FixedString_1426501b0(FixedString_1426501b0&&);
 ~FixedString_1426501b0();
};
struct StringValue {
 FixedString_1426501b0 text; unsigned int type;
 StringValue(StringValue&& other):text(static_cast<FixedString_1426501b0&&>(other.text)),type(other.type){}
};
struct StringOption:public StringValue {
 bool enabled;
 StringOption(StringValue&& other,const bool& option):StringValue(static_cast<StringValue&&>(other)),enabled(option){}
};
StringOption* impl_Memory_New(StringValue&& value,const bool& enabled) {
 return new(impl_Memory_s_allocator(0x480)) StringOption(static_cast<StringValue&&>(value),enabled);
}
}   // namespace f4m_1426c3cb0

// @f4 0x1426c3d20
// ??$SetData@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VUpgradeTokenResult@bnet@@@1@@Z
namespace f4m_1426c3d30 {
struct MovePair_1426c3d30 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426c3d30& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426c3d30 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426c3d30 pair;

    void bnet_Callback_SetData(MovePair_1426c3d30* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426c3d30::bnet_Callback_SetData(MovePair_1426c3d30* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426c3d30

// @f4 0x1426c3d70
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseI
namespace f4m_1426c3d80 {
namespace bnet {

class BaseTarget_1426c3d80 {};
class DerivedSource_1426c3d80 : public BaseTarget_1426c3d80 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426c3d80> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426c3d80>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426c3d80*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426c3d80> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426c3d80>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426c3d80>(static_cast<bnet::BaseTarget_1426c3d80*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426c3d80

// @f4 0x1426c3da0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniqueP
namespace f4m_1426c3db0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_1426c3db0

// @f4 0x1426c3de0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VUpgrad
namespace f4m_1426c3df0 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_1426c3df0;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_1426c3df0* self, size_t cap);
void std_vector_push_back(SmallVec_1426c3df0* self, const char* const* val);

struct SmallVec_1426c3df0 {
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

struct CbSlot_1426c3df0 {
    uint8_t unk00[0x18];
    ~CbSlot_1426c3df0();
};

struct CbBase_1426c3df0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426c3df0 Clone() const;
};

struct Member215d8_1426c3df0;
void impl_JsonBuilder_ctor(Member215d8_1426c3df0* self);
struct Member215d8_1426c3df0 {
    uint8_t unk00[0x1070];
    Member215d8_1426c3df0() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_1426c3df0();
};

struct HttpRequestBase_1426c3df0;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_1426c3df0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426c3df0 {
    virtual ~HttpRequestBase_1426c3df0();
    uint8_t unk08[0x1158];
    SmallVec_1426c3df0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426c3df0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426c4310 { void AddUserAgentHeader(const void* globalInfo); };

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
class UpgradeTokenResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426c3df0 {
public:
    Member215d8_1426c3df0 m_215d8;
    CbSlot_1426c3df0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c3df0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UpgradeTokenResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c3df0& cb, bool a7)
    : HttpRequestBase_1426c3df0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c4310*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_1426c3df0

// @f4 0x1426c3ef0
// ??0AccessToken@bnet@@AEAA@$$QEAV?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@W4Type@01@@Z
namespace f4m_1426c3f00 {
struct Object_1426c3f00 {
    char pad00[0x470];
    uint32_t id;  // 470
};
void detail_FixedString_ctor(Object_1426c3f00* object, void* argument);

// Initializes through detail_FixedString_ctor and stores the id at +0x470.
Object_1426c3f00* bnet_AccessToken_ctor(Object_1426c3f00* object, void* argument, uint32_t id)
{
    detail_FixedString_ctor(object, argument);
    object->id = id;
    return object;
}
}   // namespace f4m_1426c3f00

// @f4 0x1426c3f20
// ??0TokenUpgradeRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBVUpgradeTokenInfo@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c3f30 {
struct CbBase_1426c3df0;
extern const char* bnet_TokenUpgradeRequest_ENDPOINT;
struct RequestBodyWriter {
    void impl_JsonBuilder_ObjectBegin();
    void impl_JsonBuilder_AddKeyValue(const char* name, const char* value);
    void impl_JsonBuilder_AddKeyValue_2(const char* name, int value);
    void impl_JsonBuilder_ObjectEnd();
};

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UpgradeTokenResult;
typedef UniquePtr<UpgradeTokenResult> TokenUpgradeResultValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<TokenUpgradeResultValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426c3df0&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char*);
    void bnet_BaseHttpRequest_AddUserToken(const void*, bool);
    void bnet_BaseHttpRequest_AddPlatform();
};
typedef HttpRequest<Callback<TokenUpgradeResultValue,HttpResponseInfo> > TokenUpgradeBase;
struct UpgradeDetails {
    int desiredTokenType;
    const char* username;
    const char* password;
    int securityQuestion;
    const char* securityAnswer;
};
const char* bnet_TokenUpgradeRequest_GetTokenTypeName(int tokenType);
class TokenUpgradeRequest : public TokenUpgradeBase {
public:
    TokenUpgradeRequest(const void* service, const void* session, const UpgradeDetails& details, int, const CbBase_1426c3df0& callback);
private:
    unsigned char beforeWriter[0x215d8 - sizeof(TokenUpgradeBase)];
    RequestBodyWriter writer;
    unsigned char afterWriter[0x22668 - 0x215d8 - sizeof(RequestBodyWriter)];
    int desiredTokenType;
};
// src: TokenUpgradeRequest RTTI, the bound base constructor and its JSON field names.
TokenUpgradeRequest::TokenUpgradeRequest(const void* service, const void* session, const UpgradeDetails& details, int, const CbBase_1426c3df0& callback)
    : TokenUpgradeBase(1, service, bnet_TokenUpgradeRequest_ENDPOINT, 1, callback, false),
      desiredTokenType(details.desiredTokenType)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    bnet_BaseHttpRequest_AddUserToken(session, true);
    bnet_BaseHttpRequest_AddPlatform();
    writer.impl_JsonBuilder_ObjectBegin();
    writer.impl_JsonBuilder_AddKeyValue("desired_token_type", bnet_TokenUpgradeRequest_GetTokenTypeName(details.desiredTokenType));
    writer.impl_JsonBuilder_AddKeyValue("username", details.username);
    writer.impl_JsonBuilder_AddKeyValue("password", details.password);
    writer.impl_JsonBuilder_AddKeyValue_2("security_question", details.securityQuestion);
    writer.impl_JsonBuilder_AddKeyValue("security_answer", details.securityAnswer);
    writer.impl_JsonBuilder_ObjectEnd();
}
}
}   // namespace f4m_1426c3f30

// @f4 0x1426c4050
// ??0UpgradeTokenResult@bnet@@AEAA@$$QEAVAccessToken@1@$$QEA_N@Z
namespace f4m_1426c4060 {
extern "C" void detail_FixedString_ctor(void* self, void* src);

struct Obj_1426c4060 {
    uint8_t unk000[0x470];
    uint32_t unk470;
    uint8_t unk474[4];
    uint8_t unk478;
};

extern "C" Obj_1426c4060* bnet_UpgradeTokenResult_ctor(Obj_1426c4060* self, Obj_1426c4060* src, uint8_t* flag)
{
    detail_FixedString_ctor(self, src);
    self->unk470 = src->unk470;
    self->unk478 = *flag;
    return self;
}
}   // namespace f4m_1426c4060

// @f4 0x1426c40a0
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_1426c40b0 {
struct Member_1426c40b0 {
    ~Member_1426c40b0();   // 0x14260c2a0
};

struct Base_1426c40b0 {
    virtual ~Base_1426c40b0();   // 0x14260c030
};

struct HttpRequest_1426c40b0 : public Base_1426c40b0 {
    char unk08[0x215d0];
    Member_1426c40b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c40b0();
};

// src: PDB 1.10.155
HttpRequest_1426c40b0::~HttpRequest_1426c40b0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c40b0

// @f4 0x1426c4100
// ??1TokenUpgradeRequest@bnet@@UEAA@XZ
namespace f4m_1426c4110 {
struct Member_1426c4110 {
    ~Member_1426c4110();   // 0x14260c2a0
};

struct Base_1426c4110 {
    virtual ~Base_1426c4110();   // 0x14260c030
};

struct HttpRequest_1426c4110 : public Base_1426c4110 {
    char unk08[0x215d0];
    Member_1426c4110 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c4110();
};

// src: PDB 1.10.155
HttpRequest_1426c4110::~HttpRequest_1426c4110() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c4110

// @f4 0x1426c4160
// ??1UpgradeTokenResult@bnet@@QEAA@XZ
namespace f4m_1426c4170 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_UpgradeTokenResult_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426c4170

// @f4 0x1426c41b0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426c41c0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c41c0 {
    ~Member_1426c41c0();   // 0x14260c2a0
};

struct Base_1426c41c0 {
    virtual ~Base_1426c41c0();   // 0x14260c030
};

struct HttpRequest_1426c41c0 : public Base_1426c41c0 {
    char unk08[0x215d0];
    Member_1426c41c0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c41c0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c41c0(HttpRequest_1426c41c0* p, unsigned int flags) {
    p->HttpRequest_1426c41c0::~HttpRequest_1426c41c0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c41c0

// @f4 0x1426c4230
// ??_GTokenUpgradeRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c4240 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c4240 {
    ~Member_1426c4240();   // 0x14260c2a0
};

struct Base_1426c4240 {
    virtual ~Base_1426c4240();   // 0x14260c030
};

struct HttpRequest_1426c4240 : public Base_1426c4240 {
    char unk08[0x215d0];
    Member_1426c4240 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c4240() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c4240(HttpRequest_1426c4240* p, unsigned int flags) {
    p->HttpRequest_1426c4240::~HttpRequest_1426c4240();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c4240

// @f4 0x1426c42b0
// ??_GUpgradeTokenResult@bnet@@QEAAPEAXI@Z
namespace f4m_1426c42c0 {
extern "C" void op_delete(void* ptr);
extern "C" void* DAT_1465a34c0;

struct FUN_142622ef0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" FUN_142622ef0_Struct* FUN_1426c42b0(FUN_142622ef0_Struct* self, uint32_t flags)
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
}   // namespace f4m_1426c42c0

// @f4 0x1426c46d0
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_1426c46e0 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace f4m_1426c46e0

// @f4 0x1426c46f0
// ?GetAdditionalInfo@TokenUpgradeRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_1426c4700 {
const char* bnet_BaseHttpRequest_GetAdditionalInfo(void*, int, void*);

const void* bnet_TokenUpgradeRequest_GetAdditionalInfo(void* apArg1, int apArg2, void* apArg3)
{
    bool is409 = false;
    switch (apArg2)
    {
    case 203:
        return "Possible causes:\012    - This login is valid but further actions are required from the client\012";
    case 400:
        return "Possible causes:\012    - Empty or malformed JSON request body\012    - Invalid security question/answer or password if requesting secure token\012";
    case 401:
        return "Possible causes:\012    - Invalid or missing X-Client-API-key header\012    - Invalid X-Access-Token header\012";
    case 404:
        return "Possible causes:\012    - No account found matching account ID\012    - Multiple accounts found matching account ID\012";
    case 409:
        is409 = true;
        break;
    }
    if (is409)
    {
        return "Possible causes:\012    - Error in credential parameters\012";
    }
    uint8_t* field = *(uint8_t**)((uint8_t*)apArg1 + 0x22648);
    if (field != 0)
    {
        return field + 0x258;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1426c4700

// @f4 0x1426c4760
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_1426c4770 {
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
}   // namespace f4m_1426c4770

// @f4 0x1426c4780
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426c4790 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c4790

// @f4 0x1426c4790
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_1426c47a0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426c47a0

// @f4 0x1426c47a0
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_1426c47b0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c47b0

// @f4 0x1426c47b0
// ?GetTokenTypeName@TokenUpgradeRequest@bnet@@CAPEBDW4Type@AccessToken@2@@Z
namespace f4m_1426c47c0 {
extern const char DAT_14305c518[];
extern const char DAT_142c4bb83[];

const char* bnet_TokenUpgradeRequest_GetTokenTypeName(int32_t securityType)
{
    switch (securityType)
    {
    case 0: return "basic";
    case 1: return "high-security";
    case 2: return "security-questions";
    case 3: return "grace-period";
    case 4: return "legal-document";
    case 5: return DAT_14305c518;
    case 6: return "undefined";
    default: return DAT_142c4bb83;
    }
}
}   // namespace f4m_1426c47c0

// @f4 0x1426c4830
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426c4840 {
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
}   // namespace f4m_1426c4840

// @f4 0x1426c4840
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426c4850 {
void detail_FixedString_Append(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append(apArg1);
}
}   // namespace f4m_1426c4850

// @f4 0x1426c4870
// ?SetError@?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_1426c4880 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426c4880

// @f4 0x1426c4880
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426c4890 {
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
}   // namespace f4m_1426c4890

// @f4 0x1426c4a20
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_1426c4a30 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426c4a30

// @f4 0x1426c4a30
// ?SetStatus@?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426c4a40 {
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
}   // namespace f4m_1426c4a40

// @f4 0x1426c4a40
// ?get@?$UniquePtr@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEBAPEAV?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@XZ
namespace f4m_1426c4a50 {
struct Object_1426c4a50
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_1426c4a50* object)
{
    return object->value;
}
}   // namespace f4m_1426c4a50
