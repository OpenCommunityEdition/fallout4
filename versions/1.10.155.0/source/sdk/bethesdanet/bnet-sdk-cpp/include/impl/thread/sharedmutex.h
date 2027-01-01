#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/pattern/refcount.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/thread/win/winmutex.h"

namespace bnet { namespace _impl { class SharedMutex; }}

namespace bnet {

namespace _impl {

class SharedMutex : public bnet::_impl::RefCount {
public:
    static bnet::_impl::SharedMutex * Create();
    void lock();
    void unlock();
protected:
    SharedMutex();
    virtual ~SharedMutex();
private:
    bnet::_impl::Mutex m_mutex;  // 0x10
};

}  // namespace _impl

}  // namespace bnet
