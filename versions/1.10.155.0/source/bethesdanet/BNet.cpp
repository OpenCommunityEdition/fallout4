#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>
#include <stdint.h>
#include <assert.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x1425aeba0
// ??$Create@VEmptyTerminationCB@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VEmptyTerminationCB@bnet@@@2@PEAVEmptyTerminationCB@2@@Z
namespace f4m_1425aebb0 {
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
}   // namespace f4m_1425aebb0

// @f4 0x1425aebd0
// ??$Create@VEmptyTerminationCB@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@VEmptyTerminationCB@bnet@@@1@AEBVEmptyTerminationCB@1@@Z
namespace f4m_1425aebe0 {
extern "C" {
    extern const void* const DAT_143038530[];
    extern const void* const DAT_1430430a0[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425aebe0 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425aebe0 {
    size_t status;
    uint64_t state;
    RespText_1425aebe0<0x208> textBuf;
    RespText_1425aebe0<0x200> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425aebe0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0xf];
    uint64_t m20;
    HttpResp_1425aebe0 resp;

    CallbackBase_1425aebe0(const CallbackBase_1425aebe0& o)
        : vtbl(DAT_143038530), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425aebe0 : CallbackBase_1425aebe0 {
    DerivedCB_1425aebe0(const CallbackBase_1425aebe0& o)
        : CallbackBase_1425aebe0(o)
    {
        vtbl = DAT_1430430a0;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425aebe0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425aebe0(const CallbackBase_1425aebe0* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425aebe0::CallbackHandle_1425aebe0(const CallbackBase_1425aebe0* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create(this, new (src, a3, a4, 0) DerivedCB_1425aebe0(*src));
}
}   // namespace f4m_1425aebe0

// @f4 0x1425aec70
// ??$Create@VEmptyTerminationCB@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@VEmptyTerminationCB@bnet@@@1@$$QEAVEmptyTerminationCB@1@@Z
namespace f4m_1425aec80 {
extern "C" {
    extern const void* const DAT_143038530[];
    extern const void* const DAT_1430430a0[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425aec80 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425aec80 {
    size_t status;
    uint64_t state;
    RespText_1425aec80<0x208> textBuf;
    RespText_1425aec80<0x200> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425aec80 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0xf];
    uint64_t m20;
    HttpResp_1425aec80 resp;

    CallbackBase_1425aec80(const CallbackBase_1425aec80& o)
        : vtbl(DAT_143038530), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425aec80 : CallbackBase_1425aec80 {
    DerivedCB_1425aec80(const CallbackBase_1425aec80& o)
        : CallbackBase_1425aec80(o)
    {
        vtbl = DAT_1430430a0;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425aec80 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425aec80(const CallbackBase_1425aec80* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425aec80::CallbackHandle_1425aec80(const CallbackBase_1425aec80* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create(this, new (src, a3, a4, 0) DerivedCB_1425aec80(*src));
}
}   // namespace f4m_1425aec80

// @f4 0x1425aed10
// ??$Create@VJob@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VJob@bnet@@@2@PEAVJob@2@@Z
namespace f4m_1425aed20 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_2(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_2(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_2);
}
}   // namespace f4m_1425aed20

// @f4 0x1425aed80
// ??$Delete@V?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425aed90 {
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
}   // namespace f4m_1425aed90

// @f4 0x1425aedb0
// ??$Delete@VEmptyTerminationCB@bnet@@@Memory@_impl@bnet@@SAXPEAVEmptyTerminationCB@2@@Z
namespace f4m_1425aedc0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aedc0

// @f4 0x1425aede0
// ??$Delete@VInternalBNet@bnet@@@Memory@_impl@bnet@@SAXPEAVInternalBNet@2@@Z
namespace f4m_1425aedf0 {
void bnet_InternalBNet_dtor(void* object);

extern void (*DAT_1465a34c0)(void*);

void impl_Memory_Delete_3(void* object)
{
    if (object == NULL)
        return;
    bnet_InternalBNet_dtor(object);
    DAT_1465a34c0(object);
}
}   // namespace f4m_1425aedf0

// @f4 0x1425aee10
// ??$Delete@VJob@bnet@@@Memory@_impl@bnet@@SAXPEAVJob@2@@Z
namespace f4m_1425aee20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aee20

// @f4 0x1425aee40
// ??$Deleter@V?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425aee50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aee50

// @f4 0x1425aee70
// ??$Deleter@VEmptyTerminationCB@bnet@@@Memory@_impl@bnet@@SAXPEAVEmptyTerminationCB@2@@Z
namespace f4m_1425aee80 {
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
}   // namespace f4m_1425aee80

// @f4 0x1425aeea0
// ??$Deleter@VJob@bnet@@@Memory@_impl@bnet@@SAXPEAVJob@2@@Z
namespace f4m_1425aeeb0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425aeeb0

// @f4 0x1425aeed0
// ??$New@VEmptyTerminationCB@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAVEmptyTerminationCB@2@AEBV32@@Z
namespace f4m_1425aeee0 {
// bnet's allocation hooks
extern void* (*impl_Memory_s_allocator)(unsigned __int64 uiSize);
extern void (*DAT_1465a34c0)(void* pMemory);

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE = 0
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x200> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();

        static void* operator new(unsigned __int64 uiSize) { return impl_Memory_s_allocator(uiSize); }
        static void operator delete(void* pMemory) { DAT_1465a34c0(pMemory); }
    };

    struct CallbackTarget
    {
        CallbackTarget(const CallbackTarget& rhs) : pOwner(rhs.pOwner), bActive(rhs.bActive) {}

        void* pOwner;
        bool bActive;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        // copies only the target; the result and reply start empty
        Callback(const Callback& rhs) : kTarget(rhs.kTarget) {}
        virtual Callback* Clone() const;

        CallbackTarget kTarget;
        Result kResult;

        // the request's reply: a copy starts with none
        struct Reply
        {
            Reply() : pUserData(0) {}

            void* pUserData;
            Response kResponse;
        } kReply;
    };

    class EmptyTerminationCB : public Callback<BNetError, HttpResponseInfo>
    {
    public:
        virtual Callback<BNetError, HttpResponseInfo>* Clone() const;
    };

    // 0x1425aeee0
    Callback<BNetError, HttpResponseInfo>* EmptyTerminationCB::Clone() const
    {
        return new EmptyTerminationCB(*this);
    }
}
}   // namespace f4m_1425aeee0

// @f4 0x1425aef40
// ??$New@VEmptyTerminationCB@bnet@@V12@@Memory@_impl@bnet@@SAPEAVEmptyTerminationCB@2@$$QEAV32@@Z
namespace f4m_1425aef50 {
// bnet's allocation hooks
extern void* (*impl_Memory_s_allocator)(unsigned __int64 uiSize);
extern void (*DAT_1465a34c0)(void* pMemory);

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE = 0
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x200> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();

        static void* operator new(unsigned __int64 uiSize) { return impl_Memory_s_allocator(uiSize); }
        static void operator delete(void* pMemory) { DAT_1465a34c0(pMemory); }
    };

    struct CallbackTarget
    {
        CallbackTarget(const CallbackTarget& rhs) : pOwner(rhs.pOwner), bActive(rhs.bActive) {}

        void* pOwner;
        bool bActive;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        // copies only the target; the result and reply start empty
        Callback(const Callback& rhs) : kTarget(rhs.kTarget) {}
        virtual Callback* impl_Memory_New() const;

        CallbackTarget kTarget;
        Result kResult;

        // the request's reply: a copy starts with none
        struct Reply
        {
            Reply() : pUserData(0) {}

            void* pUserData;
            Response kResponse;
        } kReply;
    };

    class EmptyTerminationCB : public Callback<BNetError, HttpResponseInfo>
    {
    public:
        virtual Callback<BNetError, HttpResponseInfo>* impl_Memory_New() const;
    };

    // 0x1425aef50
    Callback<BNetError, HttpResponseInfo>* EmptyTerminationCB::impl_Memory_New() const
    {
        return new EmptyTerminationCB(*this);
    }
}
}   // namespace f4m_1425aef50

// @f4 0x1425aefb0
// ??$New@VInternalBNet@bnet@@AEBVProduct@2@AEAW4Language@2@AEBVServerInfo@2@AEBVBNetOption@2@AEBVBNetServerOption@2@VSDKInternalErrorCB@2@PEAVSDKTerminatedCB@2@@Memory@_impl@bnet@@SAPEAVInternalBNet@2@A
namespace f4m_1425aefc0 {
extern "C" { extern void* const impl_Memory_s_allocator; }

// src: placement-new with out-of-line throwing ctor (bnet_InternalBNet_ctor)
namespace bnet_InternalBNet_ctor {
struct Obj {
  Obj(void*, int, void*, void*, void*, void*, void*);
};
}

void* impl_Memory_New_2(void* a1, int* a2, void* a3, void* a4, void* a5, void* a6, void** a7) {
  return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x1c820))
      bnet_InternalBNet_ctor::Obj(a1, *a2, a3, a4, a5, a6, *a7);
}
}   // namespace f4m_1425aefc0

// @f4 0x1425af050
// ??$New@VResumeFlow@bnet@@VGlobalInfo@2@VOnOperationCompleted@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVResumeFlow@2@$$QEAVGlobalInfo@2@$$QEAVOnOperationCo
namespace f4m_1425af060 {
struct ResumeFlowCallback;
class ResumeFlow {
public:
    ResumeFlow(void* session, const uint64_t& id, const ResumeFlowCallback& callback);
};
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the ResumeFlow constructor and allocator
ResumeFlow* CreateResumeFlow(void* session, const uint64_t& id, const ResumeFlowCallback& callback) {
    void* storage = impl_Memory_s_allocator(0x170);
    return new (storage) ResumeFlow(session, id, callback);
}
}   // namespace f4m_1425af060

// @f4 0x1425af0c0
// ??$New@VSuspendFlow@bnet@@VGlobalInfo@2@VOnOperationCompleted@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVSuspendFlow@2@$$QEAVGlobalInfo@2@$$QEAVOnOperation
namespace f4m_1425af0d0 {
// Bethesda.net client: allocates a bnet::SuspendFlow job (constructor bound by its decorated name) with the
// bnet allocation hook. Real name unknown.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

struct Arg3;

namespace bnet
{
    class SuspendFlow
    {
    public:
        SuspendFlow(void* apOwner, void** appResult, Arg3* apArg);

        char unk00[0x170];
    };
}

bnet::SuspendFlow* impl_Memory_New_3(void* apOwner, void** appResult, Arg3* apArg)
{
    return new (impl_Memory_s_allocator(sizeof(bnet::SuspendFlow))) bnet::SuspendFlow(apOwner, appResult, apArg);
}
}   // namespace f4m_1425af0d0

// @f4 0x1425af130
// ??$PlacementDelete@V?$UniquePtr@VJob@bnet@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$UniquePtr@VJob@bnet@@@2@@Z
namespace f4m_1425af140 {
void impl_Memory_PlacementDelete(void* self) {
    if (self != nullptr) {
        void* func_ptr = *(void**)((uint8_t*)self + 0x8);
        if (func_ptr != nullptr) {
            void* first_arg = *(void**)self;
            ((void (*)(void*))func_ptr)(first_arg);
        }
        *(void**)self = nullptr;
    }
}
}   // namespace f4m_1425af140

// @f4 0x1425af170
// ??$StaticCast@V?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@bnet@@VEmptyTerminationCB@2@@?$UniquePtr@VEmptyTerminationCB@bnet@@@bnet@@KA?AV?$UniquePtr@V?$Callback@W4BNetError@bnet@@VHttpResponseI
namespace f4m_1425af180 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> bnet_UniquePtr_StaticCast(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    return UniquePtr<void>(UniquePtr<void>(ptr.Release(), newDeleter));
}
}   // namespace f4m_1425af180

// @f4 0x1425af1a0
// ??$StaticCast@V?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@bnet@@VEmptyTerminationCB@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@bnet@@@2@
namespace f4m_1425af1b0 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_1425af1b0

// @f4 0x1425af290
// ??$_Fn@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@bnet@@V?$UniquePtr@VJob@bnet@@@3@@_Alloc_destroy@std@@SAXHAEAV?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@bnet@@PEAV?$UniquePtr@VJ
namespace f4m_1425af2a0 {
// A pointer together with the function that releases it.
struct OwnedPointer
{
    void* pointer;
    void (*release)(void* pointer);
};

// Releases the held pointer, if a release function is set, and clears it.
void std_Alloc_destroy_Fn(void* unused1, void* unused2, OwnedPointer* owned)
{
    if (owned)
    {
        if (owned->release)
            owned->release(owned->pointer);
        owned->pointer = NULL;
    }
}
}   // namespace f4m_1425af2a0

// @f4 0x1425af2e0
// ??$destroy@V?$UniquePtr@VJob@bnet@@@bnet@@@?$_Wrap_alloc@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@bnet@@@std@@QEAAXPEAV?$UniquePtr@VJob@bnet@@@bnet@@@Z
namespace f4m_1425af2f0 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void std_Wrap_alloc_destroy(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425af2f0

// @f4 0x1425af310
// ??$destroy@V?$UniquePtr@VJob@bnet@@@bnet@@@?$allocator_traits@V?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@bnet@@PEAV?$
namespace f4m_1425af320 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void std_allocator_traits_destroy(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425af320

// @f4 0x1425af5d0
// ??0SDKInternalErrorCB@bnet@@QEAA@PEBV?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@1@@Z
namespace f4m_1425af5e0 {

struct CallbackOwnedPointer {
    CallbackOwnedPointer() : pointer(0), release(0) {}
    ~CallbackOwnedPointer()
    {
        if (release)
            release(pointer);
    }

    // takes the other pointer and lets go of the old one through it
    void Take(CallbackOwnedPointer&& r)
    {
        void (*f)(void*) = release;
        release = r.release;
        r.release = f;
        void* p = pointer;
        pointer = r.pointer;
        r.pointer = p;
        if (r.release)
            r.release(r.pointer);
        r.pointer = 0;
    }

    void* pointer;
    void (*release)(void*);
};

struct Owner {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual CallbackOwnedPointer take() = 0;
};

struct Holder {
    __forceinline Holder(Owner* src)
    {
        if (src) {
            owned.Take(src->take());
            static_cast<int64_t*>(owned.pointer)[1] = -2;
        }
    }

    CallbackOwnedPointer owned;
};

Holder* bnet_SDKInternalErrorCB_ctor(Holder* dst, Owner* src)
{
    dst->Holder::Holder(src);
    return dst;
}

}   // namespace f4m_1425af5e0

// @f4 0x1425af680
// ??1?$Composite@UThreadSafe@ta@bnet@@@bnet@@UEAA@XZ
namespace f4m_1425af690 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: reasoned name 0x1425af850

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_1425af690 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_1425af690();
};

JobQueueHolder_1425af690::~JobQueueHolder_1425af690()
{
}
}   // namespace f4m_1425af690

// @f4 0x1425af6e0
// ??1?$FixedString@$03$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425af6f0 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void impl_FixedString_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1425af6f0

// @f4 0x1425af710
// ??1?$FixedString@$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425af720 {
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
}   // namespace f4m_1425af720

