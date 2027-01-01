#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/pattern/refcount.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/thread/win/winmutex.h"

namespace bnet {

namespace _impl {

class SharedMutex : public RefCount {
public:
    static SharedMutex *Create();

    void lock() { m_mutex.lock(); }
    void unlock() { m_mutex.unlock(); }

protected:
    SharedMutex();
    virtual ~SharedMutex();

private:
    friend class Memory;

    Mutex m_mutex;
};

}  // namespace _impl

}  // namespace bnet
