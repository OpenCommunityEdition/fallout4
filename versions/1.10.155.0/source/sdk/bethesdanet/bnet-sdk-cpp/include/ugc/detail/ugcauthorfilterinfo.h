#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

namespace _detail {

class UgcAuthorFilterInfo {
public:
    UgcAuthorFilterInfo() {  }
    void SetAuthorName(const char *authorName) {
        m_authorName = authorName;
    }
    bool IsAuthorNameSet() const;
protected:
    ~UgcAuthorFilterInfo() {  }
private:
    _impl::FixedString<64> m_authorName;
};

}  // namespace _detail

}  // namespace bnet
