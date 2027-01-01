#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/win32/bsstring_win32.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utility>
#include <wchar.h>

#undef BS_FILE
#ifdef BS_ALT_BSSTRING   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSString.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSString.h"
#endif

// The string functions of the C library under the names of the game.
inline int BSstrcmp(const char *apLeft, const char *apRight) { return strcmp(apLeft, apRight); }
inline int BSstrcmp(const wchar_t *apLeft, const wchar_t *apRight) { return wcscmp(apLeft, apRight); }
inline int BSstrncmp(const char *apLeft, const char *apRight, size_t auiCount) { return strncmp(apLeft, apRight, auiCount); }

// strstr without regard to case.
inline const char *BSstristr(const char *apString, const char *apSubString) {
    int iLength = static_cast<int>(strlen(apString));
    int iSubLength = static_cast<int>(strlen(apSubString));
    for (int i = 0; i < iLength - iSubLength + 1; ++i) {
        int j;
        for (j = 0; j < iSubLength; ++j) {
            if (tolower(apString[i + j]) != tolower(apSubString[j]))
                break;
        }
        if (j == iSubLength)
            return apString + i;
    }
    return nullptr;
}

inline char *BSstristr(char *apString, const char *apSubString) {
    int iLength = static_cast<int>(strlen(apString));
    int iSubLength = static_cast<int>(strlen(apSubString));
    for (int i = 0; i < iLength - iSubLength + 1; ++i) {
        int j;
        for (j = 0; j < iSubLength; ++j) {
            if (tolower(apString[i + j]) != tolower(apSubString[j]))
                break;
        }
        if (j == iSubLength)
            return apString + i;
    }
    return nullptr;
}

inline int BSstricmp(const char *apLeft, const char *apRight) { return _stricmp(apLeft, apRight); }
inline int BSstrnicmp(const char *apLeft, const char *apRight, size_t auiCount) { return _strnicmp(apLeft, apRight, auiCount); }
inline size_t BSstrlen(const char *apString) { return strlen(apString); }
inline size_t BSstrlen(const wchar_t *apString) { return wcslen(apString); }
inline int BSvsprintf(char *apDest, const char *apFormat, va_list aList) { return vsprintf(apDest, apFormat, aList); }

// Writes behind what is in apDest already.
inline int BSsprintfcat(char *apDest, size_t auiSize, const char *apFormat, ...) {
    size_t uilength = BSstrlen(apDest);
    BSASSERT(362, uilength < auiSize, "String passed to BSsprintfcat has overflowed its max size");
    va_list args;
    va_start(args, apFormat);
    int iresult = BSvsprintf(apDest + uilength, auiSize - uilength, apFormat, args);
    va_end(args);
    return iresult;
}

inline double BSstrtod(const char *apString, char **appEnd) { return strtod(apString, appEnd); }
inline bool BSstrempty(const char *apString) { return !apString || !*apString; }
inline bool BSstrempty(const wchar_t *apString) { return !apString || !*apString; }

// Where a BSStringT has its characters: in memory of its own, or in the string itself.
template <class T, int Size>
class DynamicMemoryManagementPol {
protected:
    // Returns how many characters there is place for.
    size_t Allocate(size_t uiSize, T *&arpArray) {
        const size_t uiMaxCount = static_cast<size_t>(-1) / sizeof(T);
        size_t uiCount = uiSize > uiMaxCount ? uiMaxCount : uiSize;
        arpArray = new T[uiCount];
        return arpArray ? uiCount : 0;
    }

    void Deallocate(T *&arpArray) {
        delete[] arpArray;
        arpArray = nullptr;
    }

    void Swap(T *&arpArray1, unsigned short, T *&arpArray2, unsigned short) { BSSwap(arpArray1, arpArray2); }

private:
    DynamicMemoryManagementPol(const DynamicMemoryManagementPol<T, Size> &);

protected:
    DynamicMemoryManagementPol() {}
    ~DynamicMemoryManagementPol() {}

private:
    DynamicMemoryManagementPol<T, Size> &operator=(const DynamicMemoryManagementPol<T, Size> &);
};

template <class T, int Size>
class FixedLengthMemoryManagementPol {
protected:
    size_t Allocate(size_t, T *&arpArray) {
        arpArray = pMemberString;
        return Size;
    }

    void Deallocate(T *&arpArray) { arpArray = nullptr; }
    void Swap(T *&arpArray1, unsigned short, T *&arpArray2, unsigned short);

private:
    FixedLengthMemoryManagementPol(const FixedLengthMemoryManagementPol<T, Size> &);

protected:
    FixedLengthMemoryManagementPol() {}
    ~FixedLengthMemoryManagementPol() {}

private:
    FixedLengthMemoryManagementPol<T, Size> &operator=(const FixedLengthMemoryManagementPol<T, Size> &);

    T pMemberString[Size];
};

namespace BSStringHelperStruct {

template <class T>
struct EmptyString {
    static const T *QEmpty();
};

template <>
inline const char *EmptyString<char>::QEmpty() {
    return "";
}

template <>
inline const wchar_t *EmptyString<wchar_t>::QEmpty() {
    return L"";
}

}  // namespace BSStringHelperStruct

