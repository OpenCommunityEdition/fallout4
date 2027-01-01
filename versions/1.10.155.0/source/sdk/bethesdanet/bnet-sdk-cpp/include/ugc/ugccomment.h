#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class UgcComment; }

namespace bnet {

class UgcComment {
public:
    UgcComment(UgcComment &&);
    UgcComment(const UgcComment &);
    UgcComment();
    UgcComment &operator=(const UgcComment &);
    const char *GetUsername() const;
    const char *GetAuthorId() const;
    const char *GetCommentId() const;
    const char *GetComment() const;
    const char *GetAvatar() const;
    const char *GetPubished() const;
    const char *GetUpdated() const;
private:
    _impl::FixedString<64> &GetRefUsername();
    _impl::FixedString<10> &GetRefAuthorId();
    _impl::FixedString<32> &GetRefCommentId();
    _impl::FixedString<512, true, false> &GetRefComment();
    _impl::FixedString<256> &GetRefAvatar();
    _impl::FixedString<33> &GetRefPublished();
    _impl::FixedString<33> &GetRefUpdated();
    _impl::FixedString<64> m_username;
    _impl::FixedString<10> m_authorId;
    _impl::FixedString<32> m_commentId;
    _impl::FixedString<512, true, false> m_comment;
    _impl::FixedString<256> m_avatar;
    _impl::FixedString<33> m_published;
    _impl::FixedString<33> m_updated;
};

}  // namespace bnet
