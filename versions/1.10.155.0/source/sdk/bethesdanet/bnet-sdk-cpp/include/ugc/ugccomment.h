#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"

namespace bnet { class UgcComment; }
namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class UgcComment {
public:
    UgcComment(bnet::UgcComment &&);
    UgcComment(const bnet::UgcComment &);
    UgcComment();
    bnet::UgcComment & operator=(const bnet::UgcComment &);
    const char * GetUsername() const;
    const char * GetAuthorId() const;
    const char * GetCommentId() const;
    const char * GetComment() const;
    const char * GetAvatar() const;
    const char * GetPubished() const;
    const char * GetUpdated() const;
private:
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefUsername();
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefAuthorId();
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefCommentId();
    bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator<char> > & GetRefComment();
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefAvatar();
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefPublished();
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > & GetRefUpdated();
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_username;  // 0x0
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_authorId;  // 0x60
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_commentId;  // 0x90
    bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator<char> > m_comment;  // 0xd0
    bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator<char> > m_avatar;  // 0x2f0
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_published;  // 0x410
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_updated;  // 0x458
};

}  // namespace bnet
