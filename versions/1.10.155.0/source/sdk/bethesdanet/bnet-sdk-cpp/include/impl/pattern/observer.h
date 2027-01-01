#pragma once
#include <utility>
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/thread/scopedmutex.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/thread/sharedmutex.h"

namespace bnet {

namespace _impl {

template <class T, class MutexT> class LockedPtr;
template <class T, class MutexT> class ConstLockedPtr;

// Follows an Observable, which may end first and then leaves its state here. Both share the mutex.
template <class ObservableT>
class Observer {
public:
    typedef typename ObservableT::TerminationStateT TerminationStateT;
    typedef LockedPtr<typename ObservableT::ObservedT, SharedMutex> InstancePtrT;
    typedef ConstLockedPtr<typename ObservableT::ObservedT, SharedMutex> ConstInstancePtrT;

    Observer();
    Observer(TerminationStateT &&terminationState);
    Observer(ObservableT *observable);
    Observer(Observer &&other);

    ~Observer() {
        Release();
    }

private:
    Observer(const Observer &other);
    Observer &operator=(const Observer &other);

public:
    Observer &operator=(Observer &&other);

    bool IsValid() const;
    bool IsAlive() const;
    const TerminationStateT &GetTerminationState() const;
    TerminationStateT &&MoveTerminationState();
    ConstInstancePtrT Get() const;
    InstancePtrT Get();

    void Release() {
        if (m_mutex) {
            {
                ScopedMutex<SharedMutex> mutex(m_mutex);
                if (m_observable)
                    m_observable->OnObserverDestruction();
                m_observable = nullptr;
            }
            m_mutex->Release();
            m_mutex = nullptr;
        }
    }

    void OnObservableDestruction(TerminationStateT &&terminationState);

private:
    ObservableT *m_observable;
    TerminationStateT m_terminationState;
    SharedMutex *m_mutex;
};

template <class T, class TerminationState>
class Observable : public T {
public:
    typedef TerminationState TerminationStateT;
    typedef T ObservedT;
    typedef Observable<T, TerminationState> TypeT;
    typedef Observer<TypeT> ObserverT;
    typedef LockedPtr<T, SharedMutex> InstancePtrT;
    typedef ConstLockedPtr<T, SharedMutex> ConstInstancePtrT;

    Observable();
    ~Observable();

    void SetTerminationState(TerminationState terminationState);
    void StartDestruction();

private:
    friend class Observer<Observable<T, TerminationState> >;

    ConstInstancePtrT Get() const;
    InstancePtrT Get();
    void SetObserver(ObserverT *observer);

    void OnObserverDestruction() {
        ScopedMutex<SharedMutex> mutex(m_mutex);
        m_observer = nullptr;
    }

    void Destroy();

    ObserverT *m_observer;
    SharedMutex *m_mutex;
    TerminationState m_terminationState;
};

}  // namespace _impl

}  // namespace bnet
