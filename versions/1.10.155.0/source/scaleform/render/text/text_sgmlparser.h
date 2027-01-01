#pragma once
#include <ctype.h>
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_std.h"

namespace Scaleform { class MemoryHeap; }

namespace Scaleform {

namespace Render {

namespace Text {

enum SGMLParserState {
    SGMLPS_NONE,
    SGMLPS_ERROR,
    SGMLPS_START_ELEMENT,
    SGMLPS_CONTENT,
    SGMLPS_END_ELEMENT,
    SGMLPS_EMPTY_ELEMENT,
    SGMLPS_EMPTY_ELEMENT_NAME_END,
    SGMLPS_START_ELEMENT_ATTR,
    SGMLPS_START_ELEMENT_ATTR_VALUE,
    SGMLPS_START_ELEMENT_END_OF_ATTRS,
    SGMLPS_FINISHED = 0x8000,
    SGMLPS_EMPTY_ELEMENT_FINISHED = 0x8005,
    SGMLPS_START_ELEMENT_FINISHED = 0x8002,
    SGMLPS_END_ELEMENT_FINISHED = 0x8004,
};

// The characters of a text in markup. In the contents of elements and attributes, references such as &amp; are one character.
template <class CharT>
class SGMLCharIter {
    UInt32 DecodeCurrentChar() {
        if (pCurChar < pEnd) {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
            return CurChar;
        }
        return 0;
    }
    UInt32 DecodeEscapedChar();

public:
    SGMLCharIter(const CharT *pstr, UPInt len) : pNextChar(pstr), CurChar(0), DoContentParsing(false) {
        pCurChar = pstr;
        pEnd = pstr + len;
        DecodeCurrentChar();
    }

    bool IsFinished() const { return pCurChar >= pEnd; }
    UInt32 operator*() const { return CurChar; }
    void operator++() {
        pCurChar = pNextChar;
        if (DoContentParsing && *pCurChar == '&')
            DecodeEscapedChar();
        else
            DecodeCurrentChar();
    }
    const CharT *GetCurCharPtr() const { return pCurChar; }
    unsigned GetCurCharLength() const { return unsigned(pNextChar - pCurChar); }
    bool IsEscapedChar() const { return DoContentParsing && *pCurChar == '&'; }

    void StartContentParsing() {
        bool wasParsing = DoContentParsing;
        DoContentParsing = true;
        if (!wasParsing && *pCurChar == '&')
            DecodeEscapedChar();
    }
    void EndContentParsing() { DoContentParsing = false; }

    static int EncodeCharTo(UInt32 ch, CharT *pbuffer) {
        *pbuffer = (CharT)ch;
        return 1;
    }

    static bool IsSpace(UInt32 ch) { return SFiswspace((wchar_t)ch) != 0; }
    static bool IsAlpha(UInt32 ch) { return SFiswalpha((wchar_t)ch) != 0; }
    static bool IsAlphaNum(UInt32 ch) { return SFiswalnum((wchar_t)ch) != 0; }
    static bool IsDigit(UInt32 ch) { return isdigit((int)ch) != 0; }
    static bool IsXDigit(UInt32 ch) { return isxdigit((int)ch) != 0; }
    static UInt32 ToLower(UInt32 ch) { return SFtowlower((wchar_t)ch); }

