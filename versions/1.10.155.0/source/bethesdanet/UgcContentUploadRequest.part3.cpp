#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <xmemory>
#include <stdint.h>
#include <vector>
#include <string.h>

// @f4 0x142627af0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@?$UniquePtr@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@KA?AV?$UniqueP
namespace f4m_142627b00 {
namespace bnet {

class BaseTarget_142627b00 {};
class DerivedSource_142627b00 : public BaseTarget_142627b00 {};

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
bnet::UniquePtr<bnet::BaseTarget_142627b00> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142627b00>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142627b00*))
{
    bnet::UniquePtr<bnet::DerivedSource_142627b00> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142627b00>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142627b00>(static_cast<bnet::BaseTarget_142627b00*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142627b00

// @f4 0x142627b20
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Callback@W4
namespace f4m_142627b30 {
struct Request142627b30;
// The completion callback.
void impl_Memory_Deleter(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142627b30* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142627b30 {
    Request142627b30* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter as its callback.
Request142627b30* Request142627b30::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter, context, 0);
    return this;
}
}   // namespace f4m_142627b30

// @f4 0x142627b90
// ??0?$FixedString@$0PNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_142627ba0 {
// src: PC_PDB_2019 0x142627ba0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142627ba0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142627ba0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_142627ba0::FixedVectorImpl2_142627ba0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_142627ba0

// @f4 0x142627bd0
// ??0?$FixedString@D$0PNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_142627be0 {
// src: PC_PDB_2019 0x142627be0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142627be0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142627be0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_142627be0::FixedVectorImpl2_142627be0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_142627be0

// @f4 0x142627c10
// ??0?$HttpRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpRes
namespace f4m_142627c20 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142627c20;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142627c20* self, size_t cap);
void std_vector_push_back(SmallVec_142627c20* self, const char* const* val);

struct SmallVec_142627c20 {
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

struct CbSlot_142627c20 {
    uint8_t unk00[0x18];
    ~CbSlot_142627c20();
};

struct CbBase_142627c20 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142627c20 Clone() const;
};

struct Member215d8_142627c20;
void impl_JsonBuilder_ctor(Member215d8_142627c20* self);
struct Member215d8_142627c20 {
    uint8_t unk00[0x1070];
    Member215d8_142627c20() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142627c20();
};

struct HttpRequestBase_142627c20;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142627c20* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142627c20 {
    virtual ~HttpRequestBase_142627c20();
    uint8_t unk08[0x1158];
    SmallVec_142627c20 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142627c20(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426282b0 { void AddUserAgentHeader(const void* globalInfo); };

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
namespace UgcType { enum UploadStatus { kZero = 0 }; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142627c20 {
public:
    Member215d8_142627c20 m_215d8;
    CbSlot_142627c20 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142627c20& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UgcType::UploadStatus, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142627c20& cb, bool a7)
    : HttpRequestBase_142627c20(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426282b0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142627c20

// @f4 0x142627d10
// ??0?$UgcUploadRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD2PEBE_K2AEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseI
namespace f4m_142627d20 {
struct CbBase_142627c20;
extern const char DAT_1430536d0[];
extern const char DAT_1430536f8[];

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace UgcType { enum UploadStatus : int; }
typedef UgcType::UploadStatus UploadResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UploadResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142627c20&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void*, bool);
    void bnet_BaseHttpRequest_AddContentType(const char*);
};
typedef HttpRequest<Callback<UploadResult,HttpResponseInfo> > UploadRequestBase;
struct UploadBytes {
    unsigned char* first;
    unsigned char* last;
    unsigned char* limit;
    UploadBytes() : first(nullptr), last(nullptr), limit(nullptr) {}
    void std_vector_resize(size_t size);
};
typedef Callback<UgcType::UploadStatus, HttpResponseInfo> UploadCallback;
template<class C> class UgcUploadRequest;
template<> class UgcUploadRequest<UploadCallback> : public UploadRequestBase {
public:
    UgcUploadRequest(const void* options, const void* service, const char* firstHeader, const char* secondHeader, const void* data, size_t size, const void* endpoint, const CbBase_142627c20& callback);
private:
    unsigned char storage[0x22668 - sizeof(UploadRequestBase)];
    UploadBytes bytes;
    void bnet_BaseHttpRequest_AddHeader(const char*, const char* const*);
    void bnet_BaseHttpRequest_AddHeader_2(const char*, const char* const*);
};
// src: request RTTI, header keys and the byte vector used for the upload.
UgcUploadRequest<UploadCallback>::UgcUploadRequest(const void* options, const void* service, const char* firstHeader, const char* secondHeader, const void* data, size_t size, const void* endpoint, const CbBase_142627c20& callback)
    : UploadRequestBase(6, service, endpoint, 1, callback, true)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options, true);
    bnet_BaseHttpRequest_AddHeader(DAT_1430536d0, &firstHeader);
    bnet_BaseHttpRequest_AddHeader_2(DAT_1430536f8, &secondHeader);
    bnet_BaseHttpRequest_AddContentType("application/octet-stream");
    bytes.std_vector_resize(size);
    memcpy(bytes.first, data, size);
}
}
}   // namespace f4m_142627d20