// @f4 0x1425af740
// ??1?$FixedString@D$03$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425af750 {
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
}   // namespace f4m_1425af750

// @f4 0x1425af770
// ??1?$FixedString@D$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425af780 {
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
}   // namespace f4m_1425af780

// @f4 0x1425af7a0
// ??1?$FixedString@_W$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425af7b0 {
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
}   // namespace f4m_1425af7b0

// @f4 0x1425af7d0
// ??1?$FixedWString@$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425af7e0 {
extern void (*DAT_1465a34c0)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
};

void impl_FixedWString_dtor(Buffer* buffer)
{
    if (buffer->begin)
    {
        DAT_1465a34c0(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace f4m_1425af7e0

// @f4 0x1425af800
// ??1?$IProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@@bnet@@IEAA@XZ
namespace f4m_1425af810 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143043068[];
}

void bnet_IProducerConsumerQueue_dtor(void* self)
{
    *(void**)self = DAT_143043068;
}
}   // namespace f4m_1425af810

// @f4 0x1425af810
// ??1?$NetString@$0DB@$00$00@bnet@@QEAA@XZ
namespace f4m_1425af820 {
struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void bnet_NetString_dtor(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        DAT_1465a34c0(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}
}   // namespace f4m_1425af820

// @f4 0x1425af840
// ??1?$Parallel@UThreadSafe@ta@bnet@@UNoErrorPropagation@23@@bnet@@UEAA@XZ
namespace f4m_1425af850 {
// src: reasoned name 0x1425af850

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_1425af850 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_1425af850();
};

JobQueueHolder_1425af850::~JobQueueHolder_1425af850()
{
}
}   // namespace f4m_1425af850

// @f4 0x1425af8a0
// ??1?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425af8b0 {
extern char DAT_143043068[];
extern void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement_1425af8b0 { unsigned __int64 fields[8]; };
struct QueueBase_1425af8b0 { void* vtable; unsigned __int64 field08; ~QueueBase_1425af8b0() { vtable = DAT_143043068; } };
class bnet_ProducerConsumerQueue_dtor : public QueueBase_1425af8b0 { public: QueueElement_1425af8b0 elements[2]; ~bnet_ProducerConsumerQueue_dtor(); };
bnet_ProducerConsumerQueue_dtor::~bnet_ProducerConsumerQueue_dtor() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement_1425af8b0), 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor);
}
}   // namespace f4m_1425af8b0

