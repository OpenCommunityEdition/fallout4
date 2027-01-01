#pragma once
#include <windows.h>

namespace bnet {

namespace _impl {

class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
private:
    _RTL_CRITICAL_SECTION m_criticalSection;  // 0x0
};

}  // namespace _impl

}  // namespace bnet
