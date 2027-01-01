#pragma once

namespace bnet {

namespace _impl {

class StringUtil {
public:
    static unsigned __int64 CodePointLength(const wchar_t *);
    static unsigned __int64 CodePointLength(const char *);
    static unsigned __int64 Count(const char *, char);
    static wchar_t * FindChar(wchar_t *, wchar_t);
    static const wchar_t * FindChar(const wchar_t *, wchar_t);
    static char * FindChar(char *, char);
    static const char * FindChar(const char *, char);
    static char * FindString(char *, const char *);
    static const char * FindString(const char *, const char *);
    static unsigned __int64 WCharToChar(char *, unsigned __int64, const wchar_t *, unsigned __int64);
    static unsigned __int64 CharToWChar(wchar_t *, unsigned __int64, const char *, unsigned __int64);
    static int vsnprintf(char *, unsigned __int64, const char *, char *);
    static int vsnwprintf(wchar_t *, unsigned __int64, const wchar_t *, char *);
    static void SafeCopy(const wchar_t *, wchar_t *, unsigned __int64);
    static void SafeCopy(const char *, char *, unsigned __int64);
    static void ToLower(char *, unsigned __int64);
    static void ToLower(char *);
    static char ToLower(char);
    static void ToUpper(char *, unsigned __int64);
    static void ToUpper(char *);
    static char ToUpper(char);
    static int Compare(const wchar_t *, const wchar_t *, unsigned __int64);
    static int Compare(const char *, const char *, unsigned __int64);
    static int Compare(const wchar_t *, const wchar_t *);
    static int Compare(const char *, const char *);
    static int AsciiCaseCompare(const char *, const char *, unsigned __int64);
    static int AsciiCaseCompare(const char *, const char *);
    static bool IsAlphaNumeric(char);
    static bool IsURLCompatible(char);
private:
    StringUtil();
    static unsigned short ConvertUTF16toUTF8Code(const char * const);
public:
    static const char * HEX_DIGITS;
    static const unsigned __int64 MAX_UTF16_CODEPOINT_SIZE;
};

}  // namespace _impl

}  // namespace bnet
