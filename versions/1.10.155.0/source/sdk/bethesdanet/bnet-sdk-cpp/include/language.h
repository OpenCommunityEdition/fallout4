#pragma once

namespace bnet {

enum class Language {
    CHINESE_SIMPLIFIED,
    CHINESE_TRADITIONAL,
    ENGLISH,
    FRENCH,
    GERMAN,
    ITALIAN,
    JAPANESE,
    KOREAN,
    LATIN_AMERICAN_SPANISH,
    POLISH,
    PORTUGUESE,
    PORTUGUESE_BRAZIL,
    RUSSIAN,
    SPANISH,
    TURKISH,
    UNKNOWN_LANGUAGE,
    COUNT,
};

const char *LanguageEnumToString(Language language);
Language LanguageStringToEnum(const char *language);

}  // namespace bnet