    // Without regard to case.
    static int StrCompare(const CharT *pstr1, UPInt len1, const CharT *pstr2, UPInt len2);
    static __forceinline int StrCompare(const CharT *pstr, const char *pcstr, UPInt len);

private:
    const CharT *pCurChar;
    const CharT *pNextChar;
    const CharT *pEnd;
    UInt32 CurChar;
    bool DoContentParsing;
};

template <class CharT>
UInt32 SGMLCharIter<CharT>::DecodeEscapedChar() {
    if (pCurChar < pEnd) {
        pNextChar = pCurChar;
        if (*pNextChar == '&') {
            CurChar = '&';
            pNextChar++;
            if (pNextChar + 5 <= pEnd) {
                if (StrCompare(pNextChar, "quot;", 5) == 0) {
                    pNextChar += 5;
                    CurChar = '"';
                    return CurChar;
                } else if (StrCompare(pNextChar, "apos;", 5) == 0) {
                    pNextChar += 5;
                    CurChar = '\'';
                    return CurChar;
                }
            }
            if (pNextChar + 4 <= pEnd) {
                if (StrCompare(pNextChar, "amp;", 4) == 0) {
                    pNextChar += 4;
                    CurChar = '&';
                    return CurChar;
                }
            }
            if (pNextChar + 3 <= pEnd) {
                if (StrCompare(pNextChar, "lt;", 3) == 0) {
                    pNextChar += 3;
                    CurChar = '<';
                    return CurChar;
                } else if (StrCompare(pNextChar, "gt;", 3) == 0) {
                    pNextChar += 3;
                    CurChar = '>';
                    return CurChar;
                }
            }
            if (pNextChar + 2 <= pEnd && *pNextChar == '#') {
                const CharT *psaved = pNextChar;
                UInt32 value = 0;
                pNextChar++;
                if (SFtowlower(*pNextChar == 'x')) {
                    pNextChar++;
                    while (pNextChar < pEnd && *pNextChar != ';') {
                        if (!isxdigit(*pNextChar)) {
                            value = ~0u;
                            break;
                        }
                        value <<= 4;
                        CharT ch = (CharT)SFtowlower(*pNextChar);
                        if (ch >= '0' && ch <= '9')
                            value |= (ch - '0') & 0xF;
                        else if (ch >= 'a' && ch <= 'f')
                            value |= ((ch - 'a') & 0xF) + 10;
                        pNextChar++;
                    }
                } else if (isdigit(*pNextChar)) {
                    while (pNextChar < pEnd && *pNextChar != ';') {
                        if (!isdigit(*pNextChar)) {
                            value = ~0u;
                            break;
                        }
                        value = value * 10 + (*pNextChar++ - '0');
                    }
                } else
                    value = ~0u;

                if (value != ~0u) {
                    if (*pNextChar == ';')
                        pNextChar++;
                    CurChar = value;
                } else
                    pNextChar = psaved;
            }
        }
        return CurChar;
    }
    return 0;
}

template <class CharT>
int SGMLCharIter<CharT>::StrCompare(const CharT *pstr, const char *pcstr, UPInt len) {
    if (len) {
        const UPInt fullLen = len;
        const char *pfullStr = pcstr;
        int f, l;
        do {
            f = SFtowlower(*pstr++);
            l = SFtowlower(*pcstr++);
        } while (--len && f && f == l && *pcstr != 0);

        if (f == l && (len || *pcstr != 0))
            return (int)(fullLen - SFstrlen(pfullStr));
        return f - l;
    }
    return 0 - (int)SFstrlen(pcstr);
}

template <class CharT>
int SGMLCharIter<CharT>::StrCompare(const CharT *pstr1, UPInt len1, const CharT *pstr2, UPInt len2) {
    if (len1) {
        const UPInt fullLen1 = len1, fullLen2 = len2;
        int f, l;
        do {
            f = SFtowlower(*pstr1++);
            l = SFtowlower(*pstr2++);
        } while (--len1 && f && f == l && --len2);

        if (f == l && (len1 || len2))
            return (int)(fullLen1 - fullLen2);
        return f - l;
    }
    return 0 - (int)len2;
}

// Reads markup step by step: GetNext finds the next thing, and the function for its state reads it.
template <class CharT>
class SGMLParser {
public:
    SGMLParser(MemoryHeap *pheap, const CharT *pstr, UPInt len) :
        pHeap(pheap), CurState(SGMLPS_NONE), Iter(pstr, len), pBuffer(0), BufSize(0), BufPos(0), CondenseWhite(false) { }
    ~SGMLParser() { Memory::Free(pBuffer); }

    void ResetBuf() { BufPos = 0; }
    void AppendToBuf(const CharT *pstr, UPInt len);
    void AppendCharToBuf(UInt32 ch);

