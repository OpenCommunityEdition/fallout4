#pragma once

namespace bnet {

namespace _impl {

template <class T>
class ScopedMutex {
    // TODO ScopedMutex: DEPENDENT ScopedMutex(bnet::_impl::ScopedMutex<T> &&)
    // TODO ScopedMutex: DEPENDENT ScopedMutex(T *)
    // TODO ~ScopedMutex: DEPENDENT ~ScopedMutex()
    T * m_mutex;
};

}  // namespace _impl

}  // namespace bnet
