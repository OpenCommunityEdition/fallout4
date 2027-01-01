#include "f4_common.h"
#include <wchar.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <ctype.h>
#include <new>
#include "Setting.h"

// @f4 0x1422e7330
// BSScaleformTranslator::AddTranslations   bsscaleformtranslator.cpp:36
namespace f4m_1422e7340 {
// src: PC_PDB_2019 0x1422e7340 (function name, the parameter arParser, the locals keyBuffer, valueBuffer, delimiters, key
// and value)
// src: PDB 1.10.155 (class, member, method and template names, layouts and template arguments of the stand-in types;
// the parameter names auiCharValue, auiDestOffset, apSrcStart, auiElemCount and auiLen)

// src: PC_PDB_2019 0x140042ee0 (the parameter aSize)
inline void* operator new[](size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140021bd0 (the parameter apPtr)
inline void operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class NiBinaryStream;

// The parsers' thread-local delimiter bit table (the PDB's uiMatchTableG, src: PDB 1.10.155): one bit per character
// value, at offset 0x1570 of the thread's TLS block. The shared map does not name it, so it is bound by its address.
extern __declspec(thread) unsigned int uiMatchTableG_f[2048];

// src: PDB 1.10.155 (class, the virtual slots Begin, End and GetStream)
class BSStreamParserData
{
public:
    virtual ~BSStreamParserData();
    virtual bool Begin() = 0;
    virtual void End() = 0;
    virtual NiBinaryStream* GetStream() const = 0;
};

// src: PDB 1.10.155 (class template, Allocate and Deallocate)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 uiSize, T*& arpArray);
    void Deallocate(T*& arpArray)
    {
        delete[] arpArray;
        arpArray = 0;
    }
};

// src: PC_PDB_2019 0x141b56580 (the parameters uiSize and arpArray)
template <class T, int MAXLEN>
unsigned __int64 DynamicMemoryManagementPol<T, MAXLEN>::Allocate(unsigned __int64 uiSize, T*& arpArray)
{
    if (uiSize > (unsigned __int64)MAXLEN)
        uiSize = MAXLEN;
    arpArray = new T[uiSize];
    return arpArray ? uiSize : 0;
}

// src: PDB 1.10.155 (the engine's minimum helper for this type: its name and the parameters auiA and auiB)
inline unsigned __int64 BSMIN(unsigned __int64 auiA, unsigned __int64 auiB)
{
    return auiA < auiB ? auiA : auiB;
}

// src: PDB 1.10.155 (class template, its base, members and methods)
template <class T, int MAXLEN, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<T, MAXLEN>
{
public:
    BSStringT() { Init(); }
    ~BSStringT()
    {
        if (pString)
            this->Deallocate(pString);
    }
    operator const T*() const { return QString(); }

    const T* QString() const;

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0);
    unsigned __int64 QLength() const;
    unsigned __int64 QMaxLength() const { return sMaxLen; }
    BSStringT& operator+=(const T* apString);

protected:
    void Init()
    {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
    }
    // lengths from 0xFFFF up are kept as 0xFFFF (QLength then counts the characters)
    void SetLength(unsigned __int64 auiLen) { sLen = (unsigned short)(auiLen <= 0xFFFF ? auiLen : 0xFFFF); }
    void SetMaxLength(unsigned __int64 auiLen) { sMaxLen = (unsigned short)(auiLen <= 0xFFFF ? auiLen : 0xFFFF); }
    void CopyFrom(unsigned __int64 auiDestOffset, const T* apSrcStart, unsigned __int64 auiElemCount)
    {
        unsigned __int64 uiRoom = QMaxLength() - auiDestOffset;
        unsigned __int64 uiDestCount = uiRoom < auiElemCount ? uiRoom : auiElemCount;
        T* pDest = pString + auiDestOffset;
        const T* pDestEnd = pString + uiDestCount;
        const T* pSrcEnd = apSrcStart + auiElemCount;

        // the source and the destination do not overlap: a plain copy
        if (pSrcEnd <= pDest || pDestEnd <= apSrcStart)
            memcpy_s(pDest, uiDestCount * sizeof(T), apSrcStart, auiElemCount * sizeof(T));
        else
            memmove_s(pDest, uiDestCount * sizeof(T), apSrcStart, auiElemCount * sizeof(T));
    }

public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// The wide instance's members that use the wide C library (explicit specializations of the class template's members)
template <>
inline const wchar_t* BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::QString() const
{
    return pString ? pString : L"";
}

// src: PC_PDB_2019 0x141b56770
template <>
inline unsigned __int64 BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::QLength() const
{
    return sLen == 0xFFFF ? (unsigned int)wcslen(pString) : sLen;
}

// src: PC_PDB_2019 0x141b56840 (the parameters apString and auiMaxLen)
template <>
inline bool BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::Set(const wchar_t* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLength = apString ? wcslen(apString) : 0;

    if (!auiMaxLen)
        auiMaxLen = uiLength + 1;
    else
        ++auiMaxLen;

    wchar_t* pOldString = pString;
    if (auiMaxLen > QMaxLength())
    {
        SetMaxLength(Allocate(auiMaxLen, pString));
        if (QMaxLength() < auiMaxLen)
            auiMaxLen = QMaxLength();
    }

    if (auiMaxLen <= uiLength)
        uiLength = auiMaxLen - 1;

    if (pString)
    {
        if (apString)
        {
            if (QMaxLength() >= 1)
            {
                CopyFrom(0, apString, uiLength);
                pString[uiLength] = 0;
                SetLength(uiLength);
            }
            else
                SetLength(0);
        }
        else if (auiMaxLen)
        {
            pString[0] = 0;
            SetLength(0);
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }

        if (pOldString != pString && pOldString)
            Deallocate(pOldString);
    }
    return uiLength != 0;
}

// src: PC_PDB_2019 0x141b562d0 (the parameter apString)
template <>
inline BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::operator+=(const wchar_t* apString)
{
    if (apString)
    {
        unsigned __int64 uiAddLength = wcslen(apString);
        unsigned __int64 uiNewLength = QLength() + uiAddLength;

        if (uiNewLength >= QMaxLength())
        {
            Set(pString, uiNewLength);
            uiNewLength = BSMIN(uiNewLength, QMaxLength() - 1);
            uiAddLength = uiNewLength - QLength();
        }

        if (pString)
        {
            CopyFrom(QLength(), apString, uiAddLength);
            pString[uiNewLength] = 0;
            SetLength(uiNewLength);
        }
        else
            Set(apString);
    }
    return *this;
}

// src: PDB 1.10.155 (class template, its constants, members and methods)
template <class T>
class BSStreamParser
{
public:
    static const T NullValueC;
    // the table's size in words for this character type (one bit per character value; our own expression)
    static const unsigned int uiDelimiterTableSizeC = (1 << (sizeof(T) * 8)) / 32;

