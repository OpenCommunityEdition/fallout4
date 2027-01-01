#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include <algorithm>
#include <atomic>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>

// @f4 0x14261f030
// ??$Log@VBdkNetworkLogT@bnet@@@Logger@bnet@@SAXW4LoggerSeverity@1@PEB_WZZ
namespace f4m_14261f040 {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_BdkNetworkLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_BdkNetworkLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Network" channel when it is enabled.  src: STRING "BDK Network"
void bnet_Logger_Log_2(int32_t level, const char* format, ...)
{
    if (bnet_BdkNetworkLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(level, bnet_BdkNetworkLogT_s_channel, "BDK Network", format, args);
    }
}
}   // namespace f4m_14261f040

// @f4 0x14261f070
// ??$New@VFileChunk@bnet@@QEAVFileDownloader@2@PEAEAEAK_KAEAPEAVSharedMutex@_impl@2@@Memory@_impl@bnet@@SAPEAVFileChunk@2@$$QEBQEAVFileDownloader@2@$$QEAPEAEAEAK$$QEA_KAEAPEAVSharedMutex@12@@Z
namespace f4m_14261f080 {
extern "C" { extern void* const impl_Memory_s_allocator; }
struct H { void* m_inner; };
struct B { void* m_val; };
struct C { unsigned int m_val; };
struct D { void* m_val; };
struct E { void* m_val; };
// src: reasoned
namespace bnet_FileChunk_ctor { struct Obj { Obj(void*, void*, unsigned long long, void*, void*); }; }
void* impl_Memory_New(H* h, B* b, C* c, D* d, E* e) {
  return new (((void* (*)(size_t))impl_Memory_s_allocator)(0x30)) bnet_FileChunk_ctor::Obj(h->m_inner ? (char*)h->m_inner + 0x148 : 0, b->m_val, (unsigned long long)c->m_val, d->m_val, e->m_val);
}
}   // namespace f4m_14261f080

// @f4 0x14261f130
// ??0?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEB_W@Z
namespace f4m_14261f140 {
struct Storage_14261f140
{
    Storage_14261f140() { memset(this, 0, offsetof(Storage_14261f140, owned) + sizeof(owned)); current = begin; }
    ~Storage_14261f140();

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

struct Buffer_14261f140
{
    Buffer_14261f140(const char* string);

    Storage_14261f140 storage;
};

size_t impl_StringUtil_CodePointLength(const char* string);
void impl_FixedString_Set(Buffer_14261f140* buffer, const char* data, size_t size);

Buffer_14261f140::Buffer_14261f140(const char* string)
{
    impl_FixedString_Set(this, string, impl_StringUtil_CodePointLength(string) + 1);
}
}   // namespace f4m_14261f140

// @f4 0x14261f190
// ??0?$FixedString@_W$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEB_W_K@Z
namespace f4m_14261f1a0 {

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

struct Obj_14261f1a0
{
    Obj_14261f1a0();
    void detail_FixedString_Append();

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

Obj_14261f1a0::Obj_14261f1a0() : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    detail_FixedString_Append();
}

}   // namespace f4m_14261f1a0

// @f4 0x14261f1e0
// ??0?$FixedWString@$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEB_W_K@Z
namespace f4m_14261f1f0 {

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

struct Obj_14261f1f0
{
    Obj_14261f1f0();
    void detail_FixedString_Append();

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

Obj_14261f1f0::Obj_14261f1f0() : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    detail_FixedString_Append();
}

}   // namespace f4m_14261f1f0

// @f4 0x14261f250
// ??0FileDownloader@bnet@@QEAA@PEBDPEAE_K2AEBV?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@1@AEBVOnOperationCompleted@1@AEBUPlatformInfo@ConnectionInfo@1@@Z
namespace f4m_14261f260 {
extern unsigned char DAT_143052598[];
extern unsigned char DAT_1430525f8[];
extern unsigned char DAT_143052608[];
extern unsigned char DAT_143052628[];
void bnet_HttpConnection_ctor(__int64);
void bnet_BaseFileDownloader_ctor(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct M0_14261f260_FUN_14269e660 { __int64 d[1]; M0_14261f260_FUN_14269e660(__int64 p0, __int64 p1, __int64 p2, __int64 p3, __int64 p4, __int64 p5) { bnet_BaseFileDownloader_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14261f260_FUN_14269e660(); };
struct C_14261f260 {
    M0_14261f260_FUN_14269e660 m0;
    unsigned char pad8[16];
    __int64 f18;
    unsigned char pad20[256];
    __int64 f120;
    unsigned char pad128[32];
    __int64 f148;
    unsigned char pad150[624];
    int f3c0;
    unsigned char pad3c4[28];
    __int64 f3e0;
    __int64 f3e8;
    unsigned char f3f0;
    C_14261f260(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5, __int64 arg6);
};
C_14261f260::C_14261f260(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5, __int64 arg6)
    : m0(arg1, arg2, arg3, arg4, arg5, arg6)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143052598;
    f18 = (__int64)DAT_1430525f8;
    f120 = (__int64)DAT_143052608;
    f148 = (__int64)DAT_143052628;
    f3c0 = 1;
    bnet_HttpConnection_ctor(self + 968);
    f3e0 = 0;
    f3e8 = 0;
    f3f0 = 0;
    _InterlockedExchange((long*)((char*)self + 0x3f4), (long)0);
    _InterlockedExchange((long*)((char*)self + 0x3f8), (long)0);
    _InterlockedExchange((long*)((char*)self + 0x3fc), (long)0);
}
}   // namespace f4m_14261f260

// @f4 0x14261f310
// ??0FileDownloader@bnet@@QEAA@PEBDPEAE_KAEBV?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@1@AEBVOnOperationCompleted@1@AEBUPlatformInfo@ConnectionInfo@1@@Z
namespace f4m_14261f320 {
extern unsigned char DAT_143052598[];
extern unsigned char DAT_1430525f8[];
extern unsigned char DAT_143052608[];
extern unsigned char DAT_143052628[];
extern unsigned char bnet_BaseFileDownloader_UNKNOWN_SIZE[];
void bnet_HttpConnection_ctor(__int64);
void bnet_BaseFileDownloader_ctor(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct M0_14261f320_FUN_14269e660 { __int64 d[1]; M0_14261f320_FUN_14269e660(__int64 p0, __int64 p1, __int64 p2, __int64 p3, __int64 p4, __int64 p5) { bnet_BaseFileDownloader_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14261f320_FUN_14269e660(); };
struct C_14261f320 {
    M0_14261f320_FUN_14269e660 m0;
    unsigned char pad8[16];
    __int64 f18;
    unsigned char pad20[256];
    __int64 f120;
    unsigned char pad128[32];
    __int64 f148;
    unsigned char pad150[624];
    int f3c0;
    unsigned char pad3c4[28];
    __int64 f3e0;
    __int64 f3e8;
    unsigned char f3f0;
    C_14261f320(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5);
};
C_14261f320::C_14261f320(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5)
    : m0(arg1, arg2, arg3, *(__int64*)bnet_BaseFileDownloader_UNKNOWN_SIZE, arg4, arg5)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143052598;
    f18 = (__int64)DAT_1430525f8;
    f120 = (__int64)DAT_143052608;
    f148 = (__int64)DAT_143052628;
    f3c0 = 1;
    bnet_HttpConnection_ctor(self + 968);
    f3e0 = 0;
    f3e8 = 0;
    f3f0 = 0;
    _InterlockedExchange((long*)((char*)self + 0x3f4), (long)0);
    _InterlockedExchange((long*)((char*)self + 0x3f8), (long)0);
    _InterlockedExchange((long*)((char*)self + 0x3fc), (long)0);
}
}   // namespace f4m_14261f320

// @f4 0x14261f3d0
// ??1?$FixedString@_W$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_14261f3e0 {
extern void (*DAT_1465a34c0)(void* storage);

struct BufferRange
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* allocationEnd;

