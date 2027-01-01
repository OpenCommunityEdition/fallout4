#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace CMS {

class Message {
public:
    Message();
    bnet::CMS::TypeId GetTypeId() const;
    bnet::CMS::MessageId GetMessageId() const;
    bnet::Language GetLanguage() const;
    const char * GetLanguageCode() const;
    const char * GetTitle() const;
    const char * GetContent() const;
    const char * GetVersion() const;
    const char * GetCreationDate() const;
    const char * GetAuthor() const;
    const char * GetModificationDate() const;
    const char * GetLastEditor() const;
private:
    bnet::CMS::TypeId m_typeId;  // 0x0
    bnet::CMS::MessageId m_messageId;  // 0x4
    bnet::Language m_language;  // 0x8
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_title;  // 0x10
    bnet::_impl::FixedString<500, 1, 1, bnet::_impl::StdAllocator<char> > m_content;  // 0x70
    bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > m_version;  // 0x288
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_creationDate;  // 0x2c8
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_author;  // 0x310
    bnet::_impl::FixedString<33, 1, 1, bnet::_impl::StdAllocator<char> > m_modificationDate;  // 0x370
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_lastEditor;  // 0x3b8
    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > m_languageCode;  // 0x418
};

}  // namespace CMS

}  // namespace bnet
