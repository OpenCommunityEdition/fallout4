#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/basecallback.h"

namespace bnet { template <class T, class U> class Callback; template <class T> class UniquePtr; }

namespace bnet {

struct EmptyStatus {
};

template <class T, class U>
class Callback : public bnet::BaseCallback {
public:
    typedef T DataT;
    typedef U StatusT;
    // TODO typedef DEPENDENT DataReturnT
    // TODO typedef DEPENDENT DataMoveT
    // TODO typedef DEPENDENT DataArgumentT
    typedef bnet::Callback<T, U> CallbackT;
    virtual bnet::UniquePtr<bnet::Callback<T, U> > Clone() const = 0;
    virtual bnet::UniquePtr<bnet::Callback<T, U> > MakePtr();
    Callback(bnet::Callback<T, U> && other);
    Callback(const bnet::Callback<T, U> & other);
    Callback();
    bnet::Callback<T, U> & operator=(bnet::Callback<T, U> &&);
    bnet::Callback<T, U> & operator=(const bnet::Callback<T, U> &);
    virtual ~Callback();
    virtual bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
    // TODO MoveData: DEPENDENT MoveData()
    // TODO GetData: DEPENDENT GetData()
    virtual bnet::BNetError GetError() const;
    void SetError(bnet::BNetError);
    U & GetStatus();
    const U & GetStatus() const;
    void SetStatus(U &&);
    void SetStatus(const U &);
    unsigned __int64 GetOperationId() const;
    void SetOperationId(unsigned __int64);
private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    T m_data;
    bnet::BNetError m_error;
    U m_status;
};

}  // namespace bnet
