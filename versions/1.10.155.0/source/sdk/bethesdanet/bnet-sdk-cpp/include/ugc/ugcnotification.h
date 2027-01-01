#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class UgcNotification; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcNotification {
public:
    UgcNotification(bnet::UgcNotification &&);
    UgcNotification(const bnet::UgcNotification &);
    UgcNotification();
    const char * GetAction();
    const char * GetText();
    const char * GetUrl();
    const char * GetPublished();
    const char * GetContentId();
private:
    bnet::_impl::FixedString<14, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefAction();
    bnet::_impl::FixedString<20, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefText();
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefUrl();
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefPubished();
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefContentId();
    bnet::_impl::FixedString<14, 1, 1, bnet::_impl::StdAllocator<char> > m_action;  // 0x0
    bnet::_impl::FixedString<20, 1, 1, bnet::_impl::StdAllocator<char> > m_text;  // 0x30
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > m_url;  // 0x68
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_published;  // 0x188
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_contentId;  // 0x1d0
};

}  // namespace bnet
