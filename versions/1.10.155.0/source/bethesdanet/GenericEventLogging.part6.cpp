#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>
#include <cstring>
#include <cstdint>
#include <vector>
#include <intrin.h>
#include <windows.h>
#include <xmemory>
#include <stdexcept>
#include <utility>

// @f4 0x1426081f0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_142608200 {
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
}   // namespace f4m_142608200

// @f4 0x142608220
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_142608230 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143050568[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText_142608230 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_142608230 {
    size_t status;
    uint64_t state;
    RespText_142608230<0x208> textBuf;
    RespText_142608230<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_142608230 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_142608230 resp;

    CallbackBase_142608230(const CallbackBase_142608230& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_142608230 : CallbackBase_142608230 {
    DerivedCB_142608230(const CallbackBase_142608230& o)
        : CallbackBase_142608230(o)
    {
        vtbl = DAT_143050568;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_142608230 {
    void* cb;

    // src: reasoned name
    CallbackHandle_142608230(const CallbackBase_142608230* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_142608230::CallbackHandle_142608230(const CallbackBase_142608230* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create(this, new (src, a3, a4, 0) DerivedCB_142608230(*src));
}
}   // namespace f4m_142608230

// @f4 0x1426082c0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_1426082d0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143050568[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426082d0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1426082d0 {
    size_t len;
    char text[0x208];

    HdrBuf_1426082d0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1426082d0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1426082d0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1426082d0(const CallbackBase_1426082d0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426082d0 : CallbackBase_1426082d0 {
    HdrBuf_1426082d0 headerBuf;

    DerivedCB_1426082d0(const CallbackBase_1426082d0& o)
        : CallbackBase_1426082d0(o)
    {
        vtbl = DAT_143050568;
    }
};


struct CallbackHandle_1426082d0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426082d0(const CallbackBase_1426082d0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1426082d0::CallbackHandle_1426082d0(const CallbackBase_1426082d0* src, void* a3, void* a4) {
    void* mem = impl_Memory_s_allocator(sizeof(DerivedCB_1426082d0), src, a3, a4, 0);
    DerivedCB_1426082d0* p = mem ? new (mem) DerivedCB_1426082d0(*src) : 0;
    impl_UniquePtrFactory_Create(this, p);
}
}   // namespace f4m_1426082d0

// @f4 0x142608360
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_142608370 {
// The callback handle stores a heap object and the routine that releases it.
// src: vtable names in the constructing caller (bnet::CallbackWrapper<>).
struct VolatileSlot {
    volatile int value;
    char unused[12];
};

struct CallbackHandle {
    void* object;
    void (*release)(CallbackHandle*);

    CallbackHandle(void* anObject);
};

void impl_Memory_Deleter_2(CallbackHandle*);

CallbackHandle::CallbackHandle(void* anObject)
{
    VolatileSlot slot;
    slot.value = 0;
    object = anObject;
    release = &impl_Memory_Deleter_2;
}
}   // namespace f4m_142608370

// @f4 0x142608390
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1426083a0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_1430504c8[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create_2(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426083a0 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1426083a0 {
    size_t status;
    uint64_t state;
    RespText_1426083a0<0x208> textBuf;
    RespText_1426083a0<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1426083a0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1426083a0 resp;

    CallbackBase_1426083a0(const CallbackBase_1426083a0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426083a0 : CallbackBase_1426083a0 {
    DerivedCB_1426083a0(const CallbackBase_1426083a0& o)
        : CallbackBase_1426083a0(o)
    {
        vtbl = DAT_1430504c8;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1426083a0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426083a0(const CallbackBase_1426083a0* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1426083a0::CallbackHandle_1426083a0(const CallbackBase_1426083a0* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create_2(this, new (src, a3, a4, 0) DerivedCB_1426083a0(*src));
}
}   // namespace f4m_1426083a0

// @f4 0x142608430
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_142608440 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_1430504c8[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create_2(void* self, void* cb);
}

template<size_t Cap>
struct RespText_142608440 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_142608440 {
    size_t len;
    char text[0x208];

    HdrBuf_142608440() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_142608440 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_142608440<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_142608440(const CallbackBase_142608440& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_142608440 : CallbackBase_142608440 {
    HdrBuf_142608440 headerBuf;

    DerivedCB_142608440(const CallbackBase_142608440& o)
        : CallbackBase_142608440(o)
    {
        vtbl = DAT_1430504c8;
    }
};


struct CallbackHandle_142608440 {
    void* cb;

    // src: reasoned name
    CallbackHandle_142608440(const CallbackBase_142608440* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_142608440::CallbackHandle_142608440(const CallbackBase_142608440* src, void* a3, void* a4) {
    void* mem = impl_Memory_s_allocator(sizeof(DerivedCB_142608440), src, a3, a4, 0);
    DerivedCB_142608440* p = mem ? new (mem) DerivedCB_142608440(*src) : 0;
    impl_UniquePtrFactory_Create_2(this, p);
}
}   // namespace f4m_142608440

// @f4 0x1426084d0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1426084e0 {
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
}   // namespace f4m_1426084e0

// @f4 0x142608500
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_142608510 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143050668[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create_3(void* self, void* cb);
}

template<size_t Cap>
struct RespText_142608510 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_142608510 {
    size_t status;
    uint64_t state;
    RespText_142608510<0x208> textBuf;
    RespText_142608510<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_142608510 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_142608510 resp;

    CallbackBase_142608510(const CallbackBase_142608510& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_142608510 : CallbackBase_142608510 {
    DerivedCB_142608510(const CallbackBase_142608510& o)
        : CallbackBase_142608510(o)
    {
        vtbl = DAT_143050668;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_142608510 {
    void* cb;

    // src: reasoned name
    CallbackHandle_142608510(const CallbackBase_142608510* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_142608510::CallbackHandle_142608510(const CallbackBase_142608510* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create_3(this, new (src, a3, a4, 0) DerivedCB_142608510(*src));
}
}   // namespace f4m_142608510

// @f4 0x1426085a0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_1426085b0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143050668[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create_3(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1426085b0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1426085b0 {
    size_t len;
    char text[0x208];

    HdrBuf_1426085b0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1426085b0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1426085b0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1426085b0(const CallbackBase_1426085b0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1426085b0 : CallbackBase_1426085b0 {
    HdrBuf_1426085b0 headerBuf;

    DerivedCB_1426085b0(const CallbackBase_1426085b0& o)
        : CallbackBase_1426085b0(o)
    {
        vtbl = DAT_143050668;
    }
};


struct CallbackHandle_1426085b0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1426085b0(const CallbackBase_1426085b0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1426085b0::CallbackHandle_1426085b0(const CallbackBase_1426085b0* src, void* a3, void* a4) {
    void* mem = impl_Memory_s_allocator(sizeof(DerivedCB_1426085b0), src, a3, a4, 0);
    DerivedCB_1426085b0* p = mem ? new (mem) DerivedCB_1426085b0(*src) : 0;
    impl_UniquePtrFactory_Create_3(this, p);
}
}   // namespace f4m_1426085b0

// @f4 0x142608670
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_142608680 {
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
}   // namespace f4m_142608680

// @f4 0x1426086a0
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1426086b0 {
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
}   // namespace f4m_1426086b0

// @f4 0x1426086d0
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1426086e0 {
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
}   // namespace f4m_1426086e0

// @f4 0x142608700
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_142608710 {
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
}   // namespace f4m_142608710

// @f4 0x142608730
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_142608740 {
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
}   // namespace f4m_142608740

// @f4 0x142608760
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_142608770 {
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
}   // namespace f4m_142608770

// @f4 0x142608790
// ??$Log@VEventLoggingLogT@bnet@@@Logger@bnet@@SAXW4LoggerSeverity@1@PEBDZZ
namespace f4m_1426087a0 {
extern unsigned char bnet_EventLoggingLogT_s_isEnabled;
extern int bnet_EventLoggingLogT_s_channel;

void bnet_Logger_Log(int, int, const char*, const char*, void*);

void bnet_Logger_Log_2(int severity, const char* fmt, ...)
{
    if (bnet_EventLoggingLogT_s_isEnabled != 0)
    {
        va_list ap;
        va_start(ap, fmt);
        bnet_Logger_Log(severity, bnet_EventLoggingLogT_s_channel, "EventLogging", fmt, ap);
        va_end(ap);
    }
}
}   // namespace f4m_1426087a0

// @f4 0x1426087d0
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_1426087e0 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_143050568[];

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
    self->vtable = DAT_143050568;
    return self;
}
}   // namespace f4m_1426087e0

// @f4 0x142608820
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_142608830 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_1430504c8[];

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
CallbackObject* bnet_MakeCallback_2(CallbackObject* self, const void* lambda)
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
    self->vtable = DAT_1430504c8;
    return self;
}
}   // namespace f4m_142608830

// @f4 0x142608870
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_142608880 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_143050668[];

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
CallbackObject* bnet_MakeCallback_3(CallbackObject* self, const void* lambda)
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
    self->vtable = DAT_143050668;
    return self;
}
}   // namespace f4m_142608880

// @f4 0x142608c10
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_142608c20 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143050568[];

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
struct HttpResponseCallbackWrapper_761a9567 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_761a9567(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_143050568;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_761a9567* CreateHttpResponseWrapper_761a9567(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_761a9567(*callback);
}
}   // namespace f4m_142608c20

// @f4 0x142608c80
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_142608c90 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_143050568[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_143050568; }

    ResponseCallbackWrapper* impl_Memory_New() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::impl_Memory_New() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_142608c90

// @f4 0x142608d00
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_142608d10 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern const void* DAT_14303b2f8;
extern const void* DAT_1430504c8;

// src: reasoned names for the callback allocation and its captured response state.
namespace bnet
{
    struct CallbackStringAllocator
    {
    };

    struct CallbackResponseString
    {
        CallbackStringAllocator allocator;
        size_t length;
        char text[512];

        void Clear()
        {
            length = 0;
            text[length] = '\0';
        }
    };

    struct CallbackResponseState
    {
        void* response;
        int64_t status;
        CallbackResponseString headers;
        CallbackResponseString body;
        void* context;

        void Reset()
        {
            memset(&response, 0, sizeof(response));
            status = -1;
            headers.Clear();
            body.Clear();
        }
    };

    // src: RTTI for the response callback and its wrapper.
    struct HttpResponseCallback
    {
        const void* vtable;
        void* target;
        bool ownsTarget;

        HttpResponseCallback(const HttpResponseCallback& callback)
            : vtable(&DAT_14303b2f8), target(callback.target), ownsTarget(callback.ownsTarget)
        {
        }
    };

    struct HttpResponseCallbackWrapper : HttpResponseCallback
    {
        CallbackResponseState responseState;

        static void* operator new(size_t size) throw()
        {
            return impl_Memory_s_allocator(size);
        }

        explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
            : HttpResponseCallback(callback)
        {
            responseState.Reset();
            vtable = &DAT_1430504c8;
        }
    };
}

// src: reasoned name for an allocating callback copy.
bnet::HttpResponseCallback* impl_Memory_New_2(const bnet::HttpResponseCallback* callback)
{
    return new bnet::HttpResponseCallbackWrapper(*callback);
}
}   // namespace f4m_142608d10

// @f4 0x142608d70
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_142608d80 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_1430504c8[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_1430504c8; }

    ResponseCallbackWrapper* impl_Memory_New_3() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::impl_Memory_New_3() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_142608d80

// @f4 0x142608df0
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_142608e00 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143050668[];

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
struct HttpResponseCallbackWrapper_cb01a838 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_cb01a838(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_143050668;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_cb01a838* CreateHttpResponseWrapper_cb01a838(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_cb01a838(*callback);
}
}   // namespace f4m_142608e00

// @f4 0x142608e60
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_142608e70 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_143050668[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_143050668; }

    ResponseCallbackWrapper* impl_Memory_New_4() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::impl_Memory_New_4() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_142608e70

// @f4 0x142608ee0
// ??$New@VCollectErrorRequest@?A0xf7e204e1@EventLog@bnet@@VGlobalInfo@4@AEB_KAEBQEBDAEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@4@@Memory@_impl@bnet@@SAPEAVCollectErrorRequest@?A0xf
namespace f4m_142608ef0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14260b1f0 { public: _FUN_14260b1f0(void*,void*,void*,void*,void*); };
_FUN_14260b1f0* FUN_142608ee0(void* first,void* const& second,void* const& third,void* const& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x23628)) _FUN_14260b1f0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142608ef0

// @f4 0x142608f70
// ??$New@VCollectLogBatchRequest@?A0xf7e204e1@EventLog@bnet@@VGlobalInfo@4@AEB_KAEBQEBDAEAW4Environment@EventLogType@4@AEAV?$ArrayView@UEvent@EventLog@bnet@@@4@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResp
namespace f4m_142608f80 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);
namespace FUN_14260b3a0 {
struct Stack16 { __m128 m; };
struct Obj { Obj(void* a1, void* a2, void* a3, unsigned int a4, FUN_14260b3a0::Stack16* s, void* a6); };
}
// FUN_142608f70: allocate a 0x23628-byte object, copy a 16-byte stack record, construct in place. src: reasoned
void* FUN_142608f70(void* a1, void** a2, void** a3, unsigned int* a4, void const* a5, void* a6)
{
    FUN_14260b3a0::Stack16 s;
    return new (impl_Memory_s_allocator(0x23628)) FUN_14260b3a0::Obj(
        a1, *a2, *a3, *a4, (memcpy(&s, a5, 16), &s), a6);
}
}   // namespace f4m_142608f80

// @f4 0x142609010
// ??$New@VCollectLogRequest@?A0xf7e204e1@EventLog@bnet@@VGlobalInfo@4@AEB_KAEBQEBDAEAPEBDAEAW4Environment@EventLogType@4@AEAPEBDAEAPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@4@@Memory
namespace f4m_142609020 {
extern "C" { extern void* const impl_Memory_s_allocator; }
namespace FUN_14260b5e0 {
struct Obj { Obj(void*, void*, void*, void*, unsigned, void*, void*, void*); };
}
void* FUN_142609010(void* a1, void* a2, void* a3, void* a4,
                    void* a5, void* a6, void* a7, void* a8)
{
    void* mem = ((void* (*)(unsigned long long))impl_Memory_s_allocator)(0x23628);
    return ::new (mem) FUN_14260b5e0::Obj(a1, *(void**)a2, *(void**)a3, *(void**)a4,
            *(unsigned*)a5, *(void**)a6, *(void**)a7, a8);
}
}   // namespace f4m_142609020

// @f4 0x1426091a0
// ??$PlacementNew@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@2
namespace f4m_1426091b0 {
void* operator new(size_t, void* p) throw() { return p; }
void operator delete(void*, void*) throw();

namespace bnet {

struct FixedStringW48
{
    uint64_t data[16];

    FixedStringW48(FixedStringW48&& source);
    ~FixedStringW48();
};

struct FixedStringW4048
{
    uint64_t data[16];

    FixedStringW4048(FixedStringW4048&& source);
    ~FixedStringW4048();
};

}

struct FieldA_1426091b0
{
    bnet::FixedStringW48 str;

    FieldA_1426091b0(FieldA_1426091b0&& source)
        : str(static_cast<bnet::FixedStringW48&&>(source.str))
    {
    }
};

struct FieldB_1426091b0
{
    bnet::FixedStringW4048 str;

    FieldB_1426091b0(FieldB_1426091b0&& source)
        : str(static_cast<bnet::FixedStringW4048&&>(source.str))
    {
    }
};

struct Object_1426091b0
{
    FieldA_1426091b0 fieldA;
    FieldB_1426091b0 fieldB;

    Object_1426091b0(Object_1426091b0&& source)
        : fieldA(static_cast<FieldA_1426091b0&&>(source.fieldA)),
          fieldB(static_cast<FieldB_1426091b0&&>(source.fieldB))
    {
    }
};

// src: PDB 1.10.155 bnet::_impl::Memory::PlacementNew<bnet::HttpHeader<...>, bnet::HttpHeader<...>>
Object_1426091b0* impl_Memory_PlacementNew(Object_1426091b0* destination, Object_1426091b0* source)
{
    return new (destination) Object_1426091b0(static_cast<Object_1426091b0&&>(*source));
}
}   // namespace f4m_1426091b0

// @f4 0x142609220
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@
namespace f4m_142609230 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_142609230 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_142609230;

Owner bnet_UniquePtr_StaticCast(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace f4m_142609230

// @f4 0x142609250
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@
namespace f4m_142609260 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_142609260

// @f4 0x142609280
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@
namespace f4m_142609290 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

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

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    return bnet::UniquePtr<bnet::TargetObject>(bnet::UniquePtr<bnet::TargetObject>(ptr.Release(), newDeleter));
}
}   // namespace f4m_142609290

// @f4 0x1426092b0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@
namespace f4m_1426092c0 {
struct Request1426092c0;
// The completion callback.
void impl_Memory_Deleter_5(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_2(Request1426092c0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426092c0 {
    Request1426092c0* impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_5 as its callback.
Request1426092c0* Request1426092c0::impl_UniquePtrFactory_StaticCast_2(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_2(this, name, impl_Memory_Deleter_5, context, 0);
    return this;
}
}   // namespace f4m_1426092c0

// @f4 0x1426092e0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@
namespace f4m_1426092f0 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1426092f0 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1426092f0;

Owner bnet_UniquePtr_StaticCast_3(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace f4m_1426092f0

// @f4 0x142609310
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@
namespace f4m_142609320 {
struct Request142609320;
// The completion callback.
void impl_Memory_Deleter_5(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_3(Request142609320* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142609320 {
    Request142609320* impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_5 as its callback.
Request142609320* Request142609320::impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_3(this, name, impl_Memory_Deleter_5, context, 0);
    return this;
}
}   // namespace f4m_142609320

// @f4 0x142609750
// ??$_Fn@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_impl@bnet@@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@3@V43@@_Al
namespace f4m_142609760 {
// src: reasoned name unknown; kept as the placeholder.
// Copy-constructs a two-part element in place (the element construct step of a container).

struct Half142609760;

void detail_FixedString_ctor(Half142609760* apDst, const Half142609760* apSrc);   // copies the first half
void detail_FixedString_ctor_2(Half142609760* apDst, const Half142609760* apSrc);   // copies the second half

struct Half142609760
{
    uint8_t data[0x80];
};

struct First142609760 : Half142609760
{
    ~First142609760();
    First142609760(const First142609760& other) { detail_FixedString_ctor(this, &other); }
};

struct Second142609760 : Half142609760
{
    Second142609760(const Second142609760& other) { detail_FixedString_ctor_2(this, &other); }
};

struct Pair142609760
{
    First142609760 first;
    Second142609760 second;
};

void std_Alloc_construct_Fn(void* apAlloc, void* apUnused, Pair142609760* apPtr, const Pair142609760& arValue)
{
    ::new ((void*)apPtr) Pair142609760(arValue);
}
}   // namespace f4m_142609760

// @f4 0x1426097f0
// ??$_Insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@_W@std@@@std@@@std@@@std@@@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@QEAAXV?$_Vector_const_iterator@V?$_Vector_val
namespace f4m_142609800 {
// src: reasoned - VC11 std::vector<2-byte element>::_Insert(where, first, last, forward_iterator_tag)
typedef unsigned short Elem2;            // src: reasoned (2-byte scalar element)
struct Elem2Alloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Elem2*&, Elem2*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct Elem2Iter { Elem2* ptr; };   // src: reasoned (vector iterator)
struct Elem2Vector { Elem2* first; Elem2* last; Elem2* end; };
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);
Elem2* std_Uninit_move(Elem2* first, Elem2* last, Elem2* dest, Elem2Alloc& al, Elem2* valType, ScalarPtrTag tag);
Elem2* std_Uninit_copy(Elem2Iter first, Elem2Iter last, Elem2* dest, Elem2Alloc& al, ScalarPtrTag tag);
void std_Rotate(Elem2* first, Elem2* mid, Elem2* last, long long* dist, Elem2* valType);
inline void Rotate(Elem2* first, Elem2* mid, Elem2* last) { if (first != mid && mid != last) std_Rotate(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert(Elem2Vector* self, Elem2Iter where, Elem2Iter first, Elem2Iter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x7fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x7fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Elem2* newvec = (Elem2*)impl_Memory_s_allocator(capacity * sizeof(Elem2));
    Elem2* ptr = newvec;
    try
    {
      Elem2Alloc al;
      ptr = std_Uninit_move(self->first, where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = std_Uninit_copy(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move(where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      DAT_1465a34c0(self->first);
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    Elem2Alloc al;
    std_Uninit_copy(first, last, self->last, al, PtrCat(first.ptr, self->last));
    Rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_142609800

// @f4 0x1426099e0
// ??$_Move@PEA_WPEA_W@std@@YAPEA_WPEA_W00@Z
namespace f4m_1426099f0 {
uint16_t* std_Move(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}
}   // namespace f4m_1426099f0

// @f4 0x142609a20
// ??$_Move@PEA_WPEA_W@std@@YAPEA_WPEA_W00U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_142609a30 {
uint16_t* std_Move_2(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}
}   // namespace f4m_142609a30

// @f4 0x142609aa0
// ??$_Rotate@PEA_W@std@@YAXPEA_W00Urandom_access_iterator_tag@0@@Z
namespace f4m_142609ab0 {
void std_Rotate(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_2(void* apA, void* apB, void* apC)
{
	std_Rotate(apA, apB, apC, 0, 0);
}
}   // namespace f4m_142609ab0

// @f4 0x142609ac0
// ??$_Rotate@PEA_W_J_W@std@@YAXPEA_W00PEA_J0@Z
namespace f4m_142609ad0 {
// std::_Rotate<wchar_t*,__int64,wchar_t>  // src: modding community (Buffout 4 PDB)
template void std::_Rotate<wchar_t*, __int64, wchar_t>(wchar_t*, wchar_t*, wchar_t*, __int64*, wchar_t*);
}   // namespace f4m_142609ad0

// @f4 0x142609b80
// ??$_Ucopy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@_W@std@@@std@@@std@@@std@@@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@IEAAPEA_WV?$move_iterator@V?$_Vector_iterator@
namespace f4m_142609b90 {
struct ByteIterator142609b90
{
	const char* m_ptr;
};

struct NonscalarTag142609b90
{
};

struct ByteAllocator142609b90
{
	ByteAllocator142609b90() {}
	ByteAllocator142609b90(const ByteAllocator142609b90&) {}
};

char* std_Uninit_copy(ByteIterator142609b90 a_first, ByteIterator142609b90 a_last, char* a_dest, ByteAllocator142609b90& a_allocator, NonscalarTag142609b90 a_tag);

inline NonscalarTag142609b90 PtrCat142609b90(ByteIterator142609b90&, char*&)
{
	NonscalarTag142609b90 tag;
	return tag;
}

inline char* UninitializedCopy142609b90(ByteIterator142609b90 a_first, ByteIterator142609b90 a_last, char* a_dest, ByteAllocator142609b90& a_allocator)
{
	return std_Uninit_copy(a_first, a_last, a_dest, a_allocator, PtrCat142609b90(a_first, a_dest));
}

struct ByteVector142609b90
{
	ByteAllocator142609b90 GetAllocator() const { return ByteAllocator142609b90(); }

	char* std_vector_Ucopy(ByteIterator142609b90 a_first, ByteIterator142609b90 a_last, char* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator, using the non-scalar path.
char* ByteVector142609b90::std_vector_Ucopy(ByteIterator142609b90 a_first, ByteIterator142609b90 a_last, char* a_dest)
{
	ByteAllocator142609b90 allocator(GetAllocator());
	return UninitializedCopy142609b90(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_142609b90

// @f4 0x142609bc0
// ??$_Umove@PEAPEB_W@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@IEAAPEAPEB_WPEAPEB_W00@Z
namespace f4m_142609bd0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move_2(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_142609bd0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_142609bd0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move_2(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609bd0

// @f4 0x142609bf0
// ??$_Umove@PEAV?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V
namespace f4m_142609c00 {
struct Tag
{
};
void std_Uninit_move_3(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_3(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142609c00

// @f4 0x142609c30
// ??$_Umove@PEA_W@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@IEAAPEA_WPEA_W00@Z
namespace f4m_142609c40 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_142609c40
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_142609c40::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609c40

// @f4 0x142609c70
// ??$_Uninit_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@_W@std@@@std@@@std@@@std@@PEA_WV?$StdAllocator@_W@_impl@bnet@@@std@@YAPEA_WV?$move_iterator@V?$_Vector_iterator@V?$
namespace f4m_142609c80 {
uint16_t* std_Uninit_copy(uint16_t* begin, uint16_t* end, uint16_t* out)
{
    try
    {
        for (; begin != end; ++begin)
        {
            if (out)
                *out = *begin;
            ++out;
        }
        return out;
    }
    catch (...)
    {
        if (begin)
            throw;
        throw;
    }
}
}   // namespace f4m_142609c80

// @f4 0x142609cb0
// ??$_Uninit_def_fill_n@PEA_W_KV?$StdAllocator@_W@_impl@bnet@@_W@std@@YAXPEA_W_KAEAU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_142609cc0 {
// Zero each word in the buffer while the count remains, tolerating a null pointer.
void std_Uninit_def_fill_n(uint16_t* buffer, size_t count)
{
    try {
        for (; count; --count, ++buffer) {
            if (buffer) *buffer = 0;
        }
    } catch (...) {
        throw;
    }
}
}   // namespace f4m_142609cc0

// @f4 0x142609ce0
// ??$_Uninit_def_fill_n@PEA_W_KV?$StdAllocator@_W@_impl@bnet@@_W@std@@YAXPEA_W_KAEAU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@0@0U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_142609cf0 {
// The tag that picks the non-scalar form of the fill.
struct NonscalarTag
{
};

void std_Uninit_def_fill_n(void* a_first, size_t a_count, void* a_value, void* a_type, NonscalarTag a_tag);

// The short form of the default fill std_Uninit_def_fill_n: no value type given, the non-scalar form.
void std_Uninit_def_fill_n_2(void* a_first, size_t a_count, void* a_value)
{
	std_Uninit_def_fill_n(a_first, a_count, a_value, 0, NonscalarTag());
}
}   // namespace f4m_142609cf0

// @f4 0x142609d00
// ??$_Uninit_move@PEAPEB_WPEAPEB_WV?$StdAllocator@PEB_W@_impl@bnet@@PEB_W@std@@YAPEAPEB_WPEAPEB_W00AEAU?$_Wrap_alloc@V?$StdAllocator@PEB_W@_impl@bnet@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_142609d10 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_2(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_142609d10

// @f4 0x142609d40
// ??$_Uninit_move@PEAPEB_WPEAPEB_WV?$StdAllocator@PEB_W@_impl@bnet@@PEB_W@std@@YAPEAPEB_WPEAPEB_W00AEAU?$_Wrap_alloc@V?$StdAllocator@PEB_W@_impl@bnet@@@0@0U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_142609d50 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move_2(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142609d50(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_2(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609d50

// @f4 0x142609d60
// ??$_Uninit_move@PEAV?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@PEAV12@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet
namespace f4m_142609d70 {
// std::_Uninit_move<T*, T*, _Wrap_alloc<bnet::_impl::StdAllocator<T>>, T> (src: STL <xmemory>, VS2012) for a 0x2040-byte
// Bethesda.net record made of two wide FixedString buffers (layout reasoned from the two member move constructors it
// calls, which empty their source): move-constructs [first, last) into raw storage at dest, as a vector grows.

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
        void destroy(T* p);
    };

    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, wide, reduced)
    template <unsigned int N>
    class FixedWString
    {
    public:
        FixedWString(FixedWString&& other);

        ~FixedWString()
        {
            if (m_begin)
            {
                DAT_1465a34c0(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        wchar_t* m_begin;      // 00 heap text once it no longer fits m_local
        wchar_t* m_end;        // 08
        wchar_t* m_capacity;   // 10
        size_t m_length;       // 18
        wchar_t m_local[N];    // 20
    };
}
}

// The two buffers' move constructors (not inlined in the game).
void detail_FixedString_ctor(bnet::_impl::FixedWString<48>* self, bnet::_impl::FixedWString<48>* other);
void detail_FixedString_ctor_2(bnet::_impl::FixedWString<4048>* self, bnet::_impl::FixedWString<4048>* other);

namespace bnet
{
namespace _impl
{
    template <>
    inline FixedWString<48>::FixedWString(FixedWString&& other)
    {
        detail_FixedString_ctor(this, &other);
    }

    template <>
    inline FixedWString<4048>::FixedWString(FixedWString&& other)
    {
        detail_FixedString_ctor_2(this, &other);
    }
}

    // A name/value pair of wide strings (reasoned name).
    class WideStringPair
    {
    public:
        WideStringPair(WideStringPair&& other)
            : m_name(static_cast<_impl::FixedWString<48>&&>(other.m_name)),
              m_value(static_cast<_impl::FixedWString<4048>&&>(other.m_value))
        {
        }

        _impl::FixedWString<48> m_name;      // 0000
        _impl::FixedWString<4048> m_value;   // 0080
    };
}

// The allocator's destroy for this record: runs the destructor, freeing the value buffer, then the name (not inlined in
// the game). The catch handler of the move loop calls it for every record already built.
void FUN_14260a120(bnet::_impl::StdAllocator<bnet::WideStringPair>* self, bnet::WideStringPair* p);

namespace bnet
{
namespace _impl
{
    template <>
    inline void StdAllocator<WideStringPair>::destroy(WideStringPair* p)
    {
        FUN_14260a120(this, p);
    }
}
}

template bnet::WideStringPair* std::_Uninit_move<bnet::WideStringPair*, bnet::WideStringPair*,
    bnet::_impl::StdAllocator<bnet::WideStringPair>, bnet::WideStringPair>(
    bnet::WideStringPair*, bnet::WideStringPair*, bnet::WideStringPair*,
    std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::WideStringPair> >&, bnet::WideStringPair*,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_142609d70

// @f4 0x142609de0
// ??$_Uninit_move@PEA_WPEA_WV?$StdAllocator@_W@_impl@bnet@@_W@std@@YAPEA_WPEA_W00AEAU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@0@0U_Nonscalar_ptr_iterator_tag@0@@Z
namespace f4m_142609df0 {
unsigned short* std_Uninit_move(unsigned short* first, unsigned short* last, unsigned short* dest)
{
    unsigned short* next = dest;
    try {
        for (; first != last; ++next, ++first)
            ::new ((void*)next) unsigned short(*first);
    } catch (...) {
        throw;
    }
    return next;
}
}   // namespace f4m_142609df0

// @f4 0x142609e20
// ??$_Uninit_move@PEA_WPEA_WV?$StdAllocator@_W@_impl@bnet@@_W@std@@YAPEA_WPEA_W00AEAU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@0@0U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_142609e30 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142609e30(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609e30

// @f4 0x142609e40
// ??$_Uninitialized_copy@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@_W@std@@@std@@@std@@@std@@PEA_WU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@2@@std@@YAPEA_WV?$move_iterato
namespace f4m_142609e50 {
struct Tag
{
};
void std_Uninit_copy(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_142609e50

// @f4 0x142609e60
// ??$_Uninitialized_default_fill_n@PEA_W_KU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@std@@@std@@YAXPEA_W_KAEAU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@0@@Z
namespace f4m_142609e70 {
struct Tag
{
};
void std_Uninit_def_fill_n(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninitialized_default_fill_n(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_142609e70

// @f4 0x142609e80
// ??$_Uninitialized_move@PEAPEB_WPEAPEB_WU?$_Wrap_alloc@V?$StdAllocator@PEB_W@_impl@bnet@@@std@@@std@@YAPEAPEB_WPEAPEB_W00AEAU?$_Wrap_alloc@V?$StdAllocator@PEB_W@_impl@bnet@@@0@@Z
namespace f4m_142609e90 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move_2(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142609e90(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_2(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609e90

// @f4 0x142609ea0
// ??$_Uninitialized_move@PEAV?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetStrin
namespace f4m_142609eb0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move_3 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142609eb0 {
};

void std_Uninit_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142609eb0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142609eb0 tag;
    std_Uninit_move_3(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142609eb0

// @f4 0x142609ec0
// ??$_Uninitialized_move@PEA_WPEA_WU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@std@@@std@@YAPEA_WPEA_W00AEAU?$_Wrap_alloc@V?$StdAllocator@_W@_impl@bnet@@@0@@Z
namespace f4m_142609ed0 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142609ed0(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609ed0

// @f4 0x142609f50
// ??$assign@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@_W@std@@@std@@@std@@@std@@@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@QEAAXV?$move_iterator@V?$_Vector_iterator@V?$_
#pragma push_macro("PRE")
namespace f4m_142609f60 {
// src: PDB 1.10.155 0x142609f60 std::vector<wchar_t,bnet::_impl::StdAllocator<wchar_t> >::assign<move_iterator>
struct Vec
{
    void* begin;
    void* finish;
    void* end;
};
struct FwdTag
{
};
struct Iter
{
    void* ptr;
};
extern "C" void std_vector_Insert(Vec*, void*, Iter, Iter, FwdTag);
#define PRE unsigned __int64 raw = *(unsigned __int64*)&first; FwdTag tag = (FwdTag&)raw;
struct Holder { void* p; };
void std_vector_assign(Vec* self, Iter first, Iter last)
{
    PRE
    Holder h; h.p = self->begin;
    self->finish = h.p;
    std_vector_Insert(self, h.p, first, last, tag);
}
}   // namespace f4m_142609f60
#pragma pop_macro("PRE")

// @f4 0x142609fe0
// ??$construct@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V12@@?$_Wrap_alloc@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2
namespace f4m_142609ff0 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void detail_FixedString_ctor(void* self, const void* other); // copy-constructs the base part
void detail_FixedString_ctor_2(void* self, const void* other);  // copy-constructs the member

struct Base_142610040
{
    char data[0x80];
    Base_142610040(const Base_142610040& other) { detail_FixedString_ctor(this, &other); }
    ~Base_142610040();
};

struct Member_142610040
{
    void* data[2];
    Member_142610040(const Member_142610040& other) { detail_FixedString_ctor_2(this, &other); }
    ~Member_142610040();
};

struct Value_142610040 : Base_142610040
{
    Member_142610040 member;
    Value_142610040(const Value_142610040& other) : Base_142610040(other), member(other.member)
    {
    }
};

struct Allocator_142610040
{
    void std_Wrap_alloc_construct(Value_142610040* p, const Value_142610040& value);
};

void Allocator_142610040::std_Wrap_alloc_construct(Value_142610040* p, const Value_142610040& value)
{
    ::new ((void*)p) Value_142610040(value);
}
}   // namespace f4m_142609ff0

// @f4 0x14260a040
// ??$construct@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V12@@?$allocator_traits@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00
namespace f4m_14260a050 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void detail_FixedString_ctor(void* self, const void* other); // copy-constructs the base part
void detail_FixedString_ctor_2(void* self, const void* other);  // copy-constructs the member

struct Base_142610040
{
    char data[0x80];
    Base_142610040(const Base_142610040& other) { detail_FixedString_ctor(this, &other); }
    ~Base_142610040();
};

struct Member_142610040
{
    void* data[2];
    Member_142610040(const Member_142610040& other) { detail_FixedString_ctor_2(this, &other); }
    ~Member_142610040();
};

struct Value_142610040 : Base_142610040
{
    Member_142610040 member;
    Value_142610040(const Value_142610040& other) : Base_142610040(other), member(other.member)
    {
    }
};

struct Allocator_142610040
{
    void std_allocator_traits_construct(Value_142610040* p, const Value_142610040& value);
};

void Allocator_142610040::std_allocator_traits_construct(Value_142610040* p, const Value_142610040& value)
{
    ::new ((void*)p) Value_142610040(value);
}
}   // namespace f4m_14260a050

// @f4 0x14260a350
// ??$insert@V?$move_iterator@V?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@_W@std@@@std@@@std@@@std@@@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@QEAA?AV?$_Vector_iterator@V?$_Vector_val@U?$_S
namespace f4m_14260a360 {
struct InsertTag_14260a360
{
};

struct WideIterator_14260a360
{
	wchar_t* m_ptr;
	WideIterator_14260a360(wchar_t* a_ptr) : m_ptr(a_ptr) {}
};

struct MoveIterator_14260a360
{
	wchar_t* m_current;
};

struct WideVector_14260a360
{
	wchar_t* m_first;
	wchar_t* m_last;
	wchar_t* m_end;

	void std_vector_Insert(WideIterator_14260a360 a_where, MoveIterator_14260a360 a_first, MoveIterator_14260a360 a_last, InsertTag_14260a360 a_tag);
	WideIterator_14260a360 std_vector_insert(WideIterator_14260a360 a_where, MoveIterator_14260a360 a_first, MoveIterator_14260a360 a_last);
};

WideIterator_14260a360 WideVector_14260a360::std_vector_insert(WideIterator_14260a360 a_where, MoveIterator_14260a360 a_first, MoveIterator_14260a360 a_last)
{
	unsigned long long offset = a_where.m_ptr - m_first;
	InsertTag_14260a360 tag;
	std_vector_Insert(a_where, a_first, a_last, tag);
	return WideIterator_14260a360(m_first + offset);
}
}   // namespace f4m_14260a360

// @f4 0x14260a4f0
// ??$rotate@PEA_W@std@@YAPEA_WPEA_W00@Z
namespace f4m_14260a500 {
uint64_t std_Rotate(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t std_rotate(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == arg2)) {
        if (!(arg2 == arg3)) {
            std_Rotate(arg1, arg2, arg3, 0, 0);
        }
    }
    return arg1 + (static_cast<uint64_t>((static_cast<int64_t>((arg3 - arg2)) >> 1)) * 2);
}
}   // namespace f4m_14260a500

// @f4 0x14260a540
// ??$str@V?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_14260a550 {
extern void bnet_JsonSubString_CopyTo(void);

int64_t bnet_JsonSubString_str(uint64_t argument1,int64_t argument2)
{
  uint64_t *length = (uint64_t *)(argument2 + 8);
  *length = 0;
  int64_t result = argument2;
  *(uint8_t *)(argument2 + 0x10) = 0;
  bnet_JsonSubString_CopyTo();
  return result;
}
}   // namespace f4m_14260a550

// @f4 0x14260a820
// ??0?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_14260a830 {
extern "C" void detail_FixedString_Append(void* dst, const char* src, void* ptr);

struct _Base_14260a830 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_14260a830 : _Base_14260a830 {
    char buf[8];

    _MoveObj_14260a830* MoveConstruct_14260a830(_MoveObj_14260a830* rhs);
};

// Move-constructs by zeroing destination, transferring payload via detail_FixedString_Append, and clearing source.
// src: reasoned name
_MoveObj_14260a830* _MoveObj_14260a830::MoveConstruct_14260a830(_MoveObj_14260a830* rhs) {
    ptr = 0;
    buf[0] = 0;
    detail_FixedString_Append(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_14260a830

// @f4 0x14260a880
// ??0?$FixedString@$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_14260a890 {
void detail_FixedString_ctor_3(void* apThis);

void* impl_FixedString_ctor(void* apThis)
{
	detail_FixedString_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_14260a890

// @f4 0x14260a8c0
// ??0?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_14260a8d0 {
// src: PC_PDB_2019 0x14260a8d0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14260a8d0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14260a8d0();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_14260a8d0::FixedVectorImpl2_14260a8d0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_14260a8d0

// @f4 0x14260a900
// ??0?$FixedString@$0JG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_14260a910 {
// src: PC_PDB_2019 0x14260a910
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14260a910 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14260a910();
};

void detail_FixedString_Append_3(void* apThis);

FixedVectorImpl2_14260a910::FixedVectorImpl2_14260a910()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_3(this);
}
}   // namespace f4m_14260a910

// @f4 0x14260a940
// ??0?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_14260a950 {
extern "C" void detail_FixedString_Append(void* dst, const char* src, void* ptr);

struct _Base_14260a950 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_14260a950 : _Base_14260a950 {
    char buf[8];

    _MoveObj_14260a950* MoveConstruct_14260a950(_MoveObj_14260a950* rhs);
};

// Move-constructs by zeroing destination, transferring payload via detail_FixedString_Append, and clearing source.
// src: reasoned name
_MoveObj_14260a950* _MoveObj_14260a950::MoveConstruct_14260a950(_MoveObj_14260a950* rhs) {
    ptr = 0;
    buf[0] = 0;
    detail_FixedString_Append(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_14260a950

// @f4 0x14260a9a0
// ??0?$FixedString@D$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_14260a9b0 {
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

class FixedStringMove_14260a9b0;
extern void detail_FixedString_Append_4(FixedStringMove_14260a9b0* self, const char* s, size_t n);

class FixedStringMove_14260a9b0 {
public:
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[33];

    FixedStringMove_14260a9b0(FixedStringMove_14260a9b0&& other);
    FixedStringMove_14260a9b0() : heap(), len(0) {}
};

// detail_FixedString_ctor_3 is the move constructor of the 32-character fixed string.
FixedStringMove_14260a9b0::FixedStringMove_14260a9b0(FixedStringMove_14260a9b0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        detail_FixedString_Append_4(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_14260a9b0

// @f4 0x14260aa50
// ??0?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_14260aa60 {
// src: PC_PDB_2019 0x14260aa60
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14260aa60 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14260aa60();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_14260aa60::FixedVectorImpl2_14260aa60()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_14260aa60

// @f4 0x14260aa90
// ??0?$FixedString@D$0JG@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_14260aaa0 {
// src: PC_PDB_2019 0x14260aaa0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14260aaa0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14260aaa0();
};

void detail_FixedString_Append_3(void* apThis);

FixedVectorImpl2_14260aaa0::FixedVectorImpl2_14260aaa0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_3(this);
}
}   // namespace f4m_14260aaa0

// @f4 0x14260aad0
// ??0?$FixedString@_W$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_14260aae0 {
void std_vector_op_assign(void* dst, void* src);
void detail_FixedString_Append_5(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW48 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[48];

    FixedStringW48(FixedStringW48&& other);
};

FixedStringW48::FixedStringW48(FixedStringW48&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_op_assign(this, &other);
        length = other.length;
    } else {
        detail_FixedString_Append_5(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace f4m_14260aae0

// @f4 0x14260ab60
// ??0?$FixedString@_W$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEB_W@Z
namespace f4m_14260ab70 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

struct WideFixedString_14260ab70;
void detail_FixedString_Append_6(WideFixedString_14260ab70* self, const wchar_t* ptr);

struct WideFixedString_14260ab70
{
    WideFixedString_14260ab70(const wchar_t* ptr);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

WideFixedString_14260ab70::WideFixedString_14260ab70(const wchar_t* ptr) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    detail_FixedString_Append_6(this, ptr);
}

}   // namespace f4m_14260ab70

// @f4 0x14260ac10
// ??0?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_14260ac20 {
void std_vector_op_assign(void* dst, void* src);
void detail_FixedString_Append_7(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW4048 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[4048];

    FixedStringW4048(FixedStringW4048&& other);
};

FixedStringW4048::FixedStringW4048(FixedStringW4048&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_op_assign(this, &other);
        length = other.length;
    } else {
        detail_FixedString_Append_7(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace f4m_14260ac20

// @f4 0x14260acc0
// ??0?$FixedWString@$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_14260acd0 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedWString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14260acd0

// @f4 0x14260ace0
// ??0?$FixedWString@$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEB_W@Z
namespace f4m_14260acf0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

struct WideFixedString_14260acf0;
void detail_FixedString_Append_6(WideFixedString_14260acf0* self, const wchar_t* ptr);

struct WideFixedString_14260acf0
{
    WideFixedString_14260acf0(const wchar_t* ptr);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

WideFixedString_14260acf0::WideFixedString_14260acf0(const wchar_t* ptr) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    detail_FixedString_Append_6(this, ptr);
}

}   // namespace f4m_14260acf0

// @f4 0x14260ad70
// ??0?$FixedWString@$0JG@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_14260ad80 {
// src: reasoned name (the wide-character fixed string constructor)
//
// A wide-character string with a 149-character inline buffer. The storage base owns the heap
// buffer a long string allocates, so its destructor is non-trivial.
// The heap block, its length and the local buffer.
class WideStringStorage
{
public:
    WideStringStorage()
    {
        memset(this, 0, offsetof(WideStringStorage, macBuffer));
        macBuffer[0] = 0;
        mpEnd = mpData;
    }
    ~WideStringStorage();

    wchar_t* mpData;         // 00
    wchar_t* mpEnd;          // 08
    wchar_t* mpCapacity;     // 10
    size_t   muiSize;        // 18
    wchar_t  macBuffer[150]; // 20
};

class WideString : public WideStringStorage
{
public:
    WideString(const char* apText);
};

size_t impl_StringUtil_CodePointLength(const char* apText);
void impl_FixedWString_Set(WideString* apString, const char* apText, size_t auiLength);

WideString::WideString(const char* apText)
{
    impl_FixedWString_Set(this, apText, impl_StringUtil_CodePointLength(apText) + 1);
}
}   // namespace f4m_14260ad80

// @f4 0x14260add0
// ??0?$FixedWString@$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_14260ade0 {
void detail_FixedString_ctor_2(void* apThis);

void* impl_FixedWString_ctor_2(void* apThis)
{
	detail_FixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_14260ade0

// @f4 0x14260ae10
// ??0?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14260ae20 {
// The base part and the member's copy constructors are not bound to names yet: called by placeholder.
struct CopyBase;
struct CopyMember;
void detail_FixedString_ctor(CopyBase* apThis, const CopyBase* apOther);
void detail_FixedString_ctor_2(CopyMember* apThis, const CopyMember* apOther);

// The first 0x80 bytes of the object (copied by its own copy constructor).
struct CopyBase {
    CopyBase(const CopyBase& arOther) { detail_FixedString_ctor(this, &arOther); }
    ~CopyBase();

    uint64_t uiData[16];
};

// The member at +0x80 (copied by its own copy constructor).
struct CopyMember {
    CopyMember(const CopyMember& arOther) { detail_FixedString_ctor_2(this, &arOther); }
    ~CopyMember();

    uint64_t uiData;
};

namespace bnet_HttpHeader_ctor {

class CopyPair : public CopyBase {
public:
    CopyPair(const CopyPair& arOther);

    CopyMember kMember;   // 80
};

// Copy constructor: the base part, then the member.
CopyPair::CopyPair(const CopyPair& arOther) : CopyBase(arOther), kMember(arOther.kMember)
{
}

}
}   // namespace f4m_14260ae20

// @f4 0x14260aec0
// ??0?$HttpRequest@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1
namespace f4m_14260aed0 {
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

namespace bnet_std { struct void_t {}; }

struct HttpRequest_14260ca10 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_14260aed0 {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_142625850 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14260ca10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14260aed0

// @f4 0x14260afc0
// ??0?$NetString@$0DA@$00$00@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14260afd0 {
void detail_FixedString_ctor(void* apThis);

void* bnet_NetString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14260afd0

// @f4 0x14260afe0
// ??0?$NetString@$0DA@$00$00@bnet@@QEAA@PEB_W@Z
namespace f4m_14260aff0 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

struct WideFixedString_14260aff0;
void detail_FixedString_Append_6(WideFixedString_14260aff0* self, const wchar_t* ptr);

struct WideFixedString_14260aff0
{
    WideFixedString_14260aff0(const wchar_t* ptr);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

WideFixedString_14260aff0::WideFixedString_14260aff0(const wchar_t* ptr) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    detail_FixedString_Append_6(this, ptr);
}

}   // namespace f4m_14260aff0

// @f4 0x14260b070
// ??0?$NetString@$0PNA@$00$00@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14260b080 {
void detail_FixedString_ctor_2(void* apThis);

void* bnet_NetString_ctor_2(void* apThis)
{
	detail_FixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_14260b080

// @f4 0x14260b560
// ??0CollectLogRequest@?A0xf7e204e1@EventLog@bnet@@QEAA@AEBVGlobalInfo@3@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_14260b570 {
extern const char DAT_142c4bb83;
extern const char DAT_143050348;

struct CollectLogRequest_14260b570
{
    const void* vtable;
    uint8_t unk08[0x22668 - 0x08];
    uint64_t unk22668;
    uint64_t unk22670;
    uint64_t unk22678;
    uint64_t unk22680;
    uint16_t unk22688;
};

void bnet_HttpRequest_ctor(CollectLogRequest_14260b570* self, int id, void* context, const char* text, int count, void* extra, bool flag);

CollectLogRequest_14260b570* FUN_14260b560(CollectLogRequest_14260b570* self, void* context, void* extra)
{
    bnet_HttpRequest_ctor(self, 14, context, &DAT_142c4bb83, 1, extra, false);

    self->vtable = &DAT_143050348;
    memset(&self->unk22668, 0, 0x22);
    self->unk22670 = self->unk22668;

    return self;
}
}   // namespace f4m_14260b570

// @f4 0x14260b810
// ??0HttpResponseInfo@bnet@@QEAA@HH$$QEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_14260b820 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0;
    int m4;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
    uint8_t pad18[0x208];
    void* m220;
    unsigned char m228;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern "C" void detail_FixedString_Append(void*, void*, void*);

Object* bnet_HttpResponseInfo_ctor(Object* apArg1, int apArg2, int apArg3, Object2* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m4 = apArg3;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m8;
    sub->m10 = 0;
    detail_FixedString_Append(sub, &apArg4->m10, apArg4->m8);
    apArg4->m8 = 0;
    apArg4->m10 = 0;
    (&apArg1->m220)[0] = 0;
    Object* result = apArg1;
    apArg1->m228 = 0;
    return result;
}
}   // namespace f4m_14260b820

// @f4 0x14260b880
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@UEAA@XZ
namespace f4m_14260b890 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14260b890

// @f4 0x14260b890
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@UEAA@XZ
namespace f4m_14260b8a0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor_2(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14260b8a0

// @f4 0x14260b8a0
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@UEAA@XZ
namespace f4m_14260b8b0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor_3(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14260b8b0

// @f4 0x14260b8b0
// ??1?$FixedString@$0BAAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260b8c0 {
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
}   // namespace f4m_14260b8c0

// @f4 0x14260b8e0
// ??1?$FixedString@$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260b8f0 {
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
}   // namespace f4m_14260b8f0

// @f4 0x14260b910
// ??1?$FixedString@$0JG@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260b920 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor_3(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260b920

// @f4 0x14260b940
// ??1?$FixedString@$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260b950 {
struct RawVectorStorage
{
    void* begin;
    void* end;
    void* capacityEnd;
};

extern void (*DAT_1465a34c0)(void* memory);

// src: reasoned name; frees a vector allocation and resets its storage pointers.
void ReleaseRawVectorAllocation(RawVectorStorage* vector)
{
    if (vector->begin) {
        DAT_1465a34c0(vector->begin);
        vector->begin = 0;
        vector->end = 0;
        vector->capacityEnd = 0;
    }
}
}   // namespace f4m_14260b950

// @f4 0x14260b970
// ??1?$FixedString@D$0BAAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14260b980 {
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
}   // namespace f4m_14260b980

// @f4 0x14260b9a0
// ??1?$FixedString@D$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14260b9b0 {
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
}   // namespace f4m_14260b9b0

// @f4 0x14260b9d0
// ??1?$FixedString@D$0JG@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14260b9e0 {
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
}   // namespace f4m_14260b9e0

// @f4 0x14260ba00
// ??1?$FixedString@D$0PKA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14260ba10 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_4(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260ba10

// @f4 0x14260ba30
// ??1?$FixedString@_W$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14260ba40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_5(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260ba40

// @f4 0x14260ba60
// ??1?$FixedString@_W$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14260ba70 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_6(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260ba70

// @f4 0x14260ba90
// ??1?$FixedString@_W$0JG@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14260baa0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_7(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260baa0

// @f4 0x14260bac0
// ??1?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14260bad0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_8(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bad0

// @f4 0x14260baf0
// ??1?$FixedVector@PEB_W$02$00V?$StdAllocator@PEB_W@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260bb00 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_14260bb00

// @f4 0x14260bb40
// ??1?$FixedVector@ULevelData@JsonBuilder@_impl@bnet@@$05$00V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@_impl@bnet@@QEAA@XZ
namespace f4m_14260bb50 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_2(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_14260bb50

// @f4 0x14260bb90
// ??1?$FixedVector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@$0BA@$00V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@
namespace f4m_14260bba0 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
// impl_FixedVector_dtor_3: destroy the live element range, then release the backing block.
// The catch keeps a cleared state if element destruction throws.
// src: the RTTI-named DestroyRange_14260f460 callee and the field layout of its element stride.
struct Elem_14260f460;
void impl_FixedVector_ClearStaticBuffer(HeapVector* self);
void std_vector_Destroy(HeapVector* self, Elem_14260f460* first, Elem_14260f460* last);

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

    Elem_14260f460* first;
    Elem_14260f460* last;
    Elem_14260f460* limit;
};

struct VectorState_14260bba0
{
    __forceinline ~VectorState_14260bba0()
    {
        Elem_14260f460* first = heap.first;
        Elem_14260f460* last = heap.last;
        if (first == last)
            impl_FixedVector_ClearStaticBuffer(&heap);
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

void impl_FixedVector_dtor_3(VectorState_14260bba0* self)
{
    self->~VectorState_14260bba0();
}

}   // namespace f4m_14260bba0

// @f4 0x14260bc10
// ??1?$FixedWString@$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260bc20 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedWString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bc20

// @f4 0x14260bc40
// ??1?$FixedWString@$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260bc50 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedWString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bc50

// @f4 0x14260bc70
// ??1?$FixedWString@$0JG@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260bc80 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedWString_dtor_3(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bc80

// @f4 0x14260bca0
// ??1?$FixedWString@$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14260bcb0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedWString_dtor_4(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bcb0

// @f4 0x14260bcd0
// ??1?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@QEAA@XZ
namespace f4m_14260bce0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void bnet_HttpHeader_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x80);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_14260bce0

// @f4 0x14260bd30
// ??1?$HttpRequest@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAA@XZ
namespace f4m_14260bd40 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Member_142624a70 {
    ~Member_142624a70();   // 0x14260c2a0
};

struct Base_142624a70 {
    virtual ~Base_142624a70();   // 0x14260c030
};

struct HttpRequest_14260bd40 : public Base_142624a70 {
    char unk08[0x215d0];
    Member_142624a70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14260bd40();
};

// src: PDB 1.10.155
HttpRequest_14260bd40::~HttpRequest_14260bd40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14260bd40

// @f4 0x14260bd90
// ??1?$NetString@$0DA@$00$00@bnet@@QEAA@XZ
namespace f4m_14260bda0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bda0

// @f4 0x14260bdc0
// ??1?$NetString@$0HNA@$00$00@bnet@@QEAA@XZ
namespace f4m_14260bdd0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bdd0

// @f4 0x14260bdf0
// ??1?$NetString@$0PNA@$00$00@bnet@@QEAA@XZ
namespace f4m_14260be00 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_dtor_3(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260be00

// @f4 0x14260be20
// ??1?$Optional@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_14260be30 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct Buffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x88];
    uint8_t active;
};

void bnet_Optional_dtor(Buffer* buffer)
{
    if (buffer->active != 0)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
        buffer->active = 0;
    }
}
}   // namespace f4m_14260be30

// @f4 0x14260be60
// ??1?$Optional@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_14260be70 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct Buffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x88];
    uint8_t active;
};

void detail_Optional_dtor(Buffer* buffer)
{
    if (buffer->active != 0)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
        buffer->active = 0;
    }
}
}   // namespace f4m_14260be70

// @f4 0x14260bea0
// ??1?$Optional@W4BNetServer@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_14260beb0 {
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
}   // namespace f4m_14260beb0

// @f4 0x14260beb0
// ??1?$Optional@W4BNetServer@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_14260bec0 {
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
}   // namespace f4m_14260bec0

// @f4 0x14260bec0
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14260bed0 {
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
}   // namespace f4m_14260bed0

// @f4 0x14260bf00
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14260bf10 {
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
}   // namespace f4m_14260bf10

// @f4 0x14260bf40
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14260bf50 {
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
}   // namespace f4m_14260bf50

// @f4 0x14260bf80
// ??1?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@QEAA@XZ
namespace f4m_14260bf90 {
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
}   // namespace f4m_14260bf90

// @f4 0x14260bfb0
// ??1?$vector@ULevelData@JsonBuilder@_impl@bnet@@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@std@@QEAA@XZ
namespace f4m_14260bfc0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bfc0

// @f4 0x14260bfe0
// ??1?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_impl@2@@st
namespace f4m_14260bff0 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct Buffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern void std_vector_Destroy(Buffer* object, void* data, uint64_t count);

void std_vector_dtor_3(Buffer* object)
{
    if (object->data != NULL)
    {
        std_vector_Destroy(object, object->data, object->unknown008);
        DAT_1465a34c0(object->data);
        object->data = NULL;
        object->unknown008 = 0;
        object->unknown010 = 0;
    }
}
}   // namespace f4m_14260bff0

// @f4 0x14260c020
// ??1BaseHttpRequest@bnet@@UEAA@XZ
namespace f4m_14260c030 {
typedef void (*Deallocator)(void*);
extern Deallocator DAT_1465a34c0;

void bnet_HttpConnection_Close(void*);
void impl_FixedVector_dtor_3(void*);
void bnet_HttpConnection_dtor(void*);

struct Buffer
{
    void* begin;
    void* end;
    void* capacity;

    ~Buffer()
    {
        if (begin != nullptr)
        {
            DAT_1465a34c0(begin);
            begin = nullptr;
            end = nullptr;
            capacity = nullptr;
        }
    }
};

struct OptionalNumber
{
    unsigned value;
    bool flag;

    ~OptionalNumber()
    {
        if (flag)
            flag = false;
    }
};

struct OptionalText
{
    void* begin;
    void* end;
    void* capacity;
    char pad[0xa0 - 0x18];
    bool flag;
    char padA1[0xb0 - 0xa1];

    ~OptionalText()
    {
        if (flag)
        {
            reinterpret_cast<Buffer*>(this)->~Buffer();
            flag = false;
        }
    }
};

struct Connection
{
    char storage[0x28];

    ~Connection()
    {
        bnet_HttpConnection_dtor(this);
    }
};

struct Text
{
    Buffer data;
    char pad18[0x1160 - 0x1b8];
};

struct TailBuffer
{
    Buffer data;
    void* reserved;
    char pad20[0x1198 - 0x1180];

    ~TailBuffer()
    {
        if (data.begin != data.end)
            data.end = data.begin;
        reserved = nullptr;
    }
};

struct Headers
{
    char storage[0x40];

    ~Headers()
    {
        impl_FixedVector_dtor_3(this);
    }
};

struct HttpRequestLayout
{
    virtual ~HttpRequestLayout();

    OptionalNumber number08;
    OptionalText text10;
    OptionalText textC0;
    char pad170[0x178 - 0x170];
    Connection connection;
    Text text1A0;
    TailBuffer tail;
    Headers headers;
};

// src: PDB 1.10.155 bnet::BaseHttpRequest::~BaseHttpRequest
HttpRequestLayout::~HttpRequestLayout()
{
    bnet_HttpConnection_Close(&connection);
}
}   // namespace f4m_14260c030

// @f4 0x14260c160
// ??1CollectErrorRequest@?A0xf7e204e1@EventLog@bnet@@UEAA@XZ
namespace f4m_14260c170 {
namespace bnet_std { struct void_t; }
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    class HttpResponseInfo;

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

    class HttpRequestOwner_FUN_14260c210 : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
    {
    public:
        void FUN_14260c160();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_FUN_14260c210::FUN_14260c160()
    {
        if (extraBegin)
        {
            DAT_1465a34c0(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_14260c170

// @f4 0x14260c200
// ??1CollectLogRequest@?A0xf7e204e1@EventLog@bnet@@UEAA@XZ
namespace f4m_14260c210 {
namespace bnet_std { struct void_t; }
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    class HttpResponseInfo;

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

    class HttpRequestOwner_FUN_14260c210 : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
    {
    public:
        void FUN_14260c200();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_FUN_14260c210::FUN_14260c200()
    {
        if (extraBegin)
        {
            DAT_1465a34c0(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_14260c210

// @f4 0x14260c290
// ??1JsonBuilder@_impl@bnet@@QEAA@XZ
namespace f4m_14260c2a0 {
// src: PC_PDB_2019 0x14260c2a0
// Releases the two owned heap blocks of the request payload and empties them.

extern void (*DAT_1465a34c0)(void*);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    char* first;
    char* last;
    char* limit;
};

struct InlineBuffer
{
    ~InlineBuffer()
    {
        if (heap.first != heap.last)
            heap.last = heap.first;
        size = 0;
    }

    HeapVector heap;
    uint64_t size;
};

struct RequestData
{
    ~RequestData();

    HeapVector head;
    uint8_t gap[0x1020 - sizeof(HeapVector)];
    InlineBuffer tail;
};

RequestData::~RequestData()
{
}

}   // namespace f4m_14260c2a0

// @f4 0x14260c310
// ??1Url@bnet@@QEAA@XZ
namespace f4m_14260c320 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_Url_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260c320

// @f4 0x14260c340
// ??4?$FixedString@_W$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_14260c350 {
struct FixedString48;
void detail_FixedString_Append_5(FixedString48*,const wchar_t*,size_t);
void std_vector_op_assign(void*, void*);

// Wide string with heap range plus a small inline buffer
struct WideString_14260c350 {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString_14260c350* detail_FixedString_op_assign(WideString_14260c350* self, WideString_14260c350* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_op_assign(self, other);
        self->m_length = other->m_length;
    } else {
        detail_FixedString_Append_5((FixedString48*)self, other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace f4m_14260c350

// @f4 0x14260c3b0
// ??4?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_14260c3c0 {
struct FixedString4048;
void detail_FixedString_Append_7(FixedString4048*,const wchar_t*,size_t);
void std_vector_op_assign(void*, void*);

// Wide string with heap range plus a large inline buffer
struct WideString_14260c3c0 {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString_14260c3c0* detail_FixedString_op_assign_2(WideString_14260c3c0* self, WideString_14260c3c0* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_op_assign(self, other);
        self->m_length = other->m_length;
    } else {
        detail_FixedString_Append_7((FixedString4048*)self, other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace f4m_14260c3c0

// @f4 0x14260c420
// ??4?$FixedWString@$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_14260c430 {
void detail_FixedString_op_assign(void* apThis);

void* impl_FixedWString_op_assign(void* apThis)
{
	detail_FixedString_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_14260c430

// @f4 0x14260c440
// ??4?$FixedWString@$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_14260c450 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedWString_Set_2(void* apThis, const void* apString, __int64 aiLength);

void* impl_FixedWString_op_assign_2(void* apThis, const void* apString)
{
	impl_FixedWString_Set_2(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_14260c450

// @f4 0x14260c480
// ??4?$FixedWString@$0JG@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_14260c490 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedWString_Set(void* apThis, const void* apString, __int64 aiLength);

void* impl_FixedWString_op_assign_3(void* apThis, const void* apString)
{
	impl_FixedWString_Set(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_14260c490

// @f4 0x14260c4c0
// ??4?$FixedWString@$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_14260c4d0 {
void detail_FixedString_op_assign_2(void* apThis);

void* impl_FixedWString_op_assign_4(void* apThis)
{
	detail_FixedString_op_assign_2(apThis);
	return apThis;
}
}   // namespace f4m_14260c4d0

// @f4 0x14260c4e0
// ??4?$NetString@$0DA@$00$00@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14260c4f0 {
// Buffer object that is moved from another one by the out-of-line helper.
struct MovableBuffer
{
    void detail_FixedString_op_assign(MovableBuffer& source);
    MovableBuffer* bnet_NetString_op_assign(MovableBuffer& source);
};

// Moves source into this object and returns this object.
MovableBuffer* MovableBuffer::bnet_NetString_op_assign(MovableBuffer& source)
{
    detail_FixedString_op_assign(source);
    return this;
}
}   // namespace f4m_14260c4f0

// @f4 0x14260c500
// ??4?$NetString@$0HNA@$00$00@bnet@@QEAAAEAV01@PEBD@Z
namespace f4m_14260c510 {
struct String_14260c510
{
};

size_t impl_StringUtil_CodePointLength(const char* s);
void impl_FixedWString_Set_2(String_14260c510* self, const char* s, size_t n);

String_14260c510* bnet_NetString_op_assign_2(String_14260c510* self, const char* s)
{
    impl_FixedWString_Set_2(self, s, impl_StringUtil_CodePointLength(s) + 1);
    return self;
}
}   // namespace f4m_14260c510

// @f4 0x14260c540
// ??4?$NetString@$0PNA@$00$00@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_14260c550 {
void detail_FixedString_op_assign_2(void* apThis);

void* bnet_NetString_op_assign_3(void* apThis)
{
	detail_FixedString_op_assign_2(apThis);
	return apThis;
}
}   // namespace f4m_14260c550

// @f4 0x14260c6f0
// ??Y?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEB_W@Z
namespace f4m_14260c700 {
void detail_FixedString_Append_8(void* apThis);

void* detail_FixedString_op_add(void* apThis)
{
	detail_FixedString_Append_8(apThis);
	return apThis;
}
}   // namespace f4m_14260c700

// @f4 0x14260c730
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@UEAAPEAXI@Z
namespace f4m_14260c740 {
void op_delete(void *object);

extern void *DAT_143038348;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_14260c730(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143038348;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_14260c740

// @f4 0x14260c760
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@UEAAPEAXI@Z
namespace f4m_14260c770 {
struct DispatchReleaser14260c770 { const void* dispatch; };
extern const char DAT_143038348[];
void op_delete(DispatchReleaser14260c770* self);

DispatchReleaser14260c770* FUN_14260c760(DispatchReleaser14260c770* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_14260c770

// @f4 0x14260c790
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@UEAAPEAXI@Z
namespace f4m_14260c7a0 {
struct DispatchReleaser14260c7a0 { const void* dispatch; };
extern const char DAT_143038348[];
void op_delete(DispatchReleaser14260c7a0* self);

DispatchReleaser14260c7a0* FUN_14260c790(DispatchReleaser14260c7a0* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_14260c7a0

// @f4 0x14260c7c0
// ??_G?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@QEAAPEAXI@Z
namespace f4m_14260c7d0 {
uint64_t op_delete(uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);

uint64_t FUN_14260c7c0(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x80);
    if (!(value181 == 0)) {
        DAT_1465a34c0(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    }
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value611 == 0)) {
        DAT_1465a34c0(value611);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        op_delete(arg1);
    }
    return arg1;
}
}   // namespace f4m_14260c7d0

// @f4 0x14260c840
// ??_G?$HttpRequest@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_14260c850 {

// src: PC_PDB_2019 (operator delete)
void FreeDefaultAlignedAllocation(void* apMemory);

struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};

struct JsonBuilder {
    ~JsonBuilder();

    char data[0x1070];
};

struct VoidHttpRequest : HttpRequestBase {
    virtual ~VoidHttpRequest()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    void* FUN_14260c840(unsigned int auiFlags);

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};

void* VoidHttpRequest::FUN_14260c840(unsigned int auiFlags)
{
    this->VoidHttpRequest::~VoidHttpRequest();
    if (auiFlags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}

}   // namespace f4m_14260c850

// @f4 0x14260c8c0
// ??_GBaseHttpRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14260c8d0 {
void bnet_BaseHttpRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14260c8c0(void* apArg1, int apArg2)
{
    bnet_BaseHttpRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14260c8d0

// @f4 0x14260c8f0
// ??_GCollectErrorRequest@?A0xf7e204e1@EventLog@bnet@@UEAAPEAXI@Z
namespace f4m_14260c900 {
void FUN_14260c160(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14260c8f0(void* apArg1, int apArg2)
{
    FUN_14260c160(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14260c900

// @f4 0x14260c920
// ??_GCollectLogBatchRequest@?A0xf7e204e1@EventLog@bnet@@UEAAPEAXI@Z
namespace f4m_14260c930 {
void FUN_14260c200(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14260c920(void* apArg1, int apArg2)
{
    FUN_14260c200(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14260c930

// @f4 0x14260c950
// ??_GCollectLogRequest@?A0xf7e204e1@EventLog@bnet@@UEAAPEAXI@Z
namespace f4m_14260c960 {
void FUN_14260c200(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14260c950(void* apArg1, int apArg2)
{
    FUN_14260c200(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14260c960

// @f4 0x14260c990
// ?AddSupportedMedia@BaseHttpRequest@bnet@@QEAAXQEB_W@Z
namespace f4m_14260c9a0 {
struct SmallVec_14260c9a0 {
    uint64_t* first;
    uint64_t* last;
    uint64_t* end;
    uint64_t count;
    uint64_t inlineSlots[3];
};

void impl_FixedVector_CopyStaticToDynamic(SmallVec_14260c9a0* v, uint64_t n);
void std_vector_push_back(SmallVec_14260c9a0* v, uint64_t* value);

struct Owner_14260c9a0 {
    char pad[0x1160];
    SmallVec_14260c9a0 vec;
    void bnet_BaseHttpRequest_AddSupportedMedia(uint64_t value);
};

void Owner_14260c9a0::bnet_BaseHttpRequest_AddSupportedMedia(uint64_t value) {
    SmallVec_14260c9a0* v = &vec;
    if (v->first == v->last) {
        uint64_t n = v->count + 1;
        if (n > 3) {
            impl_FixedVector_CopyStaticToDynamic(v, n);
        } else {
            uint64_t* slot = &v->inlineSlots[n - 1];
            if (slot)
                *slot = value;
            ++v->count;
            return;
        }
    }
    std_vector_push_back(v, &value);
    v->count = v->last - v->first;
}
}   // namespace f4m_14260c9a0

// @f4 0x14260cae0
// ?Append@?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_14260caf0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log_3(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_9(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_3(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append(self, src, len);
}
}   // namespace f4m_14260caf0

// @f4 0x14260cb50
// ?Append@?$FixedString@D$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_14260cb60 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log_3(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_3(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1499;
    }

    void detail_FixedString_Append_4(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1500];
};

void FixedString::detail_FixedString_Append_4(const char* src, size_t count) {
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
}   // namespace f4m_14260cb60

// @f4 0x14260cd40
// ?Append@?$FixedString@D$0JG@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_14260cd50 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log_3(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_3(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 149;
    }

    void detail_FixedString_Append_3(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[150];
};

void FixedString::detail_FixedString_Append_3(const char* src, size_t count) {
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
}   // namespace f4m_14260cd50

// @f4 0x14260cf30
// ?Append@?$FixedString@_W$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEB_W@Z
namespace f4m_14260cf40 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log_3(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength_2(const char* str);
void detail_FixedString_Append_5(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_6(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_3(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength_2(src);
    detail_FixedString_Append_5(self, src, len);
}
}   // namespace f4m_14260cf40

// @f4 0x14260d1b0
// ?Append@?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEB_W@Z
namespace f4m_14260d1c0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log_3(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength_2(const char* str);
void detail_FixedString_Append_7(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_8(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_3(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength_2(src);
    detail_FixedString_Append_7(self, src, len);
}
}   // namespace f4m_14260d1c0

// @f4 0x14260d430
// ?ApplyResponse@CollectErrorRequest@?A0xf7e204e1@EventLog@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@4@$$QEAVHttpResponse@4@@Z
namespace f4m_14260d440 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void bnet_HttpRequest_SetResponseInfo(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t bnet_HttpResponse_GetCode(Input* input);
void* bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
char bnet_HttpResponse_HasError(Input* input);
void impl_UniquePtrFactory_StaticCast_4(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_14260d430(Owner* owner, void* output, Input* input, void* extra)
{
    bnet_HttpRequest_SetResponseInfo(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = bnet_HttpResponse_GetCode(input);
    void* value = bnet_StatusCodeToUslError(first, second);
    if (bnet_HttpResponse_HasError(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        impl_UniquePtrFactory_StaticCast_4(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14260d440

// @f4 0x14260d4d0
// ?ApplyResponse@CollectLogRequest@?A0xf7e204e1@EventLog@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@4@$$QEAVHttpResponse@4@@Z
namespace f4m_14260d4e0 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void bnet_HttpRequest_SetResponseInfo(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t bnet_HttpResponse_GetCode(Input* input);
void* bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
char bnet_HttpResponse_HasError(Input* input);
void impl_UniquePtrFactory_StaticCast_4(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_14260d4d0(Owner* owner, void* output, Input* input, void* extra)
{
    bnet_HttpRequest_SetResponseInfo(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = bnet_HttpResponse_GetCode(input);
    void* value = bnet_StatusCodeToUslError(first, second);
    if (bnet_HttpResponse_HasError(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        impl_UniquePtrFactory_StaticCast_4(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14260d4e0

// @f4 0x14260d670
// ?BuildUrl@CollectErrorRequest@?A0xf7e204e1@EventLog@bnet@@SA?AVUrl@4@PEBD@Z
namespace f4m_14260d680 {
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

namespace bnet
{
namespace EventLog
{
class CollectErrorRequest
{
public:
    static Url BuildUrl(const char* signatureHash);
};
}
}

// src: PDB 1.10.155 0x14260d680
Url bnet::EventLog::CollectErrorRequest::BuildUrl(const char* signatureHash)
{
    Url url("/log/collect_errordata");
    bnet_Url_AppendQuery(&url, "signature_hash", signatureHash);
    return url;
}
}   // namespace f4m_14260d680

// @f4 0x14260d6d0
// ?BuildUrl@CollectLogRequest@?A0xf7e204e1@EventLog@bnet@@SA?AVUrl@4@PEBD@Z
namespace f4m_14260d6e0 {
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

namespace bnet
{
namespace EventLog
{
class CollectLogRequest
{
public:
    static Url BuildUrl(const char* signatureHash);
};
}
}

// src: PDB 1.10.155 0x14260d6e0
Url bnet::EventLog::CollectLogRequest::BuildUrl(const char* signatureHash)
{
    Url url("/log/v3/collect_logdata");
    bnet_Url_AppendQuery(&url, "signature_hash", signatureHash);
    return url;
}
}   // namespace f4m_14260d6e0

// @f4 0x14260d730
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@UEAAXXZ
namespace f4m_14260d740 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call()
{
}
}   // namespace f4m_14260d740

// @f4 0x14260d740
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@UEAAXXZ
namespace f4m_14260d750 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_2()
{
}
}   // namespace f4m_14260d750

// @f4 0x14260d750
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@UEAAXXZ
namespace f4m_14260d760 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call_3()
{
}
}   // namespace f4m_14260d760

// @f4 0x14260d760
// ?ClearStaticBuffer@?$FixedVector@PEB_W$02$00V?$StdAllocator@PEB_W@_impl@bnet@@@_impl@bnet@@AEAAXXZ
namespace f4m_14260d770 {
// Does nothing (an empty override or callback).
void impl_FixedVector_ClearStaticBuffer_2()
{
}
}   // namespace f4m_14260d770

// @f4 0x14260d770
// ?ClearStaticBuffer@?$FixedVector@ULevelData@JsonBuilder@_impl@bnet@@$05$00V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@_impl@bnet@@AEAAXXZ
namespace f4m_14260d780 {
// Does nothing (an empty override or callback).
void impl_FixedVector_ClearStaticBuffer_3()
{
}
}   // namespace f4m_14260d780

// @f4 0x14260d780
// ?ClearStaticBuffer@?$FixedVector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@$0BA@$00V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA
namespace f4m_14260d790 {
extern void (*DAT_1465a34c0)(void* object);

struct ResourcePair_14260d790 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x68];
    void* unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint8_t unk98[0x1FA8];
};

struct ResourceTable_14260d790 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    ResourcePair_14260d790 entries[1];
};

void impl_FixedVector_ClearStaticBuffer(ResourceTable_14260d790* table)
{
    for (uint64_t i = 0; i < table->count; ++i) {
        ResourcePair_14260d790* entry = &table->entries[i];
        if (entry->unk80 != 0) {
            DAT_1465a34c0(entry->unk80);
            entry->unk80 = 0;
            entry->unk88 = 0;
            entry->unk90 = 0;
        }
        if (entry->unk00 != 0) {
            DAT_1465a34c0(entry->unk00);
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
        }
    }
}
}   // namespace f4m_14260d790

// @f4 0x14260d810
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_14260d820 {
class CallbackWrapper_14260d820;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260d820Ptr
{
public:
    ~CallbackWrapper_14260d820Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260d820* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d820*);
};

CallbackWrapper_14260d820Ptr bnet_CallbackFactory_Create(const CallbackWrapper_14260d820& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackWrapper_14260d820Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d820.
class CallbackWrapper_14260d820
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x14260d820
bnet_UniquePtr_dtor_4 CallbackWrapper_14260d820::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14260d820

// @f4 0x14260d870
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_14260d880 {
class CallbackWrapper_14260d880;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260d880Ptr
{
public:
    ~CallbackWrapper_14260d880Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260d880* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d880*);
};

CallbackWrapper_14260d880Ptr bnet_CallbackFactory_Create_2(const CallbackWrapper_14260d880& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_14260d880Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d880.
class CallbackWrapper_14260d880
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x14260d880
bnet_UniquePtr_dtor_4 CallbackWrapper_14260d880::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14260d880

// @f4 0x14260d8d0
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_14260d8e0 {
class CallbackWrapper_14260d8e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260d8e0Ptr
{
public:
    ~CallbackWrapper_14260d8e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260d8e0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260d8e0*);
};

CallbackWrapper_14260d8e0Ptr bnet_CallbackFactory_Create_3(const CallbackWrapper_14260d8e0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_3(CallbackWrapper_14260d8e0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x14260d8e0.
class CallbackWrapper_14260d8e0
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x14260d8e0
bnet_UniquePtr_dtor_4 CallbackWrapper_14260d8e0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_14260d8e0

// @f4 0x14260da00
// ?CollectErrorData@EventLog@bnet@@YA?AVAsyncOperationProxy@2@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_14260da10 {
namespace bnet_std { struct void_t; }

namespace bnet
{
// The callback passes the error on as a 64-bit value (CallbackBind::Call, 0x1425955c0).
enum BNetError : uint64_t;

class HttpResponseInfo;
class Job;

template<class T> class UniquePtr
{
public:
    UniquePtr(UniquePtr&& kOther) : pObject(kOther.pObject), pDeleter(kOther.pDeleter)
    {
        kOther.pObject = 0;
        kOther.pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* operator->() const { return pObject; }

    T* pObject;
    void (*pDeleter)(T*);
};

// Slots from ??_7BaseCallback@bnet@@6B@ (slot 1 is pure; CallbackBind names it Call).
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call() = 0;
};

// Slot names from the CallbackBind vtable; fields from CallbackBind::Call (0x1425955c0).
template<class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual void UnknownVirtual18();   // placeholder slot, not used here
    virtual UniquePtr<Callback> Clone() const;

    uint64_t uiOperationId;   // guessed name (the "OperationId not set." check reads it)
    uint64_t uiUnknown10;     // meaning unknown
    BNetError eError;         // guessed name
};

namespace ta { struct ThreadSafe; }

template<class T> class IProducerConsumerQueue
{
public:
    // Earlier slots have unknown signatures.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void Enqueue(T&& kItem);   // guessed name (slot 3, 0x1425f3f30)
};

template<class T, class Policy> class ProducerConsumerQueue : public IProducerConsumerQueue<T> {};

namespace _impl
{
template<class T> class StdAllocator;

template<class T, unsigned N> struct FixedVector
{
    std::vector<T> overflow;
    size_t count;
    T entries[N];   // inline elements when the heap range is empty
};

namespace _detail
{
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator> class FixedString;
template<class Allocator> class FixedString<char, 256, false, false, Allocator>
{
    uint64_t uiUnknown00;   // meaning unknown
    size_t length;
    char text[256];         // inline message text
};
}
}

struct NetworkError   // guessed name for the queued code and message
{
    uint64_t code;
    _impl::_detail::FixedString<char, 256, false, false, _impl::StdAllocator<char> > message;
};

template<class T> struct IDispenser { virtual void UnknownVirtual00(); };
struct IHttpConnectionProvider
{
    virtual bool CanConnect(uint32_t uiId);   // guessed name (slot 0)
};
struct IJobCollection { virtual void UnknownVirtual00(); };

// Network layout from the Network functions (0x1425b0ae0, 0x1425f22b0): the callback queue is at 0x3b0.
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection
{
public:
    _impl::FixedVector<NetworkError, 3> errors;
    CRITICAL_SECTION errorLock;
    bool winsockStarted;
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
};
class InternalBNet : public Network {};

struct EventData;
struct LogContext;
struct LogDetails;

// src: PDB 1.10.155 (default constructor at 0x1425adae0)
struct AsyncOperationProxy
{
    ~AsyncOperationProxy();
    void* pUnknown00;       // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    void* pUnknown10;       // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LogCallback;

extern bnet::InternalBNet* bnet_g_bnet;
bnet::AsyncOperationProxy bnet_AsyncOperationProxy_ctor();   // src: PDB 1.10.155 bnet::AsyncOperationProxy::AsyncOperationProxy(void)
bnet::AsyncOperationProxy FUN_14260e320(char* pszError, LogCallback& kCallback);   // src: PDB 1.10.155 bnet::EventLog::anonymous_namespace::DoCollectErrorData

namespace bnet
{
// src: PDB 1.10.155 0x14260da10 bnet::EventLog::CollectErrorData
AsyncOperationProxy CollectErrorData(char* pszError, LogCallback& kCallback)
{
    if (!bnet_g_bnet->CanConnect(14))
    {
        UniquePtr<LogCallback> pResult = kCallback.Clone();
        pResult->eError = BNetError(0x1000000000001);
        pResult->uiOperationId = (uint64_t)-3;
        {
            UniquePtr<BaseCallback> pPosted(reinterpret_cast<UniquePtr<BaseCallback>&&>(pResult));
            // Q14: the queue address goes through a temporary so the null test is on the address itself.
            struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &bnet_g_bnet->callbacks };
            if (q.p)
                q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
        return bnet_AsyncOperationProxy_ctor();
    }
    return FUN_14260e320(pszError, kCallback);
}
}
}   // namespace f4m_14260da10

// @f4 0x14260dc10
// ?CollectLogData@EventLog@bnet@@YA?AVAsyncOperationProxy@2@PEBDW4Environment@EventLogType@2@00AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_14260dc20 {
namespace bnet_std { struct void_t; }

namespace bnet
{
// The callback passes the error on as a 64-bit value (CallbackBind::Call, 0x1425955c0).
enum BNetError : uint64_t;

class HttpResponseInfo;
class Job;

template<class T> class UniquePtr
{
public:
    UniquePtr(UniquePtr&& kOther) : pObject(kOther.pObject), pDeleter(kOther.pDeleter)
    {
        kOther.pObject = 0;
        kOther.pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* operator->() const { return pObject; }

    T* pObject;
    void (*pDeleter)(T*);
};

// Slots from ??_7BaseCallback@bnet@@6B@ (slot 1 is pure; CallbackBind names it Call).
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call() = 0;
};

// Slot names from the CallbackBind vtable; fields from CallbackBind::Call (0x1425955c0).
template<class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual void UnknownVirtual18();   // placeholder slot, not used here
    virtual UniquePtr<Callback> Clone() const;

    uint64_t uiOperationId;   // guessed name (the "OperationId not set." check reads it)
    uint64_t uiUnknown10;     // meaning unknown
    BNetError eError;         // guessed name
};

namespace ta { struct ThreadSafe; }

template<class T> class IProducerConsumerQueue
{
public:
    // Earlier slots have unknown signatures.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void Enqueue(T&& kItem);   // guessed name (slot 3, 0x1425f3f30)
};

template<class T, class Policy> class ProducerConsumerQueue : public IProducerConsumerQueue<T> {};

namespace _impl
{
template<class T> class StdAllocator;

template<class T, unsigned N> struct FixedVector
{
    std::vector<T> overflow;
    size_t count;
    T entries[N];   // inline elements when the heap range is empty
};

namespace _detail
{
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator> class FixedString;
template<class Allocator> class FixedString<char, 256, false, false, Allocator>
{
    uint64_t uiUnknown00;   // meaning unknown
    size_t length;
    char text[256];         // inline message text
};
}
}

struct NetworkError   // guessed name for the queued code and message
{
    uint64_t code;
    _impl::_detail::FixedString<char, 256, false, false, _impl::StdAllocator<char> > message;
};

template<class T> struct IDispenser { virtual void UnknownVirtual00(); };
struct IHttpConnectionProvider
{
    virtual bool CanConnect(uint32_t uiId);   // guessed name (slot 0)
};
struct IJobCollection { virtual void UnknownVirtual00(); };

// Network layout from the Network functions (0x1425b0ae0, 0x1425f22b0): the callback queue is at 0x3b0.
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection
{
public:
    _impl::FixedVector<NetworkError, 3> errors;
    CRITICAL_SECTION errorLock;
    bool winsockStarted;
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
};
class InternalBNet : public Network {};

struct EventData;
struct LogContext;
struct LogDetails;

struct EventLogResult
{
    ~EventLogResult();
    void* pUnknown00;       // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    void* pUnknown10;       // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};
}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LogCallback;

extern bnet::InternalBNet* bnet_g_bnet;
bnet::EventLogResult bnet_AsyncOperationProxy_ctor();   // empty result
bnet::EventLogResult FUN_14260e400(const bnet::EventData& kData, uint32_t uiLevel, const bnet::LogContext& kContext,
                                   const bnet::LogDetails& kDetails, const LogCallback& kCallback);

namespace bnet
{
// src: reasoned name 0x14260dc20, the callback form of EventLog::CollectLogData (0x14260db30): same checks, same worker
EventLogResult CollectLogData(const EventData& kData, uint32_t uiLevel, const LogContext& kContext,
                              const LogDetails& kDetails, const LogCallback& kCallback)
{
    if (!bnet_g_bnet->CanConnect(14))
    {
        UniquePtr<LogCallback> pResult = kCallback.Clone();
        pResult->eError = BNetError(0x1000000000001);
        pResult->uiOperationId = (uint64_t)-3;
        {
            UniquePtr<BaseCallback> pPosted(reinterpret_cast<UniquePtr<BaseCallback>&&>(pResult));
            struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &bnet_g_bnet->callbacks };
            if (q.p)
                q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
        return bnet_AsyncOperationProxy_ctor();
    }
    return FUN_14260e400(kData, uiLevel, kContext, kDetails, kCallback);
}
}
}   // namespace f4m_14260dc20

// @f4 0x14260de90
// ?CollectLogDataBatch@EventLog@bnet@@YA?AVAsyncOperationProxy@2@W4Environment@EventLogType@2@V?$ArrayView@UEvent@EventLog@bnet@@@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_14260dea0 {
namespace bnet_std { struct void_t; }

namespace bnet
{
// The callback passes the error on as a 64-bit value (CallbackBind::Call, 0x1425955c0).
enum BNetError : uint64_t;

class HttpResponseInfo;
class Job;

template<class T> class UniquePtr
{
public:
    UniquePtr(UniquePtr&& kOther) : pObject(kOther.pObject), pDeleter(kOther.pDeleter)
    {
        kOther.pObject = 0;
        kOther.pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* operator->() const { return pObject; }

    T* pObject;
    void (*pDeleter)(T*);
};

// Slots from ??_7BaseCallback@bnet@@6B@ (slot 1 is pure; CallbackBind names it Call).
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call() = 0;
};

// Slot names from the CallbackBind vtable; fields from CallbackBind::Call (0x1425955c0).
template<class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual void UnknownVirtual18();   // placeholder slot, not used here
    virtual UniquePtr<Callback> Clone() const;

    uint64_t uiOperationId;   // guessed name (the "OperationId not set." check reads it)
    uint64_t uiUnknown10;     // meaning unknown
    BNetError eError;         // guessed name
};

namespace ta { struct ThreadSafe; }

template<class T> class IProducerConsumerQueue
{
public:
    // Earlier slots have unknown signatures.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void Enqueue(T&& kItem);   // guessed name (slot 3, 0x1425f3f30)
};

template<class T, class Policy> class ProducerConsumerQueue : public IProducerConsumerQueue<T> {};

namespace _impl
{
template<class T> class StdAllocator;

template<class T, unsigned N> struct FixedVector
{
    std::vector<T> overflow;
    size_t count;
    T entries[N];   // inline elements when the heap range is empty
};

namespace _detail
{
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator> class FixedString;
template<class Allocator> class FixedString<char, 256, false, false, Allocator>
{
    uint64_t uiUnknown00;   // meaning unknown
    size_t length;
    char text[256];         // inline message text
};
}
}

struct NetworkError   // guessed name for the queued code and message
{
    uint64_t code;
    _impl::_detail::FixedString<char, 256, false, false, _impl::StdAllocator<char> > message;
};

template<class T> struct IDispenser { virtual void UnknownVirtual00(); };
struct IHttpConnectionProvider
{
    virtual bool CanConnect(uint32_t uiId);   // guessed name (slot 0)
};
struct IJobCollection { virtual void UnknownVirtual00(); };

// Network layout from the Network functions (0x1425b0ae0, 0x1425f22b0): the callback queue is at 0x3b0.
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection
{
public:
    _impl::FixedVector<NetworkError, 3> errors;
    CRITICAL_SECTION errorLock;
    bool winsockStarted;
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
};
class InternalBNet : public Network {};


// A small wrapper around a pointer to the callback queue.
struct CallbackQueuePtr
{
    IProducerConsumerQueue<UniquePtr<BaseCallback> >* pValue;
    operator IProducerConsumerQueue<UniquePtr<BaseCallback> >*() const { return pValue; }
    IProducerConsumerQueue<UniquePtr<BaseCallback> >* operator->() const { return pValue; }
};

namespace EventLog
{
struct BatchRange   // event pointer and event count
{
    const void* pEvents;
    uint64_t uiCount;
};

struct RequestHandle
{
    ~RequestHandle();
    void* pUnknown00;       // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    void* pUnknown10;       // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};
}

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LogCallback;

extern bnet::InternalBNet* bnet_g_bnet;
bnet::EventLog::RequestHandle bnet_AsyncOperationProxy_ctor();   // empty result
bnet::EventLog::RequestHandle FUN_14260e510(uint32_t uiChannel, bnet::EventLog::BatchRange kBatch, void* pCallback);   // SubmitLogBatch (0x14260e520), batch range passed by value

namespace bnet
{
namespace EventLog
{

// src: reasoned name 0x14260dea0, the checked front of SubmitLogBatch (0x14260e520): same connection check as CollectLogData
RequestHandle SubmitLogBatchChecked(uint32_t uiChannel, const BatchRange& kBatch, const LogCallback& kCallback)
{
    if (!bnet_g_bnet->CanConnect(14))
    {
        UniquePtr<LogCallback> pResult = kCallback.Clone();
        pResult->eError = BNetError(0x1000000000001);
        pResult->uiOperationId = (uint64_t)-3;
        {
            UniquePtr<BaseCallback> pPosted(reinterpret_cast<UniquePtr<BaseCallback>&&>(pResult));
            CallbackQueuePtr pQueue = { &bnet_g_bnet->callbacks };
            if (pQueue)
                pQueue->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
        return bnet_AsyncOperationProxy_ctor();
    }
    if (kBatch.uiCount > 100)
    {
        UniquePtr<LogCallback> pResult = kCallback.Clone();
        pResult->eError = BNetError(0x26000000000000);
        pResult->uiOperationId = (uint64_t)-3;
        {
            UniquePtr<BaseCallback> pPosted(reinterpret_cast<UniquePtr<BaseCallback>&&>(pResult));
            CallbackQueuePtr pQueue = { &bnet_g_bnet->callbacks };
            if (pQueue)
                pQueue->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
        return bnet_AsyncOperationProxy_ctor();
    }
    if (kBatch.uiCount == 0)
    {
        UniquePtr<LogCallback> pResult = kCallback.Clone();
        pResult->eError = BNetError(0x26000000000001);
        pResult->uiOperationId = (uint64_t)-3;
        {
            UniquePtr<BaseCallback> pPosted(reinterpret_cast<UniquePtr<BaseCallback>&&>(pResult));
            CallbackQueuePtr pQueue = { &bnet_g_bnet->callbacks };
            if (pQueue)
                pQueue->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
        return bnet_AsyncOperationProxy_ctor();
    }
    return FUN_14260e510(uiChannel, kBatch, (void*)&kCallback);
}
}
}
}   // namespace f4m_14260dea0

// @f4 0x14260e0e0
// ?CopyStaticToDynamic@?$FixedVector@PEB_W$02$00V?$StdAllocator@PEB_W@_impl@bnet@@@_impl@bnet@@AEAAX_K@Z
namespace f4m_14260e0f0 {
// bnet::_impl::FixedVector<wchar_t*,3,1,bnet::_impl::StdAllocator<wchar_t*>>::CopyStaticToDynamic // src: PDB 1.10.155
struct FixedVectorStorage
{
    wchar_t** first;
    wchar_t** last;
    wchar_t** end;
    unsigned __int64 staticSize;
    wchar_t* staticValues[3];
    void impl_FixedVector_CopyStaticToDynamic(unsigned __int64 requestedSize);
};

extern const char DAT_142c67f50[];
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}
extern "C"
{
    void std_vector_Reallocate();
    void std_vector_Reserve(FixedVectorStorage*, int);
}

void FixedVectorStorage::impl_FixedVector_CopyStaticToDynamic(unsigned __int64 requestedSize)
{
    FixedVectorStorage* vector = this;
    if (static_cast<unsigned __int64>(vector->end - vector->first) < requestedSize)
    {
        if (requestedSize > 0x1FFFFFFFFFFFFFFFULL)
            std::_Xlength_error(DAT_142c67f50);
        std_vector_Reallocate();
    }

    unsigned __int64 index = 0;
    if (vector->staticSize > index)
    {
        wchar_t** staticElement = vector->staticValues;
        do
        {
            wchar_t** last = vector->last;
            if (staticElement >= last || vector->first > staticElement)
            {
                if (last == vector->end)
                    std_vector_Reserve(vector, 1);
                wchar_t** destination = vector->last;
                if (destination != nullptr)
                    *destination = *staticElement;
            }
            else
            {
                unsigned __int64 sourceIndex = static_cast<unsigned __int64>(staticElement - vector->first);
                if (last == vector->end)
                    std_vector_Reserve(vector, 1);
                wchar_t** destination = vector->last;
                if (destination != nullptr)
                    *destination = vector->first[sourceIndex];
            }
            vector->last += 1;
            ++index;
            ++staticElement;
        } while (index < vector->staticSize);
    }
}
}   // namespace f4m_14260e0f0

// @f4 0x14260e1d0
// ?CopyStaticToDynamic@?$FixedVector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@$0BA@$00V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0P
namespace f4m_14260e1e0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

extern void (*DAT_1465a34c0)(void*);

extern "C" void std_vector_Reallocate_2(void* self, size_t count);
extern "C" void std_vector_push_back_2(void* self, void* slot);

struct Slot_14260e1e0 {
    void* data00;
    void* finish00;
    void* capacity00;
    uint8_t pad18[0x68];
    void* data80;
    void* finish80;
    void* capacity80;
    uint8_t pad98[0x1fa8];
};

struct Pool_14260e1e0 {
    void* begin;
    void* end;
    void* limit;
    size_t slotCount;
    Slot_14260e1e0 slots[1];
};

extern "C" void impl_FixedVector_CopyStaticToDynamic_2(Pool_14260e1e0* self, size_t count)
{
    size_t capacity = (static_cast<char*>(self->limit) - static_cast<char*>(self->begin)) / 0x2040;
    if (capacity < count) {
        if (count > 0x7f01fc07f01fcULL)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_2(self, count);
    }

    for (size_t i = 0; i < self->slotCount; ++i)
        std_vector_push_back_2(self, reinterpret_cast<char*>(self) + 0x20 + i * 0x2040);

    size_t j = 0;
    if (self->slotCount > 0) {
        Slot_14260e1e0* slot = reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(self) + 0xa0);
        do {
            if (slot->data00) {
                DAT_1465a34c0(slot->data00);
                slot->data00 = 0;
                slot->finish00 = 0;
                slot->capacity00 = 0;
            }
            if (reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->data00) {
                DAT_1465a34c0(reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->data00);
                reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->data00 = 0;
                reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->finish00 = 0;
                reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) - 0x80)->capacity00 = 0;
            }
            slot = reinterpret_cast<Slot_14260e1e0*>(reinterpret_cast<char*>(slot) + 0x2040);
            ++j;
        } while (j < self->slotCount);
    }
}
}   // namespace f4m_14260e1e0

// @f4 0x14260e2d0
// ?DestroyData@?$Optional@V?$FixedString@$0IA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@detail@bnet@@AEAAXXZ
namespace f4m_14260e2e0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void detail_Optional_DestroyData(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        DAT_1465a34c0(value1);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint8_t*>(arg1 + 0xa0) = static_cast<uint8_t>(0);
        return;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0xa0) = 0;
    return;
}
}   // namespace f4m_14260e2e0

// @f4 0x14260e320
// ?DoCollectErrorData@?A0xf7e204e1@EventLog@bnet@@YA?AVAsyncOperationProxy@3@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_14260e330 {
// The SDK's block allocator hook and the network singleton.
extern unsigned __int64 impl_Memory_s_allocator;
extern unsigned __int64 bnet_g_bnet;

namespace bnet
{
struct HttpResponseInfo;

class Product;
class GlobalInfo;

// The base of every request object.
class BaseHttpRequest
{
public:
    unsigned char m_storage[1];
};

// The session a request is built for.
class Session
{
public:
    Session() {}
};

// A request handed to the network: the object and the call that releases it.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_pfnRelease)
            m_pfnRelease(m_p);
    }

    T* m_p;
    void (*m_pfnRelease)(T*);
};

// The handle an issued operation is tracked through.
class AsyncOperationProxy
{
public:
    AsyncOperationProxy(void* apOperation);
    ~AsyncOperationProxy();

    void* m_pOperation;
    void* m_pContext;
};

template <class Result, class Info>
class Callback
{
public:
    void* m_vptr;
};

// The product data a request is built from.  // src: reasoned
class Product
{
public:
    char m_pad000[0x590];
    unsigned __int64 m_productId;
    char m_pad598[0x10];
    char m_productPath[0x100];
};

// The per-network state a request is built against.  // src: reasoned
class GlobalInfo
{
public:
    unsigned char m_marker;
};

// The error report request of the event log.  // src: PDB 1.10.155
// The constructor is not in the shared symbol map; this wrapper namespace binds its call to 0x14260b1f0.
namespace FUN_14260b1e0 {
class CollectErrorRequest : public BaseHttpRequest
{
public:
    static void* operator new(size_t, void* apMemory) { return apMemory; }
    static void operator delete(void*, void*) {}

    CollectErrorRequest(const GlobalInfo& arInfo, unsigned __int64 productId, const char* apPath,
                        const char* apMessage, const Callback<void, HttpResponseInfo>& arCallback);

    unsigned char m_body[0x23627];

};
}  // namespace FUN_14260b1e0
using FUN_14260b1e0::CollectErrorRequest;

class EventLog
{
public:
    static AsyncOperationProxy DoCollectErrorData(char* apMessage, const Callback<void, HttpResponseInfo>& arCallback);
};

class Network
{
public:
    AsyncOperationProxy bnet_Network_Push(UniquePtr<BaseHttpRequest>&& arRequest);
};
}  // namespace bnet

bnet::Product* bnet_GlobalInfo_GetProduct(const bnet::Session& arSession);
void impl_StringUtil_CodePointLength(char* apText);
bnet::UniquePtr<bnet::BaseHttpRequest> impl_UniquePtrFactory_Create_4(bnet::BaseHttpRequest* apRequest);

// src: PDB 1.10.155
bnet::AsyncOperationProxy bnet::EventLog::DoCollectErrorData(char* apMessage, const bnet::Callback<void, bnet::HttpResponseInfo>& arCallback)
{
    bnet::GlobalInfo globalInfo;
    bnet::Product* product = bnet_GlobalInfo_GetProduct(bnet::Session());
    unsigned __int64 productId = product->m_productId;
    char* productPath = product->m_productPath;
    impl_StringUtil_CodePointLength(productPath);

    return ((bnet::Network*)bnet_g_bnet)->bnet_Network_Push(impl_UniquePtrFactory_Create_4(
        new ((void*)((void* (*)(size_t))impl_Memory_s_allocator)(0x23628))
            bnet::CollectErrorRequest(globalInfo, productId, productPath, apMessage, arCallback)));
}
}   // namespace f4m_14260e330

// @f4 0x14260e400
// ?DoCollectLogData@?A0xf7e204e1@EventLog@bnet@@YA?AVAsyncOperationProxy@3@PEBDW4Environment@EventLogType@3@00AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_14260e410 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pSource;
    void* pNetwork;
    void* pSubscription;
    void* pId;
    ~AsyncOperationProxy();
};
}

// The game's allocation hooks: the request objects of this unit are built in memory they hand out.
extern void* (*impl_Memory_s_allocator)(size_t uiSize);

inline void* operator new(size_t, void* pPlace)
{
    return pPlace;
}

inline void operator delete(void*, void*)
{
}

// src: PC_PDB_2019 0x142625850 the callback base every bnet request carries
struct CbBase_142625850
{
};

namespace bnet
{
class BaseHttpRequest;
class HttpResponseInfo;
class Network;
class Product;

template<class T> class UniquePtr;

template<class Result, class Info> class Callback;

namespace _impl
{
// src: PDB 1.10.155 bnet::_impl::StdAllocator: the stateless allocator bnet hands to its containers
template<class T> class StdAllocator
{
};
}

namespace EventLogType
{
// src: PDB 1.10.155 bnet::EventLogType::Environment: the environment an event is reported for
enum Environment : int
{
    DEV = 0,
    LIVE = 1
};
}
}

namespace bnet_std
{
struct void_t
{
};
}

// src: PDB 1.10.155 bnet::AsyncOperationProxy: the operation handle the request queue hands back


namespace bnet
{
// src: PDB 1.10.155 bnet::UniquePtr: an owned pointer and the function that releases it
template<class T> class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_pDeleter)
            m_pDeleter(m_pObject);
    }

    T* m_pObject;
    void (*m_pDeleter)(T*);
};

// src: PDB 1.10.155 bnet::BaseHttpRequest: the request base the factory wraps
class BaseHttpRequest
{
};

// src: PDB 1.10.155 bnet::Callback: the response handler a request calls back into
template<class Result, class Info> class Callback : public CbBase_142625850
{
};

// src: PDB 1.10.155 bnet::GlobalInfo: the process-wide bnet state handle
class GlobalInfo
{
};

// src: PDB 1.10.155 bnet::Product: the product block of the global info
class Product
{
public:
    char m_unknown000[0x590];
    char const* pszProductId;
    char m_unknown598[0x10];
    char szName[1];
};

// src: PDB 1.10.155 bnet::Network: the request queue a new request is pushed to
class Network
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(UniquePtr<BaseHttpRequest>&& arRequest);
};

// src: PDB 1.10.155 bnet::Network instance
extern Network* bnet_g_bnet;

// src: PDB 1.10.155 bnet::GlobalInfo::GetProduct
extern Product* bnet_GlobalInfo_GetProduct(GlobalInfo* pInfo);

// src: PDB 1.10.155 bnet::_impl::StringUtil::CodePointLength
extern size_t impl_StringUtil_CodePointLength(char* pszText);

// src: PDB 1.10.155 bnet::_impl::UniquePtrFactory::Create<bnet::BaseHttpRequest>
extern UniquePtr<BaseHttpRequest> impl_UniquePtrFactory_Create_4(BaseHttpRequest* pRequest);

namespace EventLog
{
namespace
{

// src: PDB 1.10.155 bnet::EventLog::CollectLogRequest: the queued request that reports one event batch
struct CollectLogRequest : BaseHttpRequest
{
    CollectLogRequest(void const* pAllocator, char const* pszProductId, void const* pProductName,
        char const* pszEventData, int environment, char const* pszDataA, char const* pszDataB,
        CbBase_142625850 const& arCallback);

    char m_body[0x23628];
};

// src: PDB 1.10.155 bnet::EventLog::DoCollectLogData
bnet::AsyncOperationProxy DoCollectLogData(char* pszEventData, EventLogType::Environment environment, char* pszDataA,
    char* pszDataB, Callback<bnet_std::void_t, HttpResponseInfo>& arCallback)
{
    GlobalInfo kInfo;
    _impl::StdAllocator<char> kAllocator;
    Product* pProduct = bnet_GlobalInfo_GetProduct(&kInfo);
    char const* pszProductId = pProduct->pszProductId;
    char* pszProductName = pProduct->szName;
    impl_StringUtil_CodePointLength(pszProductName);
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_4(
        new (impl_Memory_s_allocator(sizeof(CollectLogRequest))) CollectLogRequest(&kAllocator, pszProductId,
            pszProductName, pszEventData, environment, pszDataA, pszDataB, arCallback)));
}
}
}
}
}   // namespace f4m_14260e410

// @f4 0x14260e510
// ?DoCollectLogDataBatch@?A0xf7e204e1@EventLog@bnet@@YA?AVAsyncOperationProxy@3@W4Environment@EventLogType@3@V?$ArrayView@UEvent@EventLog@bnet@@@3@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet
namespace f4m_14260e520 {
namespace bnet {
class AsyncOperationProxy {
public:
    void* source;
    ~AsyncOperationProxy();
};

namespace EventLog {
struct BatchRange { uint64_t first, last; };
struct RequestTag { RequestTag() {} };
struct Environment {
    char reserved[0x590];
    void* endpoint;
    char reservedAfterEndpoint[0x10];
    char name[1];
};
extern Environment* bnet_GlobalInfo_GetProduct(const RequestTag&);
extern size_t impl_StringUtil_CodePointLength(const char*);
extern void* (*impl_Memory_s_allocator)(size_t);
struct CollectLogBatchRequest_FUN_14260b3b0 {
    char storage[0x23628];
    CollectLogBatchRequest_FUN_14260b3b0(const RequestTag&, void*, const char*, unsigned, BatchRange, void*);
};
typedef CollectLogBatchRequest_FUN_14260b3b0 Request;
struct OwnedRequest {
    Request* request;
    void (*release)(Request*);
    ~OwnedRequest() { if (release) release(request); request = 0; }
};
extern OwnedRequest impl_UniquePtrFactory_Create_4(Request*);
struct Client { AsyncOperationProxy bnet_Network_Push(const OwnedRequest&); };
extern Client* bnet_g_bnet;

// src: reasoned from the CollectLogBatchRequest vtable and client dispatch.
AsyncOperationProxy SubmitLogBatch(unsigned count, const BatchRange& range, void* callback)
{
    Environment* env = bnet_GlobalInfo_GetProduct(RequestTag());
    void* endpoint = env->endpoint;
    const char* name = env->name;
    impl_StringUtil_CodePointLength(name);
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create_4(
        new (impl_Memory_s_allocator(sizeof(Request))) Request(RequestTag(), endpoint, name, count, range, callback)));
}
}
}
}   // namespace f4m_14260e520

// @f4 0x14260eb60
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_14260eb70 {
class CallbackWrapper_14260eb70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260eb70Ptr
{
public:
    ~CallbackWrapper_14260eb70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260eb70* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260eb70*);
};

CallbackWrapper_14260eb70Ptr bnet_CallbackFactory_Create_4(CallbackWrapper_14260eb70& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackWrapper_14260eb70Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260eb70.
class CallbackWrapper_14260eb70
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x14260eb70
bnet_UniquePtr_dtor_4 CallbackWrapper_14260eb70::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_14260eb70

// @f4 0x14260ebc0
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_14260ebd0 {
class CallbackWrapper_14260ebd0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260ebd0Ptr
{
public:
    ~CallbackWrapper_14260ebd0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260ebd0* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260ebd0*);
};

CallbackWrapper_14260ebd0Ptr bnet_CallbackFactory_Create_5(CallbackWrapper_14260ebd0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_14260ebd0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260ebd0.
class CallbackWrapper_14260ebd0
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x14260ebd0
bnet_UniquePtr_dtor_4 CallbackWrapper_14260ebd0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_5(*this));
}
}   // namespace f4m_14260ebd0

// @f4 0x14260ec20
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_14260ec30 {
class CallbackWrapper_14260ec30;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_14260ec30Ptr
{
public:
    ~CallbackWrapper_14260ec30Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_14260ec30* m_ptr;
    void (*m_deleter)(CallbackWrapper_14260ec30*);
};

CallbackWrapper_14260ec30Ptr bnet_CallbackFactory_Create_6(CallbackWrapper_14260ec30& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_3(CallbackWrapper_14260ec30Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14260ec30.
class CallbackWrapper_14260ec30
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x14260ec30
bnet_UniquePtr_dtor_4 CallbackWrapper_14260ec30::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_3(bnet_CallbackFactory_Create_6(*this));
}
}   // namespace f4m_14260ec30

// @f4 0x14260ed70
// ?Set@?$FixedWString@$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD@Z
namespace f4m_14260ed80 {
uint64_t impl_StringUtil_CodePointLength(void* source);
uint64_t impl_FixedWString_Set_2(void* object, void* source, uint64_t count);

uint64_t impl_FixedWString_Set_3(void* object, void* source)
{
    uint64_t count = impl_StringUtil_CodePointLength(source);
    return impl_FixedWString_Set_2(object, source, count + 1);
}
}   // namespace f4m_14260ed80

// @f4 0x14260ef50
// ?Set@?$FixedWString@$0JG@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD@Z
namespace f4m_14260ef60 {
uint64_t impl_StringUtil_CodePointLength(void* source);
uint64_t impl_FixedWString_Set(void* object, void* source, uint64_t count);

uint64_t impl_FixedWString_Set_4(void* object, void* source)
{
    uint64_t count = impl_StringUtil_CodePointLength(source);
    return impl_FixedWString_Set(object, source, count + 1);
}
}   // namespace f4m_14260ef60

// @f4 0x14260f130
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_14260f140 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void detail_FixedString_Append_9(SubObject* sub);

void bnet_HttpRequest_SetAdditionalInfo(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    detail_FixedString_Append_9(sub);
}
}   // namespace f4m_14260f140

// @f4 0x14260f200
// ?SetError@?$HttpRequest@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_14260f210 {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void impl_UniquePtrFactory_StaticCast_4(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    impl_UniquePtrFactory_StaticCast_4(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14260f210

// @f4 0x14260f670
// ?_Reallocate@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_14260f680 {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*impl_Memory_s_allocator)(size_t byteCount); // allocation hook
extern "C" void (*DAT_1465a34c0)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)impl_Memory_s_allocator(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { DAT_1465a34c0(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** std_Uninit_move_2(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_2(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace f4m_14260f680

// @f4 0x14260f700
// ?_Reallocate@?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_
namespace f4m_14260f710 {
extern "C" {
    extern void* (*impl_Memory_s_allocator)(unsigned long long);
    extern void (*DAT_1465a34c0)(void*);
}

namespace bnet {

class WideStringPair {
public:
    WideStringPair(WideStringPair&& o);
    ~WideStringPair();
    char pad[0x2040];
};

namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};
}
}

typedef bnet::WideStringPair WSP;
typedef bnet::_impl::StdAllocator<WSP> WSPAlloc;
typedef std::_Wrap_alloc<WSPAlloc> WSPWrap;

struct _Elem_14260f460;
void DestroyRange_14260f460(void* a, _Elem_14260f460* first, _Elem_14260f460* last);

struct Vec {
    WSP* m0;
    WSP* m1;
    WSP* m2;
};

void std_vector_Reallocate_2(Vec* v, unsigned __int64 count)
{
    WSP* p = (WSP*)impl_Memory_s_allocator(count * sizeof(WSP));
    std::_Nonscalar_ptr_iterator_tag tag;
    WSPWrap al;
    try {
        std::_Uninit_move(v->m0, v->m1, p, al, (WSP*)0, tag);
    } catch (...) {
        DAT_1465a34c0(p);
        throw;
    }
    WSP* last = v->m1;
    WSP* first = v->m0;
    long long n = last - first;
    if (first) {
        DestroyRange_14260f460(v, (_Elem_14260f460*)first, (_Elem_14260f460*)last);
        DAT_1465a34c0(v->m0);
    }
    v->m2 = p + count;
    v->m1 = p + n;
    v->m0 = p;
}

template WSP* std::_Uninit_move<WSP*, WSP*, WSPAlloc, WSP>(
    WSP*, WSP*, WSP*, WSPWrap&, WSP*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14260f710

// @f4 0x14260f7d0
// ?_Reallocate@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_14260f7e0 {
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

extern void* (*impl_Memory_s_allocator)(unsigned long long a_size);
extern void (*DAT_1465a34c0)(void* a_ptr);

template <>
inline wchar_t* bnet::_impl::StdAllocator<wchar_t>::allocate(size_t count)
{
    return (wchar_t*)impl_Memory_s_allocator(count * sizeof(wchar_t));
}
template <>
inline void bnet::_impl::StdAllocator<wchar_t>::deallocate(wchar_t* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

wchar_t* std_Uninit_move(wchar_t* first, wchar_t* last, wchar_t* dest, WideAlloc& al, wchar_t* val,
                      std::_Nonscalar_ptr_iterator_tag tag);

inline wchar_t* _Uninit_move(wchar_t* first, wchar_t* last, wchar_t* dest, WideAlloc& al, wchar_t* val,
                             std::_Scalar_ptr_iterator_tag)
{
    return std_Uninit_move(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_Reallocate_3(size_t count);
    void std_vector_resize_2(size_t _Newsize);

};


void WideVector::std_vector_Reallocate_3(size_t count)
{
    _Alty _Alval(this->_Getal());
    pointer _Ptr = _Alval.allocate(count);
    try
    {
        _Uninit_move(this->_Myfirst, this->_Mylast, _Ptr, _Alval, std::_Val_type(this->_Myfirst), std::_Ptr_cat(this->_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Alval.deallocate(_Ptr, count);
        throw;
    }
    size_type _Size = size();
    if (this->_Myfirst != 0)
    {
        _Destroy(this->_Myfirst, this->_Mylast);
        _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    }
    this->_Myend = _Ptr + count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}
}   // namespace f4m_14260f7e0

// @f4 0x14260f860
// ?_Reserve@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_14260f870 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Reallocate(vec, cap);
    }
}
}   // namespace f4m_14260f870

// @f4 0x14260f8f0
// ?_Reserve@?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_imp
namespace f4m_14260f900 {
// std::vector<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>,bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector {
    // bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>,bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>>: 8256 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[8256];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_2(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_2(std_vector_Grow_to(size() + count));
    }
}
}   // namespace f4m_14260f900

// @f4 0x14260f990
// ?_Reserve@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_14260f9a0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142933750 {
    char data[0x2];
};
struct Vector_142933750 {
    Element_142933750* first;
    Element_142933750* last;
    Element_142933750* end;
};
void std_vector_Reallocate_3(Vector_142933750* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_142933750(const Vector_142933750* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x2-byte elements (reallocation by std_vector_Reallocate_3).
void std_vector_Reserve_2(Vector_142933750* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_3(vector, GrowTo_142933750(vector, size + count));
    }
}
}   // namespace f4m_14260f9a0

// @f4 0x14260fa20
// ?_Tidy@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@IEAAXXZ
namespace f4m_14260fa30 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260fa30

// @f4 0x14260fa50
// ?_Tidy@?$vector@ULevelData@JsonBuilder@_impl@bnet@@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@std@@IEAAXXZ
namespace f4m_14260fa60 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260fa60

// @f4 0x14260fa80
// ?_Tidy@?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_impl@2
namespace f4m_14260fa90 {
extern void (*DAT_1465a34c0)(void* apMemory);
void std_vector_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_3(void** apThis)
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
}   // namespace f4m_14260fa90

// @f4 0x14260fb10
// ?_Xlen@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@IEBAXXZ
namespace f4m_14260fb20 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14260fb20

// @f4 0x14260fb30
// ?_Xlen@?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_impl@2
namespace f4m_14260fb40 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14260fb40

// @f4 0x14260fb50
// ?_Xlen@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@IEBAXXZ
namespace f4m_14260fb60 {
// std_vector_Xlen_3: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_3()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14260fb60

// @f4 0x14260fbf0
// ?append@?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD@Z
namespace f4m_14260fc00 {
void detail_FixedString_Append_9(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_9(apThis);
	return apThis;
}
}   // namespace f4m_14260fc00

// @f4 0x14260fc10
// ?append@?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_14260fc20 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_14260fc20

// @f4 0x14260ff50
// ?clear@?$FixedVector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@$0BA@$00V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@b
namespace f4m_14260ff60 {
// impl_FixedVector_clear: empties a container: when its range is empty impl_FixedVector_ClearStaticBuffer runs, otherwise the range goes to
// std_vector_Destroy and is closed; the count goes to 0 either way. The container and its items are
// private stand-ins in own words.

struct Item;

struct Container
{
    void impl_FixedVector_clear();
    void impl_FixedVector_ClearStaticBuffer();
    void std_vector_Destroy(Item* first, Item* last);

    Item* first;
    Item* last;
    uint8_t unknown010[0x8];
    uint64_t count;
};

void Container::impl_FixedVector_clear()
{
    if (first == last)
    {
        impl_FixedVector_ClearStaticBuffer();
    }
    else
    {
        std_vector_Destroy(first, last);
        last = first;
    }
    count = 0;
}
}   // namespace f4m_14260ff60

// @f4 0x14260ffc0
// ?clear@?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_impl@2
namespace f4m_14260ffd0 {
extern "C" {
    void std_vector_Destroy(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    std_vector_Destroy(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_14260ffd0

// @f4 0x142610030
// ?construct@?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_impl@bnet@@QEAAXPEAV?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@
namespace f4m_142610040 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void detail_FixedString_ctor(void* self, const void* other); // copy-constructs the base part
void detail_FixedString_ctor_2(void* self, const void* other);  // copy-constructs the member

struct Base_142610040
{
    char data[0x80];
    Base_142610040(const Base_142610040& other) { detail_FixedString_ctor(this, &other); }
    ~Base_142610040();
};

struct Member_142610040
{
    void* data[2];
    Member_142610040(const Member_142610040& other) { detail_FixedString_ctor_2(this, &other); }
    ~Member_142610040();
};

struct Value_142610040 : Base_142610040
{
    Member_142610040 member;
    Value_142610040(const Value_142610040& other) : Base_142610040(other), member(other.member)
    {
    }
};

struct Allocator_142610040
{
    void impl_StdAllocator_construct(Value_142610040* p, const Value_142610040& value);
};

void Allocator_142610040::impl_StdAllocator_construct(Value_142610040* p, const Value_142610040& value)
{
    ::new ((void*)p) Value_142610040(value);
}
}   // namespace f4m_142610040

// @f4 0x142610290
// ?erase@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@QEAA?AV?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@_W@std@@@std@@@2@V?$_Vector_const_iterator@V?$_Vector_val@U?$_Simple_types@_W@std@@@std
namespace f4m_1426102a0 {
// std::vector<uint16_t>; the member below is its range erase (VS2012 <vector>).
struct WordVector : std::vector<uint16_t>
{
    iterator std_vector_erase(const_iterator first_arg, const_iterator last_arg);
};

// erase(first, last): clears when the range is the whole vector, else moves the tail down over the hole.
WordVector::iterator WordVector::std_vector_erase(const_iterator first_arg, const_iterator last_arg)
{
    if (first_arg == begin() && last_arg == end())
        clear();
    else if (first_arg != last_arg)
    {
        iterator first = _Make_iter(first_arg);
        iterator last = _Make_iter(last_arg);

        if (first != last)
        {
            pointer ptr = std::_Move(last._Ptr, this->_Mylast, first._Ptr);
            _Destroy(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    return _Make_iter(first_arg);
}
}   // namespace f4m_1426102a0

// @f4 0x142610440
// ?push_back@?$FixedVector@PEB_W$02$00V?$StdAllocator@PEB_W@_impl@bnet@@@_impl@bnet@@QEAAXAEBQEB_W@Z
namespace f4m_142610450 {
extern void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t newCap);
extern void std_vector_push_back(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x3) {
            impl_FixedVector_CopyStaticToDynamic(self, nextCount);
            std_vector_push_back(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_142610450

// @f4 0x1426104c0
// ?push_back@?$FixedVector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@$0BA@$00V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@
namespace f4m_1426104d0 {
namespace bnet
{
    // Wide fixed-capacity string (name part of an HTTP header, 0x80 bytes).
    class HeaderName
    {
    public:
        HeaderName(HeaderName&& arOther) { detail_FixedString_ctor(this, &arOther); }
        ~HeaderName();

        static void detail_FixedString_ctor(HeaderName* apThis, HeaderName* apOther);

        void* pBegin;        // 00
        void* pEnd;          // 08
        void* pCapacity;     // 10
        unsigned __int64 uiLength;  // 18
        wchar_t Local[48];   // 20
    };

    // Wide fixed-capacity string (value part of an HTTP header, 0x1FC0 bytes).
    class HeaderValue
    {
    public:
        HeaderValue(HeaderValue&& arOther) { detail_FixedString_ctor_2(this, &arOther); }
        ~HeaderValue();

        static void detail_FixedString_ctor_2(HeaderValue* apThis, HeaderValue* apOther);

        void* pBegin;        // 00
        void* pEnd;          // 08
        void* pCapacity;     // 10
        unsigned __int64 uiLength;  // 18
        wchar_t Local[4048]; // 20
    };

    struct HttpHeader
    {
        __forceinline HttpHeader(HttpHeader&& arOther) : Name(static_cast<HeaderName&&>(arOther.Name)), Value(static_cast<HeaderValue&&>(arOther.Value)) {}

        HeaderName Name;     // 0000
        HeaderValue Value;   // 0080
    };

    class HttpHeaderVector
    {
    public:
        void push_back(HttpHeader&& arHeader) { std_vector_push_back_2(this, &arHeader); }
        static void std_vector_push_back_2(HttpHeaderVector* apThis, HttpHeader* apHeader);

        HttpHeader* pBegin;     // 00
        HttpHeader* pEnd;       // 08
        HttpHeader* pCapacity;  // 10
    };

    class HttpHeaderList
    {
    public:
        enum { LOCAL_CAPACITY = 16 };

        void PushBack(HttpHeader&& arHeader);
        void MoveToHeap(unsigned __int64 auiCapacity) { impl_FixedVector_CopyStaticToDynamic_2(this, auiCapacity); }
        static void impl_FixedVector_CopyStaticToDynamic_2(HttpHeaderList* apThis, unsigned __int64 auiCapacity);

        HttpHeaderVector Heap;          // 00
        unsigned __int64 uiSize;        // 18
        HttpHeader* GetLocal() { return reinterpret_cast<HttpHeader*>(LocalStorage); }
        char LocalStorage[LOCAL_CAPACITY * sizeof(HttpHeader)];  // 20
    };

    // src: reasoned name (append to a header list with 16 in-place slots that spills into a vector)
    void HttpHeaderList::PushBack(HttpHeader&& arHeader)
    {
        if (Heap.pBegin != Heap.pEnd)
        {
            Heap.push_back(static_cast<HttpHeader&&>(arHeader));
            uiSize = Heap.pEnd - Heap.pBegin;
            return;
        }

        unsigned __int64 uiNewSize = uiSize + 1;
        if (uiNewSize > LOCAL_CAPACITY)
        {
            MoveToHeap(uiNewSize);
            Heap.push_back(static_cast<HttpHeader&&>(arHeader));
            uiSize = Heap.pEnd - Heap.pBegin;
        }
        else
        {
            new (&GetLocal()[uiNewSize - 1]) HttpHeader(static_cast<HttpHeader&&>(arHeader));
            ++uiSize;
        }
    }
}
}   // namespace f4m_1426104d0

// @f4 0x1426105a0
// ?push_back@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@QEAAX$$QEAPEB_W@Z
namespace f4m_1426105b0 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_3(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1426105b0

// @f4 0x142610630
// ?push_back@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@QEAAXAEBQEB_W@Z
namespace f4m_142610640 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_142610640

// @f4 0x1426106c0
// ?push_back@?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_im
namespace f4m_1426106d0 {
// src: vector reserve symbol and element constructors in the target.

namespace bnet {
template <size_t Capacity>
struct NetStringStorage {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t length;
    wchar_t local[Capacity];
};
struct HeaderName : NetStringStorage<48> {
    void detail_FixedString_ctor(HeaderName& source);
    HeaderName(HeaderName&& source) { detail_FixedString_ctor(source); }
    void bnet_NetString_dtor();
    ~HeaderName() { bnet_NetString_dtor(); }
};
struct HeaderValue : NetStringStorage<4048> {
    void detail_FixedString_ctor_2(HeaderValue& source);
    HeaderValue(HeaderValue&& source) { detail_FixedString_ctor_2(source); }
};
struct HttpHeader {
    HeaderName name;
    HeaderValue value;
    HttpHeader(HttpHeader&& source)
        : name(std::move(source.name)), value(std::move(source.value)) {}
};
}
static_assert(sizeof(bnet::HttpHeader) == 8256, "HTTP header stride");

class bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector {
public:
    bnet::HttpHeader* first;
    bnet::HttpHeader* last;
    bnet::HttpHeader* limit;

    void _Reserve(size_t extra);
    void push_back(bnet::HttpHeader&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector::push_back(bnet::HttpHeader&& entry)
{
    std::allocator<bnet::HttpHeader> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::HttpHeader> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::HttpHeader> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_1426106d0

// @f4 0x1426107d0
// ?reserve@?$vector@PEB_WV?$StdAllocator@PEB_W@_impl@bnet@@@std@@QEAAX_K@Z
namespace f4m_1426107e0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_1426107e0

// @f4 0x142610810
// ?reserve@?$vector@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@V?$StdAllocator@V?$HttpHeader@V?$NetString@$0DA@$00$00@bnet@@V?$NetString@$0PNA@$00$00@2@@bnet@@@_impl
namespace f4m_142610820 {
struct _142610820_Item {
    uint8_t data[0x2040];
};

extern "C" void __fastcall std_vector_Reallocate_2(void* v, size_t n);


struct _142610820_Vec {
    _142610820_Item* first;
    _142610820_Item* last;
    _142610820_Item* end;

    // src: reasoned name
    void Reserve_142610820(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _142610820_Vec::Reserve_142610820(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x7f01fc07f01fcull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(this, n);
    }
}
}   // namespace f4m_142610820

// @f4 0x142610870
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_761a956714b46e17e88dcfef586f7e7e>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142610880 {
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
}   // namespace f4m_142610880

// @f4 0x1426108b0
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_b03e91aa70ad18dc8c2bb34f59e295dc>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426108c0 {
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
}   // namespace f4m_1426108c0

// @f4 0x1426108f0
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_cb01a8382207de35475da81539317ca7>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142610900 {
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
}   // namespace f4m_142610900

// @f4 0x1426109d0
// ?resize@?$FixedString@_W$0HNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426109e0 {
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
    void std_vector_Reallocate_3(size_t count);
    void std_vector_resize_2(size_t _Newsize);

};

struct FixedWideString_1426109e0 : WideVector
{
    size_t m_size;
    wchar_t m_buffer[2000];

    void detail_FixedString_resize(size_t a_newSize);
};

void FixedWideString_1426109e0::detail_FixedString_resize(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_resize_2(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 1999)
    {
        std_vector_resize_2(a_newSize + 1);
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
}   // namespace f4m_1426109e0

// @f4 0x142610a80
// ?resize@?$FixedString@_W$0JG@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142610a90 {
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
    void std_vector_Reallocate_3(size_t count);
    void std_vector_resize_2(size_t _Newsize);

};

struct FixedWideString_142610a90 : WideVector
{
    size_t m_size;
    wchar_t m_buffer[150];

    void detail_FixedString_resize_2(size_t a_newSize);
};

void FixedWideString_142610a90::detail_FixedString_resize_2(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_resize_2(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 149)
    {
        std_vector_resize_2(a_newSize + 1);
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
}   // namespace f4m_142610a90

// @f4 0x142610b30
// ?resize@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@QEAAX_K@Z
namespace f4m_142610b40 {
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
    void std_vector_Tidy_4();  // _Tidy
    void std_vector_Reallocate_3(size_t count);
    void std_vector_resize_2(size_t newSize);

};

// src: PDB 1.10.155
// std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> >::resize
void WideVector::std_vector_resize_2(size_t newSize)
{
    if (newSize < size())
        erase(begin() + newSize, end());
    else if (size() < newSize)
    {
        _Alty allocator(this->_Getal());
        size_t additional = newSize - size();
        if (_Unused_capacity() < additional)
        {
            if (max_size() - size() < additional)
                _Xlen();
            size_t wanted = size() + additional;
            size_t newCapacity = capacity();
            newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
            if (newCapacity < wanted)
                newCapacity = wanted;
            std_vector_Reallocate_3(newCapacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, newSize - size(), allocator, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            std_vector_Tidy_4();
            throw;
        }
        this->_Mylast += newSize - size();
    }
}
}   // namespace f4m_142610b40