// @f4 0x1425af8e0
// ??1?$UniquePtr@VEmptyTerminationCB@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425af8f0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425af8f0

// @f4 0x1425af920
// ??1?$UniquePtr@VJob@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425af930 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_dtor_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425af930

// @f4 0x1425af990
// ??1?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@QEAA@XZ
namespace f4m_1425af9a0 {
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
}   // namespace f4m_1425af9a0

// @f4 0x1425af9c0
// ??1EmptyTerminationCB@bnet@@UEAA@XZ
namespace f4m_1425af9d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_EmptyTerminationCB_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425af9d0

// @f4 0x1425af9d0
// ??1Fingerprint@bnet@@QEAA@XZ
namespace f4m_1425af9e0 {
extern "C" void* DAT_1465a34c0;
extern "C" void CryptLibrary_Hasher_dtor(void* self);

extern "C" void bnet_Fingerprint_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x20);
    if (ptr != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(ptr);
        *reinterpret_cast<void**>(p + 0x20) = nullptr;
        *reinterpret_cast<void**>(p + 0x28) = nullptr;
        *reinterpret_cast<void**>(p + 0x30) = nullptr;
    }
    CryptLibrary_Hasher_dtor(self);
}
}   // namespace f4m_1425af9e0

// @f4 0x1425afa10
// ??1InternalBNet@bnet@@QEAA@XZ
namespace f4m_1425afa20 {
extern "C" {
extern const unsigned char DAT_143043068[];
typedef void (*ReleaseFn)(void*);
extern ReleaseFn DAT_1465a34c0;
void detail_Composite_dtor(void*);
}

namespace FUN_1425afd50_Slot {
struct Slot {
    unsigned char data[0x40];
    ~Slot();
};
}

struct CompositeBase {
    unsigned char pad[0xe8];
    ~CompositeBase() { detail_Composite_dtor(this); }
};

struct QueueVft {
    const unsigned char* vftable;
    ~QueueVft() { vftable = DAT_143043068; }
};

struct QueueBody : QueueVft {
    unsigned __int64 unk08;
    FUN_1425afd50_Slot::Slot jobs[2];
    ~QueueBody() {}
};

struct UserQueueT : CompositeBase {
    QueueBody queue;
    ~UserQueueT() {}
};

struct SmartRef {
    void* ptr;
    void* unk08;
    void* unk10;
    ~SmartRef()
    {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            unk08 = 0;
            unk10 = 0;
        }
    }
};