    void detail_FixedString_dtor();
};

void BufferRange::detail_FixedString_dtor()
{
    if (begin)
    {
        DAT_1465a34c0(begin);
        begin = 0;
        end = 0;
        allocationEnd = 0;
    }
}
}   // namespace f4m_14261f3e0

// @f4 0x14261f400
// ??1?$FixedWString@$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_14261f410 {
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
}   // namespace f4m_14261f410

// @f4 0x14261f430
// ??1FileDownloader@bnet@@UEAA@XZ
namespace f4m_14261f440 {
extern void impl_Observable_Destroy(void*);
extern void bnet_HttpConnection_Close(void*);
extern void bnet_HttpConnection_dtor(void*);
extern void bnet_BaseFileDownloader_dtor(void*);
struct JobStorage {virtual ~JobStorage(); __int64 field08; unsigned __int64 field10;};
struct JobCollectionStorage {virtual ~JobCollectionStorage(); unsigned __int64 field020[32];};
struct OperationStorage {virtual ~OperationStorage(); unsigned __int64 field128,field130,field138,field140;};
struct DownloaderInterface {virtual ~DownloaderInterface(); unsigned __int64 field150[79];};
struct Downloader_FUN_14269e660:JobStorage,JobCollectionStorage,OperationStorage,DownloaderInterface {virtual ~Downloader_FUN_14269e660();};
struct FileContainerBase {unsigned __int64 field00,field08,field10; ~FileContainerBase(){bnet_HttpConnection_dtor(this);}};
struct FileContainer:FileContainerBase {};
class bnet_FileDownloader_dtor:public Downloader_FUN_14269e660 {public: FileContainer files; virtual ~bnet_FileDownloader_dtor();};
// src: RTTI FileDownloader destructor, 0x14261f440
bnet_FileDownloader_dtor::~bnet_FileDownloader_dtor()
{
    field140=static_cast<unsigned __int64>(_InterlockedOr64(&field08,0));
    impl_Observable_Destroy(static_cast<OperationStorage*>(this));
    bnet_HttpConnection_Close(&files);
}
}   // namespace f4m_14261f440

// @f4 0x14261f4e0
// ??4?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEB_W@Z
namespace f4m_14261f4f0 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedString_Set(void* apThis, const void* apString, __int64 aiLength);

