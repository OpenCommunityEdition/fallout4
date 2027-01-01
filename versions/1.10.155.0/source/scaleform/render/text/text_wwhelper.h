#pragma once

namespace Scaleform {

namespace Render {

namespace Text {

class WordWrapHelper {
public:
    enum BreakInfoFlags {
        CBI_NonStartingChar = 1,
        CBI_NonTerminatingChar,
    };
    enum WordWrappingTypes {
        WWT_Default,
        WWT_Asian,
        WWT_Prohibition,
        WWT_NoHangulWrap = 4,
        WWT_Last = 4,
        WWT_All = 7,
    };
    struct CharBreakInfo {
        wchar_t Char;  // 0x0
        unsigned char Flags;  // 0x2
    };
    static bool FindCharWithFlags(unsigned int, wchar_t, unsigned int);
    static bool IsAsianChar(unsigned int, wchar_t);
    static bool IsNonStartingChar(unsigned int, wchar_t);
    static bool IsNonTerminatingChar(unsigned int auiValue, wchar_t aiValue) { return FindCharWithFlags(auiValue, aiValue, 2); }
    static bool IsWhiteSpaceChar(wchar_t);
    static bool IsLineFeedChar(wchar_t aiValue) { return aiValue == 10; }
    static bool IsLineBreakOpportunityAt(unsigned int, wchar_t, wchar_t);
    static bool IsLineBreakOpportunityAt(unsigned int auiValue, const wchar_t *apValue, unsigned __int64 aiValue) {
        if (aiValue == 0)
            return static_cast<unsigned char>(aiValue) != 0;
        return IsLineBreakOpportunityAt(auiValue, apValue[aiValue + -1], apValue[aiValue]);
    }
    static unsigned __int64 FindNextNonWhiteSpace(const wchar_t *, unsigned __int64, unsigned __int64);
    static unsigned __int64 FindPrevNonWhiteSpace(const wchar_t *, unsigned __int64);
    static bool IsVowel(wchar_t);
    static unsigned __int64 FindWordWrapPos(unsigned int, unsigned __int64, const wchar_t *, unsigned __int64, unsigned __int64, unsigned __int64);
    static Scaleform::Render::Text::WordWrapHelper::CharBreakInfo CharBreakInfoArray[0];
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
