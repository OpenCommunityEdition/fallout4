#include "f4_common.h"
#include <intrin.h>
#include <memory>
#include <new>
#include <string.h>
#include <stdint.h>
#include <type_traits>
#include <stdarg.h>
#include <vector>
#include <xutility>
#include <cstdarg>

// @f4 0x1425e06f0
// ??$Create@VBaseHttpRequest@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseHttpRequest@bnet@@@2@PEAVBaseHttpRequest@2@@Z
namespace f4m_1425e0700 {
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
}   // namespace f4m_1425e0700

// @f4 0x1425e0730
// ??$Delete@VBaseHttpRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVBaseHttpRequest@2@@Z
namespace f4m_1425e0740 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425e0740

// @f4 0x1425e0760
// ??$Deleter@VBaseHttpRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVBaseHttpRequest@2@@Z
namespace f4m_1425e0770 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425e0770

// @f4 0x1425e0790
// ??$New@VChunkedUploadFlow@bnet@@VGlobalInfo@2@AEBVUser@2@AEAPEBDAEAW4Platform@2@AEAPEBDAEA_KAEAPEBEAEA_KAEA_KVOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@VHtt
namespace f4m_1425e07a0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct EmptyOptional {};
struct OptionalUnsigned {unsigned value;bool present;OptionalUnsigned(unsigned const& v):present(true){value=v;}};
class _FUN_142616660 {public:_FUN_142616660(void*,void*,void*,OptionalUnsigned const&,void*,void*,void*,void*,void*,void*,void*);};
// src: allocation and constructor call, 0x1425e07a0
_FUN_142616660* impl_Memory_New(void* a,void* b,void* const& c,unsigned const& d,void* const& e,void* const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(impl_Memory_s_allocator(0x370)) _FUN_142616660(a,b,c,OptionalUnsigned(d),e,f,g,h,i,j,k);}
}   // namespace f4m_1425e07a0

// @f4 0x1425e0890
// ??$New@VChunkedUploadFlow@bnet@@VGlobalInfo@2@AEBVUser@2@AEAPEBDAEBUNullOptT@2@AEAPEBDAEA_KAEAPEBEAEA_KAEA_KVOnOperationCompleted@2@AEBV?$Callback@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@VHttp
namespace f4m_1425e08a0 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct EmptyOptional {};
struct OptionalUnsigned {unsigned value;bool present;OptionalUnsigned(EmptyOptional const&):present(false){}};
class _FUN_142616660 {public:_FUN_142616660(void*,void*,void*,OptionalUnsigned const&,void*,void*,void*,void*,void*,void*,void*);};
// src: allocation and constructor call, 0x1425e08a0
_FUN_142616660* impl_Memory_New_2(void* a,void* b,void* const& c,EmptyOptional const& d,void* const& e,void* const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(impl_Memory_s_allocator(0x370)) _FUN_142616660(a,b,c,OptionalUnsigned(d),e,f,g,h,i,j,k);}
}   // namespace f4m_1425e08a0

// @f4 0x1425e0980
// ??$New@VDownloadFlow@bnet@@AEAVGlobalInfo@2@PEAV?$FixedWorkMemory@$0BAAEAA@@2@PEAVNetwork@2@AEBVUser@2@VCdpFileLocation@2@W4Platform@2@AEAPEAEAEA_KAEA_KVOnOperationCompleted@2@AEBV?$Callback@V?$Unique
namespace f4m_1425e0990 {
extern void* (*impl_Memory_s_allocator)(size_t);
struct FirstInterface {virtual void First()=0;};
struct SecondInterface {virtual void Second()=0;};
struct DownloadSource:FirstInterface,SecondInterface {};
class _FUN_14261b160 {public:_FUN_14261b160(void*,void*,SecondInterface*,void*,void*,unsigned,void*,void*,void*,void*,void*);};
// src: allocation and DownloadFlow constructor call, 0x1425e0990
_FUN_14261b160* impl_Memory_New_3(void* a,void* const& b,DownloadSource* const& c,void* d,void* e,unsigned const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(impl_Memory_s_allocator(0x101940)) _FUN_14261b160(a,b,static_cast<SecondInterface*>(c),d,e,f,g,h,i,j,k);}
}   // namespace f4m_1425e0990

// @f4 0x1425e0a80
// ??$New@VFileDownloader@bnet@@AEAPEBDAEAPEAEAEA_KAEA_KAEBV?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@2@VOnOperationCompleted@2@AEBUPlatformInfo@ConnectionInfo@2@@Memory@_impl@
namespace f4m_1425e0a90 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void* p);                   // bnet free hook

namespace bnet
{
    // The 0x408-byte object this factory builds; its constructor is unnamed in the symbol map.
    namespace bnet_FileDownloader_ctor
    {
        struct Object
        {
            Object(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7);


            char data[0x408];
        };
    }
    using bnet_FileDownloader_ctor::Object;

    // Allocates the object through the bnet allocation hook and constructs it from the arguments. Real name unknown.
    Object* impl_Memory_New_4(void* const& arArg1, void* const& arArg2, void* const& arArg3, void* const& arArg4,
                          void* apArg5, void* apArg6, void* apArg7)
    {
        Object* pObject = new (impl_Memory_s_allocator(sizeof(Object))) Object(arArg1, arArg2, arArg3, arArg4, apArg5, apArg6, apArg7);
        return pObject;
    }
}
}   // namespace f4m_1425e0a90

// @f4 0x1425e0b30
// ??$New@VListPlatformsRequest@Ugc@bnet@@VGlobalInfo@3@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2
namespace f4m_1425e0b40 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct Callback_FUN_142633a70 {
    Callback_FUN_142633a70(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_142633a70* impl_Memory_New_5(void* a, void* b)
{
    return new (impl_Memory_s_allocator(sizeof(Callback_FUN_142633a70))) Callback_FUN_142633a70(a, b);
}
}   // namespace f4m_1425e0b40

// @f4 0x1425e0b90
// ??$New@VListProductsRequest@Ugc@bnet@@VGlobalInfo@3@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString
namespace f4m_1425e0ba0 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct Callback_FUN_1426358a0 {
    Callback_FUN_1426358a0(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_1426358a0* impl_Memory_New_6(void* a, void* b)
{
    return new (impl_Memory_s_allocator(sizeof(Callback_FUN_1426358a0))) Callback_FUN_1426358a0(a, b);
}
}   // namespace f4m_1425e0ba0

// @f4 0x1425e0bf0
// ??$New@VRefreshEntitlementRequest@Ugc@bnet@@AEBVInternalUser@3@VGlobalInfo@3@AEAV?$ArrayView@PEBD@3@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Memory@_impl@bnet@@SAPEAVRefreshEntitle
namespace f4m_1425e0c00 {
extern void* (*impl_Memory_s_allocator)(size_t size);   // allocation hook

// Sixteen bytes of identifying data passed by value to the object's constructor.
struct ObjectKey
{
    uint64_t low;
    uint64_t high;
};

namespace Ugc_RefreshEntitlementRequest_ctor
{
    class LargeObject
    {
    public:

        LargeObject(void* owner, void* context, ObjectKey key, void* callback);

        unsigned char storage[0x22668];
    };
}

// Allocates and constructs the object through the allocation hooks.
Ugc_RefreshEntitlementRequest_ctor::LargeObject* impl_Memory_New_7(void* owner, void* context, const ObjectKey& key, void* callback)
{
    return new (impl_Memory_s_allocator(sizeof(Ugc_RefreshEntitlementRequest_ctor::LargeObject))) Ugc_RefreshEntitlementRequest_ctor::LargeObject(owner, context, key, callback);
}
}   // namespace f4m_1425e0c00

// @f4 0x1425e0c70
// ??$New@VUgcAddReleaseNoteRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEAW4Platform@2@AEBV?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVUgcAddReleaseNoteReq
namespace f4m_1425e0c80 {
extern void* (*impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

namespace bnet {
enum Platform { PLATFORM_DUMMY };
class UgcAddReleaseNoteRequest {
public:
    uint8_t pad[0x22668];
    UgcAddReleaseNoteRequest(const void* a, void* b, const char* c, const char* d, Platform e, void* f);
    static void* operator new(size_t size) { return impl_Memory_s_allocator(size); }
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*) {}
    static void operator delete(void*, void*) {}
};
}

// src: reasoned
bnet::UgcAddReleaseNoteRequest* impl_Memory_New_8(const void* a, void* b, const char* const& c, const char* const& d, const bnet::Platform& e, void* f) {
    return new (impl_Memory_s_allocator(sizeof(bnet::UgcAddReleaseNoteRequest))) bnet::UgcAddReleaseNoteRequest(a, b, c, d, e, f);
}
}   // namespace f4m_1425e0c80

// @f4 0x1425e0d10
// ??$New@VUgcAddVideoRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcAddVideoRequest@2@AEBVUser@2@$$QEAVGlob
namespace f4m_1425e0d20 {
namespace bnet { class UgcAddVideoRequest {
public:
    UgcAddVideoRequest(void *, void *, void *, void *, void *);
}; }
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcAddVideoRequest constructor
bnet::UgcAddVideoRequest* CreateUgcAddVideoRequest(void * first, void * second, void * const& third, void * const& fourth, void * fifth) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcAddVideoRequest(first, second, third, fourth, fifth);
}
}   // namespace f4m_1425e0d20

// @f4 0x1425e0da0
// ??$New@VUgcArgLessRequest@bnet@@AEBVInternalUser@2@VGlobalInfo@2@AEAPEBDAEAY0BE@$$CBDW4HttpMethod@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcArgLessRequ
namespace f4m_1425e0db0 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* impl_Memory_New_9(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (impl_Memory_s_allocator(0x22668))
        bnet_UgcArgLessRequest_ctor::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace f4m_1425e0db0

// @f4 0x1425e0e30
// ??$New@VUgcArgLessRequest@bnet@@AEBVInternalUser@2@VGlobalInfo@2@AEAPEBDAEAY0BG@$$CBDW4HttpMethod@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcArgLessRequ
namespace f4m_1425e0e40 {
// src: reasoned -- placement-new + out-of-line throwing constructor family
// (byte-identical twins at 0x1425e0db0 and 0x1425e0ed0).
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* impl_Memory_New_10(void* a, void* b, void** c, void* d, unsigned int* e, void* f)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet_UgcArgLessRequest_ctor::Obj(a, b, *c, d, *e, f);
}
}   // namespace f4m_1425e0e40

// @f4 0x1425e0ec0
// ??$New@VUgcArgLessRequest@bnet@@AEBVInternalUser@2@VGlobalInfo@2@AEAPEBDAEAY0BJ@$$CBDW4HttpMethod@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcArgLessRequ
namespace f4m_1425e0ed0 {
// src: reasoned -- allocator + out-of-line constructor family
// (byte-identical twin of 0x1425e0db0; same allocator/callee as 0x14264d850)
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, int e, void* f);
};
}