void* impl_FixedString_op_assign(void* apThis, const void* apString)
{
	impl_FixedString_Set(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_14261f4f0

// @f4 0x14261f560
// ??_GFileDownloader@bnet@@UEAAPEAXI@Z
namespace f4m_14261f570 {
void bnet_FileDownloader_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14261f560(void* apArg1, int apArg2)
{
    bnet_FileDownloader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14261f570

// @f4 0x14261f590
// ?AbortRequest@FileDownloader@bnet@@AEAAXXZ
namespace f4m_14261f5a0 {
typedef void* HINTERNET;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(HINTERNET handle);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();

struct HttpRequest {
    std::aligned_storage<0x3e0, 8>::type requestState;
    HINTERNET handle;
    uint32_t requestStatus;
    DWORD error;
    uint32_t callbackStatus;
    volatile long closeStarted;
    volatile long callbackPending;

    void bnet_FileDownloader_AbortRequest();
};

void HttpRequest::bnet_FileDownloader_AbortRequest()
{
    if (handle && _InterlockedExchange(&closeStarted, 1) == 0) {
        if (!WinHttpCloseHandle(handle)) {
            DWORD closeError = GetLastError();
            if (error == 0 && closeError != 0) {
                error = closeError;
                bnet_FileDownloader_AbortRequest();
            }
            _InterlockedExchange(&callbackPending, 0);
        }
    }
}
}   // namespace f4m_14261f5a0

// @f4 0x14261f870
// ?Cancel@FileDownloader@bnet@@UEAAXXZ
namespace f4m_14261f880 {
extern "C" void bnet_FileDownloader_AbortRequest(void* self);

struct Obj_14261f880 {
    uint64_t unk000;
    uint8_t unk008[0x3e4];
    uint32_t unk3ec;
};

extern "C" void bnet_FileDownloader_Cancel(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    Obj_14261f880* obj = reinterpret_cast<Obj_14261f880*>(base);
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x2CC) == 0) {
        obj->unk3ec = 0x2EF1;
        bnet_FileDownloader_AbortRequest(base);
    }
    uint64_t* vtable = *reinterpret_cast<uint64_t**>(base);
    typedef void (*Fn)(void*, uint64_t);
    Fn fn = reinterpret_cast<Fn>(vtable[4]);
    fn(base, 0x3000000000008ULL);
}
}   // namespace f4m_14261f880

// @f4 0x14261f8c0
// ?DoAbort@FileDownloader@bnet@@MEAAXXZ
namespace f4m_14261f8d0 {
extern "C" void bnet_FileDownloader_AbortRequest(void* self);
extern "C" void detail_Composite_DoAbort(void* self);

struct Cls_14261f8d0 {
    void* vtable;
    uint8_t unk08[0x3B8];
    volatile long unk3C0;
};

extern "C" void bnet_FileDownloader_DoAbort(Cls_14261f8d0* self)
{
    bool result = reinterpret_cast<bool(__fastcall*)(Cls_14261f8d0*)>(
        reinterpret_cast<void**>(self->vtable)[5])(self);
    if (result) {
        return;
    }
    _InterlockedExchange(&self->unk3C0, 2);
    bnet_FileDownloader_AbortRequest(self);
    detail_Composite_DoAbort(self);
}
}   // namespace f4m_14261f8d0

// @f4 0x14261f900
// ?DoGetNextChunk@FileDownloader@bnet@@MEAA?AW4BNetError@2@XZ
namespace f4m_14261f910 {
// src: RTTI (bnet::FileDownloader, virtual slot 9); Resume is a reasoned name.
// It refuses with the "cancelled" result (code 8 in category 3, the result the cancel path posts after
// ERROR_WINHTTP_OPERATION_CANCELLED) once the download was cancelled; otherwise marks it running again, reads the next
// chunk ("Reading file: %ls") and returns the current result.
namespace bnet {

// A result packs its category into the top 16 bits and its code into the low dword.
typedef unsigned long long Result;

inline Result MakeResult(unsigned int auiCategory, unsigned int auiCode)
{
    return ((Result)auiCategory << 48) | auiCode;
}

class FileDownloader;
}

void bnet_FileDownloader_Read(bnet::FileDownloader* apDownloader);

namespace bnet {

class FileDownloader
{
public:
    enum State
    {
        kState_Idle = 0,
        kState_Running = 1,
        kState_Cancelled = 2
    };

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Cancel();
    virtual void SetResult(Result aResult);
    virtual bool IsDone();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual Result Resume();

    void ReadNextChunk() { bnet_FileDownloader_Read(this); }   // "Reading file: %ls"

    std::atomic<Result> kResult;   // 008
    char pad010[0x3c0 - 0x10];
    std::atomic<int> iState;       // 3c0
};

Result FileDownloader::Resume()
{
    if (iState == kState_Cancelled)
        return MakeResult(3, 8);
    iState = kState_Running;
    ReadNextChunk();
    return kResult;
}

}
}   // namespace f4m_14261f910

// @f4 0x14261f980
// ?DoIsCompleted@FileDownloader@bnet@@MEBA_NXZ
namespace f4m_14261f990 {
// bnet::FileDownloader, from the RTTI class key and its vtable. src: RTTI.
//
// Only the members this function touches are named; the run in between is the
// rest of the downloader's state. The counters and the transfer state are atomics,
// which is why they are read with a compare-exchange load.
namespace bnet {

struct FileDownloader {
    void** vtable;                           // 0x000
    std::atomic<uint64_t> transferState;     // 0x008
    uint8_t unk010[0x150];                   // 0x010
    std::atomic<uint32_t> transferLockOwner; // 0x160
    uint8_t unk164[0x25C];                   // 0x164
    uint32_t state3C0;                       // 0x3C0
    uint8_t unk3C4[0x28];                    // 0x3C4
    uint32_t state3EC;                       // 0x3EC
    uint8_t flag3F0;                         // 0x3F0
    uint8_t unk3F1[3];                       // 0x3F1
    std::atomic<uint32_t> idleFlag3F4;       // 0x3F4
    std::atomic<uint32_t> active3F8;         // 0x3F8
    std::atomic<uint32_t> active3FC;         // 0x3FC

    bool IsIdle();
};

}

bool detail_Composite_DoIsCompleted(bnet::FileDownloader* self);

// True while the base downloader has work and this one has no transfer left to
// run. src: reasoned name; the idle test its own Stop() (virtual slot 3) consults.
bool bnet::FileDownloader::IsIdle()
{
    bool unlocked = (transferState.load() != 0 || state3EC != 0)
        && transferLockOwner.load() == 0;
    return detail_Composite_DoIsCompleted(this)
        && flag3F0
        && active3F8.load() == 0
        && active3FC.load() == 0
        && !unlocked;
}
}   // namespace f4m_14261f990

// @f4 0x14261fa50
// ?DoPump@?$Parallel@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@MEAAXXZ
namespace f4m_14261fa60 {
namespace bnet {

struct Job {
    uint64_t f00;
    std::atomic<int64_t> error;
};

struct JobEntry {
    Job* pJob;
    uint64_t f08;
};

namespace ta {
struct NonThreadSafe {};
struct ErrorPropagation {};
}

template <class ThreadPolicy, class ErrorPolicy>
class Parallel;

} // namespace bnet

extern void detail_Composite_DoPump(void* apSelf);
extern bnet::JobEntry* detail_Composite_End(void* apSelf);
extern void bnet_Job_Pump(bnet::Job* apJob);

namespace bnet {

template <class ThreadPolicy, class ErrorPolicy>
class Parallel {
public:
    virtual ~Parallel();
    virtual void v1();
    virtual void Execute();
    virtual void v3();
    virtual void PropagateError(int64_t aError);
    virtual void v5();
    virtual void Finish();

    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    JobEntry* pBegin;
    JobEntry* pEnd;
    uint64_t f30;
    uint64_t f38;
    JobEntry Sentinel;

    JobEntry* Begin() {
        return (pBegin != pEnd) ? pBegin : &Sentinel;
    }
};

// src: RTTI (bnet::Parallel<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>, virtual slot 2)
template <>
void Parallel<ta::NonThreadSafe, ta::ErrorPropagation>::Execute() {
    detail_Composite_DoPump(this);
    for (JobEntry* it = Begin(); it != detail_Composite_End(this); ++it) {
        bnet_Job_Pump(it->pJob);
        Job* pJob = it->pJob;
        if (pJob->error.load() != 0) {
            PropagateError(pJob->error.load());
        }
    }
    Finish();
}

} // namespace bnet
}   // namespace f4m_14261fa60

// @f4 0x14261faf0
// ?DoPump@FileDownloader@bnet@@MEAAXXZ
namespace f4m_14261fb00 {
namespace bnet {

// A value read and written only with interlocked operations (a read is an interlocked OR with 0).
template <class T> class Atomic;

template <>
class Atomic<int>
{
public:
    int Load() { return _InterlockedOr(&value, 0); }
    void Store(int v) { _InterlockedExchange(&value, v); }
    int Exchange(int v) { return _InterlockedExchange(&value, v); }

    long value;
};

template <class T>
class Atomic<T*>
{
public:
    T* Load() { return reinterpret_cast<T*>(_InterlockedOr64(&value, 0)); }

    __int64 value;   // a T*
};

namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
}

class Error;

Error* bnet_WindowsToSDKError_GetError(int code);

extern void* (*impl_Memory_s_allocator)(size_t size);   // allocation function pointer (the Request's memory comes from it)
extern void* bnet_FileChunk_UNKNOWN_SIZE;

template <class ThreadPolicy, class ErrorPolicy>
class Parallel
{
public:
    virtual ~Parallel();
    virtual void Unknown1();   // slot 1, name unknown
    virtual void Execute();
    virtual void Unknown3();   // slot 3, name unknown
    virtual void SetError(Error* error);   // slot 4; name guessed from its use

    Atomic<Error*> mError;   // 0x08
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0A0;   // 0x0a0
    void* unk0A8;   // 0x0a8
    void* unk0B0;   // 0x0b0
    void* unk0B8;   // 0x0b8
    void* unk0C0;   // 0x0c0
    void* unk0C8;   // 0x0c8
    void* unk0D0;   // 0x0d0
    void* unk0D8;   // 0x0d8
    void* unk0E0;   // 0x0e0
    void* unk0E8;   // 0x0e8
    void* unk0F0;   // 0x0f0
    void* unk0F8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
};

class RequestListener;

// The object FileDownloader creates for each download (constructor 0x1425de040; name unknown).
class Request_FUN_1425de040
{
public:
    Request_FUN_1425de040(RequestListener* listener, void* arg2, size_t arg3, void* arg4, void* arg5);

    bool Succeeded() const   // name guessed: true when the status is clear
    {
        if (pCategory == bnet_FileChunk_UNKNOWN_SIZE)
            return status == 0;
        return pCategory == 0;
    }

    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* status;            // 0x18
    void* pCategory;         // 0x20
    void* unk028;            // 0x28
};

// A callback handed to FileDownloader's completion step; the release function runs on destruction.
class Callback
{
public:
    ~Callback()
    {
        if (pRelease)
            pRelease(pContext);
    }

    void* pContext;               // 0x00
    void (*pRelease)(void*);      // 0x08
    void* unk10;                  // 0x10
};

Callback impl_UniquePtrFactory_Create(Request_FUN_1425de040* request);

// The interface the request reports back through (a second base class of FileDownloader, at 0x148).
class RequestListener
{
public:
    virtual void Unknown0();   // slot 0, name unknown
};

class FileDownloader : public Parallel<ta::NonThreadSafe, ta::ErrorPropagation>, public RequestListener
{
public:
    virtual void Execute();

    void bnet_FileDownloader_AbortRequest();
    void bnet_BaseFileDownloader_OnChunkReady(const Callback& callback);
    void bnet_BaseFileDownloader_OnFailure(Error* error);
    void bnet_BaseFileDownloader_UnsetFromChunk();

    Request_FUN_1425de040* mRequest; // 0x150
    void* mArg5;                     // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1a0
    void* unk1A8;   // 0x1a8
    void* unk1B0;   // 0x1b0
    void* unk1B8;   // 0x1b8
    void* unk1C0;   // 0x1c0
    void* unk1C8;   // 0x1c8
    void* unk1D0;   // 0x1d0
    void* unk1D8;   // 0x1d8
    void* unk1E0;   // 0x1e0
    void* unk1E8;   // 0x1e8
    void* unk1F0;   // 0x1f0
    void* unk1F8;   // 0x1f8
    void* unk200;   // 0x200
    void* unk208;   // 0x208
    void* unk210;   // 0x210
    void* unk218;   // 0x218
    void* unk220;   // 0x220
    void* unk228;   // 0x228
    void* unk230;   // 0x230
    void* unk238;   // 0x238
    void* unk240;   // 0x240
    void* unk248;   // 0x248
    void* unk250;   // 0x250
    void* unk258;   // 0x258
    void* unk260;   // 0x260
    void* unk268;   // 0x268
    void* unk270;   // 0x270
    void* unk278;   // 0x278
    void* unk280;   // 0x280
    void* unk288;   // 0x288
    void* unk290;   // 0x290
    void* unk298;   // 0x298
    void* unk2A0;   // 0x2a0
    void* unk2A8;   // 0x2a8
    void* unk2B0;   // 0x2b0
    void* unk2B8;   // 0x2b8
    void* unk2C0;   // 0x2c0
    void* unk2C8;   // 0x2c8
    void* unk2D0;   // 0x2d0
    void* unk2D8;   // 0x2d8
    void* unk2E0;   // 0x2e0
    void* unk2E8;   // 0x2e8
    void* unk2F0;   // 0x2f0
    void* unk2F8;   // 0x2f8
    void* unk300;   // 0x300
    void* unk308;   // 0x308
    void* unk310;   // 0x310
    void* unk318;   // 0x318
    void* unk320;   // 0x320
    void* unk328;   // 0x328
    void* unk330;   // 0x330
    void* unk338;   // 0x338
    void* unk340;   // 0x340
    void* unk348;   // 0x348
    void* unk350;   // 0x350
    void* unk358;   // 0x358
    void* unk360;   // 0x360
    void* unk368;   // 0x368
    void* unk370;   // 0x370
    void* unk378;   // 0x378
    void* unk380;   // 0x380
    void* mArg2;                     // 0x388
    void* unk390;                    // 0x390
    void* mArg4;                     // 0x398
    void* unk3A0;   // 0x3a0
    void* unk3A8;   // 0x3a8
    void* unk3B0;   // 0x3b0
    void* unk3B8;   // 0x3b8
    Atomic<int> mState;              // 0x3c0
    int unk3C4;   // 0x3c4
    void* unk3C8;   // 0x3c8
    void* unk3D0;   // 0x3d0
    void* unk3D8;   // 0x3d8
    void* unk3E0;   // 0x3e0
    unsigned mArg3;                  // 0x3e8
    int mErrorCode;                  // 0x3ec
    void* unk3f0;                    // 0x3f0
    Atomic<int> mStarted;            // 0x3f8
    Atomic<int> mPending;            // 0x3fc
};

// src: reasoned name (FileDownloader's virtual slot 2; it overrides Parallel::Execute and calls it first)
void FileDownloader::Execute()
{
    Parallel<ta::NonThreadSafe, ta::ErrorPropagation>::Execute();

    if (mStarted.Load() == 0)
    {
        if (mErrorCode != 0 && mError.Load() == 0)
        {
            Error* error = bnet_WindowsToSDKError_GetError(mErrorCode);
            SetError(error);
        }
        if (mError.Load() != 0)
        {
            bnet_BaseFileDownloader_OnFailure(mError.Load());
            return;
        }
    }

    if (mState.Load() == 2)
        return;
    if (mPending.Exchange(0) == 0)
        return;

    bnet_BaseFileDownloader_UnsetFromChunk();
    void* arg4 = mArg4;
    void* arg2 = mArg2;
    void* memory = impl_Memory_s_allocator(sizeof(Request_FUN_1425de040));
    mRequest = new (memory) Request_FUN_1425de040(this, arg2, mArg3, arg4, mArg5);
    mArg3 = 0;
    if (mRequest->Succeeded())
    {
        mState.Store(3);
        bnet_FileDownloader_AbortRequest();
    }
    else
        mState.Store(0);
    bnet_BaseFileDownloader_OnChunkReady(impl_UniquePtrFactory_Create(mRequest));
}

}
}   // namespace f4m_14261fb00

// @f4 0x142620180
// ?IsSslCertificateIgnored@BaseFileDownloader@bnet@@IEBA_NXZ
namespace f4m_142620190 {
uint32_t bnet_GlobalInfo_IsSslCertificateIgnored(uint32_t* out);

// Reasoned: calls bnet_GlobalInfo_IsSslCertificateIgnored with a scratch output (its argument is not used).
uint32_t bnet_BaseFileDownloader_IsSslCertificateIgnored(void*)
{
    uint32_t scratch;
    return bnet_GlobalInfo_IsSslCertificateIgnored(&scratch);
}
}   // namespace f4m_142620190

// @f4 0x1426201b0
// ?OnChunkReady@BaseFileDownloader@bnet@@IEAAX$$QEAV?$UniquePtr@VFileChunk@bnet@@@2@@Z
namespace f4m_1426201c0 {
// bnet_BaseFileDownloader_OnChunkReady: a member of bnet::FileDownloader (it sits among the FileDownloader functions and is called from
// one). Creates a request through the client, marks it and hands it the completion callback, then gives the request
// to the executor if there is one, else starts it directly.

namespace bnet
{
    // src: reasoned (an owning pointer with a deleter function: {object, deleter})
    template <class T>
    struct UniquePtr
    {
        typedef void (*Deleter)(T*);

        UniquePtr() : pObject(0), pDeleter(0) {}

        template <class U>
        UniquePtr(UniquePtr<U>&& arOther) : pObject(arOther.pObject), pDeleter((Deleter)arOther.pDeleter)
        {
            arOther.pObject = 0;
            arOther.pDeleter = 0;
        }

        ~UniquePtr()
        {
            if (pDeleter)
                pDeleter(pObject);
        }

        UniquePtr& operator=(UniquePtr&& arOther)
        {
            Deleter pOldDeleter = pDeleter;
            pDeleter = arOther.pDeleter;
            arOther.pDeleter = pOldDeleter;
            T* pOldObject = pObject;
            pObject = arOther.pObject;
            arOther.pObject = pOldObject;
            arOther.Reset();
            return *this;
        }

        void Reset()
        {
            if (pDeleter)
                pDeleter(pObject);
            pObject = 0;
        }

        T* operator->() const { return pObject; }

        T* pObject;          // 00
        Deleter pDeleter;    // 08
    };

    struct Callback;

    // src: reasoned (the client's request object, reduced)
    class Request
    {
    public:
        virtual ~Request();
        virtual void Start();

        char unk08[8];
        bool bOwnedByDownloader;           // 10
        UniquePtr<Callback> spCallback;    // 18
    };

    class DownloadRequest : public Request
    {
    };

    // src: reasoned (the HTTP client interface: slot 4 creates a request)
    class Client
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual UniquePtr<DownloadRequest> CreateRequest();
    };

    // src: reasoned (the request executor: slot 3 runs a request)
    class Executor
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Execute(UniquePtr<Request>& arRequest);
    };

    // src: reasoned (bnet::FileDownloader: its neighbouring functions are members; reduced)
    class FileDownloader
    {
    public:
        void bnet_BaseFileDownloader_OnChunkReady(UniquePtr<Callback>&& arCallback);

        char unk000[0x3A8];
        Client* pClient;          // 3A8
        char unk3B0[8];
        Executor* pExecutor;      // 3B8
    };

    void FileDownloader::bnet_BaseFileDownloader_OnChunkReady(UniquePtr<Callback>&& arCallback)
    {
        UniquePtr<DownloadRequest> spRequest = pClient->CreateRequest();
        DownloadRequest* pRequest = spRequest.pObject;
        pRequest->bOwnedByDownloader = true;
        pRequest->spCallback = std::move(arCallback);
        UniquePtr<Request> spBase(std::move(spRequest));
        if (pExecutor)
            pExecutor->Execute(spBase);
        else
            spBase->Start();
    }
}
}   // namespace f4m_1426201c0

