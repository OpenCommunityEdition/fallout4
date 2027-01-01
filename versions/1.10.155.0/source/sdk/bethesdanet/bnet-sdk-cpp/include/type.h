#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

struct Type {
    typedef _impl::FixedString<33> DateStringT;
private:
    Type();
public:
    static const unsigned __int64 DATE_SIZE;
};

}  // namespace bnet