void* impl_Memory_New_11(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (impl_Memory_s_allocator(0x22668))
        bnet_UgcArgLessRequest_ctor::Obj(p1, p2, *p3, p4, *p5, p6);
}
}   // namespace f4m_1425e0ed0

// @f4 0x1425e0f50
// ??$New@VUgcArgLessRequest@bnet@@AEBVInternalUser@2@VGlobalInfo@2@AEAPEBDAEAY0BO@$$CBDW4HttpMethod@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcArgLessRequ
namespace f4m_1425e0f60 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* impl_Memory_New_12(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (impl_Memory_s_allocator(0x22668))
        bnet_UgcArgLessRequest_ctor::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace f4m_1425e0f60

// @f4 0x1425e0fe0
// ??$New@VUgcBrowseRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0BD@$$CBDAEBVUgcBrowseInfo@2@AEAPEBDAEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl
namespace f4m_1425e0ff0 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct Callback_FUN_142621ca0 {
    Callback_FUN_142621ca0(void* a, void* b, void* c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_142621ca0* impl_Memory_New_13(void* a, void* b, void* c, void* d, void* const& e, void* f)
{
    return new (impl_Memory_s_allocator(sizeof(Callback_FUN_142621ca0))) Callback_FUN_142621ca0(a, b, c, d, e, f);
}
}   // namespace f4m_1425e0ff0

// @f4 0x1425e1080
// ??$New@VUgcBrowseRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0BD@$$CBDPEBVUgcBrowseInfo@2@PEBV52@PEBV52@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memor
namespace f4m_1425e1090 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* impl_Memory_New_14(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (impl_Memory_s_allocator(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace f4m_1425e1090

// @f4 0x1425e1150
// ??$New@VUgcBrowseRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0BF@$$CBDPEBVUgcBrowseSelfInfo@2@PEBV52@PEBVUgcAuthorFilterInfo@_detail@2@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet
namespace f4m_1425e1160 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct Callback_FUN_142621da0 {
    Callback_FUN_142621da0(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_142621da0* impl_Memory_New_15(void* a, void* b, void* c, char* const* d, void* const* e, void* const* f, void* g)
{
    return new (impl_Memory_s_allocator(sizeof(Callback_FUN_142621da0))) Callback_FUN_142621da0(a, b, c, *d ? *d + 0x1258 : 0, *e, *f, g);
}
}   // namespace f4m_1425e1160

// @f4 0x1425e1210
// ??$New@VUgcBrowseRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0BL@$$CBDPEBVUgcBrowseInfo@2@PEBV52@PEBV52@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memor
namespace f4m_1425e1220 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* impl_Memory_New_16(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (impl_Memory_s_allocator(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace f4m_1425e1220

// @f4 0x1425e12e0
// ??$New@VUgcBrowseRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0BM@$$CBDPEBVUgcBrowseInfo@2@PEBV52@PEBV52@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memor
namespace f4m_1425e12f0 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* impl_Memory_New_17(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (impl_Memory_s_allocator(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace f4m_1425e12f0

// @f4 0x1425e13b0
// ??$New@VUgcCategoryCountRequest@bnet@@VGlobalInfo@2@AEBVUgcFilterInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@bnet@@
namespace f4m_1425e13c0 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct Callback_FUN_142625a70 {
    Callback_FUN_142625a70(void* a, void* b, void* c);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_142625a70* impl_Memory_New_18(void* a, void* b, void* c)
{
    return new (impl_Memory_s_allocator(sizeof(Callback_FUN_142625a70))) Callback_FUN_142625a70(a, b, c);
}
}   // namespace f4m_1425e13c0

// @f4 0x1425e1420
// ??$New@VUgcContentRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEBV?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVUgcContentRequest@2@AEBVUser@2@$$Q
namespace f4m_1425e1430 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcContentRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// impl_Memory_New_19: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* impl_Memory_New_19(void* a, void* b, void** c, void* d)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet_UgcContentRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace f4m_1425e1430

// @f4 0x1425e14a0
// ??$New@VUgcContentUploadDetailsRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEA_KAEBV?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVUgcContentUploadD
namespace f4m_1425e14b0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcContentUploadDetailsRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// impl_Memory_New_20: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* impl_Memory_New_20(void* a, void* b, void** c, void* d)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet_UgcContentUploadDetailsRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace f4m_1425e14b0

// @f4 0x1425e1520
// ??$New@VUgcContentUploadRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEAPEBEAEA_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@Memory@_impl@bnet@@SAPEAVUgcContentUploadRe
namespace f4m_1425e1530 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct Callback_FUN_142627e60 {
    Callback_FUN_142627e60(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
    static void* operator new(size_t, void* p) { return p; }
    char storage[0x22680];
};

Callback_FUN_142627e60* impl_Memory_New_21(void* a, void* b, void* const& c, void* const& d, void* const& e, void* const& f, void* g)
{
    return new (impl_Memory_s_allocator(sizeof(Callback_FUN_142627e60))) Callback_FUN_142627e60(a, b, c, d, e, f, g);
}
}   // namespace f4m_1425e1530

// @f4 0x1425e15d0
// ??$New@VUgcCreationRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEBVUgcCreationInfo@2@AEBV?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVUgcCreation
namespace f4m_1425e15e0 {
extern "C" {
    extern void* const impl_Memory_s_allocator;
}

namespace bnet_UgcCreationRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcCreationRequest_ctor::Obj* impl_Memory_New_22(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x22668)) bnet_UgcCreationRequest_ctor::Obj(a, b, c, d);
}
}   // namespace f4m_1425e15e0

// @f4 0x1425e1650
// ??$New@VUgcEditRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEBVUgcEditInfo@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcEditRequest@2@AEBVUser@2@$$QEAVG
namespace f4m_1425e1660 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14262d400 { public: _FUN_14262d400(void*,void*,void*,void*,void*); };
_FUN_14262d400* impl_Memory_New_23(void* first,void* second,void* const& third,void* fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_14262d400(first,second,third,fourth,fifth);
}
}   // namespace f4m_1425e1660

// @f4 0x1425e16e0
// ??$New@VUgcFlagRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEAW4AbuseType@UgcType@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcFlagRequest@2@AEBV
namespace f4m_1425e16f0 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_UgcFlagRequest_ctor {
struct UgcFlagRequest {
    char storage[0x22668];
    UgcFlagRequest(__int64 user, __int64 info, char* contentId, char* message, int abuseType, __int64 callback);
};
}

// bnet::_impl::Memory::New<bnet::UgcFlagRequest, ...>  // src: PDB 1.10.155
__int64 impl_Memory_New_24(__int64 user, __int64 info, char** contentId, char** message, int* abuseType, __int64 callback)
{
    void* memory = (void*)impl_Memory_s_allocator(0x22668);
    return (__int64)new (memory) bnet_UgcFlagRequest_ctor::UgcFlagRequest(user, info, *contentId, *message, *abuseType, callback);
}
}   // namespace f4m_1425e16f0

// @f4 0x1425e1780
// ??$New@VUgcImageUploadRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEAPEBDAEAPEBEAEA_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@Memory@_impl@bnet@@SAPEAVUgcImageUploa
namespace f4m_1425e1790 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_142628cf0 { public: _FUN_142628cf0(void*,void*,void*,void*,void*,void*,void*,void*); };
_FUN_142628cf0* impl_Memory_New_25(void* first,void* second,void* const& third,void* const& fourth,void* const& fifth,void* const& sixth,void* const& seventh,void* eighth) {
 return new(impl_Memory_s_allocator(0x22680)) _FUN_142628cf0(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace f4m_1425e1790

// @f4 0x1425e1840
// ??$New@VUgcImageUploadRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEAPEBEAEA_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@Memory@_impl@bnet@@SAPEAVUgcImageUploadReques
namespace f4m_1425e1850 {
extern "C" { extern void* const impl_Memory_s_allocator; }

// src: placement-new with out-of-line throwing ctor (bnet_UgcImageUploadRequest_ctor)
namespace bnet_UgcImageUploadRequest_ctor {
struct Obj {
  Obj(void*, void*, void*, void*, void*, void*, void*);
};
}

void* impl_Memory_New_26(void* a1, void* a2, void** a3, void** a4,
                    void** a5, void** a6, void* a7) // src: reasoned
{
  return new (((void* (*)(unsigned long long))impl_Memory_s_allocator)(0x22680))
      bnet_UgcImageUploadRequest_ctor::Obj(a1, a2, *a3, *a4, *a5, *a6, a7);
}
}   // namespace f4m_1425e1850

// @f4 0x1425e18f0
// ??$New@VUgcListBlacklistedRequest@bnet@@VGlobalInfo@2@AEBV?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$Fixed
namespace f4m_1425e1900 {
// Creates a bnet::UgcListBlacklistedRequest with the bnet allocator.
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size); // bnet allocate
extern void (*DAT_1465a34c0)(void* p);                 // bnet free

namespace bnet {

class Session;
class BlacklistCallback;

class UgcListBlacklistedRequest
{
public:
    UgcListBlacklistedRequest(const Session* session, const BlacklistCallback& callback);
    char data[0x22668];
};

}

bnet::UgcListBlacklistedRequest* impl_Memory_New_27(const bnet::Session* session, const bnet::BlacklistCallback& callback)
{
    void* mem = impl_Memory_s_allocator(sizeof(bnet::UgcListBlacklistedRequest));
    return new (mem) bnet::UgcListBlacklistedRequest(session, callback);
}
}   // namespace f4m_1425e1900

// @f4 0x1425e1950
// ??$New@VUgcListByEntitlementIdsRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEBV?$ArrayView@W4EntitlementId@Fulfillment@VCCS@bnet@@@2@AEBVUgcBrowseInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcConte
namespace f4m_1425e1960 {
// src: reasoned. Bethesda.net job factory: allocates a 0x22668-byte request job through the library's allocation hook
// and constructs it from the five arguments (the third one a 16-byte value passed by reference). The job constructor is unnamed in the
// symbol map, so its class sits in a FUN_<address> namespace.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned (16-byte value the job copies)
    struct RequestKey
    {
        const void* pFirst;
        const void* pSecond;
    };

    namespace bnet_UgcListByEntitlementIdsRequest_ctor
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(const void* apArg1, const void* apArg2, const RequestKey& arKey, const void* apArg4, const void* apArg5);

            char data[0x22668];
        };
    }
    using bnet_UgcListByEntitlementIdsRequest_ctor::Job;

    Job* impl_Memory_New_28(const void* apArg1, const void* apArg2, const RequestKey& arKey, const void* apArg4, const void* apArg5)
    {
        return new (impl_Memory_s_allocator(sizeof(Job))) Job(apArg1, apArg2, arKey, apArg4, apArg5);
    }
}
}   // namespace f4m_1425e1960

// @f4 0x1425e19e0
// ??$New@VUgcListByEntitlementIdsRequest@bnet@@VGlobalInfo@2@AEBV?$ArrayView@W4EntitlementId@Fulfillment@VCCS@bnet@@@2@AEBVUgcBrowseInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0
namespace f4m_1425e19f0 {
extern "C" {
    extern void* const impl_Memory_s_allocator;
}

namespace bnet_UgcListByEntitlementIdsRequest_ctor_2 {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcListByEntitlementIdsRequest_ctor_2::Obj* impl_Memory_New_29(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x22668)) bnet_UgcListByEntitlementIdsRequest_ctor_2::Obj(a, b, c, d);
}
}   // namespace f4m_1425e19f0

// @f4 0x1425e1a60
// ??$New@VUgcListCategoriesRequest@bnet@@VGlobalInfo@2@_NAEBV?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Memory@_impl@bnet@@SAPEAVUgcListCategoriesRequest@2@$$Q
namespace f4m_1425e1a70 {
// src: REASONED (factory: allocate a fixed-size block through the game allocator and construct in place)

extern void* (*impl_Memory_s_allocator)(int numBytes);

// The request object lives at 0x22668 bytes and is constructed by 0x14262f850,
// which has no name of its own, so its class is named after that address and the
// construction call binds to it.
namespace bnet_UgcListCategoriesRequest_ctor
{
struct Object
{
    Object(void* arg1, unsigned char arg2, void* arg3);
    ~Object();
    static void* operator new(size_t numBytes, void* where) { return where; }
    static void operator delete(void* object, void* where) {}
    unsigned char storage[0x22668];
};
}

void* impl_Memory_New_30(void* arg1, unsigned char* arg2, void* arg3)
{
    bnet_UgcListCategoriesRequest_ctor::Object* object = (bnet_UgcListCategoriesRequest_ctor::Object*)impl_Memory_s_allocator(0x22668);
    return new (object) bnet_UgcListCategoriesRequest_ctor::Object(arg1, *arg2, arg3);
}
}   // namespace f4m_1425e1a70

// @f4 0x1425e1ad0
// ??$New@VUgcListContentRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0BF@$$CBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@
namespace f4m_1425e1ae0 {
extern "C" {
    extern void* const impl_Memory_s_allocator;
}

namespace bnet_UgcListContentRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcListContentRequest_ctor::Obj* impl_Memory_New_31(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x22668)) bnet_UgcListContentRequest_ctor::Obj(a, b, c, d);
}
}   // namespace f4m_1425e1ae0

// @f4 0x1425e1b50
// ??$New@VUgcListContentRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0BL@$$CBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@
namespace f4m_1425e1b60 {
extern "C" {
    extern void* const impl_Memory_s_allocator;
}

namespace bnet_UgcListContentRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcListContentRequest_ctor::Obj* impl_Memory_New_32(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x22668)) bnet_UgcListContentRequest_ctor::Obj(a, b, c, d);
}
}   // namespace f4m_1425e1b60

// @f4 0x1425e1bd0
// ??$New@VUgcListContentRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0BM@$$CBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@
namespace f4m_1425e1be0 {
extern "C" {
    extern void* const impl_Memory_s_allocator;
}

namespace bnet_UgcListContentRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcListContentRequest_ctor::Obj* impl_Memory_New_33(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x22668)) bnet_UgcListContentRequest_ctor::Obj(a, b, c, d);
}
}   // namespace f4m_1425e1be0

