#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>


// 1.10.163: 0x141b44bd0
namespace f4m_141b44bd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StringPool;
struct StringKey;

struct InsertRequest
{
    StringPool* pool;
    const StringKey* key;
    const void* characters;
    uint32_t characterCount;
    uint32_t byteCount;
    bool wide;
};

void FUN_141b43230(StringPool* pool, const StringKey* key, const void* characters,
                   uint32_t characterCount, uint32_t byteCount, bool wide);

bool FUN_141b44bd0(long* lock, uint32_t& retries, const InsertRequest& request)
{
    const bool acquired = _InterlockedCompareExchange(lock, static_cast<long>(0x80000000u), 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        FUN_141b43230(request.pool, request.key, request.characters, request.characterCount,
                      request.byteCount, request.wide);
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
    else
    {
        _InterlockedDecrement(lock);
        if (retries < 10000)
        {
            ++retries;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace f4m_141b44bd0

// 1.10.163: 0x141b44c70
namespace f4m_141b44c70 {
// src: reasoned name. One attempt at running a job under a shared/exclusive spin lock: when this thread is the only
// holder (count 1) it upgrades to exclusive (0x80000000), runs FUN_141b432d0 between full fences and releases the
// lock; otherwise it drops its share and backs off (Sleep(0) for the first 10000 tries, then Sleep(1)).

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct LockedJobArgs
{
    void* first;      // 00
    void* second;     // 08
    uint16_t count;   // 10
};

void FUN_141b432d0(void* first, void* second, uint16_t count);

bool TryRunLockedJob(volatile long* lock, uint32_t* spinCount, const LockedJobArgs& args)
{
    bool acquired = _InterlockedCompareExchange(lock, (long)0x80000000, 1) == 1;
    if (acquired) {
        _mm_mfence();
        FUN_141b432d0(args.first, args.second, args.count);
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    } else {
        _InterlockedDecrement(lock);
        if (*spinCount < 10000) {
            ++*spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace f4m_141b44c70

// 1.10.163: 0x141b44cf0
namespace f4m_141b44cf0 {
// Windows import: a plain prototype gives a direct call, so declare it dllimport.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int milliseconds);

struct LockWord {
    long state;
};

struct WorkDesc {
    void* first;        // +0x00
    void* second;       // +0x08
    uint16_t word;      // +0x10
    uint32_t dword14;   // +0x14
    uint32_t dword18;   // +0x18
    uint8_t byte1c;     // +0x1c
    uint8_t* flag;      // +0x20
};

void FUN_141b43190(void* first, void* second, uint16_t word, uint32_t dword14, uint32_t dword18, uint8_t byte1c);

bool FUN_141b44cf0(LockWord* lock, uint32_t* spinCount, WorkDesc* work)
{
    bool acquired = _InterlockedCompareExchange(&lock->state, (long)0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        FUN_141b43190(work->first, work->second, work->word, work->dword14, work->dword18, work->byte1c);
        *work->flag = 1;
        _mm_mfence();
        _InterlockedExchange(&lock->state, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->state);
        if (*spinCount < 10000)
        {
            ++*spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace f4m_141b44cf0

// 1.10.163: 0x141b44da0
namespace f4m_141b44da0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TaskArguments
{
    void* first;
    void* second;
    uint16_t kind;
    uint32_t value14;
    uint32_t value18;
    bool flag;
};

void FUN_141b43190(void* first, void* second, uint16_t kind, uint32_t value14, uint32_t value18, bool flag);

struct ExclusiveLock
{
    long state;
};

// Takes the lock exclusively when it is held once (1 -> 0x80000000), runs the task and releases the lock;
// otherwise drops the hold and backs off.
bool FUN_141b44da0(ExclusiveLock* lock, uint32_t& spinCount, const TaskArguments& arguments)
{
    bool acquired = _InterlockedCompareExchange(&lock->state, 0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        FUN_141b43190(arguments.first, arguments.second, arguments.kind, arguments.value14, arguments.value18, arguments.flag);
        _mm_mfence();
        _InterlockedExchange(&lock->state, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->state);
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    return acquired;
}
}   // namespace f4m_141b44da0

// 1.10.163: 0x141b44e40
namespace f4m_141b44e40 {
// Windows import: a plain prototype gives a direct call, so declare it dllimport.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int milliseconds);

struct LockWord {
    long state;
};

struct WorkDesc {
    void* first;        // +0x00
    void* second;       // +0x08
    uint16_t word;      // +0x10
    uint32_t dword14;   // +0x14
    uint32_t dword18;   // +0x18
    uint8_t byte1c;     // +0x1c
    uint8_t* flag;      // +0x20
};

void FUN_141b43190(void* first, void* second, uint16_t word, uint32_t dword14, uint32_t dword18, uint8_t byte1c);

bool FUN_141b44e40(LockWord* lock, uint32_t* spinCount, WorkDesc* work)
{
    bool acquired = _InterlockedCompareExchange(&lock->state, (long)0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        FUN_141b43190(work->first, work->second, work->word, work->dword14, work->dword18, work->byte1c);
        *work->flag = 1;
        _mm_mfence();
        _InterlockedExchange(&lock->state, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->state);
        if (*spinCount < 10000)
        {
            ++*spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace f4m_141b44e40

// 1.10.163: 0x141b44ef0
namespace f4m_141b44ef0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TaskArguments
{
    void* first;
    void* second;
    uint16_t kind;
    uint32_t value14;
    uint32_t value18;
    bool flag;
};

void FUN_141b43190(void* first, void* second, uint16_t kind, uint32_t value14, uint32_t value18, bool flag);

struct ExclusiveLock
{
    long state;
};

// Takes the lock exclusively when it is held once (1 -> 0x80000000), runs the task and releases the lock;
// otherwise drops the hold and backs off.
bool FUN_141b44ef0(ExclusiveLock* lock, uint32_t& spinCount, const TaskArguments& arguments)
{
    bool acquired = _InterlockedCompareExchange(&lock->state, 0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        FUN_141b43190(arguments.first, arguments.second, arguments.kind, arguments.value14, arguments.value18, arguments.flag);
        _mm_mfence();
        _InterlockedExchange(&lock->state, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->state);
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    return acquired;
}
}   // namespace f4m_141b44ef0
