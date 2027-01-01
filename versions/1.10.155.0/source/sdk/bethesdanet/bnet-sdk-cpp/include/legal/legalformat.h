#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace Legal {

class DocumentFormat {
public:
    DocumentFormat(const char * customFormat);
    DocumentFormat(bnet::Legal::DefaultFormat customFormat);
    const char * GetFormat() const;
private:
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_format;  // 0x0
};

}  // namespace Legal

}  // namespace bnet