    int GetNext();
    bool GetNextAttribute(const CharT **ppattrName, UPInt *plen);
    bool GetNextAttributeValue(const CharT **ppattrValue, UPInt *plen);
    bool ParseStartElement(const CharT **ppelemName, UPInt *plen);
    bool ParseEndElement(const CharT **ppelemName, UPInt *plen);
    bool ParseContent(const CharT **ppcontent, UPInt *plen);
    bool HasAttributes() const { return CurState == SGMLPS_START_ELEMENT_ATTR; }
    void SetCondenseWhite() { CondenseWhite = true; }

    static int StrCompare(const CharT *pstr1, UPInt len1, const CharT *pstr2, UPInt len2) {
        return SGMLCharIter<CharT>::StrCompare(pstr1, len1, pstr2, len2);
    }
    static int StrCompare(const CharT *pstr, const char *pcstr, UPInt len) { return SGMLCharIter<CharT>::StrCompare(pstr, pcstr, len); }
    static bool ParseInt(int *pdestVal, const CharT *pstr, UPInt len);
    static bool ParseHexInt(UInt32 *pdestVal, const CharT *pstr, UPInt len);
    static bool ParseFloat(float *pdestVal, const CharT *pstr, UPInt len);

protected:
    enum { MaxEncodedLength = 6 };

    void SkipName();
    void SkipSpaces() {
        while (!Iter.IsFinished() && Iter.IsSpace(*Iter))
            ++Iter;
    }
    void SkipComment();
    void SkipAttribute();
    void ParseName(const CharT **ppname, UPInt *plen);

