#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class MediaLink; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class MediaLink {
public:
    enum LinkType {
        YoutubeVideo,
    };
private:
    MediaLink();
public:
    MediaLink(bnet::MediaLink &&);
    MediaLink(const bnet::MediaLink &);
    bnet::MediaLink & operator=(bnet::MediaLink &&);
    bnet::MediaLink & operator=(const bnet::MediaLink &);
private:
    bnet::_impl::FixedString<70, 1, 1, bnet::_impl::StdAllocator<char> > & GetName();
public:
    const char * GetName() const;
    bnet::MediaLink::LinkType GetLinkType() const;
private:
    bnet::_impl::FixedString<300, 1, 1, bnet::_impl::StdAllocator<char> > & GetUrl();
public:
    const char * GetUrl() const;
private:
    void SetLinkType(bnet::MediaLink::LinkType);
    bnet::_impl::FixedString<70, 1, 1, bnet::_impl::StdAllocator<char> > m_name;  // 0x0
    bnet::MediaLink::LinkType m_linkType;  // 0x68
    bnet::_impl::FixedString<300, 1, 1, bnet::_impl::StdAllocator<char> > m_url;  // 0x70
};

}  // namespace bnet
