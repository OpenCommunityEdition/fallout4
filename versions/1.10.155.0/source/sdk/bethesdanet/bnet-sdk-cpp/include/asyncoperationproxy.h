#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/pattern/observer.h"

namespace bnet { class AsyncOperationProxy; }
namespace bnet { namespace _impl { class AsyncOperation; template <class T, class U> class Observable; }}

namespace bnet {

class AsyncOperationProxy {
public:
    typedef bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > OpObserverT;
private:
    AsyncOperationProxy(const bnet::AsyncOperationProxy &);
public:
    AsyncOperationProxy(bnet::BNetError &&);
    AsyncOperationProxy(bnet::AsyncOperationProxy &&);
    AsyncOperationProxy(bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> *);
    AsyncOperationProxy();
private:
    bnet::AsyncOperationProxy & operator=(const bnet::AsyncOperationProxy &);
public:
    bnet::AsyncOperationProxy & operator=(bnet::AsyncOperationProxy &&);
    unsigned __int64 GetOperationId() const;
    void Cancel();
    bnet::BNetError GetTerminationState() const;
    float GetProgress() const;
    bool IsValid() const;
private:
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > m_observer;  // 0x0
    unsigned __int64 m_operationId;  // 0x18
};

}  // namespace bnet
