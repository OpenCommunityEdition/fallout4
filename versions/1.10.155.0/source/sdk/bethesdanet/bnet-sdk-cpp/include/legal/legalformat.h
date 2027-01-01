#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/sdkenums.h"

namespace bnet {

namespace Legal {

class DocumentFormat {
public:
    DocumentFormat(const char *customFormat) : m_format(customFormat) {}
    DocumentFormat(Legal::DefaultFormat customFormat);
    const char *GetFormat() const;
private:
    _impl::FixedString<32> m_format;
};

}  // namespace Legal

}  // namespace bnet