// @f4 0x1425e1c50
// ??$New@VUgcListDlcRequest@bnet@@VGlobalInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0C
namespace f4m_1425e1c60 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_UgcListDlcRequest_ctor {
struct UgcListDlcRequest {
    char storage[0x22668];
    UgcListDlcRequest(void* globalInfo, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::UgcListDlcRequest>  // src: PDB 1.10.155
void* impl_Memory_New_34(void* globalInfo, void* callback)
{
    void* memory = (void*)impl_Memory_s_allocator(0x22668);
    return new (memory) bnet_UgcListDlcRequest_ctor::UgcListDlcRequest(globalInfo, callback);
}
}   // namespace f4m_1425e1c60

// @f4 0x1425e1cb0
// ??$New@VUgcListFeaturedContentRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0CE@$$CBDAEBUListFeaturedParams@Ugc@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgc
namespace f4m_1425e1cc0 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct UgcListFeaturedContentRequest_FUN_14263c910 {
    UgcListFeaturedContentRequest_FUN_14263c910(void* a, void* b, void* c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

UgcListFeaturedContentRequest_FUN_14263c910* impl_Memory_New_35(void* a, void* b, void* c, void* d, void* e)
{
    return new (impl_Memory_s_allocator(sizeof(UgcListFeaturedContentRequest_FUN_14263c910))) UgcListFeaturedContentRequest_FUN_14263c910(a, b, c, d, e);
}
}   // namespace f4m_1425e1cc0

// @f4 0x1425e1d40
// ??$New@VUgcListFeaturedContentRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAY0CE@$$CBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl
namespace f4m_1425e1d50 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(char const *, bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(char const * first, bnet::Session const * second, char const * third, bnet::UgcContentListCallback const & fourth) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third, fourth);
}
}   // namespace f4m_1425e1d50

// @f4 0x1425e1dc0
// ??$New@VUgcListFeaturedContentRequest@bnet@@VGlobalInfo@2@AEAY0CB@$$CBDAEBUListFeaturedParams@Ugc@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bne
namespace f4m_1425e1dd0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet {
class Session;
struct UgcListFeaturedContentOptions;
class UgcContentListCallback;
class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(Session const*, char const*, UgcListFeaturedContentOptions const&, UgcContentListCallback const&);
};
}

// impl_Memory_New_36: allocate a 0x22668-byte request and construct it in place.
// src: reasoned (same allocator/placement-new pattern as 0x1426587d0).
void* impl_Memory_New_36(bnet::Session const* a1, char const* a2,
                    bnet::UgcListFeaturedContentOptions const& a3,
                    bnet::UgcContentListCallback const& a4)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet::UgcListFeaturedContentRequest(a1, a2, a3, a4);
}
}   // namespace f4m_1425e1dd0

// @f4 0x1425e1e40
// ??$New@VUgcListFeaturedContentRequest@bnet@@VGlobalInfo@2@AEAY0CB@$$CBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bne
namespace f4m_1425e1e50 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third);
}
}   // namespace f4m_1425e1e50

// @f4 0x1425e1eb0
// ??$New@VUgcListFeaturedContentRequest@bnet@@VGlobalInfo@2@AEAY0CE@$$CBDAEBUListFeaturedParams@Ugc@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bne
namespace f4m_1425e1ec0 {
namespace bnet { class Session; }
namespace bnet { struct UgcListFeaturedContentOptions; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcListFeaturedContentOptions const &, bnet::UgcContentListCallback const &);
}; }
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(bnet::Session const * first, char const * second, bnet::UgcListFeaturedContentOptions const & third, bnet::UgcContentListCallback const & fourth) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third, fourth);
}
}   // namespace f4m_1425e1ec0

// @f4 0x1425e1f30
// ??$New@VUgcListFeaturedContentRequest@bnet@@VGlobalInfo@2@AEAY0CE@$$CBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bne
namespace f4m_1425e1f40 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest_1425e1f40(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third);
}
}   // namespace f4m_1425e1f40

// @f4 0x1425e1fa0
// ??$New@VUgcListFollowedAuthorRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VH
namespace f4m_1425e1fb0 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
class Obj_FUN_1426374b0 {
public:
    Obj_FUN_1426374b0(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
};
extern void* (*impl_Memory_s_allocator)(size_t);

// reasoned from the allocation and constructor
Obj_FUN_1426374b0* impl_Memory_New_37(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) Obj_FUN_1426374b0(first, second, third);
}
}   // namespace f4m_1425e1fb0

// @f4 0x1425e2010
// ??$New@VUgcListNotificationRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAHAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@b
namespace f4m_1425e2020 {
extern "C" {
    extern void* const impl_Memory_s_allocator;
}

namespace bnet_UgcListNotificationRequest_ctor {
struct Obj {
    Obj(void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_1425e0000_o2.cpp (0x1425e15e0, 0x1425e1dd0).
// The third argument is dereferenced as a 32-bit value for the constructor.
bnet_UgcListNotificationRequest_ctor::Obj* impl_Memory_New_38(void* a, void* b, int const* c, void* d)
{
    return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x22668)) bnet_UgcListNotificationRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace f4m_1425e2020

// @f4 0x1425e2090
// ??$New@VUgcNotificationAcknowledgeRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcNotificationAcknowledgeRequest@
namespace f4m_1425e20a0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcNotificationAcknowledgeRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// impl_Memory_New_39: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* impl_Memory_New_39(void* a, void* b, void** c, void* d)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet_UgcNotificationAcknowledgeRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace f4m_1425e20a0

// @f4 0x1425e2110
// ??$New@VUgcPreviewUploadRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEAPEBEAEA_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@Memory@_impl@bnet@@SAPEAVUgcPreviewUploadRe
namespace f4m_1425e2120 {
void operator delete(void*, void*) throw();

extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

class Big_FUN_14263ddc0
{
public:
    Big_FUN_14263ddc0(void* a1, void* a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7);
    static void* operator new(size_t size, void* ptr) { return ptr; }
    char data[0x22680];
};

Big_FUN_14263ddc0* impl_Memory_New_40(void* a1, void* a2, const uint64_t& a3, const uint64_t& a4, const uint64_t& a5, const uint64_t& a6, uint64_t a7)
{
    void* mem = impl_Memory_s_allocator(sizeof(Big_FUN_14263ddc0));
    return new (mem) Big_FUN_14263ddc0(a1, a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_1425e2120

// @f4 0x1425e21c0
// ??$New@VUgcQueryRequest@bnet@@AEBVUser@2@VGlobalInfo@2@PEBDW4HttpMethod@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcQueryRequest@2@AEBVUser@2@$$QEAVGloba
namespace f4m_1425e21d0 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_14263de70
{
public:
    Object_FUN_14263de70(void* a, void* b, void* c, unsigned int d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_14263de70* impl_Memory_New_41(void* a, void* b, void** c, unsigned int* d, void* e)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_14263de70))) Object_FUN_14263de70(a, b, *c, *d, e);
}
}   // namespace f4m_1425e21d0

// @f4 0x1425e2250
// ??$New@VUgcRateRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAHAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcRateRequest@2@AEBVUser@2@$$QEAVGlobalInfo@2@AE
namespace f4m_1425e2260 {
extern "C" {
    extern void* const impl_Memory_s_allocator;
}

namespace bnet_UgcRateRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_1425e0000_o2.cpp (0x1425e2020, 0x1425e15e0).
// The constructor's 4th argument is dereferenced as a qword, the 5th as a dword.
bnet_UgcRateRequest_ctor::Obj* impl_Memory_New_42(void* a1, void* a2, void* const* a3, int const* a4, void* a5)
{
    return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x22668)) bnet_UgcRateRequest_ctor::Obj(a1, a2, *a3, *a4, a5);
}
}   // namespace f4m_1425e2260

// @f4 0x1425e22e0
// ??$New@VUgcRemoveReleaseNoteRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcRemoveReleaseNoteRequest@2@AEB
namespace f4m_1425e22f0 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_14263f840
{
public:
    Object_FUN_14263f840(void* a, void* b, void* c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_14263f840* impl_Memory_New_43(void* a, void* b, void** c, void** d, void* e)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_14263f840))) Object_FUN_14263f840(a, b, *c, *d, e);
}
}   // namespace f4m_1425e22f0

