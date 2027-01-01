#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class HttpResponseInfo; }

namespace bnet {

class HttpResponseInfo {
public:
    typedef _impl::FixedString<512, false, false> ErrorMessageT;
    HttpResponseInfo(int, int, const char *, const char *);
    HttpResponseInfo(int, int, _impl::FixedString<512, false, false> &&, const char *);
    HttpResponseInfo(int, int, _impl::FixedString<512, false, false> &&);
    HttpResponseInfo(HttpResponseInfo &&);
    HttpResponseInfo(const HttpResponseInfo &);
    HttpResponseInfo()
        : m_status(-1), m_code(-1) {}
    HttpResponseInfo &operator=(HttpResponseInfo &&);
    HttpResponseInfo &operator=(const HttpResponseInfo &);
    bool IsSet() const;
    int GetStatus() const { return m_status; }
    int GetCode() const { return m_code; }
    const char *GetServerMessage() const;
    const char *GetAdditionalInformation() const;
    void SetAdditionalInformation(const char *);
    static const unsigned __int64 ERROR_MESSAGE_SIZE;
private:
    int m_status;
    int m_code;
    _impl::FixedString<512, false, false> m_serverMessage;
    _impl::FixedString<512, false, false> m_additionalInformation;
};

}  // namespace bnet
