#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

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
    typedef bnet::_impl::FixedVector<bnet::ProfanityFilter::Params::Lang, 12, 0, bnet::_impl::StdAllocator<bnet::ProfanityFilter::Params::Lang> > LanguageArrayT;
    Params(bnet::ProfanityFilter::Params::Lang, bool, bool);
    Params();
    void AddLanguage(bnet::ProfanityFilter::Params::Lang);
    void RemoveLanguage(bnet::ProfanityFilter::Params::Lang);
    bool HasLanguage(bnet::ProfanityFilter::Params::Lang) const;
    const bnet::_impl::FixedVector<bnet::ProfanityFilter::Params::Lang, 12, 0, bnet::_impl::StdAllocator<bnet::ProfanityFilter::Params::Lang> > & GetLanguages() const;
    bool IsEmailProfanity() const;
    void SetEmailIsProfanity(bool);
    bool IsPhoneProfanity() const;
    void SetPhoneIsProfanity(bool);
private:
    bnet::_impl::FixedVector<bnet::ProfanityFilter::Params::Lang, 12, 0, bnet::_impl::StdAllocator<bnet::ProfanityFilter::Params::Lang> > m_languages;  // 0x0
    bool bEmailIsProfanity;  // 0x38
    bool bPhoneNumberIsProfanity;  // 0x39
};

}  // namespace ProfanityFilter

}  // namespace bnet
