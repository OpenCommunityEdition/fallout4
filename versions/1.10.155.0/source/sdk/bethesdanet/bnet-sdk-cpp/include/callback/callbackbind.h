#pragma once
#include <type_traits>
#include <utility>
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callbackfactory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/assertion.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/uniqueptrfactory.h"

#undef BNET_FILE
#define BNET_FILE "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/CallbackBind.h"

namespace bnet {

// Calls a method of a listener.
template <class CallbackT, class Listener>
class CallbackBind : public CallbackT {
public:
    typedef void (Listener::*CallbackFct)(unsigned __int64, typename CallbackT::DataMoveT, BNetError, const typename CallbackT::StatusT &);

    CallbackBind(Listener &listener, CallbackFct fct) : m_listener(&listener), m_fct(fct) {}

    CallbackBind(const CallbackBind &other) : CallbackT(other), m_listener(other.m_listener), m_fct(other.m_fct) {}

    CallbackBind(CallbackBind &&other) : CallbackT(std::move(other)), m_listener(other.m_listener), m_fct(other.m_fct) {}

    virtual ~CallbackBind() {}

    virtual void Call() {
        BNET_ASSERT(60, this->GetOperationId() != INVALID_OPERATION_ID, "OperationId not set.");
        (m_listener->*m_fct)(this->GetOperationId(), this->MoveData(), CallbackT::GetError(), this->GetStatus());
    }

    virtual UniquePtr<CallbackT> Clone() const {
        return _impl::UniquePtrFactory::StaticCast<CallbackT>(CallbackFactory::Create<CallbackBind>(*this));
    }

    virtual UniquePtr<CallbackT> MakePtr() {
        return _impl::UniquePtrFactory::StaticCast<CallbackT>(CallbackFactory::Create<CallbackBind>(std::move(*this)));
    }

private:
    Listener *m_listener;
    CallbackFct m_fct;
};

// Calls a function or a function object.
template <class CallbackT, class Function>
class CallbackWrapper : public CallbackT {
public:
    typedef Function CallbackFct;

    CallbackWrapper(const Function &fct) : m_fct(fct) {}

    CallbackWrapper(Function &&fct) : m_fct(std::move(fct)) {}

    CallbackWrapper(const CallbackWrapper &other) : CallbackT(other), m_fct(other.m_fct) {}

    CallbackWrapper(CallbackWrapper &&other) : CallbackT(std::move(other)), m_fct(std::move(other.m_fct)) {}

    virtual ~CallbackWrapper() {}

    virtual void Call() {
        BNET_ASSERT(131, this->GetOperationId() != INVALID_OPERATION_ID, "OperationId not set.");
        m_fct(this->GetOperationId(), this->MoveData(), CallbackT::GetError(), this->GetStatus());
    }

    virtual UniquePtr<CallbackT> Clone() const {
        return _impl::UniquePtrFactory::StaticCast<CallbackT>(CallbackFactory::Create<CallbackWrapper>(*this));
    }

    virtual UniquePtr<CallbackT> MakePtr() {
        return _impl::UniquePtrFactory::StaticCast<CallbackT>(CallbackFactory::Create<CallbackWrapper>(std::move(*this)));
    }

private:
    Function m_fct;
};

template <class CallbackT, class Function>
CallbackWrapper<CallbackT, typename std::decay<Function>::type> MakeCallback(Function &&fct) {
    return CallbackWrapper<CallbackT, typename std::decay<Function>::type>(std::forward<Function>(fct));
}

}  // namespace bnet