namespace FUN_1425e6db0_Base {
struct HasherBase {
    ~HasherBase();
};
}

struct HasherT : FUN_1425e6db0_Base::HasherBase {
    unsigned char unk00[0x20];
    SmartRef ptr;
    unsigned char unk38[0x1400];
};

namespace FUN_1425ed7e0_Thread {
struct ThreadT {
    unsigned char unk00[0x660];
    ~ThreadT();
};
}

namespace FUN_1425f22b0_Network {
struct NetworkT {
    ~NetworkT();
};
}

namespace bnet {
struct InternalBNet : FUN_1425f22b0_Network::NetworkT {
    unsigned char unk00000[0x1a950];
    UserQueueT queueA;
    FUN_1425ed7e0_Thread::ThreadT thread;
    SmartRef handleA;
    unsigned char gapA[0x10];
    SmartRef handleB;
    unsigned char gapB[0x50];
    HasherT hasher;
    UserQueueT queueB;
    unsigned char gapC[0x8];
    SmartRef handleC;
    unsigned char gapD[0x50];
    SmartRef handleD;
    ~InternalBNet();
};
}

// src: PDB 1.10.155
bnet::InternalBNet::~InternalBNet()
{
}
}   // namespace f4m_1425afa20

// @f4 0x1425afba0
// ??1JobProcessorCollection@bnet@@UEAA@XZ
namespace f4m_1425afbb0 {
// src: reasoned name 0x1425afbb0

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_1425afbb0 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_1425afbb0();
};

JobQueueHolder_1425afbb0::~JobQueueHolder_1425afbb0()
{
}
}   // namespace f4m_1425afbb0

// @f4 0x1425afc00
// ??1SDKInternalErrorCB@bnet@@QEAA@XZ
namespace f4m_1425afc10 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_SDKInternalErrorCB_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425afc10

// @f4 0x1425afc40
// ??1SDKTerminatedCB@bnet@@QEAA@XZ
namespace f4m_1425afc50 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_SDKTerminatedCB_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425afc50

// @f4 0x1425afc80
// ??1UserProcessorCollection@bnet@@UEAA@XZ
namespace f4m_1425afc90 {
// src: reasoned name 0x1425afc90

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_1425afc90 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_1425afc90();
};

JobQueueHolder_1425afc90::~JobQueueHolder_1425afc90()
{
}
}   // namespace f4m_1425afc90

// @f4 0x1425afce0
// ??1UserQueue@bnet@@UEAA@XZ
namespace f4m_1425afcf0 {
extern "C" void detail_Composite_dtor(void*);
extern "C" const unsigned char DAT_143043068[];

namespace ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor {
struct JobSlot {
    unsigned char data[0x40];
    ~JobSlot();
};
}

struct Base {
    unsigned char pad[0xe8];
    ~Base() { detail_Composite_dtor(this); }
};

struct VftBase {
    const unsigned char* vftable;
    ~VftBase() { vftable = DAT_143043068; }
};

struct JobQueue : VftBase {
    unsigned __int64 unk08;
    ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor::JobSlot jobs[2];
    ~JobQueue() {}
};

struct UserQueue : Base {
    JobQueue queue;
    ~UserQueue() {}
};

// src: PDB 1.10.155 bnet::UserQueue::~UserQueue
void bnet_UserQueue_dtor(UserQueue* self)
{
    self->~UserQueue();
}
}   // namespace f4m_1425afcf0

// @f4 0x1425afd40
// ??1__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425afd50 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void std_vector_Tidy(Object* obj);
void impl_Mutex_dtor(Object* obj);

void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(Object* obj)
{
    std_vector_Tidy(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    impl_Mutex_dtor(obj);
}
}   // namespace f4m_1425afd50

// @f4 0x1425afd60
// ??4?$UniquePtr@V?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1425afd70 {
struct CallbackOwnedPointer1425afd70 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425afd70* MoveCallbackOwnedPointer_1425afd70(CallbackOwnedPointer1425afd70* destination, CallbackOwnedPointer1425afd70* source)
{
    const CallbackOwnedPointer1425afd70::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425afd70::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425afd70::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425afd70

// @f4 0x1425afdd0
// ??4?$UniquePtr@V?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1425afde0 {
struct CallbackOwnedPointer1425afde0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425afde0* MoveCallbackOwnedPointer_1425afde0(CallbackOwnedPointer1425afde0* destination, CallbackOwnedPointer1425afde0* source)
{
    const CallbackOwnedPointer1425afde0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425afde0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425afde0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425afde0

// @f4 0x1425afe80
// ??_G?$UniquePtr@VJob@bnet@@@bnet@@QEAAPEAXI@Z
namespace f4m_1425afe90 {
void FreeDefaultAlignedAllocation(void* memory);

class Callback_1425afe90
{
public:
    void* FUN_1425afe80(uint32_t flags);

