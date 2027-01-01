#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/asyncoperation.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/pattern/observer.h"

namespace bnet { class AsyncOperationProxy; }
namespace bnet { namespace _impl { class AsyncOperation; template <class T, class U> class Observable; }}

namespace bnet {

class AsyncOperationProxy {
public:
    typedef _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > OpObserverT;
private:
    AsyncOperationProxy(const AsyncOperationProxy &);
public:
    AsyncOperationProxy(BNetError &&);
    AsyncOperationProxy(AsyncOperationProxy &&);
    AsyncOperationProxy(_impl::Observable<_impl::AsyncOperation, BNetError> *);
    AsyncOperationProxy();
private:
    AsyncOperationProxy &operator=(const AsyncOperationProxy &);
public:
    AsyncOperationProxy &operator=(AsyncOperationProxy &&);
    unsigned __int64 GetOperationId() const { return m_operationId; }
    void Cancel();
    BNetError GetTerminationState() const;
    float GetProgress() const;
    bool IsValid() const;
private:
    _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > m_observer;
    unsigned __int64 m_operationId;
};

}  // namespace bnet
