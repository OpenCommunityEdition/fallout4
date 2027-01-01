#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <memory>
#include <stdint.h>
#include <cstdint>
#include <utility>

// @f4 0x14268ab70
// ??$BuildUrl@AEAPEBD@?A0x7b8d7a43@Catalog@VCCS@bnet@@YA?AVUrl@3@PEBDAEAPEBDV?$Optional@UIncludeFulfillmentsT@Catalog@VCCS@bnet@@$00@3@@Z
namespace f4m_14268ab80 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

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

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool
{
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool()
    {
        if (present)
            present = false;
    }
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
template <class Id>
Url BuildUrl(const char* itemExternalId, Id catalogId, OptionalBool includeFulfillments);

// src: PDB 1.10.155 0x14268ab80
template <>
Url BuildUrl<const char*&>(const char* itemExternalId, const char*& catalogId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        bnet_Url_AppendQuery(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    bnet_Url_AppendQuery(&url, "catalog_item_external_id", itemExternalId);
    bnet_Url_AppendQuery(&url, "catalog_external_id", catalogId);
    return url;
}
}
}
}
}
}   // namespace f4m_14268ab80

// @f4 0x14268ac30
// ??$BuildUrl@AEAW4CatalogId@Catalog@VCCS@bnet@@@?A0x7b8d7a43@Catalog@VCCS@bnet@@YA?AVUrl@3@PEBDAEAW4CatalogId@123@V?$Optional@UIncludeFulfillmentsT@Catalog@VCCS@bnet@@$00@3@@Z
namespace f4m_14268ac40 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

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

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool
{
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool()
    {
        if (present)
            present = false;
    }
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
enum CatalogId : int;
}
}
}

void FUN_14268c4d0(Url* url, bnet::VCCS::Catalog::CatalogId catalogId);

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
template <class Id>
Url BuildUrl(const char* itemExternalId, Id catalogId, OptionalBool includeFulfillments);

// src: PDB 1.10.155 0x14268ac40
template <>
Url BuildUrl<CatalogId&>(const char* itemExternalId, CatalogId& catalogId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        bnet_Url_AppendQuery(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    bnet_Url_AppendQuery(&url, "catalog_item_external_id", itemExternalId);
    FUN_14268c4d0(&url, catalogId);
    return url;
}
}
}
}
}
}   // namespace f4m_14268ac40

// @f4 0x14268ace0
// ??$Create@VItem@Catalog@VCCS@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VItem@Catalog@VCCS@bnet@@@2@PEAVItem@Catalog@VCCS@2@@Z
namespace f4m_14268acf0 {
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
}   // namespace f4m_14268acf0

// @f4 0x14268ad20
// ??$Delete@VItem@Catalog@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVItem@Catalog@VCCS@2@@Z
namespace f4m_14268ad30 {
extern void* DAT_1465a34c0;

void Catalog_Item_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        Catalog_Item_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14268ad30

// @f4 0x14268ad50
// ??$Deleter@VItem@Catalog@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVItem@Catalog@VCCS@2@@Z
namespace f4m_14268ad60 {
extern void* DAT_1465a34c0;

void Catalog_Item_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        Catalog_Item_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14268ad60

// @f4 0x14268ad80
// ??$New@VItem@Catalog@VCCS@bnet@@@Memory@_impl@bnet@@SAPEAVItem@Catalog@VCCS@2@XZ
namespace f4m_14268ad90 {
extern void* (*impl_Memory_s_allocator)(int);

void Catalog_Item_ctor(void*);

void impl_Memory_New()
{
    void* result = impl_Memory_s_allocator(0x4bd8);
    if (result != 0) {
        Catalog_Item_ctor(result);
    }
}
}   // namespace f4m_14268ad90

// @f4 0x14268adb0
// ??$PlacementDelete@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVFieldData@LocalizationData@Catalog@VCCS@2@@Z
namespace f4m_14268adc0 {
extern void (*DAT_1465a34c0)(void*);

struct Vec_14268adc0 {
    void* first;
    void* last;
    void* end;
    void Tidy()
    {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Obj_14268adc0 {
    Vec_14268adc0 a;
    char pad[0x30];
    Vec_14268adc0 b;
};

void impl_Memory_PlacementDelete(Obj_14268adc0* self)
{
    if (self) {
        self->b.Tidy();
        self->a.Tidy();
    }
}
}   // namespace f4m_14268adc0

// @f4 0x14268ae10
// ??$PlacementDelete@VItem@Fulfillment@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVItem@Fulfillment@VCCS@2@@Z
namespace f4m_14268ae20 {

extern void (*DAT_1465a34c0)(void*);
void Fulfillment_Details_dtor(void* details);

struct Details {
    ~Details() { Fulfillment_Details_dtor(this); }

