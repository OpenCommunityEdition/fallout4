#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedstring.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/sdkenums.h"

namespace bnet {

class AccountQuickCreationInfo {
public:
    typedef _impl::FixedVector<int, 16> LegalDocumentIdArrayT;
    AccountQuickCreationInfo(const char *email, Country country, Language language, bool newsOfferOptIn, bool coppaCompliant)
        : m_email(email), m_country(country), m_language(language), m_newsOfferOptIn(newsOfferOptIn), m_coppaCompliant(coppaCompliant),
          m_emailVerificationRequired(false) {}
    void SetEmail(const char *);
    void SetCountry(Country);
    void SetLanguage(Language);
    void SetOptIn(bool);
    void SetCoppaCompliant(bool);
    void AddAcceptedLegalDocument(int documentId) {
        m_legalDocuments.push_back(documentId);
    }
    void SetUsername(const char *username) {
        m_username = username;
    }
    void SetEmailVerificationRequired(bool);
    static const unsigned __int64 LEGAL_DOCUMENT_SIZE;
private:
    _impl::FixedString<96> m_email;
    Country m_country;
    Language m_language;
    bool m_newsOfferOptIn;
    bool m_coppaCompliant;
    _impl::FixedString<64> m_username;
    _impl::FixedVector<int, 16> m_legalDocuments;
    bool m_emailVerificationRequired;
};

}  // namespace bnet