    bool BeginParse()
    {
        pReadPosition = pReadBufferA;
        return pData->Begin();
    }
    void EndParse()
    {
        pData->End();
        pReadPosition = 0;
    }
    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters);

private:
    static const unsigned int uiMatchIndexMaskC;

    bool BufferStream();

    unsigned int GetDelimiterBit(unsigned int auiCharValue)
    {
        return uiMatchTableG_f[(auiCharValue >> 5) & uiMatchIndexMaskC] & (1 << (auiCharValue & 31));
    }
    void ClearDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG_f[(auiCharValue >> 5) & uiMatchIndexMaskC] &= ~(1 << (auiCharValue & 31));
    }
    void SetDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG_f[(auiCharValue >> 5) & uiMatchIndexMaskC] |= 1 << (auiCharValue & 31);
    }

public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned __int64 StreamSizeInBytes;
};

template <class T>
const T BSStreamParser<T>::NullValueC = 0;

template <class T>
const unsigned int BSStreamParser<T>::uiMatchIndexMaskC = BSStreamParser<T>::uiDelimiterTableSizeC - 1;

// src: PC_PDB_2019 0x1422e79d0 (the parameters arToken and apDelimiters)
template <class T>
bool BSStreamParser<T>::GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters)
{
    bool bFound = false;
    T cChar;

    if (pReadPosition)
    {
        // mark the delimiters in the thread's table
        const T* pMark = apDelimiters;
        if (apDelimiters)
        {
            while ((cChar = *pMark) != NullValueC)
            {
                SetDelimiterBit(cChar);
                ++pMark;
            }
        }

        while (*pReadPosition != NullValueC || BufferStream())
        {
            // skip the delimiters before a token (not inside a token carried over from the last buffer)
            while ((cChar = *pReadPosition) != NullValueC && !bFound && GetDelimiterBit(cChar))
                ++pReadPosition;

            if (cChar != NullValueC)
            {
                T* pStart = pReadPosition;
                while ((cChar = *pReadPosition) != NullValueC && !GetDelimiterBit(cChar))
                    ++pReadPosition;

                if (cChar != NullValueC)
                {
                    // the token ends at a delimiter in this buffer
                    *pReadPosition = NullValueC;
                    ++pReadPosition;
                    if (!bFound)
                        arToken.Set(pStart, 0);
                    else
                        arToken += pStart;
                    bFound = true;
                    break;
                }

                // the buffer ends inside the token: keep what was read and buffer the rest
                if (!bFound)
                    arToken.Set(pStart, 0);
                else
                    arToken += pStart;
                bFound = arToken.QLength() != 0;
            }
        }

        // clear the marks again
        if (apDelimiters)
        {
            pMark = apDelimiters;
            while ((cChar = *pMark) != NullValueC)
            {
                ClearDelimiterBit(cChar);
                ++pMark;
            }
        }
    }
    return bFound;
}

