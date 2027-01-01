#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/sdkenums.h"

namespace bnet {

namespace CMS {

class Message {
public:
    Message();
    CMS::TypeId GetTypeId() const;
    CMS::MessageId GetMessageId() const;
    Language GetLanguage() const;
    const char *GetLanguageCode() const;
    const char *GetTitle() const;
    const char *GetContent() const { return m_content.c_str(); }
    const char *GetVersion() const;
    const char *GetCreationDate() const;
    const char *GetAuthor() const;
    const char *GetModificationDate() const;
    const char *GetLastEditor() const;
private:
    CMS::TypeId m_typeId;
    CMS::MessageId m_messageId;
    Language m_language;
    _impl::FixedString<64> m_title;
    _impl::FixedString<500> m_content;
    _impl::FixedString<32> m_version;
    _impl::FixedString<33> m_creationDate;
    _impl::FixedString<64> m_author;
    _impl::FixedString<33> m_modificationDate;
    _impl::FixedString<64> m_lastEditor;
    _impl::FixedString<10> m_languageCode;
};

}  // namespace CMS

}  // namespace bnet