// @f4 0x1425e2370
// ??$New@VUgcUpdateReleaseNoteRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEAPEBDAEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcUpdateReleaseNot
namespace f4m_1425e2380 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);
namespace bnet_UgcUpdateReleaseNoteRequest_ctor {
struct Stack { void* value; unsigned char flag; };
struct Obj {
    Obj(void* a, void* b, void* c, void* d, void* e, Stack* s, void* g);
};
}
// impl_Memory_New_44: allocate a 0x22668-byte object and construct it in place. src: reasoned
void* impl_Memory_New_44(void* a1, void* a2, void** a3, void** a4, void** a5, void** a6, void* a7)
{
    bnet_UgcUpdateReleaseNoteRequest_ctor::Stack s;
    return new (impl_Memory_s_allocator(0x22668)) bnet_UgcUpdateReleaseNoteRequest_ctor::Obj(
        a1, a2, *a3, *a4, *a5, (s.flag = 1, s.value = *a6, &s), a7);
}
}   // namespace f4m_1425e2380

// @f4 0x1425e2430
// ??$New@VUgcUpdateReleaseNoteRequest@bnet@@AEBVUser@2@VGlobalInfo@2@AEAPEBDAEAPEBDAEAPEBDAEBUNullOptT@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVUgcUpdateRe
namespace f4m_1425e2440 {
void operator delete(void*, void*) throw();

extern "C" {
    extern void* (*impl_Memory_s_allocator)(size_t);
}

struct InitParam {
    uint64_t field0;
    bool flag;
    InitParam() : flag(false) {}
};

struct _FUN_14263f580 {
    uint8_t body[0x22668];

    static void* operator new(size_t, void* p) {
        return p;
    }

    _FUN_14263f580(void* a1, void* a2, void* a3, void* a4, void* a5, const InitParam& a6, void* a7);
};

// src: reasoned name 0x1425e2440
_FUN_14263f580* CreateAllocatedObject(void* a1, void* a2, void** a3, void** a4, void** a5, void* a6, void* a7) {
    (void)a6;
    void* mem = impl_Memory_s_allocator(sizeof(_FUN_14263f580));
    return new (mem) _FUN_14263f580(a1, a2, *a3, *a4, *a5, InitParam(), a7);
}
}   // namespace f4m_1425e2440

// @f4 0x1425e2770
// ??0?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425e2780 {
// src: PC_PDB_2019 0x1425e2780
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425e2780 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425e2780();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1425e2780::FixedVectorImpl2_1425e2780()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425e2780

// @f4 0x1425e27b0
// ??0?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425e27c0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 10, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace f4m_1425e27c0

// @f4 0x1425e2890
// ??0CdpFileLocation@bnet@@QEAA@PEBDHH@Z
namespace f4m_1425e28a0 {
extern const char DAT_142c4c18c;

namespace bnet
{
namespace _impl
{
    template <class T>
    class StdAllocator
    {
    };

namespace _detail
{
    template <class CharT, class Alloc>
    struct DynBuffer
    {
        CharT* pFirst;
        CharT* pLast;
        CharT* pEnd;

        DynBuffer()
            : pFirst(0)
            , pLast(0)
            , pEnd(0)
        {
        }

        void Clear()
        {
            pLast = pFirst;
        }

        ~DynBuffer();
    };

    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    private:
        DynBuffer<CharT, Alloc> kDynBuf;
        size_t ulLength;
        CharT cBuf[N];

        void Clear()
        {
            ulLength = 0;
            cBuf[0] = 0;
            kDynBuf.Clear();
        }

        void Append(const char* apText);

    public:
        FixedString()
            : ulLength(0)
        {
            Clear();
        }

        explicit FixedString(const char* apText)
            : ulLength(0)
        {
            Clear();
            Append(apText);
        }

        ~FixedString();
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > BnetFixedString10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > BnetFixedString32;

BnetFixedString32* detail_FixedString_format(BnetFixedString32* apStr, const char* apFmt, ...);

class BnetRecordEntry
{
public:
    BnetRecordEntry(const char* apText, uint32_t auiFirstValue, uint32_t auiSecondValue);

    BnetFixedString10 kFirst;
    BnetFixedString32 kSecond;
    BnetFixedString32 kThird;
};

// src: reasoned (bnet FixedString record constructor)
BnetRecordEntry::BnetRecordEntry(const char* apText, uint32_t auiFirstValue, uint32_t auiSecondValue)
    : kFirst(apText)
{
    detail_FixedString_format(&kSecond, &DAT_142c4c18c, auiFirstValue);
    detail_FixedString_format(&kThird, &DAT_142c4c18c, auiSecondValue);
}
}   // namespace f4m_1425e28a0

// @f4 0x1425e2960
// ??1?$Optional@PEBD$00@bnet@@QEAA@XZ
namespace f4m_1425e2970 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_Optional_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_1425e2970

// @f4 0x1425e2970
// ??1?$Optional@PEBD@detail@bnet@@QEAA@XZ
namespace f4m_1425e2980 {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void detail_Optional_dtor();
};

// Clears the flag if it is set.
void Object::detail_Optional_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_1425e2980

// @f4 0x1425e2980
// ??1?$Optional@W4Platform@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_1425e2990 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_dtor_2(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425e2990

// @f4 0x1425e2990
// ??1?$Optional@W4Platform@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_1425e29a0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void detail_Optional_dtor_2(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425e29a0

// @f4 0x1425e29a0
// ??1?$UniquePtr@VBaseHttpRequest@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425e29b0 {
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
}   // namespace f4m_1425e29b0

// @f4 0x1425e29e0
// ??1CdpFileLocation@bnet@@QEAA@XZ
namespace f4m_1425e29f0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void bnet_CdpFileLocation_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value451 == 0)) {
        DAT_1465a34c0(value451);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    }
    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value721 == 0)) {
        DAT_1465a34c0(value721);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_1425e29f0

// @f4 0x1425e2a50
// ?AcknowledgeNotification@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e2a60 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcNotificationAcknowledgeRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcNotificationAcknowledgeRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_AcknowledgeNotification(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_1425e2a60

// @f4 0x1425e2b10
// ?AddReleaseNote@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD1W4Platform@2@AEBV?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e2b20 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag_1425e2b20
    {
        Tag_1425e2b20() {}
        Tag_1425e2b20(const Tag_1425e2b20&) {}
    };

    struct Session;

    namespace bnet_UgcAddReleaseNoteRequest_ctor
    {
        struct Job_1425e2b20
        {
            Job_1425e2b20(Session* apSession, Tag_1425e2b20 akTag, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4);

            char data[0x22668];
        };
    }
    using bnet_UgcAddReleaseNoteRequest_ctor::Job_1425e2b20;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr_1425e2b20
    {
        JobPtr_1425e2b20(Job_1425e2b20* apJob);
        ~JobPtr_1425e2b20()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job_1425e2b20* pJob;
        void (*pDeleter)(Job_1425e2b20*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr_1425e2b20;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager_1425e2b20
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr_1425e2b20& arJob);
    };
}

extern bnet::JobManager_1425e2b20* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_AddReleaseNote(Session* apSession, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr_1425e2b20(new (impl_Memory_s_allocator(sizeof(Job_1425e2b20)))
        Job_1425e2b20(apSession, Tag_1425e2b20(), apArg1, apArg2, aiArg3, apArg4)));
}
}
}   // namespace f4m_1425e2b20

// @f4 0x1425e2be0
// ?AddVideo@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD1AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e2bf0 {
struct _FUN_142628ef0;
struct _FUN_1425e0700;
struct InitTag {
    InitTag() {}
};

namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

struct ObjectManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const _FUN_1425e0700& handle);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t);
extern ObjectManager* bnet_g_bnet;
}

void operator delete(void*, void*) throw();

struct _FUN_142628ef0 {
    uint8_t data[0x22668];

    _FUN_142628ef0(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _FUN_1425e0700 {
    void* ptr;
    void (*dtor)(void*);

    _FUN_1425e0700(_FUN_142628ef0* obj);
    ~_FUN_1425e0700() {
        if (dtor) {
            dtor(ptr);
        }
    }
};

// src: PC_PDB_2019 0x1425e2bf0
bnet::AsyncOperationProxy bnet_Ugc_AddVideo(void* a1, void* a2, void* a3, void* a4) {
    return bnet_g_bnet->bnet_Network_Push(
        _FUN_1425e0700(new (impl_Memory_s_allocator(sizeof(_FUN_142628ef0))) _FUN_142628ef0(a1, InitTag(), a2, a3, a4)));
}
}   // namespace f4m_1425e2bf0

// @f4 0x1425e2cc0
// ?Browse@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBVUgcBrowseInfo@2@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e2cd0 {
// src: string "/ugc-workshop/list" in 0x1425e2cd0
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    namespace impl_UniquePtrFactory_Create
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
        };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
    AsyncOperationProxy bnet_Ugc_Browse(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, const_cast<char*>("/ugc-workshop/list"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace f4m_1425e2cd0

// @f4 0x1425e2db0
// ?Create@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBVUgcCreationInfo@2@AEBV?$Callback@V?$UniquePtr@VUgcCreationResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e2dc0 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcCreationRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcCreationRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_Create(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_1425e2dc0

// @f4 0x1425e2e70
// ?Delete@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e2e80 {
// src: string in the exe ("/ugc-content/remove"), reasoned name bnet::UgcContentRemove (0x1425e2e80)
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_Delete(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/remove", 3, apArg2)));
}
}
}   // namespace f4m_1425e2e80