template <class T, int Size = -1, template <class, int> class MemoryManagementPol = DynamicMemoryManagementPol>
class BSStringT : private MemoryManagementPol<T, Size> {
public:
    typedef BSStringT<T, Size, MemoryManagementPol> TheBaseStringType;
    typedef BSStringT<T, Size, MemoryManagementPol> MyType;
    typedef MemoryManagementPol<T, Size> MemoryManagementType;

protected:
    // A length that does not fit in sLen is stored as this; the string is measured then.
    static const unsigned short usMaxLengthC = 0xFFFF;

    void Swap(MyType &&amString) {
        MemoryManagementType::Swap(pString, sMaxLen, amString.pString, amString.sMaxLen);
        BSSwap(sLen, amString.sLen);
        BSSwap(sMaxLen, amString.sMaxLen);
    }

public:
    BSStringT() { Init(); }

    BSStringT(const MyType &apString) {
        Init();
        Set(apString);
    }

    BSStringT(const T *apString) {
        Init();
        Set(apString);
    }

    BSStringT(MyType &&apString) : pString(nullptr), sLen(apString.sLen), sMaxLen(apString.sMaxLen) {
        MemoryManagementType::Swap(pString, sMaxLen, apString.pString, apString.sMaxLen);
        apString.sLen = 0;
        apString.sMaxLen = 0;
    }

    ~BSStringT() {
        if (pString)
            MemoryManagementType::Deallocate(pString);
    }

    bool Set(const MyType &arString) { return Set(arString.QString()); }

    // Returns whether the string is not empty. auiMaxLen makes place for a longer string.
    bool Set(const T *apString, size_t auiMaxLen = 0) {
        size_t uiLength = apString ? BSstrlen(apString) : 0;
        if (auiMaxLen == 0)
            auiMaxLen = uiLength + 1;
        else
            ++auiMaxLen;

        T *pOldString = pString;
        if (auiMaxLen > QMaxLength()) {
            SetMaxLength(MemoryManagementType::Allocate(auiMaxLen, pString));
#ifdef BETAVERSION
            if (auiMaxLen > QMaxLength())
                BSCoreMessage::Warning("BSString::Set(): Could not allocate full amount of memory asked for with aiMaxLen.");
#endif
            auiMaxLen = BSMIN(QMaxLength(), auiMaxLen);
        }
        if (auiMaxLen <= uiLength)
            uiLength = auiMaxLen - 1;
        BSASSERT(739, auiMaxLen ? auiMaxLen > uiLength : uiLength == 0,
                 "The length of the string copy should be less than the size of the buffer (or both 0)");
        BSASSERT(740, auiMaxLen <= QMaxLength(),
                 "The local max length (calculated or passed in) is greater than the string buffer's max length.");

        if (pString) {
            if (apString) {
                if (QMaxLength() >= 1) {
                    BSASSERT(745, QMaxLength() > uiLength,
                             "The length of the local buffer should always be at least one more than the length of the string copied.");
                    CopyFrom(0, apString, uiLength);
                    pString[uiLength] = 0;
                    SetLength(uiLength);
                } else {
                    SetLength(0);
                }
            } else if (auiMaxLen) {
                *pString = 0;
                SetLength(0);
            } else {
                Init();
            }

            if (pOldString != pString && pOldString)
                MemoryManagementType::Deallocate(pOldString);
        }
        return uiLength != 0;
    }

    const T *QString() const { return pString ? pString : BSStringHelperStruct::EmptyString<T>::QEmpty(); }
    size_t QByteLength() const { return QLength() * sizeof(T); }
    size_t QByteLengthWithNull() const { return (QLength() + 1) * sizeof(T); }
    size_t QLength() const { return sLen == usMaxLengthC ? static_cast<unsigned int>(BSstrlen(pString)) : sLen; }
    size_t QMaxLength() const { return sMaxLen; }

    void Fill(T aChar);

    int VSPrintF(const T *apFormat, va_list aList) {
        T acBuffer[4096];
        BSASSERT(785, BSstrlen(apFormat) <= sizeof(acBuffer), "String passed to VSPrintF has overflowed its max size");
        if (BSstrlen(apFormat) > sizeof(acBuffer))
            const_cast<T *>(apFormat)[sizeof(acBuffer) - 1] = 0;
        int iResult = vsprintf_s(acBuffer, sizeof(acBuffer), apFormat, aList);
        BSASSERT(795, iResult >= 0, "String processing error.");
        Set(acBuffer);
        return iResult;
    }

    int SPrintF(const T *apFormat, ...) {
        va_list list;
        va_start(list, apFormat);
        int iResult = VSPrintF(apFormat, list);
        va_end(list);
        return iResult;
    }

    int StrCmp(const MyType &arString, bool abIgnoreCase = true) const { return StrCmp(arString.QString(), abIgnoreCase); }

    int StrCmp(const T *arString, bool abIgnoreCase = true) const {
        const T *pThisString = QString();
        if (arString) {
            if (abIgnoreCase)
                return BSstricmp(pThisString, arString);
            return BSstrcmp(pThisString, arString);
        }
        if (pString)
            return 1;
        return 0;
    }

