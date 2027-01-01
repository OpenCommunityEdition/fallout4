#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class UgcAuthor; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcAuthor {
public:
    UgcAuthor(bnet::UgcAuthor &&);
    UgcAuthor(const bnet::UgcAuthor &);
    UgcAuthor();
    const char * GetId() const;
private:
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefId();
    bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> > m_id;  // 0x0
};

}  // namespace bnet