// @f4 0x1425e3160
// ?DownloadPreview@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD_KPEAE2AEBV?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e3170 {
void operator delete(void*, void*) throw();

// src: symbol map for Source and Handle.
struct Source
{
    std::aligned_storage<0x2e8, 8>::type state;
};

class Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names for the request interfaces and their shared context.
struct RequestContext
{
};

struct Submission;

class RequestClock
{
public:
    virtual void ReservedOperation0();
    virtual void ReservedOperation1();
    virtual void ReservedOperation2();
    virtual int64_t GetRequestTime();
};

class RequestQueue
{
public:
    virtual void Submit(const Submission& submission);
};

struct RequestServices
{
    void* serviceTable;
    RequestClock clock;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

// src: reasoned name for the request with the constructor at 0x14261f260.
class Request_FUN_14261f260
{
public:
    Request_FUN_14261f260(int64_t requestData, int64_t options, int64_t userData, int64_t callback,
        int64_t extraData, RequestContext* const& context, int64_t requestTime);

    void* operator new(size_t, void* storage)
    {
        return storage;
    }


    Source* GetSource()
    {
        return &source;
    }

private:
    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
};

// src: reasoned name for the object passed to the submission queue.
struct Submission
{
    Submission(const Submission& other);

    Request_FUN_14261f260* request;
    void* ownership;
};

extern RequestServices* bnet_g_bnet;
extern void* (*impl_Memory_s_allocator)(size_t);
Submission impl_UniquePtrFactory_Create_2(Request_FUN_14261f260* request);

// src: reasoned signature for constructing, submitting and returning a request handle.
Handle bnet_Ugc_DownloadPreview(int64_t, int64_t requestData, int64_t callback, int64_t options,
    int64_t userData, int64_t extraData)
{
    RequestServices& services = *bnet_g_bnet;
    // Q14: Bind the clock before taking the address of the context.
    RequestClock& clock = services.clock;
    RequestContext* context = &services.context;
    const int64_t requestTime = clock.GetRequestTime();

    void* storage = impl_Memory_s_allocator(sizeof(Request_FUN_14261f260));
    Request_FUN_14261f260* request = new (storage) Request_FUN_14261f260(
        requestData, options, userData, callback, extraData, context, requestTime);

    RequestServices& submitServices = *bnet_g_bnet;
    RequestQueue& queue = submitServices.queue;
    // Q14: Form the submission before dispatching the queue operation.
    [&queue](const Submission& submission) { queue.Submit(submission); }(impl_UniquePtrFactory_Create_2(request));

    return Handle(request ? request->GetSource() : nullptr);
}
}   // namespace f4m_1425e3170

// @f4 0x1425e3260
// ?EditContent@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBVUgcEditInfo@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e3270 {
struct _FUN_14262d400;
struct _FUN_1425e0700;
struct InitTag {
    InitTag() {}
};


namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

void operator delete(void*, void*) throw();

struct ObjectManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const _FUN_1425e0700& handle);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t);
extern ObjectManager* bnet_g_bnet;
}

struct _FUN_14262d400 {
    uint8_t data[0x22668];

    _FUN_14262d400(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _FUN_1425e0700 {
    void* ptr;
    void (*dtor)(void*);

    _FUN_1425e0700(_FUN_14262d400* obj);
    ~_FUN_1425e0700() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e3270
bnet::AsyncOperationProxy CreateAndRegisterObject(void* a1, void* a2, void* a3, void* a4) {
    return bnet_g_bnet->bnet_Network_Push(
        _FUN_1425e0700(new (impl_Memory_s_allocator(sizeof(_FUN_14262d400))) _FUN_14262d400(a1, InitTag(), a2, a3, a4)));
}
}   // namespace f4m_1425e3270

// @f4 0x1425e3330
// ?Flag@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD1W4AbuseType@UgcType@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e3340 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_UgcFlagRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4);

            char data[0x22668];
        };
    }
    using bnet_UgcFlagRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_Flag(Session* apSession, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, aiArg3, apArg4)));
}
}
}   // namespace f4m_1425e3340

// @f4 0x1425e3400
// ?Follow@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e3410 {
// src: string "/ugc-content/follow" in 0x1425e3410
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_Follow(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/follow", 1, apArg2)));
}
}
}   // namespace f4m_1425e3410

// @f4 0x1425e3850
// ?GetDetailedContent@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBV?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e3860 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcContentRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcContentRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_GetDetailedContent(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_1425e3860

// @f4 0x1425e3950
// ?GetUploadDetails@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@_KAEBV?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e3960 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcContentUploadDetailsRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcContentUploadDetailsRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_GetUploadDetails(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_1425e3960

// @f4 0x1425e3a30
// ?ListAuthoredContent@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@
namespace f4m_1425e3a40 {
// src: string "/ugc-content/list/me" in 0x1425e3a40
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

struct CbBase_14262e470;

namespace bnet
{
    class User;

    class UgcListContentRequest
    {
    public:
        UgcListContentRequest(const void* a_user, const void* a_tag, const void* a_path, const CbBase_14262e470& a_callback);
    };
}

struct MemoryFourArgs_1425e0000
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListAuthoredContent(const bnet::User& a_user, const CbBase_14262e470& a_callback)
{
    AllocatorTag_1425e0000 tag;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(MemoryFourArgs_1425e0000::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase_14262e470&>(impl_Memory_s_allocator(0x22668), &a_user, &tag, "/ugc-content/list/me", a_callback)));
}
}   // namespace f4m_1425e3a40

// @f4 0x1425e3af0
// ?ListAuthoredContent@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBVUgcBrowseSelfInfo@2@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e3b00 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t val;
    ~AsyncOperationProxy();
};
}

typedef void* (*BnetAllocFn)(size_t size);
typedef void (*BnetFreeFn)(void* ptr);
extern BnetAllocFn impl_Memory_s_allocator;
extern BnetFreeFn DAT_1465a34c0;

struct BrowseBase {
    uint8_t pad00[0x1258];
};

struct BrowseListener {
    uint8_t dummy;
};

struct BrowseCallback : BrowseBase, BrowseListener {};

namespace bnet_UgcBrowseRequest_ctor {
struct UgcBrowseRequest {
    uint8_t data[0x22668];

    void* operator new(size_t, void* p) {
        return p;
    }

    UgcBrowseRequest(
        void* a1,
        void* a2,
        const char* endpoint,
        BrowseListener* listener,
        BrowseCallback* callback,
        void* reserved,
        void* userData);
};
}

namespace impl_UniquePtrFactory_Create {
struct SmartPtr {
    void* ptr;
    void (*deleter)(void*);

    SmartPtr(void* p);
    ~SmartPtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}



struct RequestMgr {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::SmartPtr& sp);
};

extern RequestMgr* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListAuthoredContent_2(void* a1, BrowseCallback* callback, void* userData) {
    uint8_t tag;
    void* mem = impl_Memory_s_allocator(sizeof(bnet_UgcBrowseRequest_ctor::UgcBrowseRequest));
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::SmartPtr(
            new (mem) bnet_UgcBrowseRequest_ctor::UgcBrowseRequest(
                a1, &tag, "/ugc-content/list/me", callback, callback, 0, userData)));
}
}   // namespace f4m_1425e3b00

// @f4 0x1425e3bd0
// ?ListBlacklistedContent@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V
namespace f4m_1425e3be0 {
// src: reasoned UgcListBlacklistedRequest wrapper 0x1425e3be0
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class Session
    {
    public:
        Session() {}
    };
    class BlacklistCallback;

    class UgcListBlacklistedRequest
    {
    public:
        UgcListBlacklistedRequest(const Session* a_session, const BlacklistCallback& a_callback);
    };

    namespace _impl
    {
        struct Memory
        {
            template <class T, class A, class B>
            static T* PlacementNew(void* a_memory, A a_first, B a_second)
            {
                return ::new (a_memory) T(a_first, a_second);
            }
        };
    }
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListBlacklistedContent(const bnet::BlacklistCallback& a_callback)
{
    bnet::Session session;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(bnet::_impl::Memory::PlacementNew<bnet::UgcListBlacklistedRequest, const bnet::Session*, const bnet::BlacklistCallback&>(impl_Memory_s_allocator(0x22668), &session, a_callback)));
}
}   // namespace f4m_1425e3be0

// @f4 0x1425e3c70
// ?ListCategories@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e3c80 {
extern void* (*impl_Memory_s_allocator)(size_t size);

struct CbBase_14262f680
{
    uint8_t m_callbackData[8];
};

struct RequestTag
{
    uint8_t m_tag;
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* pImpl;
        ~AsyncOperationProxy();
    };

    class UgcListCategoriesRequest
    {
    public:
        UgcListCategoriesRequest(const void* apTag, bool abFlag, const CbBase_14262f680& arCallback);

        uint8_t m_requestData[0x22668];
    };

    struct Ugc
    {
        static AsyncOperationProxy ListCategories(const CbBase_14262f680& arCallback);
    };
}

namespace impl_UniquePtrFactory_Create
{
    struct RequestPtr
    {
        void* pObj;
        void (*pDeleter)(void*);

        explicit RequestPtr(bnet::UgcListCategoriesRequest* apRequest);

        ~RequestPtr()
        {
            if (pDeleter)
            {
                pDeleter(pObj);
            }
        }
    };
}

class RequestDispatcher
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::RequestPtr& arRequest);
};

extern RequestDispatcher* bnet_g_bnet;

// src: reasoned from bnet::UgcListCategoriesRequest (0x14262f850)
bnet::AsyncOperationProxy bnet::Ugc::ListCategories(const CbBase_14262f680& arCallback)
{
    RequestTag kTag;
    void* pMem = impl_Memory_s_allocator(sizeof(bnet::UgcListCategoriesRequest));
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create::RequestPtr(new (pMem) bnet::UgcListCategoriesRequest(&kTag, false, arCallback)));
}
}   // namespace f4m_1425e3c80

// @f4 0x1425e3d10
// ?ListCategoryCounts@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUgcFilterInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$Count@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@b
namespace f4m_1425e3d20 {
// src: RTTI UgcCategoryCountRequest in 0x1425e3d20
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*impl_Memory_s_allocator)(size_t bytes);

    class UgcCategoryCountRequest_FUN_142625a70
    {
    public:
        UgcCategoryCountRequest_FUN_142625a70(const GlobalInfo& globalInfo, const char* category,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        UgcCategoryCountRequest_FUN_142625a70* request;
        void (*destroy)(UgcCategoryCountRequest_FUN_142625a70* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest impl_UniquePtrFactory_Create(UgcCategoryCountRequest_FUN_142625a70* request);

    AsyncOperationProxy bnet_Ugc_ListCategoryCounts(const char* category, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(
            new (impl_Memory_s_allocator(UgcCategoryCountRequest_FUN_142625a70::RequestStorageSize))
                UgcCategoryCountRequest_FUN_142625a70(globalInfo, category, callback)));
    }
}
}   // namespace f4m_1425e3d20

