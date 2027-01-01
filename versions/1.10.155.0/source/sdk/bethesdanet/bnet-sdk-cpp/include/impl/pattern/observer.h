#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet { namespace _impl { class AsyncOperation; class SharedMutex; template <class T, class U> class Observable; template <class T> class Observer; }}

namespace bnet {

namespace _impl {

template <class T>
class Observer {
public:
    typedef bnet::_impl::LockedPtr<bnet::_impl::AsyncOperation, bnet::_impl::SharedMutex> InstancePtrT;
    typedef bnet::_impl::ConstLockedPtr<bnet::_impl::AsyncOperation, bnet::_impl::SharedMutex> ConstInstancePtrT;
    // TODO Observer: DEPENDENT Observer(const bnet::_impl::Observer<T> &)
    // TODO Observer: DEPENDENT Observer(bnet::_impl::Observer<T> &&)
    // TODO Observer: DEPENDENT Observer(T *)
    // TODO Observer: DEPENDENT Observer(bnet::BNetError &&)
    // TODO Observer: DEPENDENT Observer()
    // TODO ~Observer: DEPENDENT ~Observer()
private:
    bnet::_impl::Observer<T> & operator=(const bnet::_impl::Observer<T> &);
public:
    bnet::_impl::Observer<T> & operator=(bnet::_impl::Observer<T> &&);
    // TODO IsValid: DEPENDENT IsValid()
    // TODO IsAlive: DEPENDENT IsAlive()
    const bnet::BNetError & GetTerminationState() const;
    bnet::BNetError && MoveTerminationState();
    bnet::_impl::ConstLockedPtr<bnet::_impl::AsyncOperation, bnet::_impl::SharedMutex> Get() const;
    bnet::_impl::LockedPtr<bnet::_impl::AsyncOperation, bnet::_impl::SharedMutex> Get();
    // TODO Release: DEPENDENT Release()
    // TODO OnObservableDestruction: DEPENDENT OnObservableDestruction(bnet::BNetError &&)
private:
    T * m_observable;
    bnet::BNetError m_terminationState;
    bnet::_impl::SharedMutex * m_mutex;
};

template <class T, class U>
class Observable : public T {
public:
    typedef U TerminationStateT;
    typedef T ObservedT;
    typedef bnet::_impl::Observable<T, U> TypeT;
    typedef bnet::_impl::Observer<bnet::_impl::Observable<T, U> > ObserverT;
    typedef bnet::_impl::LockedPtr<T, bnet::_impl::SharedMutex> InstancePtrT;
    typedef bnet::_impl::ConstLockedPtr<T, bnet::_impl::SharedMutex> ConstInstancePtrT;
    // TODO Observable: DEPENDENT Observable()
    // TODO ~Observable: DEPENDENT ~Observable()
    // TODO SetTerminationState: DEPENDENT SetTerminationState(U)
    // TODO StartDestruction: DEPENDENT StartDestruction()
private:
    bnet::_impl::ConstLockedPtr<T, bnet::_impl::SharedMutex> Get() const;
    bnet::_impl::LockedPtr<T, bnet::_impl::SharedMutex> Get();
    // TODO SetObserver: DEPENDENT SetObserver(bnet::_impl::Observer<bnet::_impl::Observable<T, U> > *)
    // TODO OnObserverDestruction: DEPENDENT OnObserverDestruction()
    // TODO Destroy: DEPENDENT Destroy()
    bnet::_impl::Observer<bnet::_impl::Observable<T, U> > * m_observer;
    bnet::_impl::SharedMutex * m_mutex;
    U m_terminationState;
};

}  // namespace _impl

}  // namespace bnet