// @f4 0x142627e50
// ??0UgcContentUploadRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD2PEBE_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@1@@Z
namespace f4m_142627e60 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_1430536b8[];
extern void* DAT_143053648[];
void bnet_UgcUploadRequest_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* bnet_UgcContentUploadRequest_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	bnet_UgcUploadRequest_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, auiArg6, DAT_1430536b8, auiArg7);
	apThis->pVtable = DAT_143053648;
	return apThis;
}
}   // namespace f4m_142627e60

// @f4 0x142627ec0
// ??1?$FixedString@$0PNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142627ed0 {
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
}   // namespace f4m_142627ed0

// @f4 0x142627ef0
// ??1?$FixedString@D$0PNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142627f00 {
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
}   // namespace f4m_142627f00

// @f4 0x142627f20
// ??1?$HttpRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142627f30 {
struct Member_142627f30 {
    ~Member_142627f30();   // 0x14260c2a0
};

struct Base_142627f30 {
    virtual ~Base_142627f30();   // 0x14260c030
};

struct HttpRequest_142627f30 : public Base_142627f30 {
    char unk08[0x215d0];
    Member_142627f30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142627f30();
};

// src: PDB 1.10.155
HttpRequest_142627f30::~HttpRequest_142627f30() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142627f30

// @f4 0x142627f80
// ??1?$UgcUploadRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142627f90 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    class HttpResponseInfo;

    class UgcType
    {
    public:
        enum UploadStatus { UploadStatus_None = 0 };
    };

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();
        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
        char pad2[0x22668 - 0x22658];
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    class HttpRequestOwner_FUN_142627f90 : public HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >
    {
    public:
        void bnet_UgcUploadRequest_dtor();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_FUN_142627f90::bnet_UgcUploadRequest_dtor()
    {
        if (extraBegin)
        {
            DAT_1465a34c0(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >;
}
}   // namespace f4m_142627f90

// @f4 0x142628010
// ??1?$UniquePtr@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142628020 {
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
}   // namespace f4m_142628020

// @f4 0x142628050
// ??1?$Vector@E@_impl@bnet@@QEAA@XZ
namespace f4m_142628060 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_Vector_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142628060

// @f4 0x142628090
// ??4?$FixedString@_W$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEB_W@Z
namespace f4m_1426280a0 {
void detail_FixedString_Append_2(void* self);

struct WidgetData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint16_t unk20;
};

WidgetData* detail_FixedString_op_assign(WidgetData* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk08 = self->unk00;
    detail_FixedString_Append_2(self);
    return self;
}
}   // namespace f4m_1426280a0

// @f4 0x1426280c0
// ??4?$FixedWString@$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEB_W@Z
namespace f4m_1426280d0 {
void detail_FixedString_Append_2(void*);

void* impl_FixedWString_op_assign(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    detail_FixedString_Append_2(apArg1);
    return apArg1;
}
}   // namespace f4m_1426280d0

