#pragma once
#include <utility>
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

class BNetErrorResult {
public:
    typedef _impl::FixedString<256, false, false> MessageStringT;

    BNetErrorResult() : m_error(BNetError::Success) {}

    BNetErrorResult(BNetError error, const char *message);
    BNetErrorResult(const BNetErrorResult &other);

    BNetErrorResult(BNetErrorResult &&other) : m_error(other.m_error), m_message(std::move(other.m_message)) {}

    BNetErrorResult &operator=(const BNetErrorResult &other);

    BNetErrorResult &operator=(BNetErrorResult &&other) {
        m_error = other.m_error;
        m_message = std::move(other.m_message);
        return *this;
    }

    BNetError GetError() const;
    const char *GetMessageA() const;
    void Set(BNetError error, const char *message);

private:
    BNetError m_error;
    MessageStringT m_message;
};

}  // namespace bnet
