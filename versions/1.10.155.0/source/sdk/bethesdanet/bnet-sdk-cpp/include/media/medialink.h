#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class MediaLink; }

namespace bnet {

class MediaLink {
public:
    enum LinkType {
        YoutubeVideo,
    };
private:
    MediaLink();
public:
    MediaLink(MediaLink &&);
    MediaLink(const MediaLink &);
    MediaLink &operator=(MediaLink &&);
    MediaLink &operator=(const MediaLink &);
private:
    _impl::FixedString<70> &GetName();
public:
    const char *GetName() const;
    MediaLink::LinkType GetLinkType() const;
private:
    _impl::FixedString<300> &GetUrl();
public:
    const char *GetUrl() const;
private:
    void SetLinkType(MediaLink::LinkType);
    _impl::FixedString<70> m_name;
    MediaLink::LinkType m_linkType;
    _impl::FixedString<300> m_url;
};

}  // namespace bnet
