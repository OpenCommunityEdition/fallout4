#pragma once

namespace bnet {

namespace _impl {

template <class MutexT>
class ScopedMutex {
public:
    ScopedMutex(MutexT *mutex) : m_mutex(mutex) {
        if (m_mutex)
            m_mutex->lock();
    }

    ScopedMutex(ScopedMutex &&other) : m_mutex(other.m_mutex) {
        other.m_mutex = nullptr;
    }

    ~ScopedMutex() {
        if (m_mutex)
            m_mutex->unlock();
    }

private:
    MutexT *m_mutex;
};

}  // namespace _impl

}  // namespace bnet