    void* context;                  // 0x00
    void (*destroy)(void*);         // 0x08
};

void* Callback_1425afe90::FUN_1425afe80(uint32_t flags)
{
    if (destroy)
        destroy(context);
    context = 0;
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_1425afe90

// @f4 0x1425afec0
// ??_GEmptyTerminationCB@bnet@@UEAAPEAXI@Z
namespace f4m_1425afed0 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI bnetEmptyTerminationCB; REASONED destroys the object and conditionally releases its storage.
void* DeletebnetEmptyTerminationCB(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_1425afed0

// @f4 0x1425afef0
// ??_GInternalBNet@bnet@@QEAAPEAXI@Z
namespace f4m_1425aff00 {
void bnet_InternalBNet_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425afef0(void* apArg1, int apArg2)
{
    bnet_InternalBNet_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425aff00

// @f4 0x1425aff20
// ?Call@EmptyTerminationCB@bnet@@UEAAXXZ
namespace f4m_1425aff30 {
namespace bnet {
class EmptyTerminationCB;

void bnet_EmptyTerminationCB_Call(EmptyTerminationCB*)
{
}
}
}   // namespace f4m_1425aff30

// @f4 0x1425aff30
// ?Call@SDKTerminatedCB@bnet@@QEAAXXZ
namespace f4m_1425aff40 {
uint64_t bnet_InternalBNet_ShutdownQueueThreads(uint64_t);
uint64_t CryptLibrary_CryptLibrary_Shutdown();
uint64_t bnet_TomCryptLibrary_Terminate();
uint64_t bnet_Configuration_Terminate();
uint64_t bnet_Allocator_Reset(uint64_t);
uint64_t bnet_InternalBNet_dtor(uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);
class DispatchInterface1425aff40_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
typedef uint64_t (*HelperCallback1425aff40_3d)(uint64_t);

extern uint64_t bnet_g_bnet;
extern unsigned char impl_Memory_s_allocator[];
extern uint8_t impl_Memory_s_initialized;
extern uint8_t bnet_BNet_s_initialized;

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t bnet_SDKTerminatedCB_Call(ObservedLayout1* typed1)
{
    const uint64_t value61 = typed1->field0;
    if (!(value61 == 0)) {
        *reinterpret_cast<uint64_t*>(value61 + 0x8) = 0xfffffffffffffffeULL;
        const uint64_t value251 = typed1->field0;
        *reinterpret_cast<uint8_t*>(value251 + 0x10) = 1;
        *reinterpret_cast<uint64_t*>(value251 + 0x18) = 0;
        const uint64_t value401 = typed1->field0;
        const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value401);
        reinterpret_cast<DispatchInterface1425aff40_2e*>(value401)->Invoke();
        const uint64_t value491 = typed1->field8;
        if (!(value491 == 0)) {
            const uint64_t value581 = typed1->field0;
            reinterpret_cast<HelperCallback1425aff40_3d>(value491)(value581);
        }
        typed1->field0 = 0;
    }
    const uint64_t value701 = bnet_g_bnet;
    bnet_InternalBNet_ShutdownQueueThreads(value701);
    const uint64_t value821 = bnet_g_bnet;
    if (!(value821 == 0)) {
        bnet_InternalBNet_dtor(value821);
        DAT_1465a34c0(value821);
    }
    bnet_g_bnet = 0;
    CryptLibrary_CryptLibrary_Shutdown();
    bnet_TomCryptLibrary_Terminate();
    bnet_Configuration_Terminate();
    const uint64_t callResult1441 = bnet_Allocator_Reset(reinterpret_cast<uintptr_t>(impl_Memory_s_allocator));
    impl_Memory_s_initialized = 0;
    bnet_BNet_s_initialized = 0;
    return callResult1441;
}
}   // namespace f4m_1425aff40

// @f4 0x1425affe0
// ?Clone@EmptyTerminationCB@bnet@@UEBA?AV?$UniquePtr@V?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@bnet@@@2@XZ
namespace f4m_1425afff0 {
class EmptyTerminationCB_1425afff0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class EmptyTerminationCB_1425afff0Ptr
{
public:
    ~EmptyTerminationCB_1425afff0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    EmptyTerminationCB_1425afff0* m_ptr;
    void (*m_deleter)(EmptyTerminationCB_1425afff0*);
};

EmptyTerminationCB_1425afff0Ptr bnet_CallbackFactory_Create(const EmptyTerminationCB_1425afff0& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(EmptyTerminationCB_1425afff0Ptr&& source);

// bnet::EmptyTerminationCB, the instance whose Clone is at 0x1425afff0.
class EmptyTerminationCB_1425afff0
{
public:
    virtual bnet_UniquePtr_dtor_3 Clone() const;
};

// src: PDB 1.10.155 0x1425afff0
bnet_UniquePtr_dtor_3 EmptyTerminationCB_1425afff0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1425afff0

// @f4 0x1425b0040
// ?DoInitialize@BNet@bnet@@CA?AW4ErrorCode@12@AEBVProduct@2@W4Language@2@AEBVServerInfo@2@AEBV?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@2@PEBV?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@2@
namespace f4m_1425b0050 {
typedef void* (*AllocateCallback)(size_t);
typedef void (*FreeCallback)(void*);
typedef void (*ReleaseCallback)(void*);

struct AllocatorCallbacks
{
    AllocateCallback allocate;
    FreeCallback free;
};

struct StartupOptions
{
    AllocatorCallbacks allocator;
    char reserved[8];
    void* serviceContext;
    int serviceFlags;
    void* platformContext;
};

struct CallbackOwner
{
    void* context;
    ReleaseCallback release;

    // Release callbacks must return without propagating exceptions.
    __declspec(nothrow) ~CallbackOwner()
    {
        if (release)
            release(context);
    }

    void Reset()
    {
        if (release)
            release(context);
        context = 0;
    }

    void Replace(CallbackOwner&& incoming)
    {
        ReleaseCallback previousRelease = release;
        release = incoming.release;
        incoming.release = previousRelease;

        void* previousContext = context;
        context = incoming.context;
        incoming.context = previousContext;

        incoming.Reset();
    }
};

struct CallbackFactory
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual CallbackOwner Create();
};

extern bool bnet_BNet_s_initialized;
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern bool impl_Memory_s_initialized;
extern AllocatorCallbacks impl_Memory_s_allocator;
extern CallbackOwner DAT_1465a31f0;
extern const wchar_t DAT_1430430f0[];
extern const wchar_t DAT_1430430d0[];
extern char impl_Memory_Allocate[];
extern char impl_Memory_Deallocate[];
extern char bnet_BNet_Log[];

struct Session_FUN_1425f9730
{
    Session_FUN_1425f9730(void* title, int environment, void* platform,
        const StartupOptions* options, void* dispatcher, CallbackOwner* logger,
        CallbackOwner* callbacks);

    static void* operator new(size_t, void* memory) throw()
    {
        return memory;
    }


    char state[0x1c820];
};

extern Session_FUN_1425f9730* bnet_g_bnet;

bool bnet_BNetOption_IsAnySystemEnabled(const StartupOptions* options);
void bnet_Assert_Initialize(void* platformContext);
void bnet_Allocator_op_assign(AllocatorCallbacks* destination, const AllocatorCallbacks* source);
void bnet_Configuration_Initialize();
void CryptLibrary_CryptLibrary_Initialize(const void* const* callbacks, const int* count, void* handler);
void bnet_TomCryptLibrary_Initialize();
struct CallbackSlot
{
    void* context;
    ReleaseCallback release;
};
CallbackOwner* bnet_SDKInternalErrorCB_ctor(CallbackSlot* storage, CallbackFactory* factory);

__forceinline int InstallAllocator(const AllocatorCallbacks& allocator)
{
    if (impl_Memory_s_initialized)
        return 1;
    bnet_Allocator_op_assign(&impl_Memory_s_allocator, &allocator);
    impl_Memory_s_initialized = true;
    return 0;
}

int bnet_BNet_DoInitialize(void* title, int environment, void* platform,
    CallbackFactory* callbackFactory, CallbackFactory* loggerFactory,
    const StartupOptions* options, void* dispatcher)
{
    if (bnet_BNet_s_initialized)
        return 1;

    if (!bnet_BNetOption_IsAnySystemEnabled(options))
        return 2;

    bnet_BNet_s_initialized = true;
    const int serviceFlags = options->serviceFlags;
    bnet_Logger_s_logFct = options->serviceContext;
    bnet_Logger_s_minSeverity = serviceFlags;
    bnet_Assert_Initialize(options->platformContext);

    if (options->allocator.allocate && options->allocator.free)
    {
        const bool installed = InstallAllocator(options->allocator) == 0;
        if (!installed)
            _wassert(DAT_1430430f0, DAT_1430430d0, 110);
    }

    bnet_Configuration_Initialize();
    {
        const void* callbacks[] = { impl_Memory_Allocate, impl_Memory_Deallocate };
        int count = 8;
        CryptLibrary_CryptLibrary_Initialize(callbacks, &count, bnet_BNet_Log);
    }
    bnet_TomCryptLibrary_Initialize();

    DAT_1465a31f0.Replace(callbackFactory->Create());

    CallbackSlot logger;
    CallbackOwner* activeLogger = bnet_SDKInternalErrorCB_ctor(&logger, loggerFactory);
    Session_FUN_1425f9730* session = new (impl_Memory_s_allocator.allocate(sizeof(Session_FUN_1425f9730)))
        Session_FUN_1425f9730(title, environment, platform, options,
            dispatcher, activeLogger, &DAT_1465a31f0);
    bnet_g_bnet = session;
    if (logger.release)
        logger.release(logger.context);
    return 0;
}
}   // namespace f4m_1425b0050

// @f4 0x1425b0330
// ?Initialize@BNet@bnet@@SA?AW4ErrorCode@12@AEBVProduct@2@W4Language@2@AEBVServerInfo@2@AEBV?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@2@AEBV?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@2@AE
namespace f4m_1425b0340 {
void bnet_BNet_DoInitialize(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth,
                   uint8_t* result);

struct Result {
    uint8_t value;
};

void bnet_BNet_Initialize(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth)
{
    Result result = {};
    bnet_BNet_DoInitialize(first, second, third, fourth, fifth, sixth, &result.value);
}
}   // namespace f4m_1425b0340

// @f4 0x1425b0380
// ?Initialize@BNet@bnet@@SA?AW4ErrorCode@12@AEBVProduct@2@W4Language@2@AEBVServerInfo@2@AEBV?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@2@PEBV?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@2@AE
namespace f4m_1425b0390 {
void bnet_BNet_DoInitialize(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth,
                   uint8_t* result);

struct Result {
    uint8_t value;
};

void bnet_BNet_Initialize_2(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth)
{
    Result result = {};
    bnet_BNet_DoInitialize(first, second, third, fourth, fifth, sixth, &result.value);
}
}   // namespace f4m_1425b0390

// @f4 0x1425b06e0
// ?Initialize@Memory@_impl@bnet@@SA?AW4ErrorCode@123@AEBVAllocator@3@@Z
namespace f4m_1425b06f0 {
extern unsigned char impl_Memory_s_initialized;
extern unsigned char impl_Memory_s_allocator[];
void bnet_Allocator_op_assign(void*, void*);

int impl_Memory_Initialize(void* apArg1)
{
    if (impl_Memory_s_initialized != 0)
    {
        return 1;
    }
    bnet_Allocator_op_assign(impl_Memory_s_allocator, apArg1);
    impl_Memory_s_initialized = 1;
    return 0;
}
}   // namespace f4m_1425b06f0

// @f4 0x1425b0720
// ?InitializeCryptLibrary@BNet@bnet@@CAXXZ
namespace f4m_1425b0730 {
extern "C" void CryptLibrary_CryptLibrary_Initialize(void* a, void* b, void* c);
extern "C" void* impl_Memory_Allocate;
extern "C" void* impl_Memory_Deallocate;
extern "C" void* bnet_BNet_Log;

extern "C" void bnet_BNet_InitializeCryptLibrary()
{
    struct {
        void* p0;
        void* p8;
    } local;
    uint32_t count;
    local.p0 = &impl_Memory_Allocate;
    local.p8 = &impl_Memory_Deallocate;
    count = 8;
    CryptLibrary_CryptLibrary_Initialize(&local, &count, &bnet_BNet_Log);
}
}   // namespace f4m_1425b0730

// @f4 0x1425b07c0
// ?MakePtr@EmptyTerminationCB@bnet@@UEAA?AV?$UniquePtr@V?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@bnet@@@2@XZ
namespace f4m_1425b07d0 {
class EmptyTerminationCB_1425b07d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class EmptyTerminationCB_1425b07d0Ptr
{
public:
    ~EmptyTerminationCB_1425b07d0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    EmptyTerminationCB_1425b07d0* m_ptr;
    void (*m_deleter)(EmptyTerminationCB_1425b07d0*);
};

EmptyTerminationCB_1425b07d0Ptr bnet_CallbackFactory_Create_2(EmptyTerminationCB_1425b07d0& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(EmptyTerminationCB_1425b07d0Ptr&& source);

// bnet::EmptyTerminationCB, the instance whose MakePtr is at 0x1425b07d0.
class EmptyTerminationCB_1425b07d0
{
public:
    virtual bnet_UniquePtr_dtor_3 MakePtr();
};

// src: PDB 1.10.155 0x1425b07d0
bnet_UniquePtr_dtor_3 EmptyTerminationCB_1425b07d0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1425b07d0

// @f4 0x1425b0820
// ?Pump@BNet@bnet@@SAXXZ
namespace f4m_1425b0830 {
extern void* bnet_g_bnet;  // the shared instance

void bnet_InternalBNet_Pump(void* instance);

// Hands the shared instance bnet_g_bnet to bnet_InternalBNet_Pump when there is one.
void bnet_BNet_Pump()
{
    if (bnet_g_bnet) {
        bnet_InternalBNet_Pump(bnet_g_bnet);
    }
}
}   // namespace f4m_1425b0830

// @f4 0x1425b0840
// ?Resume@BNet@bnet@@SA?AVAsyncOperationProxy@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425b0850 {
struct ResumeFlowCallback;
// src: reasoned from the result subobject accepted by Handle
struct Source
{
    std::aligned_storage<0x50, 8>::type state;
};
struct Handle;
extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet
{
class Job;

// src: RTTI
template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other);
    ~UniquePtr();

private:
    UniquePtr(const UniquePtr& other);

    T* object;
    void (*destroy)(T*);
};

// src: RTTI
template <class T>
class IDispenser
{
public:
    virtual T* Take() = 0; // src: reasoned from the dispenser interface
};

// src: RTTI
class IHttpConnectionProvider
{
public:
    virtual ~IHttpConnectionProvider();
};

// src: RTTI
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<Job> job); // src: reasoned from the ownership transfer
};

// src: RTTI
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    IJobCollection jobs;
    std::aligned_storage<0x398, 8>::type networkState;
    void* callbacks;
};
}

extern bnet::Network* bnet_g_bnet;

// src: RTTI
class ResumeFlow
{
public:
    ResumeFlow(void* context, const uint64_t& token, const ResumeFlowCallback& callback);

    std::aligned_storage<0x120, 8>::type jobState;
    Source resultSource;
};

bnet::UniquePtr<bnet::Job> impl_UniquePtrFactory_Create_2(ResumeFlow* flow);

// src: reasoned from the constructor that binds to the result source
struct Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct SuspendContext {}; // src: reasoned from the constructor's address-only argument

Handle bnet_BNet_Resume(const ResumeFlowCallback& request)
{
    using namespace bnet;

    SuspendContext context;
    uint64_t token = reinterpret_cast<uint64_t>(&bnet_g_bnet->callbacks);
    ResumeFlow* flow = new (impl_Memory_s_allocator(sizeof(ResumeFlow))) ResumeFlow(&context, token, request);
    Network* network = bnet_g_bnet;
    network->GetJobs().Submit(impl_UniquePtrFactory_Create_2(flow));
    return Handle(flow ? &flow->resultSource : nullptr);
}
}   // namespace f4m_1425b0850

// @f4 0x1425b0900
// ?Set@SDKTerminatedCB@bnet@@QEAAXAEBV?$Callback@W4BNetError@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1425b0910 {
// bnet_SDKTerminatedCB_Set: takes the value the source object returns, swaps it into
// the holder, then releases the holder's previous value.
// Names are guesses; only the layout and vtable slot 4 are known.
struct Releaser {
    void* pData;
    void (*pfnRelease)(void*);

