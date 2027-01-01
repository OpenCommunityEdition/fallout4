#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace _detail {

class UgcAuthorFilterInfo {
public:
    UgcAuthorFilterInfo();
    void SetAuthorName(const char * authorName);
    bool IsAuthorNameSet() const;
protected:
    ~UgcAuthorFilterInfo();
private:
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_authorName;  // 0x0
};

}  // namespace _detail

}  // namespace bnet
