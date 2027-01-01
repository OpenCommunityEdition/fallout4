#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class UgcAuthor; }

namespace bnet {

class UgcAuthor {
public:
    UgcAuthor(UgcAuthor &&);
    UgcAuthor(const UgcAuthor &);
    UgcAuthor();
    const char *GetId() const;
private:
    _impl::FixedString<40> &GetRefId();
    _impl::FixedString<40> m_id;
};

}  // namespace bnet