    ~Releaser() { if (pfnRelease) pfnRelease(pData); }
    void Take(Releaser&& akOther)
    {
        Swap(akOther);
        akOther.Reset();
    }
    void Swap(Releaser& akOther)
    {
        void (*pfnTemp)(void*) = pfnRelease;
        pfnRelease = akOther.pfnRelease;
        akOther.pfnRelease = pfnTemp;
        void* pTemp = pData;
        pData = akOther.pData;
        akOther.pData = pTemp;
    }
    void Reset()
    {
        if (pfnRelease)
            pfnRelease(pData);
        pData = 0;
    }
};

struct ReleaserSource {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Releaser Get();
};

void bnet_SDKTerminatedCB_Set(Releaser* apThis, ReleaserSource* apSource)
{
    apThis->Take(apSource->Get());
}
}   // namespace f4m_1425b0910

// @f4 0x1425b0990
// ?SetConfiguration@BNet@bnet@@SAXPEBD0@Z
namespace f4m_1425b09a0 {
extern "C" {
    void* bnet_Configuration_GetInstance(void* param_rcx);
    void bnet_Configuration_SetVariable(void* param_rcx, void* param_rdx, void* param_r8);
}

void bnet_BNet_SetConfiguration(void* param_rcx, void* param_rdx) {
    void* result_rax = bnet_Configuration_GetInstance(param_rcx);
    void* arg_r8 = param_rdx;
    void* arg_rdx = param_rcx;
    void* arg_rcx = result_rax;

    bnet_Configuration_SetVariable(arg_rcx, arg_rdx, arg_r8);
}
}   // namespace f4m_1425b09a0

// @f4 0x1425b09c0
// ?SetConfiguration@BNet@bnet@@SAXPEBDH@Z
namespace f4m_1425b09d0 {
unsigned __int64 bnet_Configuration_GetInstance();
void bnet_Configuration_SetVariable_2(unsigned __int64, unsigned __int64, unsigned int);

void bnet_BNet_SetConfiguration_2(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	unsigned __int64 r0 = bnet_Configuration_GetInstance();
	bnet_Configuration_SetVariable_2(r0, auiArg0, (unsigned int)auiArg1);
}
}   // namespace f4m_1425b09d0

// @f4 0x1425b09f0
// ?SetConfiguration@BNet@bnet@@SAXPEBDM@Z
namespace f4m_1425b0a00 {
unsigned __int64 bnet_Configuration_GetInstance();
void bnet_Configuration_SetVariable_3(unsigned __int64, unsigned __int64, float);

void bnet_BNet_SetConfiguration_3(unsigned __int64 auiArg0, float afArg1)
{
	unsigned __int64 r0 = bnet_Configuration_GetInstance();
	bnet_Configuration_SetVariable_3(r0, auiArg0, afArg1);
}
}   // namespace f4m_1425b0a00

// @f4 0x1425b0a20
// ?SetConfiguration@BNet@bnet@@SAXPEBD_J@Z
namespace f4m_1425b0a30 {
extern "C" {
    void* bnet_Configuration_GetInstance(void* param_rcx);
    void bnet_Configuration_SetVariable_4(void* param_rcx, void* param_rdx, void* param_r8);
}

void bnet_BNet_SetConfiguration_4(void* param_rcx, void* param_rdx) {
    void* result_rax = bnet_Configuration_GetInstance(param_rcx);
    void* arg_r8 = param_rdx;
    void* arg_rdx = param_rcx;
    void* arg_rcx = result_rax;

    bnet_Configuration_SetVariable_4(arg_rcx, arg_rdx, arg_r8);
}
}   // namespace f4m_1425b0a30

// @f4 0x1425b0a50
// ?SetConfiguration@BNet@bnet@@SAXPEBD_N@Z
namespace f4m_1425b0a60 {
extern void *bnet_Configuration_GetInstance();
extern void bnet_Configuration_SetVariable_5(void *service, void *owner, uint8_t enabled);
// src: reasoned forwarding of an owner and byte option through the active service.
void ForwardOwnerOption(void *owner, uint8_t enabled) {
  bnet_Configuration_SetVariable_5(bnet_Configuration_GetInstance(), owner, enabled);
}
}   // namespace f4m_1425b0a60

// @f4 0x1425b0ad0
// ?Suspend@BNet@bnet@@SA?AVAsyncOperationProxy@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425b0ae0 {
struct Arg3;
// src: reasoned from the result subobject accepted by Handle
struct Source
{
    std::aligned_storage<0x50, 8>::type state;
};
struct Handle;
extern void* (*impl_Memory_s_allocator)(size_t);

namespace bnet
{
class Job;

// src: RTTI
template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other);
    ~UniquePtr();

private:
    UniquePtr(const UniquePtr& other);