// @f4 0x1425e3dc0
// ?ListContentByAuthorId@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBVUgcBrowseInfo@2@PEBDAEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e3dd0 {
// src: string "/ugc-workshop/list" in 0x1425e3dd0
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_UgcBrowseRequest_ctor_2
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const char* apPath, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcBrowseRequest_ctor_2::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_ListContentByAuthorId(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), "/ugc-workshop/list", apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_1425e3dd0

// @f4 0x1425e3e90
// ?ListContentByVccsEntitlementIds@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$ArrayView@W4EntitlementId@Fulfillment@VCCS@bnet@@@2@AEBVUgcBrowseInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcConte
namespace f4m_1425e3ea0 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcListByEntitlementIdsRequest_ctor_2
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcListByEntitlementIdsRequest_ctor_2::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_ListContentByVccsEntitlementIds(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace f4m_1425e3ea0

// @f4 0x1425e3f50
// ?ListContentByVccsEntitlementIds@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$ArrayView@W4EntitlementId@Fulfillment@VCCS@bnet@@@2@AEBVUgcBrowseInfo@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVecto
namespace f4m_1425e3f60 {
struct _FUN_14263d230;
struct _FUN_1425e0700;
struct InitTag {
    InitTag() {}
};


namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

void operator delete(void*, void*) throw();

struct ObjectManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const _FUN_1425e0700& handle);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t);
extern ObjectManager* bnet_g_bnet;
}

struct _FUN_14263d230 {
    uint8_t data[0x22668];

    _FUN_14263d230(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _FUN_1425e0700 {
    void* ptr;
    void (*dtor)(void*);

    _FUN_1425e0700(_FUN_14263d230* obj);
    ~_FUN_1425e0700() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e3f60
bnet::AsyncOperationProxy bnet_Ugc_ListContentByVccsEntitlementIds_2(void* a1, void* a2, void* a3, void* a4) {
    return bnet_g_bnet->bnet_Network_Push(
        _FUN_1425e0700(new (impl_Memory_s_allocator(sizeof(_FUN_14263d230))) _FUN_14263d230(a1, InitTag(), a2, a3, a4)));
}
}   // namespace f4m_1425e3f60

// @f4 0x1425e4020
// ?ListCreationClubCategories@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@VUgcListCategoriesResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e4030 {
extern void* (*impl_Memory_s_allocator)(size_t size);
void operator delete(void*, void*) throw();


namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* pImpl;
        ~AsyncOperationProxy();
    };
}

struct CbBase_14262f680
{
    uint8_t data[8];
};

struct RequestTag
{
    uint8_t unused;
};

namespace bnet
{
    class UgcListCategoriesRequest
    {
    public:
        static void* operator new(size_t, void* apMem)
        {
            return apMem;
        }


        UgcListCategoriesRequest(const void* apTag, bool abFlag, const CbBase_14262f680& arCallback);

        uint8_t data[0x22668];
    };
}


namespace impl_UniquePtrFactory_Create
{
    struct RequestPtr
    {
        void* pObj;
        void (*pDeleter)(void*);

        explicit RequestPtr(bnet::UgcListCategoriesRequest* apRequest);

        ~RequestPtr()
        {
            if (pDeleter)
            {
                pDeleter(pObj);
            }
        }
    };
}

class RequestDispatcher
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::RequestPtr& arRequest);
};

extern RequestDispatcher* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListCreationClubCategories(const CbBase_14262f680& arCallback)
{
    RequestTag kTag;
    void* pMem = impl_Memory_s_allocator(sizeof(bnet::UgcListCategoriesRequest));
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create::RequestPtr(new (pMem) bnet::UgcListCategoriesRequest(&kTag, true, arCallback)));
}
}   // namespace f4m_1425e4030

// @f4 0x1425e40c0
// ?ListDlc@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$0C
namespace f4m_1425e40d0 {
// src: reasoned UgcListDlcRequest wrapper 0x1425e40d0
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

struct CbBase_142631970;

namespace bnet
{
    struct UgcListDlcRequest
    {
        UgcListDlcRequest(const void* a_tag, const CbBase_142631970& a_callback);
    };

    namespace _impl
    {
        struct Memory
        {
            template <class T, class A, class B>
            static T* PlacementNew(void* a_memory, A a_first, B a_second)
            {
                return ::new (a_memory) T(a_first, a_second);
            }
        };
    }
}

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListDlc(const CbBase_142631970& a_callback)
{
    AllocatorTag_1425e0000 tag;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(bnet::_impl::Memory::PlacementNew<bnet::UgcListDlcRequest, const void*, const CbBase_142631970&>(impl_Memory_s_allocator(0x22668), &tag, a_callback)));
}
}   // namespace f4m_1425e40d0

// @f4 0x1425e4160
// ?ListFeatured@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBUListFeaturedParams@12@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet
namespace f4m_1425e4170 {
extern void* (*impl_Memory_s_allocator)(size_t aSize);
extern const char DAT_14304ad90[];

namespace bnet
{
    class Session
    {
    };

    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    class Request
    {
    public:
        virtual ~Request();

        static void* operator new(size_t, void* apMemory) { return apMemory; }
        static void operator delete(void*, void*) {}
    };

    class UgcListFeaturedContentRequest : public Request
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apPath, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);

        unsigned char pad08[0x22668 - 8];
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData;
    };
}

struct RequestHandle
{
    ~RequestHandle()
    {
        if (pfnDestroy)
        {
            pfnDestroy(pRequest);
        }
        pRequest = 0;
    }

    bnet::Request* pRequest;
    void (*pfnDestroy)(bnet::Request* apRequest);
};

RequestHandle impl_UniquePtrFactory_Create(bnet::Request* apRequest);

class RequestManager
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(RequestHandle&& arHandle);
};

extern RequestManager* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListFeatured(const bnet::UgcListFeaturedContentOptions& arOptions, const bnet::UgcContentListCallback& arCallback)
{
    bnet::Session session;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(sizeof(bnet::UgcListFeaturedContentRequest))) bnet::UgcListFeaturedContentRequest(&session, DAT_14304ad90, arOptions, arCallback)));
}
}   // namespace f4m_1425e4170

// @f4 0x1425e4220
// ?ListFeatured@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo
namespace f4m_1425e4230 {
// src: string "/ugc-workshop/list/featured-mods" in 0x1425e4230
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class Session
    {
    public:
        Session() {}
    };
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const Session* a_session, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

struct MemoryThreeArgs_1425e0000
{
    template <class T, class A, class B, class C>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third)
    {
        return ::new (a_memory) T(a_first, a_second, a_third);
    }
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListFeatured_2(const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session session;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(MemoryThreeArgs_1425e0000::PlacementNew<bnet::UgcListFeaturedContentRequest, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(impl_Memory_s_allocator(0x22668), &session, "/ugc-workshop/list/featured-mods", a_callback)));
}
}   // namespace f4m_1425e4230

// @f4 0x1425e42c0
// ?ListFeaturedCreationClub@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBUListFeaturedParams@12@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2
namespace f4m_1425e42d0 {
extern "C" void* (*g_1465a34b8)(size_t aSize);

// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e42d0
namespace bnet
{
    class Session
    {
    };

    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    class Request
    {
    public:
        virtual ~Request();

        static void* operator new(size_t, void* apMemory) { return apMemory; }
        static void operator delete(void*, void*) {}
    };

    class UgcListFeaturedContentRequest : public Request
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apPath, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);

        unsigned char pad08[0x22668 - 8];
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData;
    };
}

struct RequestHandle
{
    ~RequestHandle()
    {
        if (pfnDestroy)
        {
            pfnDestroy(pRequest);
        }
        pRequest = 0;
    }

    bnet::Request* pRequest;
    void (*pfnDestroy)(bnet::Request* apRequest);
};

RequestHandle impl_UniquePtrFactory_Create(bnet::Request* apRequest);

class RequestManager
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(RequestHandle&& arHandle);
};

extern RequestManager* g_1466a3978;

bnet::AsyncOperationProxy bnet_Ugc_ListFeaturedCreationClub(const bnet::UgcListFeaturedContentOptions& arOptions, const bnet::UgcContentListCallback& arCallback)
{
    bnet::Session session;
    return g_1466a3978->bnet_Network_Push(impl_UniquePtrFactory_Create(new (g_1465a34b8(sizeof(bnet::UgcListFeaturedContentRequest))) bnet::UgcListFeaturedContentRequest(&session, "/ugc-workshop/list/featured-cc-mods", arOptions, arCallback)));
}
}   // namespace f4m_1425e42d0

// @f4 0x1425e4380
// ?ListFeaturedCreationClub@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttp
namespace f4m_1425e4390 {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e4390
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class Session
    {
    public:
        Session() {}
    };
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const Session* a_session, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

struct MemoryThreeArgs_1425e0000
{
    template <class T, class A, class B, class C>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third)
    {
        return ::new (a_memory) T(a_first, a_second, a_third);
    }
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListFeaturedCreationClub_2(const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session session;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(MemoryThreeArgs_1425e0000::PlacementNew<bnet::UgcListFeaturedContentRequest, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(impl_Memory_s_allocator(0x22668), &session, "/ugc-workshop/list/featured-cc-mods", a_callback)));
}
}   // namespace f4m_1425e4390

// @f4 0x1425e4420
// ?ListFeaturedCreationClub@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBUListFeaturedParams@12@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bne
namespace f4m_1425e4430 {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e4430
namespace bnet
{
    template <class T> class UniquePtr
    {
    public:
        T* ptr;
        void (*release)(T*);

        ~UniquePtr()
        {
            if (release)
                release(ptr);
            ptr = 0;
        }
    };

    class Session;
    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    struct HttpRequestBase
    {
    };

    class AsyncOperationProxy
    {
    public:
        void* value;
        ~AsyncOperationProxy();
    };

    struct HttpClient
    {
        AsyncOperationProxy bnet_Network_Push(const UniquePtr<HttpRequestBase>& request);
    };

    extern void* (*impl_Memory_s_allocator)(size_t size);
    extern HttpClient* bnet_g_bnet;

    class UgcListFeaturedContentRequest : public HttpRequestBase
    {
    public:
        UgcListFeaturedContentRequest(const char* apEndpoint, const Session* apSession, const char* apPath,
                                      const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);
    };

