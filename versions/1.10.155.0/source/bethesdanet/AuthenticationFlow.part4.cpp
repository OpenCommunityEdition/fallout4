#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>
#include <string.h>
#include <vector>
#include <xmemory0>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include <cstdint>

// @f4 0x1426bc9e0
// ??$Create@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$
namespace f4m_1426bc9f0 {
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
}   // namespace f4m_1426bc9f0

// @f4 0x1426bca10
// ??$Create@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$
namespace f4m_1426bca20 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_1426bca20

// @f4 0x1426bca40
// ??$Create@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$Uni
namespace f4m_1426bca50 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_1426bca50;
void bnet_Callback_ctor(BaseCb_1426bca50* self, const BaseCb_1426bca50* other);

struct __declspec(novtable) BaseCb_1426bca50 {
    virtual ~BaseCb_1426bca50();
    uint8_t unk08[0x488];
    __forceinline BaseCb_1426bca50(const BaseCb_1426bca50& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
}
class HttpResponseInfo;
class AuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426bca50 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426bca50(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> BindT_1426bca50;

struct SharedPtr_1426bca50;
void impl_UniquePtrFactory_Create(SharedPtr_1426bca50* self, BindT_1426bca50* ptr);

struct SharedPtr_1426bca50 {
    void* p;
    SharedPtr_1426bca50(BindT_1426bca50* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_1426bca50();
};

SharedPtr_1426bca50 Create_1426bca50(const BindT_1426bca50& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_1426bca50));
    return SharedPtr_1426bca50(new (mem) BindT_1426bca50(src));
}
}   // namespace f4m_1426bca50

// @f4 0x1426bcaf0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticatio
namespace f4m_1426bcb00 {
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
}   // namespace f4m_1426bcb00

// @f4 0x1426bcb20
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticatio
namespace f4m_1426bcb30 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_1426bcb30

