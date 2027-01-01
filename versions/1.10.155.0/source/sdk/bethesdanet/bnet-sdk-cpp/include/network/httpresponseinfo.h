#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class HttpResponseInfo; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class HttpResponseInfo {
public:
    typedef bnet::_impl::FixedString<512, 0, 0, bnet::_impl::StdAllocator<char> > ErrorMessageT;
    HttpResponseInfo(int, int, const char *, const char *);
    HttpResponseInfo(int, int, bnet::_impl::FixedString<512, 0, 0, bnet::_impl::StdAllocator<char> > &&, const char *);
    HttpResponseInfo(int, int, bnet::_impl::FixedString<512, 0, 0, bnet::_impl::StdAllocator<char> > &&);
    HttpResponseInfo(bnet::HttpResponseInfo &&);
    HttpResponseInfo(const bnet::HttpResponseInfo &);
    HttpResponseInfo();
    bnet::HttpResponseInfo & operator=(bnet::HttpResponseInfo &&);
    bnet::HttpResponseInfo & operator=(const bnet::HttpResponseInfo &);
    bool IsSet() const;
    int GetStatus() const;
    int GetCode() const;
    const char * GetServerMessage() const;
    const char * GetAdditionalInformation() const;
    void SetAdditionalInformation(const char *);
    static const unsigned __int64 ERROR_MESSAGE_SIZE;
private:
    int m_status;  // 0x0
    int m_code;  // 0x4
    bnet::_impl::FixedString<512, 0, 0, bnet::_impl::StdAllocator<char> > m_serverMessage;  // 0x8
    bnet::_impl::FixedString<512, 0, 0, bnet::_impl::StdAllocator<char> > m_additionalInformation;  // 0x218
};

}  // namespace bnet