// @f4 0x142620290
// ?OnDataAvailable@FileDownloader@bnet@@AEAAXK@Z
namespace f4m_1426202a0 {
extern "C" __declspec(dllimport) int __stdcall WinHttpReadData(void* request, void* buffer, unsigned long toRead, unsigned long* bytesRead);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

struct HttpRequest_1426202a0;
void bnet_FileDownloader_AbortRequest(HttpRequest_1426202a0* self);

static const uint32_t& Min_1426202a0(const uint32_t& a, const uint32_t& b)
{
    return a < b ? a : b;
}

struct HttpRequest_1426202a0
{
    char pad0[0x388];
    char* buffer;           // 0x388
    uint32_t expected;      // 0x390
    char pad1[0x3e0 - 0x394];
    void* request;          // 0x3e0
    uint32_t received;      // 0x3e8
    uint32_t error;         // 0x3ec

    void bnet_FileDownloader_OnDataAvailable(uint32_t count);
};

void HttpRequest_1426202a0::bnet_FileDownloader_OnDataAvailable(uint32_t count)
{
    if (expected - received != 0)
    {
        uint32_t remaining = expected - received;
        if (!WinHttpReadData(request, buffer + received, Min_1426202a0(remaining, count), 0))
        {
            unsigned long err = GetLastError();
            if (error == 0 && err != 0)
            {
                error = err;
                bnet_FileDownloader_AbortRequest(this);
            }
        }
    }
}
}   // namespace f4m_1426202a0