    UniquePtr<HttpRequestBase> impl_UniquePtrFactory_Create(UgcListFeaturedContentRequest* apRequest);

    class Session
    {
    public:
        Session() {}
    };

    AsyncOperationProxy bnet_Ugc_ListFeaturedCreationClub_3(const char* apEndpoint, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback)
    {
        Session session;
        return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(0x22668)) UgcListFeaturedContentRequest(
            apEndpoint, &session, "/ugc-workshop/list/featured-cc-mods", arOptions, arCallback)));
    }
}
}   // namespace f4m_1425e4430

// @f4 0x1425e44e0
// ?ListFeaturedCreationClub@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@
namespace f4m_1425e44f0 {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e44f0
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class User;
    class Session
    {
    public:
        Session() {}
    };
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const char* a_user, const Session* a_tag, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

struct MemoryFourArgs_1425e0000
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListFeaturedCreationClub_4(const bnet::User& a_user, const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session tag;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(MemoryFourArgs_1425e0000::PlacementNew<bnet::UgcListFeaturedContentRequest, const char*, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(impl_Memory_s_allocator(0x22668), reinterpret_cast<const char*>(&a_user), &tag, "/ugc-workshop/list/featured-cc-mods", a_callback)));
}
}   // namespace f4m_1425e44f0

// @f4 0x1425e45a0
// ?ListFollowed@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpR
namespace f4m_1425e45b0 {
// src: string "/ugc-content/list/followed" in 0x1425e45b0
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

struct CbBase_14262e470;

namespace bnet
{
    class User;

    class UgcListContentRequest
    {
    public:
        UgcListContentRequest(const void* a_user, const void* a_tag, const void* a_path, const CbBase_14262e470& a_callback);
    };
}

struct MemoryFourArgs_1425e0000
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListFollowed(const bnet::User& a_user, const CbBase_14262e470& a_callback)
{
    AllocatorTag_1425e0000 tag;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(MemoryFourArgs_1425e0000::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase_14262e470&>(impl_Memory_s_allocator(0x22668), &a_user, &tag, "/ugc-content/list/followed", a_callback)));
}
}   // namespace f4m_1425e45b0

// @f4 0x1425e4660
// ?ListFollowed@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBVUgcBrowseInfo@2@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e4670 {
// src: string in the exe ("/ugc-content/list/followed") in 0x1425e4670
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    namespace impl_UniquePtrFactory_Create
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
        };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
    AsyncOperationProxy bnet_Ugc_ListFollowed_2(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, const_cast<char*>("/ugc-content/list/followed"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace f4m_1425e4670

// @f4 0x1425e4750
// ?ListFollowedAuthors@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@V
namespace f4m_1425e4760 {
// src: inferred bnet request helper 0x1425e4760
extern void* (*impl_Memory_s_allocator)(size_t auiSize);

struct EmptyArg {
    EmptyArg() {}
};

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t uiData;
    ~AsyncOperationProxy();
};
}

namespace bnet_UgcListFollowedAuthorRequest_ctor {
struct DerivedRequest {
    uint8_t ucData[0x22668];
    DerivedRequest(const void* apArg1, const EmptyArg& arArg3, const void* apArg2);
};
}

namespace impl_UniquePtrFactory_Create {
struct ManagedPtr {
    void* pPtr;
    void (*pDeleter)(void*);

    explicit ManagedPtr(bnet_UgcListFollowedAuthorRequest_ctor::DerivedRequest* apReq);
    ~ManagedPtr() {
        if (pDeleter) {
            pDeleter(pPtr);
        }
        pPtr = 0;
    }
};
}

struct RequestManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::ManagedPtr& arReq);
};

extern RequestManager* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListFollowedAuthors(const void* apArg1, const void* apArg2) {
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::ManagedPtr(
            new (impl_Memory_s_allocator(sizeof(bnet_UgcListFollowedAuthorRequest_ctor::DerivedRequest)))
                bnet_UgcListFollowedAuthorRequest_ctor::DerivedRequest(apArg1, EmptyArg(), apArg2)));
}
}   // namespace f4m_1425e4760

// @f4 0x1425e4800
// ?ListNotification@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@HAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet
namespace f4m_1425e4810 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct EmptyTag {
};

namespace bnet_UgcListNotificationRequest_ctor {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }

    RequestObject(const void* requestData, const EmptyTag* tag, uint32_t flags, const void* callback);
};
}

void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t data[2];

    ~AsyncOperationProxy();
};
}

namespace impl_UniquePtrFactory_Create {
struct ScopedRequest {
    void* ptr;
    void (*deleter)(void*);

    ScopedRequest(bnet_UgcListNotificationRequest_ctor::RequestObject* obj);

    ~ScopedRequest() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}

struct FlowManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::ScopedRequest& request);
};

extern FlowManager* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListNotification(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::ScopedRequest(
            new (impl_Memory_s_allocator(sizeof(bnet_UgcListNotificationRequest_ctor::RequestObject)))
                bnet_UgcListNotificationRequest_ctor::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace f4m_1425e4810

// @f4 0x1425e48c0
// ?ListPlatforms@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@W4Platform@bnet@@$09$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@
namespace f4m_1425e48d0 {
// src: reasoned ListPlatformsRequest wrapper 0x1425e48d0
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

namespace Ugc_ListPlatformsRequest_ctor
{
    struct ListPlatformsRequest
    {
        ListPlatformsRequest(void* a_tag, void* a_callback);
    };
}

namespace bnet
{
    namespace _impl
    {
        struct Memory
        {
            template <class T>
            static T* PlacementNew(void* a_memory, void* a_tag, void* a_callback)
            {
                return ::new (a_memory) T(a_tag, a_callback);
            }
        };
    }
}

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListPlatforms(void* a_callback)
{
    AllocatorTag_1425e0000 tag;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(bnet::_impl::Memory::PlacementNew<Ugc_ListPlatformsRequest_ctor::ListPlatformsRequest>(impl_Memory_s_allocator(0x22668), &tag, a_callback)));
}
}   // namespace f4m_1425e48d0

// @f4 0x1425e4960
// ?ListProducts@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$07$00V?$StdAllocator@V?$FixedString@
namespace f4m_1425e4970 {
// src: reasoned ListProducts wrapper 0x1425e4970
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

struct ListProductsRequest
{
    ListProductsRequest(void* a_tag, void* a_callback);
};

namespace bnet
{
    namespace _impl
    {
        struct Memory
        {
            template <class T>
            static T* PlacementNew(void* a_memory, void* a_tag, void* a_callback)
            {
                return ::new (a_memory) T(a_tag, a_callback);
            }
        };
    }
}

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListProducts(void* a_callback)
{
    AllocatorTag_1425e0000 tag;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(bnet::_impl::Memory::PlacementNew<ListProductsRequest>(impl_Memory_s_allocator(0x22668), &tag, a_callback)));
}
}   // namespace f4m_1425e4970

// @f4 0x1425e4a00
// ?ListSubscribed@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHtt
namespace f4m_1425e4a10 {
// src: string "/ugc-content/list/subscribe" in 0x1425e4a10
struct RequestOwner_1425e0000
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner_1425e0000()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag_1425e0000
{
    AllocatorTag_1425e0000() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager_1425e0000
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner_1425e0000& a_request);
};

struct CbBase_14262e470;

namespace bnet
{
    class User;

    class UgcListContentRequest
    {
    public:
        UgcListContentRequest(const void* a_user, const void* a_tag, const void* a_path, const CbBase_14262e470& a_callback);
    };
}

struct MemoryFourArgs_1425e0000
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager_1425e0000* bnet_g_bnet;

RequestOwner_1425e0000 impl_UniquePtrFactory_Create(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListSubscribed(const bnet::User& a_user, const CbBase_14262e470& a_callback)
{
    AllocatorTag_1425e0000 tag;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(MemoryFourArgs_1425e0000::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase_14262e470&>(impl_Memory_s_allocator(0x22668), &a_user, &tag, "/ugc-content/list/subscribe", a_callback)));
}
}   // namespace f4m_1425e4a10

// @f4 0x1425e4ac0
// ?ListSubscribed@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@AEBVUgcBrowseInfo@2@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425e4ad0 {
// src: string in the exe ("/ugc-content/list/subscribe") in 0x1425e4ad0
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    namespace impl_UniquePtrFactory_Create
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
        };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
    AsyncOperationProxy bnet_Ugc_ListSubscribed_2(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, const_cast<char*>("/ugc-content/list/subscribe"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace f4m_1425e4ad0

// @f4 0x1425e4bb0
// ?Rate@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDHAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e4bc0 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t val;
    ~AsyncOperationProxy();
};
}

typedef void* (*BnetAllocFn)(size_t size);
typedef void (*BnetFreeFn)(void* ptr);
extern BnetAllocFn impl_Memory_s_allocator;
extern BnetFreeFn DAT_1465a34c0;


namespace bnet_UgcRateRequest_ctor {
struct RequestObj {
    uint8_t data[0x22668];
    void* operator new(size_t, void* p) { return p; }
    RequestObj(void* context, void* tag, void* argument, int32_t id, void* options);
};
}

namespace impl_UniquePtrFactory_Create {
struct SmartPtr {
    void* ptr;
    void (*deleter)(void*);

    SmartPtr(void* p);
    ~SmartPtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}



struct RequestMgr {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::SmartPtr& sp);
};

extern RequestMgr* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_Rate(void* context, void* argument, int32_t id, void* options) {
    uint8_t tag;
    void* mem = impl_Memory_s_allocator(sizeof(bnet_UgcRateRequest_ctor::RequestObj));
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::SmartPtr(new (mem) bnet_UgcRateRequest_ctor::RequestObj(context, &tag, argument, id, options)));
}
}   // namespace f4m_1425e4bc0

// @f4 0x1425e4c80
// ?RefreshEntitlement@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@V?$ArrayView@PEBD@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e4c90 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    struct Arg
    {
        void* p0;
        void* p1;
    };

    namespace Ugc_RefreshEntitlementRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, Arg akArg, const void* apArg1);

            char data[0x22668];
        };
    }
    using Ugc_RefreshEntitlementRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_RefreshEntitlement(const SessionRef& arSession, const Arg* apArg, const void* apArg1)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), *apArg, apArg1)));
}
}
}   // namespace f4m_1425e4c90

// @f4 0x1425e4d50
// ?RemoveReleaseNote@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD1AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e4d60 {
struct _FUN_14263f840;
struct _FUN_1425e0700;
struct InitTag {
    InitTag() {}
};


namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

