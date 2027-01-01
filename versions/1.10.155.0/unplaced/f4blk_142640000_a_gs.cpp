#include "f4_common.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <string.h>


// 1.10.163: 0x14264a3a0
namespace f4m_14264a3a0 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

// Text with inline storage for N chars: the heap vector, the length and the characters in place.
template <unsigned N>
class FixedString {
public:
    FixedString() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

    std::vector<char, StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Text with inline storage only.
template <unsigned N>
class InlineString {
public:
    InlineString() : uiLength(0) { acBuffer[0] = 0; }
    void FUN_1425f35b0(const void* apText);   // assigns another string's text

    unsigned __int64 uiReserved;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

}  // namespace _impl

// An error code with its message.
struct BNetErrorInfo {
    explicit BNetErrorInfo(unsigned __int64 auiCode) : uiCode(auiCode) {}

    unsigned __int64 uiCode;
    _impl::InlineString<0x100> kMessage;
};

// The result of a session authentication: the session token and two values that come with it.
struct SessionAuthResult {
    SessionAuthResult() : pValue0(0), pValue1(0) {}

    _impl::FixedString<0x7d0> kToken;
    const void* pValue0;
    const void* pValue1;
};

// What a request reports back (only the text read here).
struct HttpResponseInfo {
    unsigned char acReserved[0x18];
    unsigned char acText[1];   // 0x18
};

}  // namespace bnet

// The listener told about the session refresh.
class SessionListener_14264a3a0 {
public:
    void FUN_142649e40(const bnet::SessionAuthResult& arResult);   // takes the refreshed session
};

// The user processor (only the members used here).
class UserProcessor_14264a3a0 {
public:
    std::shared_ptr<SessionListener_14264a3a0> FUN_1425fcae0();   // the session listener

    unsigned char acReserved[0x1a8];
    unsigned char acObservers[8];           // 0x1a8: who is told about errors
    unsigned int uiFlags;                   // 0x1b0: bit 0 while a refresh runs
};

// The session (only the member used here).
struct Session_14264a3a0 {
    void UpdateRefreshTime() { kLastRefresh = std::chrono::system_clock::now(); }

    unsigned char acReserved[0x1628];
    std::chrono::system_clock::time_point kLastRefresh;   // 0x1628
};

// The session processor (only the member used here).
struct SessionProcessor_14264a3a0 {
    __int64 iDue;   // when the next refresh is due
};

// The library's global state (only the member read here).
struct Core_14264a3a0 {
    unsigned char acReserved[0x1a5cc];
    std::atomic<int> kShuttingDown;   // 0x1a5cc
};

extern Core_14264a3a0* DAT_1466a3978;

void FUN_142645d70(void* apObservers, const bnet::BNetErrorInfo& arError);   // tells the observers about an error

// What the refresh callback captures.
struct RefreshClosure_14264a3a0 {
    SessionProcessor_14264a3a0* pProcessor;
    UserProcessor_14264a3a0* pUser;
    Session_14264a3a0* pSession;
};

// src: reasoned name 0x14264a3a0: the session refresh's completion, called with the result, the error and the reply.
void FUN_14264a3a0(const RefreshClosure_14264a3a0* apThis, void* apOperation, const bnet::SessionAuthResult& arResult,
    unsigned __int64 auiError, const bnet::HttpResponseInfo& arInfo)
{
    if (DAT_1466a3978->kShuttingDown.fetch_or(0) == 0) {
        if (auiError) {
            const void* pMessage = arInfo.acText;
            bnet::BNetErrorInfo kError(auiError);
            kError.kMessage.FUN_1425f35b0(pMessage);
            FUN_142645d70(apThis->pUser->acObservers, kError);
            std::shared_ptr<SessionListener_14264a3a0> spListener = apThis->pUser->FUN_1425fcae0();
            if (spListener)
                spListener->FUN_142649e40(bnet::SessionAuthResult());
        } else {
            std::shared_ptr<SessionListener_14264a3a0> spListener = apThis->pUser->FUN_1425fcae0();
            if (spListener)
                spListener->FUN_142649e40(arResult);
        }
        apThis->pProcessor->iDue = 0;
        apThis->pSession->UpdateRefreshTime();
    }
    apThis->pUser->uiFlags &= ~1u;
}
}   // namespace f4m_14264a3a0

// 1.10.163: 0x14264a550
namespace f4m_14264a550 {
struct Report_14264a550
{
    uint64_t flags;
    uint64_t text;
    uint64_t unk10;
    uint8_t unk18;
};

struct Reporter_14264a550
{
    uint8_t unk00;
};

struct Manager_14264a550
{
    uint8_t pad00[0x1a8];
    Reporter_14264a550 reporter;
};

struct Flags_14264a550
{
    uint64_t value;
    uint8_t expired;
};

struct Context_14264a550
{
    Flags_14264a550* flags;
    Manager_14264a550* manager;
};

extern "C" const char DAT_143058d48[];

extern "C" uint64_t FUN_14259b740(const char* text);
extern "C" void FUN_142645d70(Reporter_14264a550* reporter, Report_14264a550* report);
extern "C" void FUN_14257a330(void* fixedString, const char* text, uint64_t value);

// src: PC_PDB_2019 0x14264a550
void FUN_14264a550(Context_14264a550* context, int64_t threshold, int64_t value)
{
    char storage[0x120];

    if (value < threshold)
    {
        Report_14264a550* report = (Report_14264a550*)storage;
        report->flags = 0x2000000000004ULL;
        report->unk10 = 0;
        report->unk18 = 0;

        uint64_t result = FUN_14259b740(DAT_143058d48);
        FUN_14257a330((uint8_t*)report + 8, DAT_143058d48, result);
        FUN_142645d70((Reporter_14264a550*)((uint8_t*)context->manager + 0x1a8), report);
        context->flags->expired = 1;
    }
    else
    {
        context->flags->value = (uint64_t)value;
    }
}
}   // namespace f4m_14264a550
