#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/sdkenums.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

class AccountQuickCreationInfo {
public:
    typedef bnet::_impl::FixedVector<int, 16, 1, bnet::_impl::StdAllocator<int> > LegalDocumentIdArrayT;
    AccountQuickCreationInfo(const char * email, bnet::Country country, bnet::Language language, bool newsOfferOptIn, bool coppaCompliant);
    void SetEmail(const char *);
    void SetCountry(bnet::Country);
    void SetLanguage(bnet::Language);
    void SetOptIn(bool);
    void SetCoppaCompliant(bool);
    void AddAcceptedLegalDocument(int documentId);
    void SetUsername(const char * username);
    void SetEmailVerificationRequired(bool);
    static const unsigned __int64 LEGAL_DOCUMENT_SIZE;
private:
    bnet::_impl::FixedString<96, 1, 1, bnet::_impl::StdAllocator<char> > m_email;  // 0x0
    bnet::Country m_country;  // 0x80
    bnet::Language m_language;  // 0x84
    bool m_newsOfferOptIn;  // 0x88
    bool m_coppaCompliant;  // 0x89
    bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > m_username;  // 0x90
    bnet::_impl::FixedVector<int, 16, 1, bnet::_impl::StdAllocator<int> > m_legalDocuments;  // 0xf0
    bool m_emailVerificationRequired;  // 0x150
};

}  // namespace bnet