    void MakeUpper() {
        if (pString)
            _strupr_s(pString, sLen + 1);
    }

    void MakeLower() {
        if (pString)
            _strlwr_s(pString, sLen + 1);
    }

    void SetChar(size_t auiIndex, const T &arChar) {
        BSASSERT(852, auiIndex < QLength(), "Tried to set a character outside the range of the string.");
        if (pString && auiIndex < QLength()) {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }

    MyType &operator=(const MyType &apString) {
        Set(apString);
        return *this;
    }

    MyType &operator=(const T *apString) {
        Set(apString);
        return *this;
    }

    MyType &operator=(MyType &&apString) {
        Swap(std::move(apString));
        return *this;
    }

    MyType &operator<<(const T *apString) { return *this += apString; }
    MyType &operator<<(const MyType &apString) { return *this += apString; }

    bool operator==(const MyType &arString) const { return StrCmp(arString) == 0; }
    bool operator==(const T *arString) const { return StrCmp(arString) == 0; }
    bool operator!=(const MyType &arString) const { return StrCmp(arString) != 0; }
    bool operator!=(const T *arString) const { return StrCmp(arString) != 0; }

    MyType &operator+=(const MyType &apString) { return *this += apString.QString(); }

    MyType &operator+=(const T *apString) {
        if (apString) {
            size_t uiAdded = BSstrlen(apString);
            size_t uiNewLength = QLength() + uiAdded;
            if (uiNewLength >= QMaxLength()) {
                Set(pString, uiNewLength);
                uiNewLength = BSMIN(uiNewLength, QMaxLength() - 1);
                uiAdded = uiNewLength - QLength();
            }

            BSASSERT(885, uiNewLength < QMaxLength(), "The total calculated length of the string exceeds the local buffer length.");
            BSASSERT(886, uiAdded < QMaxLength() - QLength(), "Attempting to copy more elements than spaces in the local buffer.");

            if (pString) {
                CopyFrom(QLength(), apString, uiAdded);
                pString[uiNewLength] = 0;
                SetLength(uiNewLength);
            } else {
                Set(apString);
            }
        }
        return *this;
    }

    bool IsEmpty() const { return sLen == 0; }
    operator const T *() const { return QString(); }

protected:
    void SetLength(size_t auiLen) { sLen = auiLen <= usMaxLengthC ? static_cast<unsigned short>(auiLen) : usMaxLengthC; }
    void SetMaxLength(size_t auiLen) { sMaxLen = auiLen <= usMaxLengthC ? static_cast<unsigned short>(auiLen) : usMaxLengthC; }

    // Copies characters into the string, as many as there is place for. The source can be a part of the string.
    void CopyFrom(size_t auiDestOffset, const T *apSrcStart, size_t auiElemCount) {
        size_t uiCount = BSMIN(QMaxLength() - auiDestOffset, auiElemCount);
        T *pDest = pString + auiDestOffset;
        if (apSrcStart + auiElemCount > pDest && pString + uiCount > apSrcStart)
            BSmemmove(pDest, uiCount * sizeof(T), apSrcStart, auiElemCount * sizeof(T));
        else
            BSmemcpy(pDest, uiCount * sizeof(T), apSrcStart, auiElemCount * sizeof(T));
    }

private:
    void Init() {
        pString = nullptr;
        SetLength(0);
        sMaxLen = 0;
    }

protected:
    T *pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char> BSString;

// The index of the last such character, or -1.
template <class T, int Size, template <class, int> class MemoryManagementPol>
size_t BSStrrchr(const BSStringT<T, Size, MemoryManagementPol> &arString, T aChar) {
    size_t uiResult = static_cast<size_t>(-1);
    for (size_t i = arString.QLength() - 1; i < static_cast<size_t>(-1) && uiResult == static_cast<size_t>(-1); --i) {
        if (arString.QString()[i] == aChar)
            uiResult = i;
    }
    return uiResult;
}

// A string of up to Size - 1 characters that needs no memory of its own.
template <int Size>
class BSStaticStringT : public BSStringT<char, Size, ::FixedLengthMemoryManagementPol> {
public:
    typedef BSStringT<char, Size, ::FixedLengthMemoryManagementPol> MyBase;
    typedef BSStaticStringT<Size> MyType;

    BSStaticStringT() {}
    BSStaticStringT(const char *apString) : MyBase(apString) {}
    BSStaticStringT(const MyType &apString) : MyBase(apString) {}
    BSStaticStringT(MyType &&amRhs) : MyBase(amRhs.QString()) {}

    MyType &operator=(const char *apString) {
        MyBase::operator=(apString);
        return *this;
    }

    MyType &operator=(const MyType &apString) {
        MyBase::operator=(apString);
        return *this;
    }

    MyType &operator=(MyType &&apString) {
        MyBase::operator=(static_cast<const MyBase &>(apString));
        return *this;
    }

    MyType &operator+=(const char *apString) {
        MyBase::operator+=(apString);
        return *this;
    }

    MyType &operator+=(const MyType &apString) {
        MyBase::operator+=(apString);
        return *this;
    }
};