// @f4 0x142620310
// ?OnError@?$Parallel@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@AEAAXPEAVJob@2@UErrorPropagation@ta@2@@Z
namespace f4m_142620320 {
// src: PDB 1.10.155
// bnet::ta::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>::OnError(Job*, ErrorPropagation)
//
// Reads the job's 64-bit state word twice under a full barrier: the first read decides whether the
// error has to be reported at all, the second hands the observed value to the sequence's error handler.
// Reproducing the two hand-written barrier loops (an interlocked OR with an empty mask) is what keeps
// the compare-exchange shape and the handler call's vtable slot.

namespace bnet
{
namespace ta
{

struct NonThreadSafe { };
struct ErrorPropagation { };

class Job
{
public:
    long long pad0;
    volatile __int64 state;     // 0x08
};

class Sequence
{
public:
    virtual void OnJobStarted();
    virtual void OnJobFinished();
    virtual void OnJobCancelled();
    virtual void OnJobSucceeded();
    virtual void OnErrorReported(__int64 state);
};

} // namespace ta
} // namespace bnet

void bnet_Parallel_OnError(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace f4m_142620320

// @f4 0x142620360
// ?OnFailure@BaseFileDownloader@bnet@@IEAAXW4BNetError@2@@Z
namespace f4m_142620370 {
// src: reasoned name unknown; kept as the placeholder.
// Starts the object's job once: makes a task, hands it the argument, notifies the object, then gives the task
// to the executor (or runs it in place when there is none).

class Task142620370
{
public:
    virtual void v00();
    virtual void Run();

    uint8_t unk08[0x28 - 0x08];
    void* pArg;
};

typedef void (*TaskDeleter142620370)(Task142620370* p);

// A task pointer that owns the task through its deleter.
struct TaskPtr142620370
{
    TaskPtr142620370(TaskPtr142620370& other) : pTask(other.pTask), pDeleter(other.pDeleter)
    {
        other.pTask = 0;
        other.pDeleter = 0;
    }
    ~TaskPtr142620370()
    {
        if (pDeleter)
            pDeleter(pTask);
    }

    Task142620370* pTask;
    TaskDeleter142620370 pDeleter;
};

// The same handle, seen through its base type.
struct TaskBasePtr142620370
{
    TaskBasePtr142620370(TaskPtr142620370& other) : pTask(other.pTask), pDeleter(other.pDeleter)
    {
        other.pTask = 0;
        other.pDeleter = 0;
    }
    ~TaskBasePtr142620370()
    {
        if (pDeleter)
            pDeleter(pTask);
    }

    Task142620370* pTask;
    TaskDeleter142620370 pDeleter;
};

class TaskFactory142620370
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual TaskPtr142620370 Create();
};

class TaskExecutor142620370
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void Submit(TaskBasePtr142620370& arTask);
};

class Job142620370
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void OnStart(void* apArg);

