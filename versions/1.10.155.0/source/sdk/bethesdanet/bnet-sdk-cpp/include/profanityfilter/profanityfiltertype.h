#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet {

namespace ProfanityFilter {

struct Params {
    enum Lang {
        EN,
        AR,
        FR,
        DE,
        HI,
        JP,
        IT,
        PT,
        RU,
        ES,
        TH,
        TR,
        Count,
    };
    typedef _impl::FixedVector<ProfanityFilter::Params::Lang, 12, false> LanguageArrayT;
    Params(ProfanityFilter::Params::Lang, bool, bool);
    Params();
    void AddLanguage(ProfanityFilter::Params::Lang);
    void RemoveLanguage(ProfanityFilter::Params::Lang);
    bool HasLanguage(ProfanityFilter::Params::Lang) const;
    const _impl::FixedVector<ProfanityFilter::Params::Lang, 12, false> &GetLanguages() const;
    bool IsEmailProfanity() const;
    void SetEmailIsProfanity(bool);
    bool IsPhoneProfanity() const;
    void SetPhoneIsProfanity(bool);
private:
    _impl::FixedVector<ProfanityFilter::Params::Lang, 12, false> m_languages;
    bool bEmailIsProfanity;
    bool bPhoneNumberIsProfanity;
};

}  // namespace ProfanityFilter

}  // namespace bnet