// @f4 0x1426280f0
// ??4?$FixedWString@$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_142628100 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedWString_Set(void* apThis, const void* apString, __int64 aiLength);

void* impl_FixedWString_op_assign_2(void* apThis, const void* apString)
{
	impl_FixedWString_Set(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_142628100

// @f4 0x142628130
// ??4?$NetString@$0DA@$00$00@bnet@@QEAAAEAV01@PEB_W@Z
namespace f4m_142628140 {
// Layout of the object operated on by bnet_NetString_op_assign.
// Offset 0x00 and 0x08 hold pointers, 0x10 is unused here,
// 0x18 holds a 64-bit field and 0x20 a 16-bit field.
struct FUN_142628140_Target {
    void* first;
    void* second;
    uint64_t unused10;
    uint64_t clear18;
    uint16_t clear20;
};

// src: callee at 0x14260cf40, invoked with the object pointer in rcx.
extern "C" void detail_FixedString_Append_2(FUN_142628140_Target* object);

FUN_142628140_Target* bnet_NetString_op_assign(FUN_142628140_Target* object) {
    object->clear18 = 0;
    object->clear20 = 0;
    object->second = object->first;
    detail_FixedString_Append_2(object);
    return object;
}
}   // namespace f4m_142628140

// @f4 0x142628160
// ??4?$NetString@$0PNA@$00$00@bnet@@QEAAAEAV01@PEBD@Z
namespace f4m_142628170 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedWString_Set(void* apThis, const void* apString, __int64 aiLength);

void* bnet_NetString_op_assign_2(void* apThis, const void* apString)
{
	impl_FixedWString_Set(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_142628170

// @f4 0x1426281c0
// ??_G?$HttpRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426281d0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426281d0 {
    ~Member_1426281d0();   // 0x14260c2a0
};

struct Base_1426281d0 {
    virtual ~Base_1426281d0();   // 0x14260c030
};

struct HttpRequest_1426281d0 : public Base_1426281d0 {
    char unk08[0x215d0];
    Member_1426281d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426281d0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426281d0(HttpRequest_1426281d0* p, unsigned int flags) {
    p->HttpRequest_1426281d0::~HttpRequest_1426281d0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426281d0

// @f4 0x142628240
// ??_G?$UgcUploadRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142628250 {
void bnet_UgcUploadRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142628240(void* apArg1, int apArg2)
{
    bnet_UgcUploadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142628250

// @f4 0x142628270
// ??_GUgcContentUploadRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142628280 {
void bnet_UgcUploadRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142628270(void* apArg1, int apArg2)
{
    bnet_UgcUploadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142628280

// @f4 0x142628380
// ?Append@?$FixedString@D$0PNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_142628390 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize_2(void* self, size_t newCap);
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
        return diff ? (diff - 1) : 4047;
    }

    void detail_FixedString_Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4048];
};

void FixedString::detail_FixedString_Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize_2(this, newLen + 1);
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
}   // namespace f4m_142628390

// @f4 0x142628570
// ?ApplyResponse@?$UgcUploadRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142628580 {
struct HttpResp_142628a10 {
    unsigned int transportState;
    int status;
};

class ReqHandler_142628a10 {
public:
    void OnHttpError(HttpResp_142628a10*);
};

int bnet_HttpResponse_GetCode(const HttpResp_142628a10*);
bool bnet_HttpResponse_HasError(const HttpResp_142628a10*);
unsigned __int64 bnet_StatusCodeToUslError(int, int);

namespace bnet {

class BaseCallback;

template<class T>
class UniquePtr {
public:
    T* pointer;
    UniquePtr(UniquePtr&&);
    ~UniquePtr();
};

struct UploadCallback {
    unsigned char callbackBase[16];
    bool hasStatus;
    unsigned int status;
    unsigned __int64 error;
    void SetStatus(unsigned int value) {
        hasStatus = true;
        status = value;
    }
};

}

bnet::UniquePtr<bnet::BaseCallback> impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::UploadCallback>&&);

namespace bnet {

template<class Callback>
class UgcUploadRequest {
public:
    virtual ~UgcUploadRequest();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual UniquePtr<BaseCallback> OnError(unsigned __int64);

    unsigned char requestState[0x22640];
    UniquePtr<Callback> callback;

    UniquePtr<BaseCallback> ApplyResponse(HttpResp_142628a10&& response);
};

// src: RTTI ?$UgcUploadRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet
template<>
UniquePtr<BaseCallback> UgcUploadRequest<UploadCallback>::ApplyResponse(HttpResp_142628a10&& response) {
    reinterpret_cast<ReqHandler_142628a10*>(this)->OnHttpError(&response);
    int status = response.status;
    int code = bnet_HttpResponse_GetCode(&response);
    unsigned __int64 error = bnet_StatusCodeToUslError(status, code);
    if (bnet_HttpResponse_HasError(&response)) {
        if (response.status == 403) {
            callback.pointer->SetStatus(25);
        } else {
            callback.pointer->SetStatus(26);
        }
        return OnError(error);
    }
    callback.pointer->error = error;
    callback.pointer->SetStatus(24);
    return impl_UniquePtrFactory_StaticCast(static_cast<UniquePtr<UploadCallback>&&>(callback));
}

}
}   // namespace f4m_142628580

// @f4 0x1426289b0
// ?SetError@?$HttpRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426289c0 {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void impl_UniquePtrFactory_StaticCast(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    impl_UniquePtrFactory_StaticCast(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426289c0

// @f4 0x142628b50
// ?SetSetupError@?$HttpRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_142628b60 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142628b60

// @f4 0x142628b60
// ?SetStatus@?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_142628b70 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m20);
}
}   // namespace f4m_142628b70