    MemoryHeap *pHeap;
    int CurState;
    SGMLCharIter<CharT> Iter;
    CharT *pBuffer;
    UPInt BufSize;
    UPInt BufPos;
    bool CondenseWhite;
};

template <class CharT>
void SGMLParser<CharT>::AppendToBuf(const CharT *pstr, UPInt len) {
    if (BufPos + len > BufSize) {
        BufSize += len;
        if (!pBuffer)
            pBuffer = (CharT *)pHeap->Alloc(BufSize * sizeof(CharT));
        else
            pBuffer = (CharT *)Memory::Realloc(pBuffer, BufSize * sizeof(CharT));
    }
    memcpy(pBuffer + BufPos, pstr, len * sizeof(CharT));
    BufPos += len;
}

template <class CharT>
void SGMLParser<CharT>::AppendCharToBuf(UInt32 ch) {
    if (BufPos + MaxEncodedLength > BufSize) {
        BufSize += MaxEncodedLength;
        if (!pBuffer)
            pBuffer = (CharT *)pHeap->Alloc(BufSize * sizeof(CharT));
        else
            pBuffer = (CharT *)Memory::Realloc(pBuffer, BufSize * sizeof(CharT));
    }
    BufPos += Iter.EncodeCharTo(ch, pBuffer + BufPos);
}

template <class CharT>
int SGMLParser<CharT>::GetNext() {
    if (CurState == SGMLPS_ERROR)
        return CurState;

    // what has not been read is skipped
    if (!(CurState & SGMLPS_FINISHED)) {
        switch (CurState) {
        case SGMLPS_START_ELEMENT:
            SkipName();
        case SGMLPS_START_ELEMENT_ATTR:
        case SGMLPS_START_ELEMENT_ATTR_VALUE:
            while (CurState == SGMLPS_START_ELEMENT_ATTR || CurState == SGMLPS_START_ELEMENT_ATTR_VALUE)
                SkipAttribute();
        case SGMLPS_START_ELEMENT_END_OF_ATTRS:
            if (*Iter == '>') {
                ++Iter;
                CurState = SGMLPS_START_ELEMENT_FINISHED;
            }
            break;
        case SGMLPS_CONTENT:
            while (!Iter.IsFinished() && *Iter != '<')
                ++Iter;
            CurState = SGMLPS_CONTENT | SGMLPS_FINISHED;
            break;
        case SGMLPS_END_ELEMENT:
            while (!Iter.IsFinished() && *Iter != '>')
                ++Iter;
            if (*Iter == '>') {
                ++Iter;
                CurState = SGMLPS_END_ELEMENT_FINISHED;
            } else
                CurState = SGMLPS_ERROR;
            break;
        }
    }
    if (CurState == SGMLPS_ERROR)
        return SGMLPS_ERROR;

    int state = SGMLPS_NONE;
    while (!Iter.IsFinished() && state == SGMLPS_NONE) {
        switch (*Iter) {
        case '<':
            ++Iter;
            if (*Iter == '!')
                SkipComment();
            else if (*Iter == '/') {
                ++Iter;
                state = SGMLPS_END_ELEMENT;
            } else
                state = SGMLPS_START_ELEMENT;
            break;
        case '/':
            if (CurState == SGMLPS_START_ELEMENT_END_OF_ATTRS || CurState == SGMLPS_EMPTY_ELEMENT_NAME_END) {
                ++Iter;
                if (*Iter == '>') {
                    ++Iter;
                    state = SGMLPS_EMPTY_ELEMENT_FINISHED;
                } else
                    state = SGMLPS_ERROR;
            } else
                state = SGMLPS_CONTENT;
            break;
        case 0:
            state = SGMLPS_ERROR;
            break;
        default:
            state = SGMLPS_CONTENT;
            break;
        }
    }
    if (state != SGMLPS_NONE)
        CurState = state;
    else
        CurState = SGMLPS_FINISHED;
    return CurState;
}

template <class CharT>
bool SGMLParser<CharT>::GetNextAttribute(const CharT **ppattrName, UPInt *plen) {
    if (CurState == SGMLPS_ERROR)
        return false;
    if (CurState == SGMLPS_START_ELEMENT_ATTR_VALUE)
        SkipAttribute();

    bool found = false;
    while (CurState == SGMLPS_START_ELEMENT_ATTR && !Iter.IsFinished()) {
        ParseName(ppattrName, plen);
        SkipSpaces();
        if (!Iter.IsFinished()) {
            if (*Iter == '=') {
                ++Iter;
                SkipSpaces();
                CurState = SGMLPS_START_ELEMENT_ATTR_VALUE;
                found = true;
            } else
                SkipAttribute();
        }
    }
    if (Iter.IsFinished())
        CurState = SGMLPS_ERROR;
    return found;
}

template <class CharT>
bool SGMLParser<CharT>::GetNextAttributeValue(const CharT **ppattrValue, UPInt *plen) {
    bool found = false;
    if (CurState == SGMLPS_START_ELEMENT_ATTR_VALUE) {
        UInt32 quote = *Iter;
        if (quote == '\"' || quote == '\'') {
            ++Iter;
            bool useBuf = false;
            *ppattrValue = Iter.GetCurCharPtr();
            *plen = 0;
            Iter.StartContentParsing();
            while (!Iter.IsFinished() && *Iter != quote) {
                if (Iter.IsEscapedChar()) {
                    if (!useBuf) {
                        ResetBuf();
                        AppendToBuf(*ppattrValue, *plen);
                        useBuf = true;
                    }
                    AppendCharToBuf(*Iter);
                } else {
                    if (useBuf)
                        AppendToBuf(Iter.GetCurCharPtr(), Iter.GetCurCharLength());
                    else
                        *plen += Iter.GetCurCharLength();
                }
                ++Iter;
            }
            Iter.EndContentParsing();
            if (useBuf) {
                *ppattrValue = pBuffer;
                *plen = BufPos;
            }

            if (Iter.IsFinished())
                CurState = SGMLPS_ERROR;
            else {
                found = true;
                ++Iter;
                SkipSpaces();
                if (*Iter != '>' && *Iter != '/')
                    CurState = SGMLPS_START_ELEMENT_ATTR;
                else
                    CurState = SGMLPS_START_ELEMENT_END_OF_ATTRS;
            }
        } else
            CurState = SGMLPS_ERROR;
    }
    if (Iter.IsFinished())
        CurState = SGMLPS_ERROR;
    return found;
}

template <class CharT>
void SGMLParser<CharT>::ParseName(const CharT **ppname, UPInt *plen) {
    bool useBuf = false;
    *ppname = Iter.GetCurCharPtr();
    *plen = 0;
    while (!Iter.IsFinished()) {
        UInt32 ch = *Iter;
        if (ch == '<' || ch == '=' || ch == '>' || ch == '/' || Iter.IsSpace(ch))
            break;
        if (Iter.IsEscapedChar()) {
            if (!useBuf) {
                ResetBuf();
                AppendToBuf(*ppname, *plen);
                useBuf = true;
            }
            AppendCharToBuf(*Iter);
        } else {
            if (useBuf)
                AppendToBuf(Iter.GetCurCharPtr(), Iter.GetCurCharLength());
            else
                *plen += Iter.GetCurCharLength();
        }
        ++Iter;
    }
    if (useBuf) {
        *ppname = pBuffer;
        *plen = BufPos;
    }
}

template <class CharT>
bool SGMLParser<CharT>::ParseStartElement(const CharT **ppelemName, UPInt *plen) {
    if (CurState == SGMLPS_START_ELEMENT) {
        ParseName(ppelemName, plen);
        if (*Iter == '>') {
            CurState = SGMLPS_START_ELEMENT_FINISHED;
            ++Iter;
        } else if (*Iter == '/')
            CurState = SGMLPS_EMPTY_ELEMENT_NAME_END;
        else {
            CurState = SGMLPS_START_ELEMENT_ATTR;
            SkipSpaces();
        }
        return true;
    }
    return false;
}

template <class CharT>
bool SGMLParser<CharT>::ParseEndElement(const CharT **ppelemName, UPInt *plen) {
    if (CurState == SGMLPS_END_ELEMENT) {
        ParseName(ppelemName, plen);
        if (*Iter == '>') {
            CurState = SGMLPS_END_ELEMENT_FINISHED;
            ++Iter;
            return true;
        }
        CurState = SGMLPS_ERROR;
    }
    return false;
}

template <class CharT>
bool SGMLParser<CharT>::ParseContent(const CharT **ppcontent, UPInt *plen) {
    if (CurState == SGMLPS_CONTENT) {
        bool useBuf = false;
        *ppcontent = Iter.GetCurCharPtr();
        *plen = 0;
        Iter.StartContentParsing();
        while (!Iter.IsFinished() && (*Iter != '<' || Iter.IsEscapedChar())) {
            if (Iter.IsSpace(*Iter) && CondenseWhite) {
                // many white characters become one space
                if (!useBuf) {
                    ResetBuf();
                    AppendToBuf(*ppcontent, *plen);
                    useBuf = true;
                }
                AppendCharToBuf(' ');
                SkipSpaces();
            } else {
                if (Iter.IsEscapedChar()) {
                    if (!useBuf) {
                        ResetBuf();
                        AppendToBuf(*ppcontent, *plen);
                        useBuf = true;
                    }
                    AppendCharToBuf(*Iter);
                } else {
                    if (useBuf)
                        AppendToBuf(Iter.GetCurCharPtr(), Iter.GetCurCharLength());
                    else
                        *plen += Iter.GetCurCharLength();
                }
                ++Iter;
            }
        }
        if (useBuf) {
            *ppcontent = pBuffer;
            *plen = BufPos;
        }
        if (!Iter.IsFinished() && (*Iter != '<' || Iter.IsEscapedChar()))
            CurState = SGMLPS_ERROR;
        else
            CurState |= SGMLPS_FINISHED;
        Iter.EndContentParsing();
    }
    return CurState != SGMLPS_ERROR;
}

template <class CharT>
void SGMLParser<CharT>::SkipName() {
    if (CurState == SGMLPS_START_ELEMENT) {
        while (!Iter.IsFinished()) {
            UInt32 ch = *Iter;
            if (ch == '<' || ch == '=' || ch == '>' || ch == '/' || Iter.IsSpace(ch))
                break;
            ++Iter;
        }
    }
}

template <class CharT>
void SGMLParser<CharT>::SkipAttribute() {
    if (CurState == SGMLPS_START_ELEMENT_ATTR) {
        SkipSpaces();
        while (!Iter.IsFinished() && Iter.IsAlphaNum(*Iter) && *Iter != '=')
            ++Iter;
        if (Iter.IsFinished()) {
            CurState = SGMLPS_ERROR;
            return;
        }
        if (*Iter == '=') {
            ++Iter;
            SkipSpaces();
            CurState = SGMLPS_START_ELEMENT_ATTR_VALUE;
        } else if (*Iter == '/' || *Iter == '>')
            CurState = SGMLPS_START_ELEMENT_END_OF_ATTRS;
        else
            CurState = SGMLPS_ERROR;
    }
    if (CurState == SGMLPS_START_ELEMENT_ATTR_VALUE) {
        UInt32 quote = *Iter;
        if (quote != '\"' && quote != '\'') {
            CurState = SGMLPS_ERROR;
            return;
        }
        do {
            ++Iter;
        } while (!Iter.IsFinished() && *Iter != quote);
        if (Iter.IsFinished()) {
            CurState = SGMLPS_ERROR;
            return;
        }
        ++Iter;
        SkipSpaces();
        if (*Iter != '>' && *Iter != '/')
            CurState = SGMLPS_START_ELEMENT_ATTR;
        else
            CurState = SGMLPS_START_ELEMENT_END_OF_ATTRS;
    }
}

// A comment ends with two dashes and a bracket.
template <class CharT>
void SGMLParser<CharT>::SkipComment() {
    int found = 0;
    while (!Iter.IsFinished() && *Iter != 0 && found != 3) {
        ++Iter;
        if (*Iter == '-') {
            if (found < 2)
                found++;
        } else if (*Iter == '>') {
            if (found == 2)
                found = 3;
        } else
            found = 0;
    }
    if (!Iter.IsFinished() && found == 3)
        ++Iter;
}

template <class CharT>
bool SGMLParser<CharT>::ParseInt(int *pdestVal, const CharT *pstr, UPInt len) {
    if (len == 0)
        return false;
    int value = 0;
    int sign = 1;
    if (*pstr == '-') {
        sign = -1;
        pstr++;
        len--;
    } else if (*pstr == '+') {
        pstr++;
        len--;
    }
    for (UPInt i = 0; i < len; i++, pstr++) {
        if (!SGMLCharIter<CharT>::IsDigit(*pstr))
            return false;
        value = value * 10 + (*pstr - '0');
    }
    *pdestVal = sign * value;
    return true;
}

template <class CharT>
bool SGMLParser<CharT>::ParseHexInt(UInt32 *pdestVal, const CharT *pstr, UPInt len) {
    if (len == 0)
        return false;
    UInt32 value = 0;
    for (UPInt i = 0; i < len; i++, pstr++) {
        if (!SGMLCharIter<CharT>::IsXDigit(*pstr))
            return false;
        value <<= 4;
        CharT ch = (CharT)SGMLCharIter<CharT>::ToLower(*pstr);
        if (ch >= '0' && ch <= '9')
            value |= (ch - '0') & 0xF;
        else if (ch >= 'a' && ch <= 'f')
            value |= ((ch - 'a') & 0xF) + 10;
    }
    *pdestVal = value;
    return true;
}

template <class CharT>
bool SGMLParser<CharT>::ParseFloat(float *pdestVal, const CharT *pstr, UPInt len) {
    if (len == 0)
        return false;
    const CharT *pend = pstr + len;
    double sign = 1, fraction = 0, value = 0;
    if (*pstr == '-') {
        sign = -1;
        pstr++;
    } else if (*pstr == '+')
        pstr++;

    for (; pstr < pend; pstr++) {
        if (*pstr != '.' && *pstr != ',') {
            if (!SGMLCharIter<CharT>::IsDigit(*pstr))
                return false;
            value = value * 10 + (*pstr - '0');
        } else
            break;
    }
    if (pstr < pend && (*pstr == '.' || *pstr == ',')) {
        pstr++;
        for (; pstr < pend; pstr++) {
            if (!SGMLCharIter<CharT>::IsDigit(*pstr))
                return false;
            fraction = (fraction + (*pstr - '0')) * 0.1;
        }
    }
    *pdestVal = (float)(sign * (value + fraction));
    return true;
}

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
