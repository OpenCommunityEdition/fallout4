#pragma once
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {
namespace UTF8Util {

// Lengths are in bytes for UTF-8 and in characters otherwise. A length of -1 means that the string ends with a 0.
SPInt GetLength(const char *putf8str, SPInt length = -1);
unsigned long GetCharAt(SPInt index, const char *putf8str, SPInt length = -1);
SPInt GetByteIndex(SPInt index, const char *putf8str, SPInt length = -1);

// The size in bytes of a character or a string in UTF-8.
int GetEncodeCharSize(unsigned long ucs2Character);
SPInt GetEncodeStringSize(const wchar_t *pchar, SPInt length = -1);

// The buffers must be large enough.
void EncodeChar(char *pbuffer, SPInt *pindex, unsigned long ucs2Character);
void EncodeString(char *pbuff, const wchar_t *pchar, SPInt length = -1);
UPInt DecodeString(wchar_t *pbuff, const char *putf8str, SPInt bytesLen = -1);

// Returns the next character and moves the pointer after it, also when it is the final 0.
unsigned long DecodeNextChar_Advance0(const char **putf8Buffer);

// The same, but stays at the final 0.
inline unsigned long DecodeNextChar(const char **putf8Buffer) {
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}

}  // namespace UTF8Util
}  // namespace Scaleform