// src: PDB 1.10.155 (class, member, constructor and destructor)
class BSFixedStringWCS
{
public:
    BSFixedStringWCS(const wchar_t* apString);
    ~BSFixedStringWCS();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class, AddTranslation)
class BSTranslator
{
public:
    void AddTranslation(const BSFixedStringWCS& arString, const BSFixedStringWCS& arTranslation);
};

namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base)
    class RefCountImpl : public RefCountImplCore
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Parent, int Kind>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Self, int Kind>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Kind>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, base, the state kind)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_None
            };

            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, the word-wrapping mode)
        class Translator : public State
        {
        public:
            unsigned int WWMode;
        };
    }
}

// src: PDB 1.10.155 (class, base, member)
class BSScaleformTranslator : public Scaleform::GFx::Translator
{
public:
    void AddTranslations(BSStreamParser<wchar_t>& arParser);

    BSTranslator Translator;
};

void BSScaleformTranslator::AddTranslations(BSStreamParser<wchar_t>& arParser)
{
    BSStringT<wchar_t, -1, DynamicMemoryManagementPol> keyBuffer;
    BSStringT<wchar_t, -1, DynamicMemoryManagementPol> valueBuffer;

    wchar_t delimiters[] = { 0xFEFF, L'\r', L'\t', L'\n', L'\r', L'\0' };

    if (arParser.BeginParse())
    {
        while (arParser.GetToken(keyBuffer, delimiters) && arParser.GetToken(valueBuffer, delimiters))
        {
            BSFixedStringWCS key(keyBuffer);
            BSFixedStringWCS value(valueBuffer);
            Translator.AddTranslation(key, value);
        }
        arParser.EndParse();
    }
}
}   // namespace f4m_1422e7340

// @f4 0x1422e74e0
// BSScaleformTranslator::Translate   bsscaleformtranslator.cpp:57
namespace f4m_1422e74f0 {
// src: PC_PDB_2019 (BSFixedStringWCS, the engine's interned wide string handle; 8 bytes)
class BSFixedStringWCS {
public:
    BSFixedStringWCS();                                         // 0x141b42ac0
    ~BSFixedStringWCS();                                        // 0x141b42c00
    BSFixedStringWCS& operator<<(const wchar_t* apString);      // 0x141b42c10
    const wchar_t* QString() const;                             // 0x141b42d20
    unsigned int QLength() const;                               // 0x141b42eb0

    void* pData;
};

// src: PC_PDB_2019 (BSTranslator, the loaded translation table)
class BSTranslator {
public:
    bool GetTranslation(BSFixedStringWCS& arTranslation, const BSFixedStringWCS& arKey) const;   // 0x142418d90

    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    void* pUnk18;
    void* pUnk20;
    void* pUnk28;
};

namespace Scaleform {
class WStringBuffer;

namespace GFx {
// src: PC_PDB_2019 (Scaleform::GFx::Translator, 0x20 bytes; only what this function uses is declared)
class Translator {
public:
    // src: PC_PDB_2019 (Scaleform::GFx::Translator::TranslateInfo, 32 bytes)
    class TranslateInfo {
    public:
        void SetResult(const wchar_t* apResultText, size_t aLength = (size_t)-1);   // 0x14212f840

