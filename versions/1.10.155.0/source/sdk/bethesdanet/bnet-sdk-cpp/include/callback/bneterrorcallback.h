#pragma once
#include "bsplatform/bsplatformenums.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class BNetErrorResult; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class BNetErrorResult {
public:
    typedef bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char> > MessageStringT;
    BNetErrorResult(bnet::BNetErrorResult && other);
    BNetErrorResult(const bnet::BNetErrorResult & other);
    BNetErrorResult(bnet::BNetError, const char *);
    BNetErrorResult();
    bnet::BNetErrorResult & operator=(bnet::BNetErrorResult && other);
    bnet::BNetErrorResult & operator=(const bnet::BNetErrorResult & other);
    bnet::BNetError GetError() const;
    const char * GetMessageA() const;
    void Set(bnet::BNetError, const char *);
private:
    bnet::BNetError m_error;  // 0x0
    bnet::_impl::FixedString<256, 0, 0, bnet::_impl::StdAllocator<char> > m_message;  // 0x8
};

}  // namespace bnet
