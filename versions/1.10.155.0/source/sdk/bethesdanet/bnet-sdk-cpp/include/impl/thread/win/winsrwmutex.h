#pragma once
#include <windows.h>

namespace bnet { namespace _impl { class WinSRWMutex; }}

namespace bnet {

namespace _impl {

class WinSRWMutex {
    WinSRWMutex(const bnet::_impl::WinSRWMutex &);
public:
    WinSRWMutex();
    void lock();
    bool try_lock();
    void unlock();
    void lock_shared();
    bool try_lock_shared();
    void unlock_shared();
private:
    bnet::_impl::WinSRWMutex & operator=(const bnet::_impl::WinSRWMutex &);
    _RTL_SRWLOCK m_lock;  // 0x0
};

}  // namespace _impl

}  // namespace bnet