void operator delete(void*, void*) throw();

struct ObjectManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const _FUN_1425e0700& handle);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t);
extern ObjectManager* bnet_g_bnet;
}

struct _FUN_14263f840 {
    uint8_t data[0x22668];

    _FUN_14263f840(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _FUN_1425e0700 {
    void* ptr;
    void (*dtor)(void*);

    _FUN_1425e0700(_FUN_14263f840* obj);
    ~_FUN_1425e0700() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e4d60
bnet::AsyncOperationProxy bnet_Ugc_RemoveReleaseNote(void* a1, void* a2, void* a3, void* a4) {
    return bnet_g_bnet->bnet_Network_Push(
        _FUN_1425e0700(new (impl_Memory_s_allocator(sizeof(_FUN_14263f840))) _FUN_14263f840(a1, InitTag(), a2, a3, a4)));
}
}   // namespace f4m_1425e4d60

// @f4 0x1425e4e20
// ?ReplaceImage@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD11PEBE_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_1425e4e30 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pData[4];
    ~AsyncOperationProxy();
};
}

// The function keeps its placeholder name: no string or symbol names it.
// Queues a Bethesda.net request job (0x22680 bytes) on the global job manager and returns its handle.
// The job and job-pointer constructors are unnamed in the symbol map, so their classes sit in FUN_<address> namespaces.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcImageUploadRequest_ctor_2
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                const void* apArg4, const void* apArg5, const void* apArg6);

            char data[0x22680];
        };
    }
    using bnet_UgcImageUploadRequest_ctor_2::Job;

    // Owning job pointer with its deleter function.
    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    

    struct JobManager
    {
        bnet::AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
bnet::AsyncOperationProxy bnet_Ugc_ReplaceImage(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4, const void* apArg5, const void* apArg6)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, apArg4, apArg5, apArg6)));
}
}
}   // namespace f4m_1425e4e30

// @f4 0x1425e4f20
// ?Subscribe@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e4f30 {
// src: string "/ugc-content/add-subscription" in 0x1425e4f30
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_Subscribe(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/add-subscription", 1, apArg2)));
}
}
}   // namespace f4m_1425e4f30

// @f4 0x1425e4ff0
// ?Unfollow@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e5000 {
// src: string "/ugc-content/unfollow", reasoned name bnet::UgcContentUnfollow (0x1425e5000)
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy UgcContentUnfollow(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/unfollow", 3, apArg2)));
}
}
}   // namespace f4m_1425e5000

// @f4 0x1425e5440
// ?Unsubscribe@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e5450 {
// src: string in the exe ("/ugc-content/unsubscribe"), reasoned name bnet::UgcContentUnsubscribe.
// Queues the Bethesda.net unsubscribe request job (0x22668 bytes) on the global job manager and returns its proxy.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    class Network
    {
    public:
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::Network* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy UgcContentUnsubscribe(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/unsubscribe", 3, apArg2)));
}
}
}   // namespace f4m_1425e5450

// @f4 0x1425e5510
// ?UpdateReleaseNote@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD111AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e5520 {
struct OptionalCharPtr {
    const char* pValue;
    bool bHasValue;
    OptionalCharPtr(const char* apValue) { bHasValue = true; pValue = apValue; }
    OptionalCharPtr(const OptionalCharPtr& arOther) : pValue(arOther.pValue), bHasValue(arOther.bHasValue) {}
};

extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {
class AsyncOperationProxy {
public:
    void* unk00;
    AsyncOperationProxy(const AsyncOperationProxy& arOther);
    ~AsyncOperationProxy();
};

class UgcUpdateReleaseNoteRequest {
public:
    UgcUpdateReleaseNoteRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* a5, OptionalCharPtr a6, const void* a7);
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void*, void*) {}
    char aRequestData[0x22668];
};
}

struct RequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    ~RequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

RequestHolder impl_UniquePtrFactory_Create(bnet::UgcUpdateReleaseNoteRequest* apRequest);

class Context {
public:
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestHolder& arHolder);
};
extern Context* bnet_g_bnet;

struct Empty4 {
    char unk00;
};

bnet::AsyncOperationProxy bnet_Ugc_UpdateReleaseNote(const void* a1, const char* a3, const char* a4, const char* a5, const char* a6, const void* a7)
{
    Empty4 kUnused;
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(new (impl_Memory_s_allocator(sizeof(bnet::UgcUpdateReleaseNoteRequest))) bnet::UgcUpdateReleaseNoteRequest(a1, &kUnused, a3, a4, a5, a6, a7)));
}
}   // namespace f4m_1425e5520

// @f4 0x1425e5610
// ?UpdateReleaseNote@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD11AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425e5620 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Optional
    {
        Optional() : bHasValue(false) {}
        Optional(const Optional& arOther) : pValue(arOther.pValue), bHasValue(arOther.bHasValue) {}

        void* pValue;
        bool bHasValue;
    };

    struct Session;

    namespace bnet_UgcUpdateReleaseNoteRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                Optional akOptional, const void* apArg4);

            char data[0x22668];
        };
    }
    using bnet_UgcUpdateReleaseNoteRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_UpdateReleaseNote_2(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, Optional(), apArg4)));
}
}
}   // namespace f4m_1425e5620

// @f4 0x1425e5700
// ?UploadContent@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD1PEBE_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_1425e5710 {
// src: reasoned (bnet::UgcContentUploadRequest builder, 0x1425e5710)
namespace bnet {
class AsyncOperationProxy {
public:
    void* a;
    void* b;
    void* c;
    void* d;
    ~AsyncOperationProxy();
};
}

namespace {
struct Temp {
    Temp() {}
};
}

namespace impl_UniquePtrFactory_Create {
struct Holder {
    void* obj;
    void (*fn)(void*);
    Holder(void* p);
    ~Holder() { if (fn) fn(obj); obj = 0; }
};
}

extern "C" {
    extern void* (*impl_Memory_s_allocator)(unsigned long long);
}

struct Global {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::Holder& r);
};
extern Global* bnet_g_bnet;

namespace bnet_UgcContentUploadRequest_ctor {
struct Obj {
    Obj(void* b, const Temp& t, void* c, void* d, void* e, void* f, void* g);
};
}

bnet::AsyncOperationProxy bnet_Ugc_UploadContent(void* b, void* c, void* d, void* e, void* f, void* g)
{
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::Holder(
            new (impl_Memory_s_allocator(0x22680)) bnet_UgcContentUploadRequest_ctor::Obj(b, Temp(), c, d, e, f, g)));
}
}   // namespace f4m_1425e5710

// @f4 0x1425e5a70
// ?UploadImage@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD1PEBE_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_1425e5a80 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_UgcImageUploadRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                const void* apArg4, const void* apArg5);

            char data[0x22680];
        };
    }
    using bnet_UgcImageUploadRequest_ctor::Job;

    namespace impl_UniquePtrFactory_Create
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using impl_UniquePtrFactory_Create::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Ugc_UploadImage(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4, const void* apArg5)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, apArg4, apArg5)));
}
}
}   // namespace f4m_1425e5a80

// @f4 0x1425e5b50
// ?UploadPreview@Ugc@bnet@@YA?AVAsyncOperationProxy@2@AEBVUser@2@PEBD1PEBE_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_1425e5b60 {
// src: reasoned (bnet request builder, 0x1425e5b60)
namespace bnet {
class AsyncOperationProxy {
public:
    void* a;
    void* b;
    void* c;
    void* d;
    ~AsyncOperationProxy();
};
}

namespace {
struct Temp {
    Temp() {}
};
}

namespace impl_UniquePtrFactory_Create {
struct Holder {
    void* obj;
    void (*fn)(void*);
    Holder(void* p);
    ~Holder() { if (fn) fn(obj); obj = 0; }
};
}

extern "C" {
    extern void* (*impl_Memory_s_allocator)(unsigned long long);
}

struct Global {
    bnet::AsyncOperationProxy bnet_Network_Push(const impl_UniquePtrFactory_Create::Holder& r);
};
extern Global* bnet_g_bnet;

namespace bnet_UgcPreviewUploadRequest_ctor {
struct Obj {
    Obj(void* a, const Temp& t, unsigned long long b, void* c, void* d, void* e, void* f);
};
}

bnet::AsyncOperationProxy bnet_Ugc_UploadPreview(void* a, unsigned long long b, void* c, void* d, void* e, void* f)
{
    return bnet_g_bnet->bnet_Network_Push(
        impl_UniquePtrFactory_Create::Holder(
            new (impl_Memory_s_allocator(0x22680)) bnet_UgcPreviewUploadRequest_ctor::Obj(a, Temp(), b, c, d, e, f)));
}
}   // namespace f4m_1425e5b60

// @f4 0x1425e5c40
// ?format@?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1425e5c50 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1425e5c50

// @f4 0x1425e5c70
// ?reserve@?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1425e5c80 {
struct ByteBuffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* limit;

    size_t Capacity() const { return limit - begin; }
    size_t MaxSize() const { return std::allocator<uint8_t>().max_size(); }
};

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];

void bnet_Logger_Log(int32_t level, const char* format, ...);
void std_vector_Reallocate(ByteBuffer* buffer, size_t capacity);

void detail_FixedString_reserve(ByteBuffer* buffer, size_t requested)
{
    if (requested > 32)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);

        if (buffer->Capacity() < requested)
        {
            if (buffer->MaxSize() < requested)
                std::_Xlength_error("vector<T> too long");
            std_vector_Reallocate(buffer, requested);
        }
    }
}
}   // namespace f4m_1425e5c80

// @f4 0x1425e5d00
// ?reserve@?$vector@DV?$StdAllocator@D@_impl@bnet@@@std@@QEAAX_K@Z
namespace f4m_1425e5d10 {
uint64_t std_vector_Reallocate();

extern unsigned char DAT_142c67f50[];

uint64_t std_vector_reserve(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!((value1 - value2) >= arg2)) {
        if (!(arg2 <= 0xffffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return std_vector_Reallocate();
    }
    return (value1 - value2);
}
}   // namespace f4m_1425e5d10

// @f4 0x1425e5d40
// ?reset@?$UniquePtr@VBaseHttpRequest@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425e5d50 {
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
}   // namespace f4m_1425e5d50

// @f4 0x1425e5d80
// ?vFormat@?$FixedString@D$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEBDPEAD@Z
namespace f4m_1425e5d90 {
extern int impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1425e5d90 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x20];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void detail_FixedString_reserve(DynFixedString_1425e5d90* self, size_t needed);

int DynFixedString_1425e5d90::FormatV(const char* fmt, va_list args) {
    int needed = impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            detail_FixedString_reserve(this, neededSize + 1);
        }
        int written = impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1425e5d90
