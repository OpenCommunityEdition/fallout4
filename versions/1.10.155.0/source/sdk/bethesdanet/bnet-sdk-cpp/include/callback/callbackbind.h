#pragma once
#include "bsplatform/bsplatformenums.h"

namespace bnet { template <class T, class U> class CallbackBind; template <class T> class UniquePtr; }

namespace bnet {

template <class T, class U>
class CallbackBind : public T {
public:
    typedef void (U::*CallbackFct)(unsigned __int64, typename T::DataMoveT, bnet::BNetError, const typename T::StatusT &);
    CallbackBind(bnet::CallbackBind<T, U> && other);
    CallbackBind(const bnet::CallbackBind<T, U> & other);
    CallbackBind(U & listener, void (U::*fct)(unsigned __int64, typename T::DataMoveT, bnet::BNetError, const typename T::StatusT &));
    virtual ~CallbackBind();
    virtual void Call();
    virtual bnet::UniquePtr<T> Clone() const;
    virtual bnet::UniquePtr<T> MakePtr();
private:
    U * m_listener;
    void (U::*m_fct)(unsigned __int64, typename T::DataMoveT, bnet::BNetError, const typename T::StatusT &);
};

template <class T, class U>
class CallbackWrapper : public T {
public:
    typedef U CallbackFct;
    // TODO CallbackWrapper: DEPENDENT CallbackWrapper(bnet::CallbackWrapper<T, U> &&)
    // TODO CallbackWrapper: DEPENDENT CallbackWrapper(const bnet::CallbackWrapper<T, U> &)
    // TODO CallbackWrapper: DEPENDENT CallbackWrapper(U &&)
    // TODO CallbackWrapper: DEPENDENT CallbackWrapper(const U &)
    // TODO ~CallbackWrapper: DEPENDENT ~CallbackWrapper()
    // TODO Call: DEPENDENT Call()
    virtual bnet::UniquePtr<T> Clone() const;
    virtual bnet::UniquePtr<T> MakePtr();
private:
    U m_fct;
};

}  // namespace bnet
