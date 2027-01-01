#include "f4_common.h"
#include <stddef.h>


// 1.10.163: 0x1426e06f0
namespace f4m_1426e06f0 {
// src: reasoned from the leading characters recognized for each token
enum TokenKind
{
    TokenUnknown = 0,
    TokenObjectBegin = 1,
    TokenArrayBegin = 2,
    TokenString = 3,
    TokenNumber = 4,
    TokenBoolean = 5,
    TokenNull = 6,
    TokenColon = 8,
    TokenEnd = 9,
    TokenComma = 10,
    TokenObjectEnd = 11,
    TokenArrayEnd = 12,
    TokenAsterisk = 13
};

// src: reasoned from skipping whitespace and classifying the first token character
const char* FUN_1426e06f0(const char* text, TokenKind* kind)
{
    char leading = *text;
    const char* cursor = text;
    while (leading && leading <= ' ')
        leading = *++cursor;

    const char first = *cursor;
    if (first == '\0')
        *kind = TokenEnd;
    else if (first == '"' || first == '\'')
        *kind = TokenString;
    else if (first >= '0' && first <= '9')
        *kind = TokenNumber;
    else if (first == '-')
        *kind = TokenNumber;
    else if (first == '{')
        *kind = TokenObjectBegin;
    else if (first == '[')
        *kind = TokenArrayBegin;
    else if (first == '}')
        *kind = TokenObjectEnd;
    else if (first == ']')
        *kind = TokenArrayEnd;
    else if (first == 't' || first == 'f')
        *kind = TokenBoolean;
    else if (first == 'n')
        *kind = TokenNull;
    else if (first == ':')
        *kind = TokenColon;
    else if (first == ',')
        *kind = TokenComma;
    else
        *kind = first == '*' ? TokenAsterisk : TokenUnknown;
    return cursor;
}
}   // namespace f4m_1426e06f0

// 1.10.163: 0x1426e07f0
namespace f4m_1426e07f0 {
struct QuotedToken {
    uint32_t kind;
    uint32_t line;
    uint32_t length;
    const char* text;
};

const char* FUN_1426e07f0(const char* input, QuotedToken* token, char delimiter)
{
    token->kind = 0;
    token->line = 1;
    token->length = 0;

    while (*input && *input <= ' ') {
        ++input;
    }

    if (*input == delimiter) {
        const char* cursor = input + 1;
        token->length = 0;
        token->text = cursor;
        uint16_t escaped = 0;
        while (*cursor) {
            if (escaped) {
                escaped = 0;
            } else if (*cursor == '\\') {
                escaped = 1;
            } else if (*cursor == delimiter) {
                token->kind = 3;
                ++cursor;
                break;
            }
            ++token->length;
            ++cursor;
        }
        return cursor;
    }
    return input;
}
}   // namespace f4m_1426e07f0

// 1.10.163: 0x1426e0ef0
namespace f4m_1426e0ef0 {
// The length of the token at text: up to a space/control character, ',', '}' or ']'.
int FUN_1426e0ef0(const char* text)
{
    int length = 0;
    for (char c = *text; c > ' ' && c != ',' && c != '}' && c != ']'; c = *++text) {
        ++length;
    }
    return length;
}
}   // namespace f4m_1426e0ef0

// 1.10.163: 0x1426e0f20
namespace f4m_1426e0f20 {
extern void* DAT_1438bce60[];

void* FUN_1426e0f20(int32_t index)
{
    return DAT_1438bce60[index];
}
}   // namespace f4m_1426e0f20

// 1.10.163: 0x1426e0f30
namespace f4m_1426e0f30 {
extern double DAT_142c5ac18;
extern double DAT_142d1eee8;
extern double DAT_142f0f6f0;

const char* FUN_1426e0f30(const char* text, double* result)
{
    double sign = DAT_142c5ac18;
    int8_t ch = static_cast<int8_t>(text[0]);
    if (static_cast<uint8_t>(ch) == '-') {
        sign = DAT_142d1eee8;
        ++text;
    } else if (static_cast<uint8_t>(ch) == '+') {
        ++text;
    }

    const double base = DAT_142f0f6f0;
    double value = 0.0;

    ch = static_cast<int8_t>(text[0]);
    while (ch >= '0' && ch <= '9') {
        value = value * base + (ch - '0');
        ++text;
        ch = static_cast<int8_t>(text[0]);
    }

    if (*text == '.') {
        ch = static_cast<int8_t>(text[1]);
        ++text;
        double divisor = base;
        while (ch >= '0' && ch <= '9') {
            value += (ch - '0') / divisor;
            divisor = divisor * base;
            ++text;
            ch = static_cast<int8_t>(text[0]);
        }
    }

    *result = value * sign;
    return text;
}
}   // namespace f4m_1426e0f30

// 1.10.163: 0x1426e0fe0
namespace f4m_1426e0fe0 {
extern "C" const char* FUN_1426e0fe0(const char* p, int* out)
{
    uint32_t value = 0;
    char c = *p;
    if (c >= '0') {
        do {
            if (c > '9') {
                break;
            }
            value = value * 10 + (uint32_t)(c - '0');
            ++p;
            c = *p;
        } while (c >= '0');
    }
    *out = (int)value;
    return p;
}
}   // namespace f4m_1426e0fe0
