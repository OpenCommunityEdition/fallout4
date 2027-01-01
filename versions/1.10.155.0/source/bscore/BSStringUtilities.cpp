#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141b13b40
// BSStringUtilities::IsWhitespace   bsstringutilities.cpp:15
namespace f4m_141b13b50 {
bool BSStringUtilities_IsWhitespace(char character)
{
    switch (character)
    {
    case '\t':
    case '\n':
    case '\r':
    case ' ':
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_141b13b50

// @f4 0x141b13b70
// BSStringUtilities::IsWhitespaceString   bsstringutilities.cpp:24
namespace f4m_141b13b80 {
// True when the text is null, empty or only spaces, tabs and line breaks.
bool BSStringUtilities_IsWhitespaceString(const char* text)
{
    bool blank = true;
    while (blank)
    {
        if (!text || !*text)
        {
            break;
        }
        char c = *text;
        blank = c == ' ' || c == '\t' || c == '\n' || c == '\r';
        ++text;
    }
    return blank;
}
}   // namespace f4m_141b13b80

// @f4 0x141b13bb0
// BSStringUtilities::IsNumericString   bsstringutilities.cpp:39
namespace f4m_141b13bc0 {
// Checks that a string is a plain number: digits, at most one decimal point,
// and an optional leading minus sign.
// src: reasoned name
bool IsValidNumberString(const char* text)
{
    bool valid = true;
    bool seenDot = false;
    bool allowSign = true;

    while (valid) {
        if (text == NULL || *text == '\0')
            break;

        char c = *text;
        if (c == '.') {
            valid = !seenDot;
            seenDot = true;
        } else {
            valid = (c >= '0' && c <= '9') || (allowSign && c == '-');
        }

        ++text;
        allowSign = false;
    }

    return valid;
}
}   // namespace f4m_141b13bc0

// @f4 0x141b13c10
// BSStringUtilities::Rstrip   bsstringutilities.cpp:65
namespace f4m_141b13c20 {
// Removes trailing whitespace from a null-terminated string in place.
char* BSStringUtilities_Rstrip(char* text)
{
    size_t length = strlen(text);
    while (length >= 1)
    {
        char c = text[length - 1];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r')
            break;
        --length;
    }
    text[length] = 0;
    return text;
}
}   // namespace f4m_141b13c20

// @f4 0x141b13c70
// BSStringUtilities::Strip   bsstringutilities.cpp:78
namespace f4m_141b13c80 {
inline bool IsSpace(char c)
{
    switch (c)
    {
    case ' ':
    case '\t':
    case '\n':
    case '\r':
        return true;
    }
    return false;
}

namespace BSStringUtilities
{
    char* Strip(char* apString);
}

// src: PC_PDB_2019 0x141b13c80
char* BSStringUtilities::Strip(char* apString)
{
    size_t len = strlen(apString);
    while (len >= 1 && IsSpace(apString[len - 1]))
        --len;
    apString[len] = 0;
    while (IsSpace(*apString))
        ++apString;
    return apString;
}
}   // namespace f4m_141b13c80

// @f4 0x141b13ce0
// BSStringUtilities::FindStrippedEnds   bsstringutilities.cpp:95
namespace f4m_141b13cf0 {
// src: reasoned name; finds inclusive bounds after trimming ASCII whitespace.
bool FindTrimmedStringBounds(const char* text, size_t* first, size_t* last)
{
    bool found = false;
    if (text) {
        size_t length = strlen(text);
        size_t end = 0;
        size_t begin = length;
        for (size_t index = 0; index < length; ++index) {
            switch (text[index]) {
            case '\t':
            case '\n':
            case '\r':
            case ' ':
                break;
            default:
                begin = begin < index ? begin : index;
                end = end > index ? end : index;
                break;
            }
        }
        if (begin <= end && begin < length) {
            *first = begin;
            *last = end;
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_141b13cf0
