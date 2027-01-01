#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

struct LegalType {
    typedef _impl::FixedString<70> DocUrlStringT;
    typedef _impl::FixedString<32> DocTypeStringT;
    typedef _impl::FixedString<40> DocNameStringT;
    typedef _impl::FixedString<10> DocIdStringT;
private:
    LegalType();
public:
    static const unsigned __int64 DOC_URL_SIZE;
    static const unsigned __int64 DOC_TYPE_SIZE;
    static const unsigned __int64 DOC_NAME_SIZE;
    static const unsigned __int64 DOC_ID_SIZE;
};

}  // namespace bnet
