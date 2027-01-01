#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class UgcNotification; }

namespace bnet {

class UgcNotification {
public:
    UgcNotification(UgcNotification &&);
    UgcNotification(const UgcNotification &);
    UgcNotification();
    const char *GetAction();
    const char *GetText();
    const char *GetUrl();
    const char *GetPublished();
    const char *GetContentId();
private:
    _impl::FixedString<14> &GetRefAction();
    _impl::FixedString<20> &GetRefText();
    _impl::FixedString<256> &GetRefUrl();
    _impl::FixedString<33> &GetRefPubished();
    _impl::FixedString<10> &GetRefContentId();
    _impl::FixedString<14> m_action;
    _impl::FixedString<20> m_text;
    _impl::FixedString<256> m_url;
    _impl::FixedString<33> m_published;
    _impl::FixedString<10> m_contentId;
};

}  // namespace bnet