    uint8_t data[0x258];
};

struct HeapText {
    ~HeapText()
    {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* data;
    void* end;
    void* capacity;
};

struct OwnedObj {
    ~OwnedObj()
    {
        if (flag290)
            flag290 = 0;
    }

    uint64_t unk00;
    HeapText text;        // 008
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Details details;      // 038
    uint8_t flag290;      // 290
};

void impl_Memory_PlacementDelete_2(OwnedObj* obj)
{
    if (obj)
        obj->~OwnedObj();
}

}   // namespace f4m_14268ae20

// @f4 0x14268aea0
// ??$SetData@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VItem@Catalog@VCCS@bnet@@@1@@Z
namespace f4m_14268aeb0 {
struct MovePair_14268aeb0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14268aeb0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14268aeb0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14268aeb0 pair;

    void bnet_Callback_SetData(MovePair_14268aeb0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14268aeb0::bnet_Callback_SetData(MovePair_14268aeb0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14268aeb0

// @f4 0x14268aef0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInf
namespace f4m_14268af00 {
namespace bnet {

class BaseTarget_14268af00 {};
class DerivedSource_14268af00 : public BaseTarget_14268af00 {};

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
bnet::UniquePtr<bnet::BaseTarget_14268af00> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14268af00>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14268af00*))
{
    bnet::UniquePtr<bnet::DerivedSource_14268af00> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14268af00>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14268af00>(static_cast<bnet::BaseTarget_14268af00*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14268af00

// @f4 0x14268af20
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePt
namespace f4m_14268af30 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14268af30

// @f4 0x14268b000
// ??$_Destroy_range@U?$_Wrap_alloc@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAXPEAVItem@Fulfillment@VCCS@bnet@@0AEAU?$_Wrap_alloc@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet
namespace f4m_14268b010 {

extern void (*DAT_1465a34c0)(void* handle);

struct Details {
    ~Details();

    char data[0x250];
};

struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            DAT_1465a34c0(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

void std_Destroy_range(Element* first, Element* last)
{
    for (; first != last; ++first) {
        if (first)
            first->~Element();
    }
}

}   // namespace f4m_14268b010

// @f4 0x14268b090
// ??$_Fn@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@VFieldData@LocalizationData@Catalog@VCCS@3@@_Alloc_destroy@std@@SAXHAEAV?$StdAllocator@VFieldData@LocalizationData@Ca
namespace f4m_14268b0a0 {
extern "C" void* DAT_1465a34c0;

struct Cls_14268b0a0 {
    void* p00;
    void* p08;
    void* p10;
    uint8_t unk18[0x30];
    void* p48;
    void* p50;
    void* p58;
};

extern "C" void std_Alloc_destroy_Fn(Cls_14268b0a0* self, void* a2, Cls_14268b0a0* a3)
{
    if (a3 == nullptr) {
        return;
    }
    void* p = a3->p48;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        a3->p48 = nullptr;
        a3->p50 = nullptr;
        a3->p58 = nullptr;
    }
    void* q = a3->p00;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        a3->p00 = nullptr;
        a3->p08 = nullptr;
        a3->p10 = nullptr;
    }
}
}   // namespace f4m_14268b0a0

// @f4 0x14268b0f0
// ??$_Fn@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@VItem@Fulfillment@VCCS@3@@_Alloc_destroy@std@@SAXHAEAV?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@PEAVItem@Fulfillment@VCC
namespace f4m_14268b100 {
extern void (*DAT_1465a34c0)(void* handle);

class Member_FUN_142612120
{
public:
    ~Member_FUN_142612120();
    char data[0x250];
};

struct HandleHolder_14268b100
{
    ~HandleHolder_14268b100()
    {
        if (handle)
        {
            DAT_1465a34c0(handle);
            handle = 0;
            res10 = 0;
            res18 = 0;
        }
    }
    void* handle;                       // 0x08
    void* res10;                        // 0x10
    void* res18;                        // 0x18
};

class Elem_14268b100
{
public:
    ~Elem_14268b100()
    {
        if (active)
            active = false;
    }
    char pad00[8];
    HandleHolder_14268b100 holder;      // 0x08
    char pad20[0x38 - 0x20];
    Member_FUN_142612120 member;        // 0x38
    char pad288[0x290 - 0x38 - 0x250];
    bool active;                        // 0x290
};

void std_Alloc_destroy_Fn_2(void* unused0, void* unused1, Elem_14268b100* p)
{
    if (p)
        p->~Elem_14268b100();
}
}   // namespace f4m_14268b100

// @f4 0x14268b230
// ??$destroy@VItem@Fulfillment@VCCS@bnet@@@?$_Wrap_alloc@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVItem@Fulfillment@VCCS@bnet@@@Z
namespace f4m_14268b240 {

extern void (*DAT_1465a34c0)(void* handle);

struct Details {
    ~Details();

    char data[0x250];
};

struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            DAT_1465a34c0(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

// std_Wrap_alloc_destroy: forwards a request to the object's subobject, then releases
// the object's held data pointers. // src: reasoned name (cleanup path).
void std_Wrap_alloc_destroy(void* unused, Element* object, uint64_t arg3, uint64_t arg4)
{
    if (object)
        object->~Element();
}

}   // namespace f4m_14268b240

// @f4 0x14268b290
// ??$destroy@VItem@Fulfillment@VCCS@bnet@@@?$allocator_traits@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@PEAVItem@Ful
namespace f4m_14268b2a0 {

extern void (*DAT_1465a34c0)(void* handle);

struct Details {
    ~Details();

    char data[0x250];
};

struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            DAT_1465a34c0(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

// std_allocator_traits_destroy: forwards a request to the object's subobject, then releases
// the object's held data pointers. // src: reasoned name (cleanup path).
void std_allocator_traits_destroy(void* unused, Element* object, uint64_t arg3, uint64_t arg4)
{
    if (object)
        object->~Element();
}

}   // namespace f4m_14268b2a0

// @f4 0x14268b3a0
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@V?$UniquePtr@VItem@Ca
namespace f4m_14268b3b0 {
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

struct HttpRequest_14268c3f0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_14268b3b0 {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; };
class Catalog { public: class Item; }; };
extern const void* DAT_143068ff8;
struct VtStore_142684db0 { VtStore_142684db0(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase_142625850, public VtStore_142684db0 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Catalog::Item>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , VtStore_142684db0(this, &DAT_143068ff8)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14268c3f0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14268b3b0

// @f4 0x14268bbe0
// ??0Item@Catalog@VCCS@bnet@@QEAA@XZ
namespace f4m_14268bbf0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + N-char inline buffer.
template <size_t N>
struct FixedString_14268bbf0
{
    FixedString_14268bbf0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[N];               // 0x20
};

// Small-buffer vector of the same family (as the FixedString<128> vector deleted by impl_Memory_Delete_2):
// std::vector storage + element count + raw inline element storage (element type unknown).
template <size_t Bytes>
struct FixedVector_14268bbf0
{
    FixedVector_14268bbf0() : m_size(0) {}

    std::vector<char> m_data;       // 0x00
    size_t m_size;                  // 0x18
    char m_storage[Bytes];          // 0x20
};

class Context_14268bbf0
{
public:
    Context_14268bbf0();

    uint64_t m_header;                          // 0x0000 (not initialised here)
    FixedString_14268bbf0<0x50> m_string0;      // 0x0008
    FixedString_14268bbf0<0x38> m_string1;      // 0x0078
    FixedString_14268bbf0<0x130> m_string2;     // 0x00d0
    FixedString_14268bbf0<0x28> m_string3;      // 0x0220
    FixedVector_14268bbf0<0x3880> m_list0;      // 0x0268
    FixedString_14268bbf0<0xc8> m_string4;      // 0x3b08
    FixedVector_14268bbf0<0x298> m_list1;       // 0x3bf0
    FixedVector_14268bbf0<0x4f8> m_list2;       // 0x3ea8
    FixedVector_14268bbf0<8> m_list3;           // 0x43c0
};

Context_14268bbf0::Context_14268bbf0()
{
}
}   // namespace f4m_14268bbf0

// @f4 0x14268bd30
// ??0LocalizationData@Catalog@VCCS@bnet@@QEAA@XZ
namespace f4m_14268bd40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* Catalog_LocalizationData_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_14268bd40

// @f4 0x14268bd50
// ??1?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@QEAA@XZ
namespace f4m_14268bd60 {
// impl_FixedVector_dtor: destructor of a bnet HTTP response/context container.
// src: reasoned from disassembly + PDB RTTI neighborhood (Context_14268bbf0 ctor).

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
struct _Elem_14268cd80;
void impl_FixedVector_ClearStaticBuffer(HeapVector* self, _Elem_14268cd80* first, _Elem_14268cd80* last);
void DestroyRange_14268cd80(HeapVector* self, _Elem_14268cd80* first, _Elem_14268cd80* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DestroyRange_14268cd80(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    _Elem_14268cd80* first;
    _Elem_14268cd80* last;
    _Elem_14268cd80* limit;
};

struct Target
{
    ~Target();

    HeapVector heap;
    uint64_t count;
};

Target::~Target()
{
    _Elem_14268cd80* first = heap.first;
    _Elem_14268cd80* last = heap.last;
    if (first == last)
        impl_FixedVector_ClearStaticBuffer(&heap, first, last);
    else
    {
        DestroyRange_14268cd80(&heap, first, last);
        heap.last = heap.first;
    }
    count = 0;
}
}   // namespace f4m_14268bd60

// @f4 0x14268bdd0
// ??1?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@QEAA@XZ
namespace f4m_14268bde0 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
struct Element;
void impl_FixedVector_ClearStaticBuffer_2(HeapVector* self);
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

struct ObjList
{
    __forceinline ~ObjList()
    {
        Element* first = heap.first;
        Element* last = heap.last;
        if (first == last)
            impl_FixedVector_ClearStaticBuffer_2(&heap);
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

void impl_FixedVector_dtor_2(ObjList* self)
{
    self->~ObjList();
}

}   // namespace f4m_14268bde0

// @f4 0x14268be50
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14268be60 {
struct Member_14268be60 {
    ~Member_14268be60();   // 0x14260c2a0
};

struct Base_14268be60 {
    virtual ~Base_14268be60();   // 0x14260c030
};

struct HttpRequest_14268be60 : public Base_14268be60 {
    char unk08[0x215d0];
    Member_14268be60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268be60();
};

// src: PDB 1.10.155
HttpRequest_14268be60::~HttpRequest_14268be60() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268be60

// @f4 0x14268beb0
// ??1?$Optional@UIncludeFulfillmentsT@Catalog@VCCS@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_14268bec0 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void bnet_Optional_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_14268bec0

// @f4 0x14268bec0
// ??1?$Optional@UIncludeFulfillmentsT@Catalog@VCCS@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_14268bed0 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void detail_Optional_dtor();
};

// Clears the flag if it is set.
void Object::detail_Optional_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_14268bed0

// @f4 0x14268bed0
// ??1?$Optional@_K$00@bnet@@QEAA@XZ
namespace f4m_14268bee0 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_Optional_dtor_2();
};

// Clears the flag if it is set.
void Object::bnet_Optional_dtor_2()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_14268bee0

// @f4 0x14268bee0
// ??1?$Optional@_K@detail@bnet@@QEAA@XZ
namespace f4m_14268bef0 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void detail_Optional_dtor_2();
};

// Clears the flag if it is set.
void Object::detail_Optional_dtor_2()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_14268bef0

// @f4 0x14268bef0
// ??1?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@QEAA@XZ
namespace f4m_14268bf00 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy_2(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor(void** apThis)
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
}   // namespace f4m_14268bf00

// @f4 0x14268bf30
// ??1?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@QEAA@XZ
namespace f4m_14268bf40 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor_2(void** apThis)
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
}   // namespace f4m_14268bf40

// @f4 0x14268bf70
// ??1FieldData@LocalizationData@Catalog@VCCS@bnet@@QEAA@XZ
namespace f4m_14268bf80 {
extern void (*DAT_1465a34c0)(void*);

struct ScratchArray {
    void* data;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct ScratchBuffers {
    ScratchArray primary;
    std::aligned_storage<0x30, 8>::type bufferState;
    ScratchArray secondary;
};

void LocalizationData_FieldData_dtor(ScratchBuffers* buffers)
{
    buffers->secondary.Release();
    buffers->primary.Release();
}
}   // namespace f4m_14268bf80

// @f4 0x14268bfc0
// ??1GetItemRequest@Catalog@VCCS@bnet@@UEAA@XZ
namespace f4m_14268bfd0 {
struct Member_14268bfd0 {
    ~Member_14268bfd0();   // 0x14260c2a0
};

struct Base_14268bfd0 {
    virtual ~Base_14268bfd0();   // 0x14260c030
};

struct HttpRequest_14268bfd0 : public Base_14268bfd0 {
    char unk08[0x215d0];
    Member_14268bfd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268bfd0();
};

// src: PDB 1.10.155
HttpRequest_14268bfd0::~HttpRequest_14268bfd0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268bfd0

// @f4 0x14268c020
// ??1Item@Catalog@VCCS@bnet@@QEAA@XZ
namespace f4m_14268c030 {
typedef void (*FreeFn)(void*);
extern FreeFn DAT_1465a34c0;

extern "C" void impl_FixedVector_dtor_3(void*);
extern "C" void impl_FixedVector_dtor_4(void*);
extern "C" void impl_FixedVector_dtor_2(void*);

struct Target {
    ~Target();
};

// A three-word array: a live allocation followed by its end and capacity words.
template <int kPart>
struct Trio {
    void* p;
    void* q;
    void* r;
    ~Trio()
    {
        if (p) {
            DAT_1465a34c0(p);
            p = 0;
            q = 0;
            r = 0;
        }
    }
};

struct Array268 {
    ~Array268() { impl_FixedVector_dtor_4(this); }
};
struct Array3BF0 {
    ~Array3BF0() { impl_FixedVector_dtor_2(this); }
};
struct Array3EA8 {
    ~Array3EA8() { impl_FixedVector_dtor_3(this); }
};
struct Member43C0 {
    ~Member43C0() { reinterpret_cast<Target*>(this)->~Target(); }
};

// The member order fixes the reverse destruction order.
struct Catalog_Item_dtor {
    char pad0[8];
    Trio<0> a8;
    char pad1[0x58];
    Trio<1> a78;
    char pad2[0x40];
    Trio<2> ad0;
    char pad3[0x138];
    Trio<3> a220;
    char pad4[0x30];
    Array268 a268;
    char pad5[0x389f];
    Trio<4> a3b08;
    char pad6[0xd0];
    Array3BF0 a3bf0;
    char pad7[0x2b7];
    Array3EA8 a3ea8;
    char pad8[0x517];
    Member43C0 a43c0;

    ~Catalog_Item_dtor();
};

Catalog_Item_dtor::~Catalog_Item_dtor() {}
}   // namespace f4m_14268c030

// @f4 0x14268c130
// ??1Item@Fulfillment@VCCS@bnet@@QEAA@XZ
namespace f4m_14268c140 {
extern "C" void Fulfillment_Details_dtor(void*) throw(...);
extern "C" void (*DAT_1465a34c0)(void*);

struct Buf14268c140 {
    void* begin;
    void* end;
    void* cap;

    ~Buf14268c140() {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Sub14268c140 {
    ~Sub14268c140() {
        Fulfillment_Details_dtor(this);
    }
};

struct S14268c140 {
    uint64_t pad0;
    Buf14268c140 buf;
    uint8_t pad20[0x18];
    Sub14268c140 sub;
    uint8_t pad39[0x257];
    uint8_t flag;

    ~S14268c140();
};

S14268c140::~S14268c140() {
    if (flag) {
        flag = 0;
    }
}
}   // namespace f4m_14268c140

// @f4 0x14268c1d0
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14268c1e0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14268c1e0 {
    ~Member_14268c1e0();   // 0x14260c2a0
};

struct Base_14268c1e0 {
    virtual ~Base_14268c1e0();   // 0x14260c030
};

struct HttpRequest_14268c1e0 : public Base_14268c1e0 {
    char unk08[0x215d0];
    Member_14268c1e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268c1e0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14268c1e0(HttpRequest_14268c1e0* p, unsigned int flags) {
    p->HttpRequest_14268c1e0::~HttpRequest_14268c1e0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14268c1e0

// @f4 0x14268c250
// ??_GFieldData@LocalizationData@Catalog@VCCS@bnet@@QEAAPEAXI@Z
namespace f4m_14268c260 {
void FreeDefaultAlignedAllocation(void* block);

extern void (*DAT_1465a34c0)(void* block); // frees vector storage

// A vector's three pointers.
struct Vector_14268c260
{
    void Free()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = NULL;
            last = NULL;
            end = NULL;
        }
    }

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

struct Object_14268c260
{
    Object_14268c260* FUN_14268c250(uint32_t flags);

    Vector_14268c260 first;  // 0x00
    uint8_t          unk18[0x30];
    Vector_14268c260 second; // 0x48
};

// Deleting destructor: frees both vectors, then the object when bit 0 is set.
Object_14268c260* Object_14268c260::FUN_14268c250(uint32_t flags)
{
    second.Free();
    first.Free();
    if (flags & 1)
    {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_14268c260

// @f4 0x14268c2c0
// ??_GGetItemRequest@Catalog@VCCS@bnet@@UEAAPEAXI@Z
namespace f4m_14268c2d0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14268c2d0 {
    ~Member_14268c2d0();   // 0x14260c2a0
};

struct Base_14268c2d0 {
    virtual ~Base_14268c2d0();   // 0x14260c030
};

struct HttpRequest_14268c2d0 : public Base_14268c2d0 {
    char unk08[0x215d0];
    Member_14268c2d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268c2d0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14268c2d0(HttpRequest_14268c2d0* p, unsigned int flags) {
    p->HttpRequest_14268c2d0::~HttpRequest_14268c2d0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14268c2d0

// @f4 0x14268c340
// ??_GItem@Catalog@VCCS@bnet@@QEAAPEAXI@Z
namespace f4m_14268c350 {
void Catalog_Item_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14268c340(void* apArg1, int apArg2)
{
    Catalog_Item_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14268c350

// @f4 0x14268c810
// ?BuildUrl@?A0x7b8d7a43@Catalog@VCCS@bnet@@YA?AVUrl@4@W4ItemId@234@V?$Optional@UIncludeFulfillmentsT@Catalog@VCCS@bnet@@$00@4@@Z
namespace f4m_14268c820 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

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

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool
{
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool()
    {
        if (present)
            present = false;
    }
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
enum ItemId : int;
}
}
}

void FUN_14268c580(Url* url, bnet::VCCS::Catalog::ItemId itemId);

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
// src: PDB 1.10.155 0x14268c820
Url BuildUrl(ItemId itemId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        bnet_Url_AppendQuery(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    FUN_14268c580(&url, itemId);
    return url;
}
}
}
}
}
}   // namespace f4m_14268c820

// @f4 0x14268c8b0
// ?ClearStaticBuffer@?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@AEAAXXZ
namespace f4m_14268c8c0 {
extern "C" void* DAT_1465a34c0;

struct Cls_14268c8c0 {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x48];
    void* ptr68;
    void* ptr70;
    void* ptr78;
};

extern "C" void impl_FixedVector_ClearStaticBuffer(Cls_14268c8c0* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x68;
        do {
            void* p = *reinterpret_cast<void**>(rbx);
            if (p != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
                *reinterpret_cast<void**>(rbx) = nullptr;
                *reinterpret_cast<void**>(rbx + 8) = nullptr;
                *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
            }
            void* q = *reinterpret_cast<void**>(rbx - 0x48);
            if (q != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
                *reinterpret_cast<void**>(rbx - 0x48) = nullptr;
                *reinterpret_cast<void**>(rbx - 0x40) = nullptr;
                *reinterpret_cast<void**>(rbx - 0x38) = nullptr;
            }
            ++i;
            rbx += 0x198;
        } while (i < self->count);
    }
}
}   // namespace f4m_14268c8c0

// @f4 0x14268c930
// ?ClearStaticBuffer@?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@AEAAXXZ
namespace f4m_14268c940 {

extern "C" {
    extern void (*DAT_1465a34c0)(void*);
}
void Fulfillment_Details_dtor(void* details);

struct Details {
    ~Details() { Fulfillment_Details_dtor(this); }

    uint8_t data[0x258];
};

struct HeapText {
    ~HeapText()
    {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* data;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (flag290)
            flag290 = 0;
    }

    uint64_t unk00;
    HeapText text;        // 008
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Details details;      // 038
    uint8_t flag290;      // 290
};

struct Owner {
    uint64_t unk00, unk08, unk10;
    size_t m_count;
    Element m_elems[1];
};

void impl_FixedVector_ClearStaticBuffer_2(Owner* owner)
{
    for (size_t i = 0; i < owner->m_count; ++i)
        owner->m_elems[i].~Element();
}

}   // namespace f4m_14268c940

// @f4 0x14268cb90
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14268cba0 {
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
}   // namespace f4m_14268cba0

// @f4 0x14268cd30
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_14268cd40 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14268cd40

// @f4 0x14268cd40
// ?SetStatus@?$Callback@V?$UniquePtr@VItem@Catalog@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_14268cd50 {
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
}   // namespace f4m_14268cd50

// @f4 0x14268cd50
// ?StaticBuffer@?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@AEAAPEAVFieldData@LocalizationData
namespace f4m_14268cd60 {
struct Obj {
    char m_pad[1];
};
void* impl_FixedVector_StaticBuffer(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x198; }
}   // namespace f4m_14268cd60

// @f4 0x14268cd60
// ?StaticBuffer@?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@AEAAPEAVItem@Fulfillment@VCCS@3@_K@Z
namespace f4m_14268cd70 {
struct Obj {
    char m_pad[1];
};
void* impl_FixedVector_StaticBuffer_2(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x298; }
}   // namespace f4m_14268cd70

// @f4 0x14268cd70
// ?_Destroy@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@IEAAXPEAVFieldData@LocalizationData@Catalog@VCCS@bnet@@0
namespace f4m_14268cd80 {
struct _Vec_14268cd80 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_14268cd80 {
    _Vec_14268cd80 a;
    uint8_t pad18[0x30];
    _Vec_14268cd80 b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_14268cd80(_Vec_14268cd80* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_14268cd80(_Elem_14268cd80* e) {
    if (e) {
        ClearVec_14268cd80(&e->b);
        ClearVec_14268cd80(&e->a);
    }
}

// Destroys vector pairs across [0x48] stride 0x198.
// src: reasoned name
void DestroyRange_14268cd80(void* unused, _Elem_14268cd80* first, _Elem_14268cd80* last) {
    for (; first != last; ++first) {
        DestroyElem_14268cd80(first);
    }
}
}   // namespace f4m_14268cd80

// @f4 0x14268ce00
// ?_Destroy@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@IEAAXPEAVItem@Fulfillment@VCCS@bnet@@0@Z
namespace f4m_14268ce10 {
extern void (*DAT_1465a34c0)(void* a_handle);
void Fulfillment_Details_dtor(void* a_object);

struct Handle_14268ce10
{
	void* m_handle;
	unsigned long long unk08;
	unsigned long long unk10;

	~Handle_14268ce10()
	{
		if (m_handle) {
			DAT_1465a34c0(m_handle);
			m_handle = 0;
			unk08 = 0;
			unk10 = 0;
		}
	}
};

struct Inner_14268ce10
{
	~Inner_14268ce10() { Fulfillment_Details_dtor(this); }

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1A0;
	unsigned long long unk1A8;
	unsigned long long unk1B0;
	unsigned long long unk1B8;
	unsigned long long unk1C0;
	unsigned long long unk1C8;
	unsigned long long unk1D0;
	unsigned long long unk1D8;
	unsigned long long unk1E0;
	unsigned long long unk1E8;
	unsigned long long unk1F0;
	unsigned long long unk1F8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
};

struct Item_14268ce10
{
	unsigned long long unk00;
	Handle_14268ce10 unk08;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	Inner_14268ce10 unk38;
	unsigned long long unk288;
	unsigned char unk290;
	unsigned char unk291;
	unsigned char unk292;
	unsigned char unk293;
	unsigned char unk294;
	unsigned char unk295;
	unsigned char unk296;
	unsigned char unk297;

	~Item_14268ce10()
	{
		if (unk290)
			unk290 = 0;
	}
};

struct Allocator_14268ce10
{
};

void std_vector_Destroy(Allocator_14268ce10* a_alloc, Item_14268ce10* first, Item_14268ce10* last)
{
	for (Item_14268ce10* current = first; current != last; ++current) {
		if (current)
			current->~Item_14268ce10();
	}
}
}   // namespace f4m_14268ce10

// @f4 0x14268ceb0
// ?_Tidy@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@IEAAXXZ
namespace f4m_14268cec0 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy_2(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy(void** apThis)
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
}   // namespace f4m_14268cec0

// @f4 0x14268cef0
// ?_Tidy@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@IEAAXXZ
namespace f4m_14268cf00 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_2(void** apThis)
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
}   // namespace f4m_14268cf00

// @f4 0x14268cf30
// ?clear@?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@QEAAXXZ
namespace f4m_14268cf40 {
struct Vector_14268cf40 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void impl_FixedVector_ClearStaticBuffer(Vector_14268cf40* vector, void* first, void* last);
void std_vector_Destroy_2(Vector_14268cf40* vector, void* first, void* last);

// Clears the container: impl_FixedVector_ClearStaticBuffer when empty, else std_vector_Destroy_2 and a reset end; +0x18 is cleared.
void impl_FixedVector_clear(Vector_14268cf40* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        impl_FixedVector_ClearStaticBuffer(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy_2(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_14268cf40

// @f4 0x14268cf80
// ?clear@?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@QEAAXXZ
namespace f4m_14268cf90 {
struct Vector_14268cf90 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void impl_FixedVector_ClearStaticBuffer_2(Vector_14268cf90* vector, void* first, void* last);
void std_vector_Destroy(Vector_14268cf90* vector, void* first, void* last);

// Clears the container: impl_FixedVector_ClearStaticBuffer_2 when empty, else std_vector_Destroy and a reset end; +0x18 is cleared.
void impl_FixedVector_clear_2(Vector_14268cf90* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        impl_FixedVector_ClearStaticBuffer_2(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_14268cf90

// @f4 0x14268cfd0
// ?clear@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@QEAAXXZ
namespace f4m_14268cfe0 {
extern "C" {
    void std_vector_Destroy_2(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    std_vector_Destroy_2(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_14268cfe0

// @f4 0x14268d000
// ?clear@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@QEAAXXZ
namespace f4m_14268d010 {
extern "C" {
    void std_vector_Destroy(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_2(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    std_vector_Destroy(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_14268d010

// @f4 0x14268d0d0
// ?destroy@?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVItem@Fulfillment@VCCS@3@@Z
namespace f4m_14268d0e0 {

extern void (*DAT_1465a34c0)(void* handle);

struct Details {
    ~Details();

    char data[0x250];
};

struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            DAT_1465a34c0(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

// src: PC_PDB_2019 0x14268d0e0
// Drops the owning flag of the block, releases the counted handle it carries and then hands the
// block's own allocation back to the allocator slot and clears the three bookkeeping pointers.
// If releasing the handle throws, the block's allocation is given back before the throw continues.
void impl_StdAllocator_destroy(void* pContext, Element* pBlock)
{
    if (pBlock)
        pBlock->~Element();
}

}   // namespace f4m_14268d0e0