    T* object;
    void (*destroy)(T*);
};

// src: RTTI
template <class T>
class IDispenser
{
public:
    virtual T* Take() = 0; // src: reasoned from the dispenser interface
};

// src: RTTI
class IHttpConnectionProvider
{
public:
    virtual ~IHttpConnectionProvider();
};

// src: RTTI
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<Job> job); // src: reasoned from the ownership transfer
};

// src: RTTI
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    IJobCollection jobs;
    std::aligned_storage<0x398, 8>::type networkState;
    void* callbacks;
};
}

extern bnet::Network* bnet_g_bnet;

namespace bnet
{
// src: RTTI
class SuspendFlow
{
public:
    SuspendFlow(void* context, void** callbacks, Arg3* request);

    std::aligned_storage<0x120, 8>::type jobState;
    Source resultSource;
};
}

bnet::UniquePtr<bnet::Job> impl_UniquePtrFactory_Create_2(bnet::SuspendFlow* flow);

// src: reasoned from the constructor that binds to the result source
struct Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct SuspendContext {}; // src: reasoned from the constructor's address-only argument

// src: reasoned from creation and submission of the suspend flow
Handle bnet_BNet_Suspend(Arg3* request)
{
    using namespace bnet;

    SuspendContext context;
    void* callbacks = &bnet_g_bnet->callbacks;
    SuspendFlow* flow = new (impl_Memory_s_allocator(sizeof(SuspendFlow))) SuspendFlow(&context, &callbacks, request);
    Network* network = bnet_g_bnet;
    network->GetJobs().Submit(impl_UniquePtrFactory_Create_2(flow));
    return Handle(flow ? &flow->resultSource : nullptr);
}
}   // namespace f4m_1425b0ae0

