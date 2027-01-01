#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet {

struct MediaType {
    typedef _impl::FixedString<300> UrlStringT;
    typedef _impl::FixedString<70> NameStringT;
private:
    MediaType();
public:
    static const unsigned __int64 URL_SIZE;
    static const unsigned __int64 NAME_SIZE;
};

}  // namespace bnet