        const wchar_t* pKey;                // 0x00
        Scaleform::WStringBuffer* pResult;  // 0x08
        const char* pInstanceName;          // 0x10
        unsigned char Flags;                // 0x18
    };

    virtual ~Translator();
    virtual void Translate(TranslateInfo* ptranslateInfo);

    volatile int RefCount;                  // 0x08
    int StateType;                          // 0x0C
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
};
}
}

// src: PC_PDB_2019 (BSScaleformTranslator, 80 bytes)
class BSScaleformTranslator : public Scaleform::GFx::Translator {
public:
    virtual void Translate(TranslateInfo* ptranslateInfo);

    BSTranslator Translator;                // 0x20
};

// src: PC_PDB_2019 0x1422e74f0
void BSScaleformTranslator::Translate(TranslateInfo* ptranslateInfo)
{
    const wchar_t* pkey = ptranslateInfo->pKey;
    if (pkey[0] != L'$')
        return;

    BSFixedStringWCS kbuff;
    const size_t uiLength = wcslen(pkey);
    const wchar_t* pTail = 0;
    const bool bLeadingPair = pkey[1] == L'$';
    bool bHasTail = false;

    if (pkey[uiLength - 1] == L'\r' || bLeadingPair)
    {
        const size_t uiBufferLength = uiLength + 1;
        MemoryManager::AutoScrapBuffer translateBuffA(uiBufferLength * sizeof(wchar_t), 8);
        wchar_t* pbuffer = static_cast<wchar_t*>(translateBuffA.pPtr);
        if (bLeadingPair)
        {
            pTail = pkey + 1;
            while (*pTail && !isspace(*pTail))
                ++pTail;
            wcscpy_s(pbuffer, uiBufferLength, pkey + 1);
            pbuffer[pTail - (pkey + 1)] = 0;
            bHasTail = uiLength - kbuff.QLength() > 1;
        }
        else if (pkey[uiLength - 1] == L'\r')
        {
            wcscpy_s(pbuffer, uiBufferLength, pkey);
            pbuffer[uiLength - 1] = 0;
        }
        if (bLeadingPair) kbuff << pbuffer; else kbuff << pbuffer;
    }
    else
    {
        kbuff << pkey;
    }

    BSFixedStringWCS translation;
    if (kbuff.QLength() > 1 && Translator.GetTranslation(translation, kbuff))
    {
        if (bHasTail)
        {
            const size_t uiTailLength = uiLength - kbuff.QLength();
            const size_t uiSize = (size_t)translation.QLength() + 1 + uiTailLength;
            MemoryManager::AutoScrapBuffer translateBuffB(uiSize * sizeof(wchar_t), 8);
            wchar_t* pbuffer = static_cast<wchar_t*>(translateBuffB.pPtr);
            wcscpy_s(pbuffer, uiSize, translation.QString());
            wcscat_s(pbuffer, uiSize, pTail);
            ptranslateInfo->SetResult(pbuffer);
        }
        else
        {
            ptranslateInfo->SetResult(translation.QString());
        }
    }
    else
    {
        ptranslateInfo->SetResult(pkey);
    }
}
}   // namespace f4m_1422e74f0

// @f4 0x142b24330
// `dynamic initializer for 'bWriteTranslationFile''   bsscaleformtranslator.cpp:17
namespace f4m_142b24340 {
// src: PC_PDB_2019 0x142b24340: bWriteTranslationFile. One definition, two functions: its dynamic initializer 0x142b24340 and its atexit
// destructor 0x142c017d0.
SettingT<INISettingCollection> bWriteTranslationFile("bWriteTranslationFile:Interface", false);
}   // namespace f4m_142b24340

// @f4 0x142c017c0
// `dynamic atexit destructor for 'bWriteTranslationFile''
namespace f4m_142c017d0 {
// src: PC_PDB_2019 0x142b24340: bWriteTranslationFile. One definition, two functions: its dynamic initializer 0x142b24340 and its atexit
// destructor 0x142c017d0.
SettingT<INISettingCollection> bWriteTranslationFile("bWriteTranslationFile:Interface", false);
}   // namespace f4m_142c017d0