    void bnet_BaseFileDownloader_OnFailure(void* apArg);

    uint8_t unk08[0x160 - 0x08];
    volatile long iStarted;
    uint8_t unk164[0x3a8 - 0x164];
    TaskFactory142620370* pFactory;
    uint8_t unk3b0[0x3b8 - 0x3b0];
    TaskExecutor142620370* pExecutor;
};

void Job142620370::bnet_BaseFileDownloader_OnFailure(void* apArg)
{
    if (_InterlockedExchange(&iStarted, 1) == 0)
    {
        TaskPtr142620370 task = pFactory->Create();
        task.pTask->pArg = apArg;
        OnStart(apArg);
        TaskBasePtr142620370 moved(task);
        if (pExecutor)
            pExecutor->Submit(moved);
        else
            moved.pTask->Run();
    }
}
}   // namespace f4m_142620370

// @f4 0x142620450
// ?OnHeadersAvailable@FileDownloader@bnet@@AEAAXXZ
namespace f4m_142620460 {
struct Object;

struct Object
{
    uint8_t pad0[0x3e0];
    void* m3e0; // +0x3e0
    uint8_t pad3e8[0x4];
    int m3ec; // +0x3ec
};

void bnet_FileDownloader_AbortRequest(void*);
extern "C" __declspec(dllimport) int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void*, int);

