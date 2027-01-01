#pragma once
#include <type_traits>
#include <utility>
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/basecallback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/assertion.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/network/httpresponseinfo.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

#undef BNET_FILE
#define BNET_FILE "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h"

namespace bnet {

struct EmptyStatus {
};

// What the SDK calls when an operation has ended: it hands over the data of the answer once, with an error and the status of the request.
template <class Data, class Status>
class Callback : public BaseCallback {
public:
    typedef Data DataT;
    typedef Status StatusT;
    typedef typename std::conditional<std::is_scalar<Data>::value, Data, const Data &>::type DataReturnT;
    typedef typename std::conditional<std::is_scalar<Data>::value, Data, Data &&>::type DataMoveT;
    typedef typename std::conditional<std::is_scalar<Data>::value, Data, const Data &>::type DataArgumentT;
    typedef Callback<Data, Status> CallbackT;

    Callback() : m_operationId(INVALID_OPERATION_ID), m_dataSet(false), m_error(BNetError::Success) {}

    Callback(const Callback &other)
        : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(BNetError::Success) {
        BNET_ASSERT(72, !m_dataSet, "In Callback copy constructor: Copy construction only valid before the data is set.");
    }

    Callback(Callback &&other)
        : BaseCallback(std::move(other)), m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_data(std::move(other.m_data)), m_error(other.m_error) {}

    Callback &operator=(const Callback &other);
    Callback &operator=(Callback &&other);

    virtual ~Callback() {}

    virtual UniquePtr<CallbackT> Clone() const = 0;

    virtual UniquePtr<BaseCallback> BaseClone() const { return Clone(); }

    virtual UniquePtr<CallbackT> MakePtr() { return Clone(); }

    DataMoveT MoveData() {
        if (!m_dataSet)
            DefaultData<Data>();
        return std::move(m_data);
    }

    DataReturnT GetData() const { return m_data; }

    virtual BNetError GetError() const { return m_error; }
    void SetError(BNetError error) { m_error = error; }

    Status &GetStatus() { return m_status; }
    const Status &GetStatus() const { return m_status; }
    void SetStatus(Status &&status) { m_status = std::move(status); }
    void SetStatus(const Status &status) { m_status = status; }

    unsigned __int64 GetOperationId() const { return m_operationId; }
    void SetOperationId(unsigned __int64 operationId) { m_operationId = operationId; }

private:
    template <class T>
    void DefaultData() {
        m_data = T();
    }

    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

}  // namespace bnet
