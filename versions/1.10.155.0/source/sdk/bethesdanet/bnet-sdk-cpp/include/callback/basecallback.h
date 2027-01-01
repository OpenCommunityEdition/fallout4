#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet {

static const unsigned __int64 INVALID_OPERATION_ID = static_cast<unsigned __int64>(-1);

class BaseCallback {
public:
    virtual ~BaseCallback() {}

    BaseCallback() {}
    BaseCallback(const BaseCallback &) {}
    BaseCallback(BaseCallback &&) {}

    BaseCallback &operator=(const BaseCallback &) { return *this; }
    BaseCallback &operator=(BaseCallback &&) { return *this; }

    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;

    virtual BNetError GetError() const {
        return BNetError::Success;
    }
};

}  // namespace bnet