// @f4 0x1426bcb50
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticatio
namespace f4m_1426bcb60 {
void* impl_Memory_New_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_3(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_3(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_1426bcb60

// @f4 0x1426bcb80
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Callb
namespace f4m_1426bcb90 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_3(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_3(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_3);
}
}   // namespace f4m_1426bcb90

// @f4 0x1426bcbb0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callb
namespace f4m_1426bcbc0 {
void* impl_Memory_New_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_3(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_4(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_3(self, value);
    return self;
}
}   // namespace f4m_1426bcbc0

// @f4 0x1426bcbe0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callback
namespace f4m_1426bcbf0 {
void* impl_Memory_New_5(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_3(void* self, void* value);

void* bnet_CallbackFactory_Create_5(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_5(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_3(self, value);
    return self;
}
}   // namespace f4m_1426bcbf0

// @f4 0x1426bcc10
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1426bcc20 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_4(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_4(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_4);
}
}   // namespace f4m_1426bcc20

// @f4 0x1426bcc40
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1426bcc50 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_1430701b8[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create_4(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426bcc50 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1426bcc50 {
    size_t status;
    uint64_t state;
    RespText_1426bcc50<0x208> textBuf;
    RespText_1426bcc50<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1426bcc50 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1426bcc50 resp;

    CallbackBase_1426bcc50(const CallbackBase_1426bcc50& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426bcc50 : CallbackBase_1426bcc50 {
    DerivedCB_1426bcc50(const CallbackBase_1426bcc50& o)
        : CallbackBase_1426bcc50(o)
    {
        vtbl = DAT_1430701b8;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1426bcc50 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426bcc50(const CallbackBase_1426bcc50* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1426bcc50::CallbackHandle_1426bcc50(const CallbackBase_1426bcc50* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create_4(this, new (src, a3, a4, 0) DerivedCB_1426bcc50(*src));
}
}   // namespace f4m_1426bcc50

// @f4 0x1426bcce0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_1426bccf0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_1430701b8[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create_4(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426bccf0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1426bccf0 {
    size_t len;
    char text[0x208];

    HdrBuf_1426bccf0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1426bccf0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1426bccf0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1426bccf0(const CallbackBase_1426bccf0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426bccf0 : CallbackBase_1426bccf0 {
    HdrBuf_1426bccf0 headerBuf;

    DerivedCB_1426bccf0(const CallbackBase_1426bccf0& o)
        : CallbackBase_1426bccf0(o)
    {
        vtbl = DAT_1430701b8;
    }
};


struct CallbackHandle_1426bccf0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426bccf0(const CallbackBase_1426bccf0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1426bccf0::CallbackHandle_1426bccf0(const CallbackBase_1426bccf0* src, void* a3, void* a4) {
    void* mem = impl_Memory_s_allocator(sizeof(DerivedCB_1426bccf0), src, a3, a4, 0);
    DerivedCB_1426bccf0* p = mem ? new (mem) DerivedCB_1426bccf0(*src) : 0;
    impl_UniquePtrFactory_Create_4(this, p);
}
}   // namespace f4m_1426bccf0

// @f4 0x1426bcd80
// ??$Create@VAccountResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VAccountResult@bnet@@@2@PEAVAccountResult@2@@Z
namespace f4m_1426bcd90 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_5(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_5(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_5);
}
}   // namespace f4m_1426bcd90

// @f4 0x1426bcdb0
// ??$Create@VListRequiredLegalDocumentsRequest@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VListRequiredLegalDocumentsRequest@bnet@@@2@PEAVListRequiredLegalDocumentsRequest@2@@Z
namespace f4m_1426bcdc0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_6(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_6(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_6);
}
}   // namespace f4m_1426bcdc0

// @f4 0x1426bcef0
// ??$DefaultData@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@AEAAXXZ
namespace f4m_1426bcf00 {
// src: placeholder name bnet_Callback_DefaultData (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1426bcf00

// @f4 0x1426bcf40
// ??$Delete@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@
namespace f4m_1426bcf50 {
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
}   // namespace f4m_1426bcf50

// @f4 0x1426bcf70
// ??$Delete@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpRespon
namespace f4m_1426bcf80 {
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
}   // namespace f4m_1426bcf80

// @f4 0x1426bcfa0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback
namespace f4m_1426bcfb0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bcfb0

// @f4 0x1426bcfd0
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticatio
namespace f4m_1426bcfe0 {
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
}   // namespace f4m_1426bcfe0

// @f4 0x1426bd000
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V
namespace f4m_1426bd010 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_5(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd010

// @f4 0x1426bd030
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1426bd040 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd040

// @f4 0x1426bd060
// ??$Delete@VAccountResult@bnet@@@Memory@_impl@bnet@@SAXPEAVAccountResult@2@@Z
namespace f4m_1426bd070 {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct ReleaseSlot_1426bd070
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot_1426bd070()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object_1426bd070
{
    ReleaseSlot_1426bd070 first;
    ReleaseSlot_1426bd070 second;
};

void impl_Memory_Delete_7(Object_1426bd070* p)
{
    if (p)
    {
        p->~Object_1426bd070();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_1426bd070

// @f4 0x1426bd0c0
// ??$Delete@VListRequiredLegalDocumentsRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVListRequiredLegalDocumentsRequest@2@@Z
namespace f4m_1426bd0d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd0d0

// @f4 0x1426bd0f0
// ??$Deleter@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D
namespace f4m_1426bd100 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_7(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd100

// @f4 0x1426bd120
// ??$Deleter@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpRespo
namespace f4m_1426bd130 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd130

// @f4 0x1426bd150
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callbac
namespace f4m_1426bd160 {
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
}   // namespace f4m_1426bd160

// @f4 0x1426bd180
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticati
namespace f4m_1426bd190 {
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
}   // namespace f4m_1426bd190

// @f4 0x1426bd1b0
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@
namespace f4m_1426bd1c0 {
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
}   // namespace f4m_1426bd1c0

// @f4 0x1426bd1e0
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_1426bd1f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd1f0

// @f4 0x1426bd210
// ??$Deleter@VAccountResult@bnet@@@Memory@_impl@bnet@@SAXPEAVAccountResult@2@@Z
namespace f4m_1426bd220 {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct ReleaseSlot_1426bd220
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot_1426bd220()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object_1426bd220
{
    ReleaseSlot_1426bd220 first;
    ReleaseSlot_1426bd220 second;
};

void impl_Memory_Deleter_5(Object_1426bd220* p)
{
    if (p)
    {
        p->~Object_1426bd220();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_1426bd220

// @f4 0x1426bd270
// ??$Deleter@VListRequiredLegalDocumentsRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVListRequiredLegalDocumentsRequest@2@@Z
namespace f4m_1426bd280 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_6(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426bd280

// @f4 0x1426bd2a0
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_1426bd2b0 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_1430701b8[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_1430701b8;
    return self;
}
}   // namespace f4m_1426bd2b0

// @f4 0x1426bd2f0
// ??$MakeCallback@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@V?$FixedString@
namespace f4m_1426bd300 {
// bnet_MakeCallback_2: builds the callback that AuthenticationFlow binds to one of its member functions for a request
// whose result is a 40-character string, and returns it by value. Everything is constructed in place in the caller's
// return slot: the Callback base (request id, done flag, its vtable), the string (an empty std::vector, size 0,
// terminated inline buffer, end = begin), the response status, code and the two response buffers, then the owner,
// the 16-byte pointer-to-member and the derived vtable. The FixedString header is the layout the move ctor
// (0x1426a90a0) and the N=9 twin's copy ctor (0x14261ad70) show: vector begin/end/capacity, uiExtra, inline buffer.
namespace bnet { namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
};
template <int N, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_vec(), uiExtra(0) { cInline[0] = 0; m_vec.clear(); }

    std::vector<char, Allocator> m_vec;   // 0x00
    uint64_t uiExtra;                     // 0x18
    char cInline[N];                      // 0x20
};

} }

namespace bnet {

template <int N>
class HttpBuffer {
public:
    HttpBuffer() : uiSize(0) { cData[0] = 0; }

    uint64_t uiSize;      // 0x00
    char cData[N];        // 0x08
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : headers(), body() {}

    HttpBuffer<0x200> headers;   // 0x00
    uint64_t pad280;
    HttpBuffer<0x200> body;      // 0x208
};

namespace _impl {

}  // namespace _impl

template <class Result, class Info>
class Callback
{
public:
    Callback() : iRequestID(-1), bDone(false), result(), iStatus(0), iCode(-1), info() {}
    virtual ~Callback() {}
    virtual void Invoke() {}

    int64_t iRequestID;   // 0x08
    bool bDone;           // 0x10
    Result result;        // 0x18
    uint64_t iStatus;     // 0x60
    int64_t iCode;        // 0x68
    uint64_t pad70;
    Info info;            // 0x78
};

class AuthenticationFlow;

template <class CallbackT, class Owner>
class CallbackBind : public CallbackT {
public:
    typedef void (Owner::*Handler)(CallbackT&);

    CallbackBind(Owner* apOwner, Handler apHandler) : pOwner(apOwner), pHandler(apHandler) {}
    virtual void Invoke() { (pOwner->*pHandler)(*this); }

    Owner* pOwner;      // 0x490
    Handler pHandler;   // 0x498
};

class AuthenticationFlowBase1 { public: virtual ~AuthenticationFlowBase1(); };
class AuthenticationFlowBase2 { public: virtual ~AuthenticationFlowBase2(); };
class AuthenticationFlow : public AuthenticationFlowBase1, public AuthenticationFlowBase2 {
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> TokenCallbackBind;

TokenCallbackBind bnet_MakeCallback_2(bnet::AuthenticationFlow* apOwner, TokenCallbackBind::Handler apHandler)
{
    return TokenCallbackBind(apOwner, apHandler);
}
}   // namespace f4m_1426bd300

// @f4 0x1426bd380
// ??$MakeCallback@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@b
namespace f4m_1426bd390 {
namespace bnet
{
class LegalDocument {};

namespace _impl
{
template <class T>
class StdAllocator {};

template <class T, int N, int M, class Alloc>
class FixedVector {};
}

template <class T>
class UniquePtr {};

class HttpResponseInfo {};
class AuthenticationFlow {};

struct MethodPtr
{
    char raw[16];
};

class FixedString512
{
public:
    void* pHeap;          // +0x000
    bool  bSet;           // +0x008
    char  szBuf[0x1ff];   // +0x009

    FixedString512() : pHeap(0), bSet(false) {}
};

// no virtuals: the error fields live in their own base
class CallbackState
{
public:
    int64_t m_errorCode;  // +0x030
    int64_t m_unk38;      // +0x038

    CallbackState() : m_errorCode(-1) {}
};

class CallbackCore
{
public:
    virtual ~CallbackCore();

    int64_t m_requestId;  // +0x008
    bool    m_hasResult;  // +0x010
    void*   m_ptr18;      // +0x018
    void*   m_ptr20;      // +0x020
    void*   m_ptr28;      // +0x028

    CallbackCore()
        : m_requestId(-1)
        , m_hasResult(false)
        , m_ptr18(0)
        , m_ptr20(0)
        , m_ptr28(0)
    {
    }
};

template <class TResult, class TInfo>
class Callback : public CallbackCore, public CallbackState
{
public:
    FixedString512 m_str1;   // +0x040
    char           m_pad248[8]; // +0x248
    FixedString512 m_str2;   // +0x250
};

template <class TCallback, class TOwner>
class CallbackBind : public TCallback
{
public:
    TOwner*   m_owner;    // +0x458
    MethodPtr m_method;   // +0x460

    CallbackBind(TOwner* apOwner, MethodPtr aMethod)
        : m_method(aMethod)
    {
        m_owner = apOwner;
    }

    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<
    bnet::Callback<
        bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >,
        bnet::HttpResponseInfo>,
    bnet::AuthenticationFlow>
    AuthLegalDocsCallbackBind;

// src: RTTI (bnet::CallbackBind for AuthenticationFlow)
AuthLegalDocsCallbackBind bnet_MakeCallback_3(bnet::AuthenticationFlow* apOwner, bnet::MethodPtr aMethod)
{
    return AuthLegalDocsCallbackBind(apOwner, aMethod);
}
}   // namespace f4m_1426bd390

// @f4 0x1426bd3f0
// ??$New@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$Callb
namespace f4m_1426bd400 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    volatile unsigned char m38; // +0x38
    uint8_t pad39[0x27];
    void* m60; // +0x60
    __int64 m68; // +0x68
    int8_t pad70[0x8];
    void* m78; // +0x78
    unsigned char m80; // +0x80
    bool pad81[0x207];
    void* m288; // +0x288
    unsigned char m290; // +0x290
    uint8_t pad291[0x1ff];
    void* m490; // +0x490
    void* m498; // +0x498
    void* m4a0; // +0x4a0
    ~Object() throw() {}
    Object& operator=(const Object& rhs_) { m0 = rhs_.m0; m8 = rhs_.m8; m10 = rhs_.m10; m18 = rhs_.m18; m20 = rhs_.m20; m28 = rhs_.m28; m30 = rhs_.m30; m38 = rhs_.m38; m60 = rhs_.m60; m68 = rhs_.m68; m78 = rhs_.m78; m80 = rhs_.m80; m288 = rhs_.m288; m290 = rhs_.m290; m490 = rhs_.m490; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad11, rhs_.pad11, sizeof(pad11)); memcpy(pad39, rhs_.pad39, sizeof(pad39)); memcpy(pad70, rhs_.pad70, sizeof(pad70)); memcpy(pad81, rhs_.pad81, sizeof(pad81)); memcpy(pad291, rhs_.pad291, sizeof(pad291)); return *this; }
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x47f];
    void* m490; // +0x490
    void* m498; // +0x498
    void* m4a0; // +0x4a0
    Object* impl_Memory_New();
    Object2(const Object2& rhs_) { m8 = rhs_.m8; m10 = rhs_.m10; m490 = (&rhs_.m490)[0]; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad11, rhs_.pad11, sizeof(pad11)); }
    Object2() {}
    __forceinline Object2& operator=(const Object2& rhs_) { m8 = (&rhs_.m8)[0]; m10 = rhs_.m10; m490 = rhs_.m490; m498 = rhs_.m498; m4a0 = rhs_.m4a0; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad11, rhs_.pad11, sizeof(pad11)); return *this; }
};

extern unsigned char DAT_143070020[];
extern unsigned char DAT_143070180[];
extern Object* (*impl_Memory_s_allocator)(int);

Object* Object2::impl_Memory_New()
{
    
    Object* ret_p2;
    {
      Object* result = (Object*)impl_Memory_s_allocator(0x4a8);
      if (0 != result)
      {
          result->m0 = DAT_143070020;
          result->m8 = this->m8;
          result->m10 = this->m10;
          (&result->m18)[0] = 0;
          result->m20 = 0;
          (&result->m28)[0] = 0;
          result->m30 = 0;
          result->m38 = 0;
          (&result->m20)[0] = (&result->m18)[0];
          result->m60 = 0;
          result->m68 = -1;
          result->m78 = 0;
          result->m80 = 0;
          result->m288 = 0;
          result->m290 = 0;
          result->m0 = DAT_143070180;
          result->m490 = this->m490;
          result->m498 = this->m498;
          result->m4a0 = (&this->m4a0)[0];
          { ret_p2 = result; goto exit_p2; }
      }
      ret_p2 = 0;
    }
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1426bd400

// @f4 0x1426bd4b0
// ??$New@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$Callback
namespace f4m_1426bd4c0 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_1426bd4c0;
void bnet_Callback_ctor(BaseCb_1426bd4c0* self, const BaseCb_1426bd4c0* other);

struct __declspec(novtable) BaseCb_1426bd4c0 {
    virtual ~BaseCb_1426bd4c0();
    uint8_t unk08[0x488];
    __forceinline BaseCb_1426bd4c0(const BaseCb_1426bd4c0& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
}
class HttpResponseInfo;
class AuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426bd4c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426bd4c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> BindT_1426bd4c0;

BindT_1426bd4c0* New_1426bd4c0(const BindT_1426bd4c0& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_1426bd4c0));
    return new (mem) BindT_1426bd4c0(src);
}
}   // namespace f4m_1426bd4c0

// @f4 0x1426bd540
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFl
namespace f4m_1426bd550 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143070148[];
}

struct _1426bd550_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426bd550_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426bd550_Sub1 {
    uint64_t m00;
    _1426bd550_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd550_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd550_Sub2() : m00(0), m08(0) {}
};

struct _1426bd550_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd550_Zero3 z;
    _1426bd550_Sub1 s1;
    uint8_t pad38[8];
    _1426bd550_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd550_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426bd550_Base(const _1426bd550_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426bd550_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd550_CallbackBind : public _1426bd550_Base {
    _1426bd550_Tail tail;

    _1426bd550_CallbackBind(const _1426bd550_CallbackBind& o)
        : _1426bd550_Base(o)
    {
        vtbl = DAT_143070148;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd550_CallbackBind* Clone();
};

_1426bd550_CallbackBind* _1426bd550_CallbackBind::Clone() {
    return new _1426bd550_CallbackBind(*this);
}
}   // namespace f4m_1426bd550

// @f4 0x1426bd5f0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFl
namespace f4m_1426bd600 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143070148[];
}

struct _1426bd600_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426bd600_MovePair(_1426bd600_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426bd600_Sub1 {
    uint64_t m00;
    _1426bd600_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd600_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd600_Sub2() : m00(0), m08(0) {}
};

struct _1426bd600_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd600_MovePair mp;
    uint64_t p28;
    _1426bd600_Sub1 s1;
    uint8_t pad38[8];
    _1426bd600_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd600_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426bd600_Base(_1426bd600_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426bd600_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd600_CallbackBind : public _1426bd600_Base {
    _1426bd600_Tail tail;

    _1426bd600_CallbackBind(_1426bd600_CallbackBind& o)
        : _1426bd600_Base(o)
    {
        vtbl = DAT_143070148;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd600_CallbackBind* MoveClone();
};

_1426bd600_CallbackBind* _1426bd600_CallbackBind::MoveClone() {
    return new _1426bd600_CallbackBind(*this);
}
}   // namespace f4m_1426bd600

// @f4 0x1426bd6b0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callbac
namespace f4m_1426bd6c0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_1430700d8[];
    extern void* DAT_143070110[];
}

struct _1426bd6c0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426bd6c0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426bd6c0_Sub1 {
    uint64_t m00;
    _1426bd6c0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd6c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd6c0_Sub2() : m00(0), m08(0) {}
};

struct _1426bd6c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd6c0_Zero3 z;
    _1426bd6c0_Sub1 s1;
    uint8_t pad38[8];
    _1426bd6c0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd6c0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426bd6c0_Base(const _1426bd6c0_Base& o)
        : vtbl(DAT_1430700d8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426bd6c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd6c0_CallbackBind : public _1426bd6c0_Base {
    _1426bd6c0_Tail tail;

    _1426bd6c0_CallbackBind(const _1426bd6c0_CallbackBind& o)
        : _1426bd6c0_Base(o)
    {
        vtbl = DAT_143070110;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd6c0_CallbackBind* Clone();
};

_1426bd6c0_CallbackBind* _1426bd6c0_CallbackBind::Clone() {
    return new _1426bd6c0_CallbackBind(*this);
}
}   // namespace f4m_1426bd6c0

// @f4 0x1426bd760
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V
namespace f4m_1426bd770 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_1430700d8[];
    extern void* DAT_143070110[];
}

struct _1426bd770_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426bd770_MovePair(_1426bd770_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426bd770_Sub1 {
    uint64_t m00;
    _1426bd770_Sub1() : m00((uint64_t)-1) {}
};

struct _1426bd770_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426bd770_Sub2() : m00(0), m08(0) {}
};

struct _1426bd770_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426bd770_MovePair mp;
    uint64_t p28;
    _1426bd770_Sub1 s1;
    uint8_t pad38[8];
    _1426bd770_Sub2 s2;
    uint8_t pad50[0x200];
    _1426bd770_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426bd770_Base(_1426bd770_Base& o)
        : vtbl(DAT_1430700d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426bd770_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426bd770_CallbackBind : public _1426bd770_Base {
    _1426bd770_Tail tail;

    _1426bd770_CallbackBind(_1426bd770_CallbackBind& o)
        : _1426bd770_Base(o)
    {
        vtbl = DAT_143070110;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426bd770_CallbackBind* MoveClone();
};

_1426bd770_CallbackBind* _1426bd770_CallbackBind::MoveClone() {
    return new _1426bd770_CallbackBind(*this);
}
}   // namespace f4m_1426bd770

// @f4 0x1426bd820
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_1426bd830 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_1430701b8[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(DAT_14303b2f8), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_1430701b8;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper* CreateHttpResponseWrapper_bfa368bf(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper(*callback);
}
}   // namespace f4m_1426bd830

// @f4 0x1426bd890
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1426bd8a0 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_1430701b8[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_1430701b8; }

    ResponseCallbackWrapper* impl_Memory_New_6() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::impl_Memory_New_6() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1426bd8a0

// @f4 0x1426bd910
// ??$New@VAccountResult@bnet@@@Memory@_impl@bnet@@SAPEAVAccountResult@2@XZ
namespace f4m_1426bd920 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_1426bd920 {
    void* a;
    void* b;
    void* c;
    void* d;
};

// Clears the block's four pointers.
inline Block_1426bd920* InitBlock_1426bd920(Block_1426bd920* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a cleared four-pointer block through the function at 0x1465a34b8.
Block_1426bd920* impl_Memory_New_7()
{
    void* memory = impl_Memory_s_allocator(0x20);
    return memory ? InitBlock_1426bd920(static_cast<Block_1426bd920*>(memory)) : 0;
}
}   // namespace f4m_1426bd920

// @f4 0x1426bd950
// ??$New@VCdpAuthenticationRequest@bnet@@AEAVGlobalInfo@2@PEBDAEAW4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlo
namespace f4m_1426bd960 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned int);
struct _FUN_1426dc3b0
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _FUN_1426dc3b0(void*, void*, unsigned int, void*);
};
_FUN_1426dc3b0* impl_Memory_New_8(void* a1, void** a2, unsigned int* a3, void* a4)
{
    return new (impl_Memory_s_allocator(0x22668u)) _FUN_1426dc3b0(a1, *a2, *a3, a4);
}
}   // namespace f4m_1426bd960

// @f4 0x1426bd9d0
// ??$New@VListRequiredLegalDocumentsRequest@bnet@@AEAVUser@2@AEBVGlobalInfo@2@W4Country@2@W4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@
namespace f4m_1426bd9e0 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_1426bb9f0 { public: _FUN_1426bb9f0(void*,void*,int,int,void*); };
_FUN_1426bb9f0* impl_Memory_New_9(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_1426bb9f0(first,second,third,fourth,fifth);
}
}   // namespace f4m_1426bd9e0

// @f4 0x1426bda60
// ??$New@VSessionResumeTokenRequest@bnet@@AEBVGlobalInfo@2@AEAVUser@2@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthent
namespace f4m_1426bda70 {
namespace bnet { class SessionResumeTokenRequest {
public:
    SessionResumeTokenRequest(void *, void *, void *);
}; }
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and SessionResumeTokenRequest constructor
bnet::SessionResumeTokenRequest* CreateSessionResumeTokenRequest(void * first, void * second, void * third) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) bnet::SessionResumeTokenRequest(first, second, third);
}
}   // namespace f4m_1426bda70

// @f4 0x1426bdad0
// ??$SetData@V?$UniquePtr@VAccountResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VAccountResult@bnet@@@1@@Z
namespace f4m_1426bdae0 {
struct MovePair_1426bdae0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426bdae0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426bdae0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426bdae0 pair;

    void bnet_Callback_SetData(MovePair_1426bdae0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426bdae0::bnet_Callback_SetData(MovePair_1426bdae0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426bdae0

// @f4 0x1426bdb60
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@
namespace f4m_1426bdb70 {
namespace bnet {

class BaseTarget_1426bdb70 {};
class DerivedSource_1426bdb70 : public BaseTarget_1426bdb70 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426bdb70> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426bdb70>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426bdb70*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426bdb70> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426bdb70>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426bdb70>(static_cast<bnet::BaseTarget_1426bdb70*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426bdb70

// @f4 0x1426bdb90
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@
namespace f4m_1426bdba0 {
extern const char impl_Memory_Deleter_9[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_9, key, 0);
    return self;
}
}   // namespace f4m_1426bdba0

// @f4 0x1426bdbc0
// ??$StaticCast@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@
namespace f4m_1426bdbd0 {
namespace bnet {

class BaseTarget_1426bdbd0 {};
class DerivedSource_1426bdbd0 : public BaseTarget_1426bdbd0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426bdbd0> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::DerivedSource_1426bdbd0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426bdbd0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426bdbd0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426bdbd0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426bdbd0>(static_cast<bnet::BaseTarget_1426bdbd0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426bdbd0

// @f4 0x1426bdbf0
// ??$StaticCast@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@
namespace f4m_1426bdc00 {
extern const char impl_Memory_Deleter_10[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_10, key, 0);
    return self;
}
}   // namespace f4m_1426bdc00

// @f4 0x1426bdc20
// ??$StaticCast@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callbac
namespace f4m_1426bdc30 {
namespace bnet {

class BaseTarget_1426bdc30 {};
class DerivedSource_1426bdc30 : public BaseTarget_1426bdc30 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426bdc30> bnet_UniquePtr_StaticCast_3(
    bnet::UniquePtr<bnet::DerivedSource_1426bdc30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426bdc30*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426bdc30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426bdc30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426bdc30>(static_cast<bnet::BaseTarget_1426bdc30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426bdc30

// @f4 0x1426bdc50
// ??$StaticCast@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callbac
namespace f4m_1426bdc60 {
struct Request1426bdc60;
// The completion callback.
void impl_Memory_Deleter_11(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_3(Request1426bdc60* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426bdc60 {
    Request1426bdc60* impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_11 as its callback.
Request1426bdc60* Request1426bdc60::impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_3(this, name, impl_Memory_Deleter_11, context, 0);
    return this;
}
}   // namespace f4m_1426bdc60

// @f4 0x1426bdc80
// ??$StaticCast@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo
namespace f4m_1426bdc90 {
namespace bnet {

class BaseTarget_1426bdc90 {};
class DerivedSource_1426bdc90 : public BaseTarget_1426bdc90 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426bdc90> bnet_UniquePtr_StaticCast_4(
    bnet::UniquePtr<bnet::DerivedSource_1426bdc90>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426bdc90*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426bdc90> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426bdc90>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426bdc90>(static_cast<bnet::BaseTarget_1426bdc90*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426bdc90

// @f4 0x1426bdcb0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo
namespace f4m_1426bdcc0 {
extern const char impl_Memory_Deleter_12[];
void bnet_UniquePtr_StaticCast_4(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_4(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_4(self, input, impl_Memory_Deleter_12, key, 0);
    return self;
}
}   // namespace f4m_1426bdcc0

// @f4 0x1426bdce0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthe
namespace f4m_1426bdcf0 {
// src: PDB 1.10.155
namespace bnet {
class BaseCallback {};
class AccountResult;
class AccountAuthenticationStatus;
template <class Result, class Status>
class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(T* ptr, Deleter deleter) : ptr(ptr), deleter(deleter) {}
    UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}
    ~UniquePtr()
    {
        if (ptr)
            deleter(ptr);
    }

    T* Release()
    {
        T* result = ptr;
        ptr = 0;
        return result;
    }

    template <class Base, class Derived>
    static UniquePtr<Base> StaticCast(UniquePtr<Derived>&& src, void (*deleter)(Base*));

private:
    T* ptr;
    Deleter deleter;
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;

// src: PDB 1.10.155
template <>
template <>
UniquePtr<BaseCallback> UniquePtr<AccountCallback>::StaticCast<BaseCallback, AccountCallback>(
    UniquePtr<AccountCallback>&& src, void (*deleter)(BaseCallback*))
{
    UniquePtr<AccountCallback> owner(static_cast<UniquePtr<AccountCallback>&&>(src));
    return UniquePtr<BaseCallback>(static_cast<BaseCallback*>(owner.Release()), deleter);
}
}
}   // namespace f4m_1426bdcf0

// @f4 0x1426bdd10
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccountAuthenticationStatus@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$U
namespace f4m_1426bdd20 {
struct Request1426bdd20;
// The completion callback.
void impl_Memory_Deleter_13(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_5(Request1426bdd20* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426bdd20 {
    Request1426bdd20* impl_UniquePtrFactory_StaticCast_5(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_13 as its callback.
Request1426bdd20* Request1426bdd20::impl_UniquePtrFactory_StaticCast_5(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_5(this, name, impl_Memory_Deleter_13, context, 0);
    return this;
}
}   // namespace f4m_1426bdd20

// @f4 0x1426bdd40
// ??$assign@V?$BasicSubString@D@bnet@@@?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV?$BasicSubString@D@3@@Z
namespace f4m_1426bdd50 {
struct BnetStringView_1426bdd50 { const char* data; size_t size; };
struct BnetBuffer_1426bdd50;
void detail_FixedString_Append(BnetBuffer_1426bdd50* self, const char* data, size_t size);
struct BnetBuffer_1426bdd50 { char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
  void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
  BnetBuffer_1426bdd50& Assign(const BnetStringView_1426bdd50& v); };
BnetBuffer_1426bdd50& BnetBuffer_1426bdd50::Assign(const BnetStringView_1426bdd50& v) { Clear(); detail_FixedString_Append(this, v.data, v.size); return *this; }
}   // namespace f4m_1426bdd50

// @f4 0x1426bdd80
// ??$assign@V?$BasicSubString@D@bnet@@@?$FixedString@D$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV?$BasicSubString@D@3@@Z
namespace f4m_1426bdd90 {
struct BnetStringView_1426bdd90 { const char* data; size_t size; };
struct BnetBuffer_1426bdd90;
void detail_FixedString_Append_2(BnetBuffer_1426bdd90* self, const char* data, size_t size);
struct BnetBuffer_1426bdd90 { char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
  void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
  BnetBuffer_1426bdd90& Assign(const BnetStringView_1426bdd90& v); };
BnetBuffer_1426bdd90& BnetBuffer_1426bdd90::Assign(const BnetStringView_1426bdd90& v) { Clear(); detail_FixedString_Append_2(this, v.data, v.size); return *this; }
}   // namespace f4m_1426bdd90

// @f4 0x1426be010
// ??0?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426be020 {
struct ResponseInfo;
void detail_FixedString_ctor(ResponseInfo* info, const ResponseInfo* other);

// src: RTTI bnet::Callback<FixedString, HttpResponseInfo>

// src: RTTI bnet::HttpResponseInfo
struct ResponseInfo {
    void* unknown000[9];
    ResponseInfo(const ResponseInfo& other) { detail_FixedString_ctor(this, &other); }
};

// A fixed-capacity string.  src: RTTI bnet::FixedString
struct FixedString {
    uint64_t length;
    char data[0x208];
    FixedString() : length(0) { data[0] = 0; }
};

// src: RTTI bnet::Callback
struct CallbackHead {
    CallbackHead() {}
    virtual ~CallbackHead();
};

// src: RTTI bnet::Callback
struct Callback : CallbackHead {
    void* function;
    bool enabled;
    ResponseInfo info;
    void* context;
    int64_t id;
    char unknown070[8];
    FixedString text;
    FixedString error;

    Callback(const Callback& other);
    virtual ~Callback();
};

Callback::Callback(const Callback& other)
    : function(other.function), enabled(other.enabled), info(other.info), context(other.context),
      id(-1)
{
}
}   // namespace f4m_1426be020

// @f4 0x1426be250
// ??0?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426be260 {
struct Object
{
	void** pVtable;
	char pad08[0x488];
	unsigned __int64 u490;
	unsigned __int64 u498;
	unsigned __int64 u4a0;
};

struct Source
{
	char pad00[0x490];
	unsigned __int64 u490;
	unsigned __int64 u498;
	unsigned __int64 u4a0;
};

void bnet_Callback_ctor(Object* apThis, Source* apOther);
extern void* DAT_143070180[];

Object* bnet_CallbackBind_ctor(Object* apThis, Source* apOther)
{
	bnet_Callback_ctor(apThis, apOther);
	apThis->pVtable = DAT_143070180;
	apThis->u490 = apOther->u490;
	apThis->u498 = apOther->u498;
	apThis->u4a0 = apOther->u4a0;
	return apThis;
}
}   // namespace f4m_1426be260

// @f4 0x1426be7c0
// ??0?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1426be7d0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString1800 {
    StringHeapStorage heap;
    size_t length;
    char local[1800];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append_3(const char*, size_t);
    InlineString1800(const InlineString1800& other);
};

// src: reasoned from inline character capacity and string append
InlineString1800::InlineString1800(const InlineString1800& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append_3(other.data(), other.size());
}
}   // namespace f4m_1426be7d0

// @f4 0x1426be820
// ??0?$FixedString@D$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1426be830 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineStringValue1800 {
    StringHeapStorage heap;
    size_t length;
    char local[1800];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append_3(const char*, size_t);
    InlineStringValue1800(const InlineStringValue1800& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue1800::InlineStringValue1800(const InlineStringValue1800& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append_3(other.data(), other.size());
}
}   // namespace f4m_1426be830

// @f4 0x1426beb50
// ??0CdpAccessToken@bnet@@QEAA@AEBV01@@Z
namespace f4m_1426beb60 {
struct BnetHeapCharVector
{
    char* pFirst;
    char* pLast;
    char* pEnd;

    BnetHeapCharVector()
        : pFirst(0), pLast(0), pEnd(0)
    {
    }

    ~BnetHeapCharVector();

    void Clear()
    {
        pLast = pFirst;
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(pEnd - pFirst);
    }
};

class BnetFixedString
{
public:
    BnetHeapCharVector m_heap;
    size_t m_length;
    char m_inlineBuf[8];

    const char* CStr() const
    {
        return m_heap.Capacity() != 0 ? m_heap.pFirst : m_inlineBuf;
    }

    size_t Length() const
    {
        return m_length;
    }

    void detail_FixedString_Append_3(const char* apStr, size_t auiLen);

    BnetFixedString(const BnetFixedString& arOther)
        : m_heap(), m_length(0)
    {
        m_inlineBuf[0] = 0;
        m_heap.Clear();
        detail_FixedString_Append_3(arOther.CStr(), arOther.Length());
    }
};

// src: reasoned name (wrapper copy ctor around bnet::_impl::FixedString member)
class BnetStringHolder
{
public:
    BnetFixedString m_value;

    BnetStringHolder(const BnetStringHolder& arOther);
};

BnetStringHolder::BnetStringHolder(const BnetStringHolder& arOther)
    : m_value(arOther.m_value)
{
}
}   // namespace f4m_1426beb60

// @f4 0x1426bebb0
// ??1?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@UEAA@XZ
namespace f4m_1426bebc0 {
extern "C" void* DAT_143070020;
extern "C" void* DAT_143038348;
extern "C" void (*DAT_1465a34c0)(void*);

struct Callback_1426bebc0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern "C" void bnet_Callback_dtor(Callback_1426bebc0* self)
{
    self->vtable = &DAT_143070020;
    void* p = self->unk18;
    if (p != nullptr) {
        DAT_1465a34c0(p);
        self->unk18 = nullptr;
        self->unk20 = nullptr;
        self->unk28 = nullptr;
    }
    self->vtable = &DAT_143038348;
}
}   // namespace f4m_1426bebc0

// @f4 0x1426bebf0
// ??1?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA@XZ
namespace f4m_1426bec00 {
struct CallbackBase_1426bec00 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1426bec00() {}
};

struct Callback_1426bec00 : public CallbackBase_1426bec00 {
    virtual ~Callback_1426bec00();
};

// src: PDB 1.10.155
Callback_1426bec00::~Callback_1426bec00() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426bec00

// @f4 0x1426bec40
// ??1?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_1426bec50 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::~Callback
extern void (*DAT_1465a34c0)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer_1426bec50
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer_1426bec50()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer_1426bec50 result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> Callback_1426bec50;

void bnet_CallbackBind_dtor(Callback_1426bec50* p)
{
    p->Callback_1426bec50::~Callback();
}
}   // namespace f4m_1426bec50

// @f4 0x1426bec90
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@
namespace f4m_1426beca0 {
struct CallbackBase_1426beca0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1426beca0() {}
};

struct Callback_1426beca0 : public CallbackBase_1426beca0 {
    virtual ~Callback_1426beca0();
};

// src: PDB 1.10.155
Callback_1426beca0::~Callback_1426beca0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426beca0

// @f4 0x1426bece0
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_1426becf0 {
struct CallbackBase_1426becf0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_1426becf0() {}
};

struct Callback_1426becf0 : public CallbackBase_1426becf0 {
    virtual ~Callback_1426becf0();
};

// src: PDB 1.10.155
Callback_1426becf0::~Callback_1426becf0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426becf0

// @f4 0x1426bed30
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@UEAA@XZ
namespace f4m_1426bed40 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1426bed40

// @f4 0x1426bed40
// ??1?$UniquePtr@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426bed50 {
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
}   // namespace f4m_1426bed50

// @f4 0x1426bed80
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426bed90 {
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
}   // namespace f4m_1426bed90

// @f4 0x1426bedc0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426bedd0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bedd0

// @f4 0x1426bee00
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenti
namespace f4m_1426bee10 {
struct OwnedPointer1426bee10 {
    void* data;
    void (*release)(void* data);
};

// Hands the data to its release function, if there is one, and forgets it.
void bnet_UniquePtr_dtor_4(OwnedPointer1426bee10* pointer)
{
    if (pointer->release)
        pointer->release(pointer->data);
    pointer->data = nullptr;
}
}   // namespace f4m_1426bee10

// @f4 0x1426bee40
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426bee50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_5(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bee50

// @f4 0x1426bee80
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426bee90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_6(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bee90

// @f4 0x1426beec0
// ??1?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426beed0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_7(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426beed0

// @f4 0x1426bef00
// ??1?$UniquePtr@VListRequiredLegalDocumentsRequest@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426bef10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_8(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bef10

// @f4 0x1426bef40
// ??1AccountResult@bnet@@QEAA@XZ
namespace f4m_1426bef50 {

struct OwnedPointer
{
    ~OwnedPointer()
    {
        if (release)
            release(pointer);
        pointer = 0;
    }

    void* pointer;
    void (*release)(void*);
};

struct Holder_1426bef50
{
    __forceinline ~Holder_1426bef50() {}

    OwnedPointer a;
    OwnedPointer b;
};

void bnet_AccountResult_dtor(Holder_1426bef50* h)
{
    h->~Holder_1426bef50();
}

}   // namespace f4m_1426bef50

// @f4 0x1426bef90
// ??1AuthenticationFlow@bnet@@UEAA@XZ
namespace f4m_1426befa0 {
extern void impl_Observable_Destroy(void*);
extern void ProducerConsumerQueue_QueueInternal_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08,field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_FUN_1425ec3a0 : JobStorage, JobCollectionStorage { virtual ~JobBase_FUN_1425ec3a0(); };
struct QueueEntry { unsigned __int64 field00,field08,field10; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){eh_vector_destructor_iterator(entries,sizeof(QueueEntry),2,ProducerConsumerQueue_QueueInternal_dtor);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_FUN_1425ec3a0 { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { impl_Observable_Destroy(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class bnet_AuthenticationFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_AuthenticationFlow_dtor(); };
// src: RTTI AuthenticationFlow destructor and its Job, IJobCollection and operation vtables, 0x1426befa0
bnet_AuthenticationFlow_dtor::~bnet_AuthenticationFlow_dtor(){impl_Observable_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_1426befa0

// @f4 0x1426bf060
// ??4?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426bf070 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_4(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* impl_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_4(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf070

// @f4 0x1426bf0d0
// ??4?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1426bf0e0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_3(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* impl_FixedString_op_assign_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_3(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf0e0

// @f4 0x1426bf140
// ??4?$FixedString@D$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_1426bf150 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_4(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_4(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf150

// @f4 0x1426bf1b0
// ??4?$FixedString@D$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_1426bf1c0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_3(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_3(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf1c0

// @f4 0x1426bf220
// ??4?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426bf230 {
struct CallbackOwnedPointer1426bf230 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426bf230* MoveCallbackOwnedPointer_1426bf230(CallbackOwnedPointer1426bf230* destination, CallbackOwnedPointer1426bf230* source)
{
    const CallbackOwnedPointer1426bf230::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426bf230::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426bf230::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426bf230

// @f4 0x1426bf290
// ??4AccessToken@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426bf2a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x44f];
    int m470;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x44f];
    int m470;
};

void std_vector_op_assign(Object*, Object2*);
void detail_FixedString_Append_4(Object*, void*, void*);

Object* bnet_AccessToken_op_assign(Object* apArg1, Object2* apArg2)
{
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    void* __restrict rax = apArg2->m10;
    if (rax != apArg2->m0)
    {
        std_vector_op_assign(apArg1, apArg2);
        apArg1->m18 = apArg2->m18;
    }
    else
    {
        auto t1 = apArg2->m18;
        detail_FixedString_Append_4(apArg1, &apArg2->m20, (t1));
    }
    apArg2->m18 = 0;
    apArg2->m20 = 0;
    apArg2->m8 = (&apArg2->m0)[0];
    apArg1->m470 = apArg2->m470;
    return apArg1;
}
}   // namespace f4m_1426bf2a0

// @f4 0x1426bf310
// ??4CdpAccessToken@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1426bf320 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_3(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_CdpAccessToken_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_3(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf320

// @f4 0x1426bf430
// ??_G?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@UEAAPEAXI@Z
namespace f4m_1426bf440 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::`scalar deleting destructor' (written out by hand)
void FreeDefaultAlignedAllocation(void* p); // operator delete
extern void (*DAT_1465a34c0)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer_1426bf440
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer_1426bf440()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer_1426bf440 result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> Callback_1426bf440;

void* FUN_1426bf430(Callback_1426bf440* p, unsigned int flags)
{
    p->Callback_1426bf440::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_1426bf440

// @f4 0x1426bf4a0
// ??_G?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z
namespace f4m_1426bf4b0 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class CdpAuthenticationResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<CdpAuthenticationResult>, HttpResponseInfo>;

}
}   // namespace f4m_1426bf4b0

// @f4 0x1426bf510
// ??_G?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_1426bf520 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::`scalar deleting destructor' (written out by hand)
void FreeDefaultAlignedAllocation(void* p); // operator delete
extern void (*DAT_1465a34c0)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer_1426bf520
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer_1426bf520()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer_1426bf520 result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> Callback_1426bf520;

void* FUN_1426bf510(Callback_1426bf520* p, unsigned int flags)
{
    p->Callback_1426bf520::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_1426bf520

// @f4 0x1426bf580
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2
namespace f4m_1426bf590 {
// src: placeholder name FUN_1426bf580 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426bf590)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_143045de8;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_1426bf580(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_143045de8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1426bf590

// @f4 0x1426bf5f0
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_1426bf600 {
// src: placeholder name FUN_1426bf5f0 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426bf600)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_1430700d8;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_1426bf5f0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_1430700d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1426bf600

// @f4 0x1426bf660
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1426bf670 {
void op_delete(void *object);

extern void *DAT_143038348;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1426bf660(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143038348;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1426bf670

// @f4 0x1426bf690
// ??_GAccountResult@bnet@@QEAAPEAXI@Z
namespace f4m_1426bf6a0 {
struct Callback_1426bf6a0
{
    void* data;                 // +0
    void (*pfnRelease)(void*);  // +8

    ~Callback_1426bf6a0()
    {
        if (pfnRelease)
            pfnRelease(data);
        data = 0;
    }
};

class Holder_1426bf6a0
{
public:
    void* FUN_1426bf690(uint32_t flags);

    Callback_1426bf6a0 first;       // 0x00
    Callback_1426bf6a0 second;      // 0x10
};

void* Holder_1426bf6a0::FUN_1426bf690(uint32_t flags)
{
    this->Holder_1426bf6a0::~Holder_1426bf6a0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1426bf6a0

// @f4 0x1426bf700
// ??_GAuthenticationFlow@bnet@@UEAAPEAXI@Z
namespace f4m_1426bf710 {
// The authentication flow base object. Only the members this unit needs are declared.
// src: RTTI (?AVAuthenticationFlow@bnet@@)
namespace bnet {
class AuthenticationFlow {
public:
    // src: RTTI vtable slot 0, a scalar deleting destructor: it runs the flow's
    // destructor body and then frees the object when the low flag bit is set.
    void* Destroy(unsigned int flags);
};
}

// Tears down the flow's members and restores its base subobjects.  src: RTTI vtable owner
void bnet_AuthenticationFlow_dtor(bnet::AuthenticationFlow* flow);
// Releases a block returned by the engine's default aligned allocator.
void FreeDefaultAlignedAllocation(void* block);

void* bnet::AuthenticationFlow::Destroy(unsigned int flags)
{
    bnet_AuthenticationFlow_dtor(this);
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_1426bf710

// @f4 0x1426bf960
// ?AssignSystem@AuthenticationFlow@bnet@@KAXAEAVSystem@AccountAuthenticationStatus@2@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_1426bf970 {
extern "C" void detail_FixedString_Append_5(void* self, void* src);

struct Cls_1426bf970 {
    uint8_t unk00[8];
    void* field08;
    uint8_t unk10[4];
    uint32_t field14;
    uint8_t unk18[0x18];
    uint8_t field30[0x108];
    uint8_t field138[0x28];
};

extern "C" void bnet_AuthenticationFlow_AssignSystem(Cls_1426bf970* self, void* a2, uint8_t* a3)
{
    self->field08 = a2;
    self->field14 = *reinterpret_cast<uint32_t*>(a3 + 4);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = *reinterpret_cast<uint32_t*>(a3);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x18;
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    p[0x20] = 0;
    *reinterpret_cast<uint64_t*>(p + 8) = *reinterpret_cast<uint64_t*>(p);
    detail_FixedString_Append_5(p, a3 + 0x18);
    uint8_t* q = reinterpret_cast<uint8_t*>(self) + 0x138;
    *reinterpret_cast<uint64_t*>(q + 0x18) = 0;
    q[0x20] = 0;
    *reinterpret_cast<uint64_t*>(q + 8) = *reinterpret_cast<uint64_t*>(q);
    detail_FixedString_Append_5(q, a3 + 0x228);
}
}   // namespace f4m_1426bf970

// @f4 0x1426bf9f0
// ?AssignSystem@AuthenticationFlow@bnet@@KAXAEAVSystem@AccountAuthenticationStatus@2@W4Status@342@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_1426bfa00 {
struct Object_1426bfa00 {
    uint32_t id;
};
void bnet_AuthenticationFlow_AssignSystem(Object_1426bfa00* object, void* a, void* b);

// Builds the object through bnet_AuthenticationFlow_AssignSystem and stores the id.
void bnet_AuthenticationFlow_AssignSystem_2(Object_1426bfa00* object, uint32_t id, void* a, void* b)
{
    bnet_AuthenticationFlow_AssignSystem(object, a, b);
    object->id = id;
}
}   // namespace f4m_1426bfa00

// @f4 0x1426bfa20
// ?BaseClone@?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_1426bfa30 {
// src: PC_PDB_2019 0x1426bfa30

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1426bfa30 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1426bfa30> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1426bfa30::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1426bfa30

// @f4 0x1426bfa90
// ?BaseClone@?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_1426bfaa0 {
// src: PC_PDB_2019 0x1426bfaa0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1426bfaa0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1426bfaa0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1426bfaa0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1426bfaa0

// @f4 0x1426bfb00
// ?Call@?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_1426bfb10 {
struct HttpResponseInfo
{
    uint8_t data[0x48];
};

struct ResponseBody
{
    uint8_t data[0x428];
};

struct RequestHandle;
struct ResponseText;

class FlowBase
{
public:
    virtual ~FlowBase();
};

class FlowListener
{
public:
    virtual ~FlowListener();
};

// Login flow that receives HTTP responses.
class AuthenticationFlow : public FlowBase, public FlowListener
{
};

typedef void (AuthenticationFlow::*ResponseHandler)(RequestHandle* request, HttpResponseInfo* info, ResponseText* text,
                                                     ResponseBody* body);

// Callback bound to a flow member: stores the response and forwards it when invoked.
class BoundResponseCallback
{
public:
    virtual ~BoundResponseCallback();
    virtual void bnet_CallbackBind_Call();

    RequestHandle* request;    // 0x08
    bool prepared;             // 0x10
    uint8_t pad11[7];
    HttpResponseInfo info;     // 0x18
    ResponseText* text;        // 0x60
    ResponseBody body;         // 0x68
    AuthenticationFlow* flow;  // 0x490
    ResponseHandler handler;   // 0x498
};

void bnet_Callback_DefaultData_2(BoundResponseCallback* callback);

// Prepares the stored response if needed, then calls the bound member of the flow with it.
void BoundResponseCallback::bnet_CallbackBind_Call()
{
    ResponseText* responseText = text;
    if (!prepared)
        bnet_Callback_DefaultData_2(this);
    (flow->*handler)(request, &info, responseText, &body);
}
}   // namespace f4m_1426bfb10

// @f4 0x1426bfb50
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow
namespace f4m_1426bfb60 {
// src: PDB 1.10.155

struct UniquePtr_1426bfb60 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_1426bfb60() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_1426bfb60& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_1426bfb60() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_1426bfb60 {
    uint8_t data[0x428];
};

struct BaseA_1426bfb60 { int a; };
struct BaseB_1426bfb60 { int b; };
struct TargetObj_1426bfb60 : BaseA_1426bfb60, BaseB_1426bfb60 {};

struct CallbackBind_1426bfb60 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_1426bfb60 up;
    void* arg2;
    Arg3_1426bfb60 arg3;
    TargetObj_1426bfb60* obj;
    void (TargetObj_1426bfb60::*fn)(void*, UniquePtr_1426bfb60&, void*, const Arg3_1426bfb60&);

    void Call();
};

void CallbackBind_1426bfb60::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_1426bfb60 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_1426bfb60

// @f4 0x1426bfbe0
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_1426bfbf0 {
// src: PDB 1.10.155

struct UniquePtr_1426bfbf0 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_1426bfbf0() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_1426bfbf0& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_1426bfbf0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_1426bfbf0 {
    uint8_t data[0x428];
};

struct BaseA_1426bfbf0 { int a; };
struct BaseB_1426bfbf0 { int b; };
struct TargetObj_1426bfbf0 : BaseA_1426bfbf0, BaseB_1426bfbf0 {};

struct CallbackBind_1426bfbf0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_1426bfbf0 up;
    void* arg2;
    Arg3_1426bfbf0 arg3;
    TargetObj_1426bfbf0* obj;
    void (TargetObj_1426bfbf0::*fn)(void*, UniquePtr_1426bfbf0&, void*, const Arg3_1426bfbf0&);

    void Call();
};

void CallbackBind_1426bfbf0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_1426bfbf0 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_1426bfbf0

// @f4 0x1426bfff0
// ?GetProgress@AuthenticationFlow@bnet@@UEBAMXZ
namespace f4m_1426c0000 {
extern float DAT_142c48d60;
extern float DAT_142c5bf74;
class Base_1426c0000 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsFull();  // slot 5
};

// 1 when the owning object (0x120 before this part) reports full (slot 5), else the value at +0x54 capped at the limit at 0x142c5bf74.
float bnet_AuthenticationFlow_GetProgress(char* part)
{
    Base_1426c0000* owner = reinterpret_cast<Base_1426c0000*>(part - 0x120);
    if (owner->IsFull()) {
        return DAT_142c48d60;
    }
    float value = *reinterpret_cast<float*>(part + 0x54);
    if (value > DAT_142c5bf74) {
        value = DAT_142c5bf74;
    }
    return value;
}
}   // namespace f4m_1426c0000

// @f4 0x1426c0040
// ?GetSessionType@SessionAuthResult@bnet@@QEBA?AV?$Optional@W4SessionAuthType@bnet@@$00@2@XZ
namespace f4m_1426c0050 {
// src: PDB 1.10.155 0x1426c0050
struct Src { char pad[0x930]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* bnet_NetworkLoop_GetThreadId(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace f4m_1426c0050

// @f4 0x1426c00d0
// ?MakePtr@?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bne
namespace f4m_1426c00e0 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1426c00e0 {
    Result_1426c00e0();
    Result_1426c00e0(const Result_1426c00e0& a_other);

    uint64_t unk00;  // 00
};

class Object_1426c00e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1426c00e0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1426c00e0 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_1426c00e0 Object_1426c00e0::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1426c00e0

// @f4 0x1426c00f0
// ?MakePtr@?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@
namespace f4m_1426c0100 {
// bnet_Callback_MakePtr_2: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1426c0100 {
    Result_1426c0100();
    Result_1426c0100(const Result_1426c0100& a_other);

    uint64_t unk00;  // 00
};

class Object_1426c0100 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1426c0100 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1426c0100 bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2);
};

Result_1426c0100 Object_1426c0100::bnet_Callback_MakePtr_2(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1426c0100

// @f4 0x1426c0110
// ?MakePtr@?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$Fixed
namespace f4m_1426c0120 {
class CallbackBind_1426c0120;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426c0120Ptr
{
public:
    ~CallbackBind_1426c0120Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c0120* m_ptr;
    void (*m_deleter)(CallbackBind_1426c0120*);
};

CallbackBind_1426c0120Ptr bnet_CallbackFactory_Create_6(CallbackBind_1426c0120& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_1426c0120Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c0120.
class CallbackBind_1426c0120
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x1426c0120
bnet_UniquePtr_dtor CallbackBind_1426c0120::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_6(*this));
}
}   // namespace f4m_1426c0120

// @f4 0x1426c0170
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationF
namespace f4m_1426c0180 {
class CallbackBind_1426c0180;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_9
{
public:
    ~bnet_UniquePtr_dtor_9();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426c0180Ptr
{
public:
    ~CallbackBind_1426c0180Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c0180* m_ptr;
    void (*m_deleter)(CallbackBind_1426c0180*);
};

CallbackBind_1426c0180Ptr bnet_CallbackFactory_Create_3(CallbackBind_1426c0180& source);
bnet_UniquePtr_dtor_9 impl_UniquePtrFactory_StaticCast_3(CallbackBind_1426c0180Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c0180.
class CallbackBind_1426c0180
{
public:
    virtual bnet_UniquePtr_dtor_9 MakePtr();
};

// src: PDB 1.10.155 0x1426c0180
bnet_UniquePtr_dtor_9 CallbackBind_1426c0180::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_1426c0180

// @f4 0x1426c01d0
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpAuthentic
namespace f4m_1426c01e0 {
class CallbackBind_1426c01e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426c01e0Ptr
{
public:
    ~CallbackBind_1426c01e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426c01e0* m_ptr;
    void (*m_deleter)(CallbackBind_1426c01e0*);
};

CallbackBind_1426c01e0Ptr bnet_CallbackFactory_Create_5(CallbackBind_1426c01e0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast_4(CallbackBind_1426c01e0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426c01e0.
class CallbackBind_1426c01e0
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x1426c01e0
bnet_UniquePtr_dtor_2 CallbackBind_1426c01e0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_4(bnet_CallbackFactory_Create_5(*this));
}
}   // namespace f4m_1426c01e0

// @f4 0x1426c0230
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_1426c0240 {
class CallbackWrapper_1426c0240;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_10
{
public:
    ~bnet_UniquePtr_dtor_10();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1426c0240Ptr
{
public:
    ~CallbackWrapper_1426c0240Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1426c0240* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426c0240*);
};

CallbackWrapper_1426c0240Ptr bnet_CallbackFactory_Create_7(CallbackWrapper_1426c0240& source);
bnet_UniquePtr_dtor_10 impl_UniquePtrFactory_StaticCast(CallbackWrapper_1426c0240Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1426c0240.
class CallbackWrapper_1426c0240
{
public:
    virtual bnet_UniquePtr_dtor_10 MakePtr();
};

// src: PDB 1.10.155 0x1426c0240
bnet_UniquePtr_dtor_10 CallbackWrapper_1426c0240::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_7(*this));
}
}   // namespace f4m_1426c0240

// @f4 0x1426c0290
// ?MoveAccessToken@BeamUserData@bnet@@QEAA?AVAccessToken@2@XZ
namespace f4m_1426c02a0 {
struct Object_1426c02a0;

void detail_FixedString_ctor_2(Object_1426c02a0* destination, const Object_1426c02a0* source, void* unk3, void* unk4, uint32_t flags); // base copy

struct Object_1426c02a0
{
    Object_1426c02a0* bnet_BeamUserData_MoveAccessToken(Object_1426c02a0* destination, void* unk3, void* unk4) const;

    uint8_t  unk000[0x470];
    uint32_t unk470; // 0x470
};

// Copies this object into the destination: the base part, then the field at 0x470.
Object_1426c02a0* Object_1426c02a0::bnet_BeamUserData_MoveAccessToken(Object_1426c02a0* destination, void* unk3, void* unk4) const
{
    detail_FixedString_ctor_2(destination, this, unk3, unk4, 0);
    destination->unk470 = unk470;
    return destination;
}
}   // namespace f4m_1426c02a0

// @f4 0x1426c02d0
// ?MoveAccessToken@CdpAuthenticationResult@bnet@@QEBA?AVCdpAccessToken@2@XZ
namespace f4m_1426c02e0 {
struct DynBuffer {
    char* pFirst;
    char* pLast;
    char* pEnd;

    DynBuffer() : pFirst(0), pLast(0), pEnd(0) {}
    void Clear() { pLast = pFirst; }
    ~DynBuffer();
};

struct FixedString {
    DynBuffer kDynBuf;
    size_t ulLength;
    char cBuf[1];

    void detail_FixedString_Append_3(const char* apText, size_t aulLen);

    void Clear() {
        ulLength = 0;
        cBuf[0] = 0;
        kDynBuf.Clear();
    }

    FixedString(const FixedString& arOther) : ulLength(0) {
        Clear();
        size_t ulCount = arOther.ulLength;
        if (arOther.kDynBuf.pEnd == arOther.kDynBuf.pFirst) {
            detail_FixedString_Append_3(arOther.cBuf, ulCount);
        } else {
            detail_FixedString_Append_3(arOther.kDynBuf.pFirst, ulCount);
        }
    }
};

struct BnetString {
    FixedString impl;

    BnetString(const BnetString& other) : impl(other.impl) {}
    BnetString bnet_CdpAuthenticationResult_MoveAccessToken() const;
};

BnetString BnetString::bnet_CdpAuthenticationResult_MoveAccessToken() const
{
    return *this;
}
}   // namespace f4m_1426c02e0

// @f4 0x1426c0330
// ?MoveData@?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@QEAA$$QEAV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@XZ
namespace f4m_1426c0340 {
extern "C" {
    void bnet_Callback_DefaultData_2(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk_field_18;
};

void* bnet_Callback_MoveData(TargetObject* self) {
    if (self->flag_10 == 0) {
        bnet_Callback_DefaultData_2(self);
        return (void*)((uint8_t*)self + 0x18);
    }
    return (void*)((uint8_t*)self + 0x18);
}
}   // namespace f4m_1426c0340

// @f4 0x1426c0360
// ?MoveData@?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAA$$QEAV?$UniquePtr@VCdpAuthenticationResult@bnet@@@2@XZ
namespace f4m_1426c0370 {
// src: placeholder name bnet_Callback_MoveData_2 (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_2(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1426c0370

// @f4 0x1426c03d0
// ?MoveUnacceptedDocs@BeamAuthResult@bnet@@QEAA?AV?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@2@XZ
namespace f4m_1426c03e0 {
struct Result
{
    void* unknown000;
    void* unknown008;

    ~Result();
};

struct Object
{
    uint8_t unknown000[0x10];
    Result unknown010;

    Result bnet_BeamAuthResult_MoveUnacceptedDocs();
};

Result Object::bnet_BeamAuthResult_MoveUnacceptedDocs()
{
    Result result;
    result.unknown000 = unknown010.unknown000;
    result.unknown008 = unknown010.unknown008;
    unknown010.unknown000 = 0;
    unknown010.unknown008 = 0;
    return result;
}
}   // namespace f4m_1426c03e0

// @f4 0x1426c0400
// ?MoveUserData@BeamAuthResult@bnet@@QEAA?AV?$UniquePtr@VBeamUserData@bnet@@@2@XZ
namespace f4m_1426c0410 {
struct Pair { void* a; void* b; };
struct Flag { volatile unsigned int value; unsigned long long pad; };
Pair* bnet_BeamAuthResult_MoveUserData(Pair* src, Pair* dst)
{
    Flag flag;
    dst->a = src->a;
    flag.value = 0;
    dst->b = src->b;
    src->a = nullptr;
    src->b = nullptr;
    return dst;
}
}   // namespace f4m_1426c0410

// @f4 0x1426c0430
// ?MoveUserId@BeamUserData@bnet@@QEAA?AV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@XZ
namespace f4m_1426c0440 {
struct Object_1426c0440 {
    char pad00[0x478];
    char member[1];  // 478
};
void detail_FixedString_ctor(void* result, void* member, void* a, void* b, uint32_t c);

// Builds the result from the member at +0x478.
void* bnet_BeamUserData_MoveUserId(Object_1426c0440* object, void* result, void* a, void* b)
{
    detail_FixedString_ctor(result, object->member, a, b, 0);
    return result;
}
}   // namespace f4m_1426c0440

// @f4 0x1426c0460
// ?MoveUsername@BeamUserData@bnet@@QEAA?AV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@XZ
namespace f4m_1426c0470 {
struct Object_1426c0470 {
    char pad00[0x4c0];
    char member[1];  // 4C0
};
void detail_FixedString_ctor_3(void* result, void* member, void* a, void* b, uint32_t c);

// Builds the result from the member at +0x4c0.
void* bnet_BeamUserData_MoveUsername(Object_1426c0470* object, void* result, void* a, void* b)
{
    detail_FixedString_ctor_3(result, object->member, a, b, 0);
    return result;
}
}   // namespace f4m_1426c0470

// @f4 0x1426c13a0
// ?OnSessionLegalListed@AuthenticationFlow@bnet@@IEAAX_K$$QEAV?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@2@W4BNetError@2@AEBVHttpRe
namespace f4m_1426c13b0 {
extern "C" void bnet_AuthenticationFlow_AssignSystem(void* p, void* arg, void* stackArg);

// src: reasoned from the byte pattern; mgr->m_node is an intrusive list head.
struct ListNode {
    void* m_prev;
    void* m_next;
};

struct OtherNode {
    char pad[0x10];
    void* m_a;
    void* m_b;
};

struct Mgr {
    char pad0[0x18];
    OtherNode* m_node;
    char pad1[8];
    void* m_flags;
    char pad2[0x288 - 0x30];
    int m_state;
};

struct Self {
    char pad0[0x148];
    Mgr* m_mgr;
    char pad1[0x174 - 0x150];
    float m_f174;
    float m_f178;
};

__forceinline void swapPtr(void** a, void** b) { void* t = *a; *a = *b; *b = t; }

// src: unknown symbol, bnet_AuthenticationFlow_OnSessionLegalListed (flagged Q9)
void bnet_AuthenticationFlow_OnSessionLegalListed(Self* self, void*, ListNode* list, void* arg, void* stackArg) {
    Mgr* mgr = self->m_mgr;
    int* state = &mgr->m_state;
    if (!arg) {
        self->m_mgr->m_flags = (void*)0x4000000000001ULL;
        OtherNode* node = self->m_mgr->m_node;
        void** pa = &node->m_b;
        void** pb = &list->m_next;
        void** pc = &node->m_a;
        void** pd = &list->m_prev;
        void* tmp = *pa;
        *pa = *pb;
        void* t3 = *pd;
        *pb = tmp;
        void* t4 = *pc;
        *pc = t3;
        void* t5 = *pb;
        *pd = t4;
        if (t5) ((void (*)())t5)();
        list->m_prev = 0;
    } else {
        bnet_AuthenticationFlow_AssignSystem(state, arg, stackArg);
        *state = 1;
        self->m_mgr->m_flags = arg;
    }
    self->m_f174 = self->m_f178 + self->m_f174;
}
}   // namespace f4m_1426c13b0

// @f4 0x1426c1470
// ?OnSessionResumeToken@AuthenticationFlow@bnet@@IEAAX_K$$QEAV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_1426c1480 {
// bnet_AuthenticationFlow_OnSessionResumeToken: 151 bytes.
// Read it with `python3 f4check.py --disasm 0x1426c1480` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`



class DynFixedString_1425ab850;
void detail_FixedString_Append(DynFixedString_1425ab850* apThis, const char* apText, size_t auiLength);   // Append

// src: reasoned name, after its Append (detail_FixedString_Append): text kept in a 40-byte buffer that moves to a heap vector
// once it outgrows it
class DynFixedString_1425ab850
{
public:
    DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& arRhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        size_t uiRhsLength = arRhs.uiLength;
        detail_FixedString_Append(this, arRhs.GetString(), uiRhsLength);
        return *this;
    }

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00
    size_t uiLength;          // +18
    char cBuffer[40];         // +20
};

// Reasoned names: the result record a bnet request fills in, held through a unique pointer.
struct RequestResult_1426c1480
{
    char cHeader[0x15e0];
    DynFixedString_1425ab850 kBody;   // +15E0
};

struct ResultHolder_1426c1480
{
    RequestResult_1426c1480* pResult;
};

class RequestState_1426c1480
{
public:
    virtual ~RequestState_1426c1480();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* GetError();         // slot 3

    char cUnk08[0x18 - 0x08];
    ResultHolder_1426c1480** ppHolder; // +18
    char cUnk20[0x28 - 0x20];
    void* pError;                      // +28
};

class RequestTask_1426c1480
{
public:
    // reasoned name: stores the response body, or the error if none is recorded yet, then advances the timer
    void bnet_AuthenticationFlow_OnSessionResumeToken(void* apUnused, const DynFixedString_1425ab850& arBody, void* apError);

    char cUnk000[0x148];
    RequestState_1426c1480* pState;   // +148
    char cUnk150[0x174 - 0x150];
    float fElapsed;                   // +174
    float fStep;                      // +178
};

// reasoned purpose: response handler of a bnet request task
void RequestTask_1426c1480::bnet_AuthenticationFlow_OnSessionResumeToken(void* apUnused, const DynFixedString_1425ab850& arBody, void* apError)
{
    if (!apError)
    {
        (*pState->ppHolder)->pResult->kBody = arBody;
    }
    else if (!pState->GetError())
    {
        pState->pError = apError;
    }
    fElapsed += fStep;
}
}   // namespace f4m_1426c1480

// @f4 0x1426c1510
// ?ProgressPerTask@?A0x21b8eb39@bnet@@YAMAEBVGlobalInfo@2@PEBVIHttpConnectionProvider@2@@Z
namespace f4m_1426c1520 {
extern "C" void* bnet_GlobalInfo_GetProduct(void* self);

struct Vtbl_1426c1520 {
    virtual bool Query(int type);
};

struct Cls_1426c1520 {
    Vtbl_1426c1520* vtbl;
};

extern "C" float FUN_1426c1510(void* arg, Vtbl_1426c1520* vtbl)
{
    int count = 1;
    for (int i = 0; i < 5; ++i) {
        int type;
        switch (i) {
        case 0: type = 1; break;
        case 1: type = 2; break;
        case 2: type = 8; break;
        case 3: type = 5; break;
        case 4: type = 0xa; break;
        default: type = 0x14; break;
        }
        if (vtbl->Query(type)) {
            ++count;
        }
    }
    if (vtbl->Query(1)) {
        uint8_t* p = static_cast<uint8_t*>(bnet_GlobalInfo_GetProduct(arg));
        if (p[0x588] == 0) {
            --count;
        }
    }
    if (vtbl->Query(8)) {
        ++count;
    }
    return 1.0f / static_cast<float>(count);
}
}   // namespace f4m_1426c1520

// @f4 0x1426c1600
// ?SetCdpAccessToken@InternalUser@bnet@@QEAAX$$QEAVCdpAccessToken@2@@Z
namespace f4m_1426c1610 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xea8];
    unsigned char mea8;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
};

void std_vector_op_assign(Object2*, Object3*);
void detail_FixedString_Append_3(Object2*, void*, void*);

void* bnet_InternalUser_SetCdpAccessToken(Object* apArg1, Object3* apArg2)
{
    Object2* sub = (Object2*)&apArg1->mea8;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* __restrict rax = apArg2->m10;
    void* rbx = apArg2->m0;
    if (rax != rbx)
    {
        std_vector_op_assign(sub, apArg2);
        sub->m18 = apArg2->m18;
    }
    else
    {
        detail_FixedString_Append_3(sub, &apArg2->m20, apArg2->m18);
    }
    apArg2->m18 = 0;
    (&apArg2->m20)[0] = 0;
    apArg2->m8 = apArg2->m0;
    return apArg2->m0;
}
}   // namespace f4m_1426c1610

// @f4 0x1426c1750
// ?reset@?$UniquePtr@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426c1760 {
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
}   // namespace f4m_1426c1760

// @f4 0x1426c1790
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426c17a0 {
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
}   // namespace f4m_1426c17a0

// @f4 0x1426c17d0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@VAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426c17e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c17e0

// @f4 0x1426c1810
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuth
namespace f4m_1426c1820 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c1820

// @f4 0x1426c1850
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426c1860 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_5(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c1860

// @f4 0x1426c1890
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bfa368bfcee47d43a2050e26590ced32>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426c18a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_6(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c18a0

// @f4 0x1426c18d0
// ?reset@?$UniquePtr@VCdpAuthenticationResult@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426c18e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_7(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c18e0

// @f4 0x1426c1910
// ?reset@?$UniquePtr@VListRequiredLegalDocumentsRequest@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426c1920 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_8(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c1920
