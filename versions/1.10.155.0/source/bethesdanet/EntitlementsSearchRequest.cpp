#include "f4_common.h"
#include <vector>

// @f4 0x142674500
// ??0SearchRequest@Entitlements@bnet@@QEAA@AEBVUser@2@AEBVGlobalInfo@2@AEBVSearchParameters@12@AEBV?$Callback@V?$UniquePtr@V?$Vector@VItem@Entitlements@bnet@@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@2@@
namespace f4m_142674510 {
struct CbBase_142670610;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
RequestString Entitlements_EntitlementsUtil_BuildSearchUrl(const char*, const void*);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace Entitlements { class Item; }
namespace _impl { template<class T> class Vector; }
typedef _impl::Vector<Entitlements::Item> Items;
typedef UniquePtr<Items> ItemsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ItemsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142670610&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
    void bnet_BaseHttpRequest_AddUserToken(const void* options);
};
typedef HttpRequest<Callback<ItemsCallbackValue,HttpResponseInfo> > ItemsRequestBase;
namespace Entitlements {
class SearchRequest : public ItemsRequestBase {
public:
    SearchRequest(const void* options, const void* service, const void* query, const CbBase_142670610& callback);
};

// src: bnet::Entitlements::SearchRequest RTTI and the bound HTTP base constructor.
SearchRequest::SearchRequest(const void* options, const void* service, const void* query, const CbBase_142670610& callback)
    : ItemsRequestBase(4, service, Entitlements_EntitlementsUtil_BuildSearchUrl("/entitlements/search", query).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddUserToken(options);
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
}
}
}
}   // namespace f4m_142674510

// @f4 0x1426746e0
// ?ApplyResponse@SearchRequest@Entitlements@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@3@$$QEAVHttpResponse@3@@Z
namespace f4m_1426746f0 {
struct BNetResponseData_1426746f0;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_1426746f0;


struct BNetEntitlementTmp_1426746f0 {
    uint8_t raw[0x518];
    __forceinline BNetEntitlementTmp_1426746f0(BNetEntitlementTmp_1426746f0*& out);
    __forceinline ~BNetEntitlementTmp_1426746f0();
};

struct BNetVec_1426746f0 {
    BNetEntitlementTmp_1426746f0* first;
    BNetEntitlementTmp_1426746f0* last;
    BNetEntitlementTmp_1426746f0* end;

    __forceinline void PushDefault();
    __forceinline BNetEntitlementTmp_1426746f0* Back() {
        BNetEntitlementTmp_1426746f0* p = last;
        p += -1;
        return p;
    }
};

struct BNetScopedData_1426746f0 {
    BNetVec_1426746f0* ptr;
    void (*deleter)(void*);

    BNetScopedData_1426746f0(BNetVec_1426746f0* p);
    ~BNetScopedData_1426746f0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_1426746f0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_1426746f0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_1426746f0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_1426746f0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetJsonItem_1426746f0 {
    uint8_t raw[0x48];
};

struct BNetJsonArray_1426746f0 {
    uint8_t pad00[0x30];
    size_t count;
    BNetJsonItem_1426746f0* items;
};

struct BNetHandler_1426746f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426746f0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_1426746f0(BNetHttpResponse_1426746f0* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void __fastcall bnet_HttpRequest_SetResponseInfo(BNetHandler_1426746f0* self, BNetHttpResponse_1426746f0* resp);
uint32_t __fastcall bnet_HttpResponse_GetCode(BNetHttpResponse_1426746f0* resp);
uint64_t __fastcall bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool __fastcall bnet_HttpResponse_HasError(BNetHttpResponse_1426746f0* resp);
void* __fastcall bnet_HttpResponse_GetData(BNetHttpResponse_1426746f0* resp);
int __fastcall bnet_ElementNode_GetNode(void* json, const char* key, BNetJsonArray_1426746f0** outNode);
__declspec(noalias) void __fastcall impl_UniquePtrFactory_Create(BNetScopedData_1426746f0* self, void* ptr) throw(...);
BNetEntitlementTmp_1426746f0* __fastcall Entitlements_Item_ctor(BNetEntitlementTmp_1426746f0* self) throw(...);
void __fastcall std_vector_push_back(BNetVec_1426746f0* vec, const BNetEntitlementTmp_1426746f0& item) throw(...);
void __fastcall Entitlements_Item_dtor(BNetEntitlementTmp_1426746f0* self);
void __fastcall Entitlements_Converter_ConvertItem(BNetJsonItem_1426746f0* src, void* dst, uint64_t* errCode, BNetErrorBuf_1426746f0* errBuf);
void __fastcall impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_1426746f0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_1426746f0**)&other);
}


__forceinline BNetEntitlementTmp_1426746f0::BNetEntitlementTmp_1426746f0(BNetEntitlementTmp_1426746f0*& out) {
    out = Entitlements_Item_ctor(this);
}

__forceinline BNetEntitlementTmp_1426746f0::~BNetEntitlementTmp_1426746f0() {
    Entitlements_Item_dtor(this);
}

__forceinline void BNetVec_1426746f0::PushDefault() {
    BNetEntitlementTmp_1426746f0* ptr;
    BNetEntitlementTmp_1426746f0 tmp(ptr);
    std_vector_push_back(this, *ptr);
}

inline BNetScopedData_1426746f0::BNetScopedData_1426746f0(BNetVec_1426746f0* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetVec_1426746f0* AllocVec_1426746f0() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetVec_1426746f0));
    if (mem) {
        BNetVec_1426746f0* v = static_cast<BNetVec_1426746f0*>(mem);
        v->first = 0;
        v->last = 0;
        v->end = 0;
        return v;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_1426746f0::HandleResponse_1426746f0(BNetHttpResponse_1426746f0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonArray_1426746f0* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_1426746f0 holder(AllocVec_1426746f0());
    BNetVec_1426746f0* vec = holder.ptr;
    BNetJsonItem_1426746f0* cur = node->items;
    BNetJsonItem_1426746f0* end = cur + node->count;
    for (; cur != end; ++cur) {
        vec->PushDefault();
        uint64_t parseErr = 0;
        BNetErrorBuf_1426746f0 errBuf;
        errBuf.f8 = 0;
        errBuf.msg[0] = 0;
        std::vector<BNetEntitlementTmp_1426746f0>* svec = reinterpret_cast<std::vector<BNetEntitlementTmp_1426746f0>*>(vec);
        Entitlements_Converter_ConvertItem(cur, &svec->back(), &parseErr, &errBuf);
        if (parseErr != 0) {
            this->LogError(errBuf.msg);
            return this->MakeError(parseErr);
        }
    }

    this->result->statusCode = errCode;
    BNetResponseData_1426746f0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetVec_1426746f0* tmpPtr = res->data.ptr;
    res->data.ptr = vec;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_1426746f0