// @f4 0x142628b70
// ?c_str@?$FixedString@D$0PNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBAPEBDXZ
namespace f4m_142628b80 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* detail_FixedString_c_str(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142628b80

// @f4 0x142628b80
// ?capacity@?$FixedString@D$0PNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_KXZ
namespace f4m_142628b90 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOrFCF(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0xfcf;
}
}   // namespace f4m_142628b90

// @f4 0x142628ba0
// ?data@?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAPEA_WXZ
namespace f4m_142628bb0 {
struct SmallBuffer_142628bb0
{
    uint16_t* begin;                 
    void* unk08;                     
    uint16_t* end;                   
    void* unk18;                     
    uint16_t inlineData[8];          
};

uint16_t* detail_FixedString_data(SmallBuffer_142628bb0* container)
{
    uint16_t* begin = container->begin;
    uint16_t* end = container->end;
    if ((size_t)(end - begin) > 0)
        return begin;
    return container->inlineData;
}
}   // namespace f4m_142628bb0

// @f4 0x142628bc0
// ?get@?$UniquePtr@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEBAPEAV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@XZ
namespace f4m_142628bd0 {
__int64 bnet_UniquePtr_get(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142628bd0

// @f4 0x142628bd0
// ?length@?$FixedString@D$0PNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_KXZ
namespace f4m_142628be0 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockE {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* detail_FixedString_length(OwnedBlockE* self)
{
    return self->unk18;
}
}   // namespace f4m_142628be0

// @f4 0x142628be0
// ?reset@?$UniquePtr@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142628bf0 {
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
}   // namespace f4m_142628bf0

// @f4 0x142628c20
// ?resize@?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142628c30 {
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
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_Reallocate(size_t count);
    void std_vector_resize_3(size_t _Newsize);

};

struct FixedWideString_142628c30 : WideVector
{
    size_t m_size;
    wchar_t m_buffer[4048];

    void detail_FixedString_resize(size_t a_newSize);
};

void FixedWideString_142628c30::detail_FixedString_resize(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_resize_3(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 4047)
    {
        std_vector_resize_3(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace f4m_142628c30