// @f4 0x1425b0b90
// ?Terminate@BNet@bnet@@SAXXZ
namespace f4m_1425b0ba0 {
// When the feature flag bnet_BNet_s_initialized is set and the object at bnet_g_bnet exists, forwards to bnet_InternalBNet_Terminate on it.

struct Object1466a3978
{
	void bnet_InternalBNet_Terminate();
};

extern bool bnet_BNet_s_initialized;
extern Object1466a3978* bnet_g_bnet;

void bnet_BNet_Terminate()
{
	if (bnet_BNet_s_initialized && bnet_g_bnet)
		bnet_g_bnet->bnet_InternalBNet_Terminate();
}
}   // namespace f4m_1425b0ba0

// @f4 0x1425b0bb0
// ?Terminate@Memory@_impl@bnet@@SAXXZ
namespace f4m_1425b0bc0 {
extern unsigned char impl_Memory_s_initialized;
extern unsigned char impl_Memory_s_allocator[];
void bnet_Allocator_Reset(void*);

void impl_Memory_Terminate()
{
    bnet_Allocator_Reset(impl_Memory_s_allocator);
    impl_Memory_s_initialized = 0;
}
}   // namespace f4m_1425b0bc0

// @f4 0x1425b0db0
// ?_Tidy@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@IEAAXXZ
namespace f4m_1425b0dc0 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void std_vector_Tidy_2(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1425b0dc0

// @f4 0x1425b0e20
// ?destroy@?$StdAllocator@V?$UniquePtr@VJob@bnet@@@bnet@@@_impl@bnet@@QEAAXPEAV?$UniquePtr@VJob@bnet@@@3@@Z
namespace f4m_1425b0e30 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void impl_StdAllocator_destroy(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425b0e30

// @f4 0x1425b0eb0
// ?reset@?$UniquePtr@VEmptyTerminationCB@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425b0ec0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425b0ec0

// @f4 0x1425b0ef0
// ?reset@?$UniquePtr@VJob@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425b0f00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425b0f00