void bnet_FileDownloader_OnHeadersAvailable(Object* apArg1)
{
    int result = WinHttpQueryDataAvailable(apArg1->m3e0, 0);
    if (result == 0)
    {
        int result2 = GetLastError();
        if (apArg1->m3ec == 0 && result2 != 0)
        {
            apArg1->m3ec = result2;
            bnet_FileDownloader_AbortRequest(apArg1);
            return;
        }
    }
}
}   // namespace f4m_142620460

// @f4 0x1426204a0
// ?OnReadComplete@FileDownloader@bnet@@AEAAXK@Z
namespace f4m_1426204b0 {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* request, unsigned long* bytes);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

extern uint64_t bnet_BaseFileDownloader_UNKNOWN_SIZE;

struct HttpRequest_1426204b0;
void bnet_FileDownloader_AbortRequest(HttpRequest_1426204b0* self);
void bnet_BaseFileDownloader_OnFailure(HttpRequest_1426204b0* self, uint64_t code);
void bnet_BaseFileDownloader_SubstractBytesRead(HttpRequest_1426204b0* self, uint64_t count);

struct HttpRequest_1426204b0
{
    char pad0[0x390];
    uint32_t expected;      // 0x390
    char pad1[4];
    uint64_t pending;       // 0x398
    uint64_t owner;         // 0x3a0
    char pad2[0x3c0 - 0x3a8];
    long state;             // 0x3c0
    char pad3[0x3e0 - 0x3c4];
    void* request;          // 0x3e0
    uint32_t received;      // 0x3e8
    uint32_t error;         // 0x3ec
    char pad5[0x3fc - 0x3f0];
    long done;              // 0x3fc

    void bnet_FileDownloader_OnReadComplete(uint32_t count);
};

void HttpRequest_1426204b0::bnet_FileDownloader_OnReadComplete(uint32_t count)
{
    if (count != 0)
    {
        received += count;
        bnet_BaseFileDownloader_SubstractBytesRead(this, count);
        if (expected - received != 0)
        {
            if (!WinHttpQueryDataAvailable(request, 0))
            {
                unsigned long err = GetLastError();
                if (error == 0 && err != 0)
                {
                    error = err;
                    bnet_FileDownloader_AbortRequest(this);
                }
            }
        }
        else
        {
            _InterlockedExchange(&done, 1);
            if (pending == 0)
            {
                _InterlockedExchange(&state, 4);
                bnet_FileDownloader_AbortRequest(this);
            }
        }
    }
    else if (owner == bnet_BaseFileDownloader_UNKNOWN_SIZE)
    {
        pending = received;
        _InterlockedExchange(&done, 1);
    }
    else if (pending > 0)
    {
        bnet_BaseFileDownloader_OnFailure(this, 0x17000000000005ULL);
    }
    else
    {
        _InterlockedExchange(&done, 1);
    }
}
}   // namespace f4m_1426204b0

// @f4 0x1426205a0
// ?OnSendRequestComplete@FileDownloader@bnet@@AEAAXXZ
namespace f4m_1426205b0 {
typedef void* HINTERNET;
extern "C" __declspec(dllimport) int __stdcall WinHttpReceiveResponse(HINTERNET hRequest, void* lpReserved);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

namespace bnet {

// src: PDB 1.10.155
class FileDownloader {
public:
    void bnet_FileDownloader_AbortRequest();

private:
    void OnSendRequestComplete();

    char pad[0x3e0];
    HINTERNET m_hRequest;       // src: reasoned
    char pad2[4];
    unsigned long m_errorCode;  // src: reasoned
};

void FileDownloader::OnSendRequestComplete()
{
    if (!WinHttpReceiveResponse(m_hRequest, NULL)) {
        unsigned long error = GetLastError();
        if (m_errorCode == 0 && error != 0) {
            m_errorCode = error;
            bnet_FileDownloader_AbortRequest();
        }
    }
}

}
}   // namespace f4m_1426205b0

// @f4 0x1426205f0
// ?Read@FileDownloader@bnet@@AEAAXXZ
namespace f4m_142620600 {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* request, unsigned long* bytesAvailable);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;

// Logs a formatted message on the "BDK Network" channel.
void bnet_Logger_Log_2(int level, const wchar_t* format, ...);

// L"Reading file: %ls"
extern const wchar_t DAT_143052678[];

// Wide-character buffer with its storage range.
struct WideBuffer
{
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    size_t Capacity() const { return end - first; }
};

