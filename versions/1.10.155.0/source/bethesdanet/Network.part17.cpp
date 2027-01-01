#include "f4_common.h"
#include <atomic>
#include <chrono>
#include <type_traits>

// @f4 0x1425f3890
// ?CheckSendHeartbeat@Network@bnet@@AEAAXXZ
namespace f4m_1425f38a0 {
namespace bnet
{
enum BNetError : int;

namespace _impl
{
class AsyncOperation;
template <class Operation, class Error> class Observable;

// src: Release symbol in the executable.
template <class Subject> class Observer
{
public:
    ~Observer() { Release(); }
    void Release();

private:
    std::aligned_storage<0x20, 8>::type state;
};
}

typedef _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > OperationObserver;
}

// src: Reasoned names from the session checks and periodic dispatch.
typedef std::chrono::system_clock EventClock;
typedef std::chrono::duration<double> DispatchInterval;

struct EventDispatchState
{
    DispatchInterval bnet_InternalBNet_GetHeartbeatInterval();

    std::aligned_storage<0x1b088, 8>::type connectionState;
    void* activeSession;
    std::aligned_storage<0x8c, 4>::type sessionState;
    bool enabled;
    std::aligned_storage<0x169b, 1>::type serviceState;
    EventClock::time_point lastPoll;
    std::atomic<int> sessionMode;
    std::aligned_storage<0x14, 4>::type eventState;
    const char* sessionName;
    const char* sessionNameCapacity;
    const char* sessionNameEnd;
    const char* sessionNameLimit;
    char emptySessionName;

    const char* SessionName() const
    {
        return sessionNameEnd == sessionName ? &emptySessionName : sessionName;
    }

    size_t DispatchMode() const
    {
        return 1 + static_cast<size_t>(sessionMode.load() != 0);
    }
};

extern EventDispatchState* bnet_g_bnet;

// src: Reasoned names from callback creation and the operation observer.
struct DispatchCallback
{
    std::aligned_storage<0x450, 16>::type callbackStorage;
};

struct DispatchCompletion {};

DispatchCallback* bnet_MakeCallback(DispatchCallback* callback, const DispatchCompletion& completion);
bnet::OperationObserver bnet_EventLog_LogHeartbeat(size_t mode, const char* sessionName, DispatchCallback* callback);

// src: Reasoned names from the dispatch timestamp.
struct EventDispatcher
{
    void bnet_Network_CheckSendHeartbeat();

    std::aligned_storage<0x1a6d8, 8>::type dispatcherState;
    EventClock::time_point lastDispatch;
};

// src: Reasoned identification from the clock and session checks.
void EventDispatcher::bnet_Network_CheckSendHeartbeat()
{
    const EventClock::time_point now = EventClock::now();
    EventDispatchState* state = bnet_g_bnet;
    if (state->enabled && state->activeSession)
    {
        if (now > lastDispatch + state->bnet_InternalBNet_GetHeartbeatInterval())
        {
            DispatchCompletion completion;
            DispatchCallback storage;
            DispatchCallback* callback = bnet_MakeCallback(&storage, completion);
            try
            {
                bnet_EventLog_LogHeartbeat(bnet_g_bnet->DispatchMode(), bnet_g_bnet->SessionName(), callback);
            }
            catch (...)
            {
                throw;
            }
            lastDispatch = now;
        }
        state = bnet_g_bnet;
    }
    state->lastPoll = EventClock::now();
}
}   // namespace f4m_1425f38a0