class HttpFileRequest
{
public:
    virtual ~HttpFileRequest();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Fail(uint64_t error);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    WideBuffer path;
    uint64_t unk180;
    wchar_t emptyPath[4];
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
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
    void* file;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    void* request;
    uint32_t unk3e8;
    uint32_t lastError;
    uint32_t unk3f0;
    long closing;
    long unk3f8;

    // Closes the request handle once.
    void bnet_FileDownloader_AbortRequest();

    const wchar_t* GetPath() const { return path.Capacity() > 0 ? path.first : emptyPath; }

    void SetError(unsigned long error)
    {
        if (lastError == 0 && error != 0)
        {
            lastError = error;
            bnet_FileDownloader_AbortRequest();
        }
    }

    void bnet_FileDownloader_Read();
};

// Starts reading the response data, logging the file name; fails when no file is open.
void HttpFileRequest::bnet_FileDownloader_Read()
{
    if (!file)
    {
        Fail(0x17000000000002);
        return;
    }
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 2 && bnet_Logger_s_maxDetail >= 1)
        bnet_Logger_Log_2(2, DAT_143052678, GetPath());
    if (!WinHttpQueryDataAvailable(request, 0))
        SetError(GetLastError());
}
}   // namespace f4m_142620600

// @f4 0x1426206d0
// ?Set@?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAXPEB_W@Z
namespace f4m_1426206e0 {
struct Buffer_1426206e0;

size_t impl_StringUtil_CodePointLength(const char* string);
void impl_FixedString_Set(Buffer_1426206e0* buffer, const char* data, size_t size);

void impl_FixedString_Set_2(Buffer_1426206e0* buffer, const char* string)
{
    impl_FixedString_Set(buffer, string, impl_StringUtil_CodePointLength(string) + 1);
}
}   // namespace f4m_1426206e0

// @f4 0x1426209a0
// ?SubstractBytesRead@BaseFileDownloader@bnet@@IEAAX_K@Z
namespace f4m_1426209b0 {
extern unsigned char DAT_143052510[];
extern unsigned char bnet_BaseFileDownloader_UNKNOWN_SIZE[];
extern unsigned char bnet_Logger_s_minSeverity[];
extern unsigned char bnet_Logger_s_maxDetail[];
extern unsigned char bnet_Logger_s_logFct[];
void bnet_Logger_Log_2(int, __int64, __int64);

__int64 bnet_BaseFileDownloader_SubstractBytesRead(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t12;
    v1002 = (__int64)((__int64)(*(__int64*)bnet_BaseFileDownloader_UNKNOWN_SIZE));
    v1003 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 928) != v1002) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 920));
        if ((unsigned __int64)(v1004) < (unsigned __int64)((__int64)(a1))) {
            if ((__int64)(*(__int64*)bnet_Logger_s_logFct) != (__int64)0) {
                if ((int)(*(int*)bnet_Logger_s_minSeverity) <= (int)2) {
                    if ((int)(*(int*)bnet_Logger_s_maxDetail) >= (int)1) {
                        auto t2 = *(__int64*)((char*)((__int64)(a0)) + 360);
                        v1005 = (__int64)(t2);
                        auto t1 = *(__int64*)((char*)((__int64)(a0)) + 376);
                        v1006 = (__int64)(t1);
                        v1007 = (__int64)(v1006 - v1005);
                        v1008 = (__int64)(v1007 >> (__int64)1);
                        if (v1008 <= 0 && v1008 >= 0) {
                            v1005 = (__int64)((__int64)(a0) + (__int64)392);
                        }
                        v1009 = (__int64)((__int64)DAT_143052510);
                        v1010 = (unsigned int)((int)2);
                        bnet_Logger_Log_2((int)((int)(v1010)), (__int64)(v1009), (__int64)(v1005));
                    }
                }
            }
            v1024 = (__int64)(*(__int64*)((char*)(v1003)));
            v1025 = (__int64)((__int64)562949953421313);
            v1026 = (__int64)(v1003);
            t12 = (__int64)((__int64 (*)(__int64, __int64))(*(__int64*)((char*)(v1024) + 32)))((__int64)(v1026), (__int64)(v1025));
            return (__int64)(t12);
        } else {
          v1002 = (__int64)(v1004 - (__int64)(a1));
          *(__int64*)((char*)((__int64)(a0)) + 920) = (__int64)(v1002);
        }
    }
    return (__int64)(v1002);
}
}   // namespace f4m_1426209b0

// @f4 0x142620b20
// ?resize@?$FixedString@D$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142620b30 {
extern "C" void* memcpy(void* dst, const void* src, size_t n);
extern "C" void* memset(void* dst, int value, size_t n);

namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std {
template <class T, class Allocator>
class vector
{
public:
    void resize(size_t newSize);
    size_t capacity() const { return end - first; }

    T* first;           // 0x00
    T* last;            // 0x08
    T* end;             // 0x10
};
}

// A byte string that keeps its first 0xff characters in an inline buffer until it outgrows it.
class SmallString_142620b30
{
public:
    void detail_FixedString_resize(size_t length);

    std::vector<char, bnet::_impl::StdAllocator<char> > heap;   // 0x00
    size_t length;                                              // 0x18
    char buffer[0x100];                                         // 0x20
};

void SmallString_142620b30::detail_FixedString_resize(size_t newLength)
{
    if (heap.capacity())
    {
        heap.resize(newLength + 1);
        length = newLength;
        return;
    }
    if (newLength > 0xff)
    {
        heap.resize(newLength + 1);
        memcpy(heap.first, buffer, length + 1);
        length = newLength;
        return;
    }
    if (newLength > length)
    {
        memset(buffer + length, 0, newLength - length + 1);
        length = newLength;
        return;
    }
    buffer[newLength] = 0;
    length = newLength;
}
}   // namespace f4m_142620b30
