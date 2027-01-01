#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <math.h>
#include <new>

// @f4 0x1423e0d30
// Scaleform::Render::Text::SGMLElementDesc::FindElem<wchar_t>   text_htmlparser.cpp:103
namespace f4m_1423e0d40 {
struct SortedEntry_1423e0d40 {
    void* key;
    void* value;
};

int Text_SGMLCharIter_StrCompare(void* context, void* entryKey, void* key);

SortedEntry_1423e0d40* Text_SGMLElementDesc_FindElem(void* context, void* key, SortedEntry_1423e0d40* entries, int64_t count)
{
    int64_t low = 0;
    int64_t remaining = count;
    while (remaining > 0) {
        int64_t half = remaining >> 1;
        int64_t mid = low + half;
        if (-Text_SGMLCharIter_StrCompare(context, entries[mid].key, key) < 0) {
            low = mid + 1;
            remaining -= half + 1;
        } else {
            remaining = half;
        }
    }
    if ((uint64_t)low < (uint64_t)count) {
        if (-Text_SGMLCharIter_StrCompare(context, entries[low].key, key) == 0)
            return &entries[low];
    }
    return 0;
}
}   // namespace f4m_1423e0d40

// @f4 0x1423e2e70
// Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>::SGMLStackElemDesc<wchar_t>
namespace f4m_1423e2e80 {
extern "C" void Text_TextFormat_ctor(void* self, void* src, uint32_t zero);
extern "C" void Text_ParagraphFormat_CopyTabStops(void* self, void* src);

struct Cls_1423e2e80 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x50];
    uint8_t unk70[0x18];
    uint16_t unk88;
    uint16_t unk8a;
    uint16_t unk8c;
    uint16_t unk8e;
    uint16_t unk90;
    uint16_t unk92;
};

struct Src_1423e2e80 {
    uint8_t unk00[0x80];
    void* unk80;
    uint16_t unk88;
    uint16_t unk8a;
    uint16_t unk8c;
    uint16_t unk8e;
    uint16_t unk90;
    uint16_t unk92;
};

extern "C" Cls_1423e2e80* Text_SGMLStackElemDesc_ctor(Cls_1423e2e80* self, Src_1423e2e80* src)
{
    *reinterpret_cast<uint64_t*>(self->unk00) = *reinterpret_cast<uint64_t*>(src->unk00);
    *reinterpret_cast<uint64_t*>(self->unk00 + 8) = *reinterpret_cast<uint64_t*>(src->unk00 + 8);
    *reinterpret_cast<uint64_t*>(self->unk00 + 0x10) = *reinterpret_cast<uint64_t*>(src->unk00 + 0x10);
    *reinterpret_cast<uint64_t*>(self->unk00 + 0x18) = *reinterpret_cast<uint64_t*>(src->unk00 + 0x18);
    Text_TextFormat_ctor(self->unk20, src->unk00 + 0x20, 0);
    uint8_t* p = self->unk70;
    *reinterpret_cast<uint32_t*>(p + 8) = 1;
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x10) = 0;
    *reinterpret_cast<uint16_t*>(p + 0x18) = src->unk88;
    *reinterpret_cast<uint16_t*>(p + 0x1a) = src->unk8a;
    *reinterpret_cast<uint16_t*>(p + 0x1c) = src->unk8c;
    *reinterpret_cast<uint16_t*>(p + 0x1e) = src->unk8e;
    *reinterpret_cast<uint16_t*>(p + 0x20) = src->unk90;
    *reinterpret_cast<uint16_t*>(p + 0x22) = src->unk92;
    Text_ParagraphFormat_CopyTabStops(self->unk70, src->unk80);
    return self;
}
}   // namespace f4m_1423e2e80

// @f4 0x1423e2f20
// Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>::SGMLStackElemDesc<wchar_t>   text_htmlparser.cpp:131
namespace f4m_1423e2f30 {
struct Object;

struct Member20_Object
{
	char data[0x50];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned __int64 u70;
	unsigned int u78;
	char pad7c[0x4];
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned int u90;
};

void Text_TextFormat_ctor_2(void*);

Object* Text_SGMLStackElemDesc_ctor_2(Object* apThis, void*, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	apThis->u0 = auiArg2;
	apThis->u10 = auiArg4;
	apThis->u8 = auiArg3;
	apThis->u18 = auiArg5;
	Text_TextFormat_ctor_2(&apThis->k20);
	apThis->u78 = 1;
	apThis->u70 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_1423e2f30

// @f4 0x1423e2f80
// Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>::SGMLStackElemDesc<wchar_t>   text_htmlparser.cpp:127
namespace f4m_1423e2f90 {
struct Source_1423e2f90
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void* FUN_slot15(void* arg);
};

extern Source_1423e2f90* Scaleform_Memory_pGlobalHeap;

struct Inner_1423e2f90
{
    void Text_TextFormat_ctor_2(void* value);
};

struct Obj_1423e2f90
{
    void* f00;
    void* f08;
    void* f10;
    uint64_t pad18;
    Inner_1423e2f90 inner;
    char pad21[0x70 - 0x21];
    void* f70;
    uint32_t f78;
    uint32_t pad7c;
    void* f80;
    void* f88;
    uint32_t f90;
};

Obj_1423e2f90* Text_SGMLStackElemDesc_ctor_3(Obj_1423e2f90* self)
{
    self->f00 = 0;
    self->f08 = 0;
    self->f10 = 0;
    self->inner.Text_TextFormat_ctor_2(Scaleform_Memory_pGlobalHeap->FUN_slot15(self));
    self->f70 = 0;
    self->f78 = 1;
    self->f80 = 0;
    self->f88 = 0;
    self->f90 = 0;
    return self;
}
}   // namespace f4m_1423e2f90

// @f4 0x1423e3170
// Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBas   sf_array.h:94
namespace f4m_1423e3180 {
struct TextFormat_1423e3180
{
    uint8_t unk00[0x50];             
};

struct ParagraphFormat_1423e3180
{
    uint8_t unk00[0x28];             
};

struct StackElemDesc_1423e3180
{
    uint8_t unk00[0x20];                          
    TextFormat_1423e3180 textFormat;              
    ParagraphFormat_1423e3180 paragraphFormat;    
};

struct Object_1423e3180
{
    StackElemDesc_1423e3180* data;    
    uint64_t count;                   
};

struct Manager_1423e3180
{
    virtual void unk00();             
    virtual void unk08();             
    virtual void unk10();             
    virtual void unk18();             
    virtual void unk20();             
    virtual void unk28();             
    virtual void unk30();             
    virtual void unk38();             
    virtual void unk40();             
    virtual void unk48();             
    virtual void unk50();             
    virtual void unk58();             
    virtual void unk60(StackElemDesc_1423e3180* data); 
};

extern Manager_1423e3180* Scaleform_Memory_pGlobalHeap;

void Text_ParagraphFormat_dtor(ParagraphFormat_1423e3180* paragraph);
void Text_TextFormat_dtor(TextFormat_1423e3180* text);

void Scaleform_ArrayDataBase_dtor(Object_1423e3180* array)
{
    uint64_t count = array->count;
    StackElemDesc_1423e3180* element = (&array->data)[0] + count - 1;

    if (count != 0)
    {
        do
        {
            Text_ParagraphFormat_dtor(&element->paragraphFormat);
            Text_TextFormat_dtor(&element->textFormat);
            --element;
            --count;
        } while (count != 0);
    }

    Scaleform_Memory_pGlobalHeap->unk60(array->data);
}
}   // namespace f4m_1423e3180

// @f4 0x1423e3210
// Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>::~SGMLStackElemDesc<wchar_t>
namespace f4m_1423e3220 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x20 and +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    First first;
    char unknown021[0x4f];
    Second second;

    void Text_SGMLStackElemDesc_dtor();
};

void Text_ParagraphFormat_dtor(Second* second);
void Text_TextFormat_dtor(First* first);

// Tears the members down, last first.
void Owner::Text_SGMLStackElemDesc_dtor()
{
    Text_ParagraphFormat_dtor(&second);
    Text_TextFormat_dtor(&first);
}
}   // namespace f4m_1423e3220

// @f4 0x1423e3310
// Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>::`scalar deleting destructor'
namespace f4m_1423e3320 {
extern "C" void Text_ParagraphFormat_dtor(void* self);
extern "C" void Text_TextFormat_dtor(void* self);
extern "C" void op_delete(void* ptr);

struct Cls_1423e3320 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x50];
    uint8_t unk70[0x8];
};

extern "C" Cls_1423e3320* Text_SGMLStackElemDesc_scalar_deleting_destructor(Cls_1423e3320* self, uint32_t flags)
{
    Text_ParagraphFormat_dtor(reinterpret_cast<uint8_t*>(self) + 0x70);
    Text_TextFormat_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1423e3320

// @f4 0x1423e3550
// Scaleform::Render::Text::SGMLElementDesc::Comparator<wchar_t>::Compare   text_htmlparser.cpp:92
namespace f4m_1423e3560 {
// Compares a counted wide string against a narrow string and returns the comparison the other way
// round: the wide string is the one that carries the length, and the narrow string is read as plain
// bytes, so only the wide string bounds the comparison.

// A run of 16-bit characters with its length kept next to it.
struct WideText
{
    uint16_t* text;                   // 0x00  the characters
    uint64_t length;                  // 0x08  how many characters to compare
};

// A run of 8-bit characters.  Only its first field is read here.
struct NarrowText
{
    char* text;                       // 0x00  the characters
};

// Compares `length` characters of `wide` against the bytes of `narrow`, and answers how `wide`
// stands relative to `narrow`.
int Text_SGMLCharIter_StrCompare(const uint16_t* wide, const char* narrow, uint64_t length);

int SGMLElementDesc_Comparator_Compare(const NarrowText* narrow, const WideText* wide)
{
    return -Text_SGMLCharIter_StrCompare(wide->text, narrow->text, wide->length);
}
}   // namespace f4m_1423e3560

// @f4 0x1423e3640
// Scaleform::Render::Text::SGMLCharIter<wchar_t>::DecodeEscapedChar   text_sgmlparser.h:121
namespace f4m_1423e3650 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_SGMLParser.h, SGMLCharIter<Char>::DecodeEscapedChar / StrCompare
// src: PC_PDB_2019 0x1423e3650
extern "C" int isdigit(int c);
extern "C" int isxdigit(int c);

namespace Scaleform {

typedef uint32_t UInt32;
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

int SFtowlower(wchar_t c);

namespace Render { namespace Text {

typedef wchar_t Char;
class SGMLCharIter
{
public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32      CurChar;
    bool        DoContentParsing;

    UInt32 Text_SGMLCharIter_DecodeEscapedChar();

    static bool IsDigit(UInt32 c) { return (isdigit((int)c) != 0); }
    static bool IsXDigit(UInt32 c) { return (isxdigit((int)c) != 0); }
    static UInt32 ToLower(UInt32 c) { return SFtowlower((wchar_t)c); }
    static int StrCompare(const Char* wstr, const char* str, UPInt len)
    {
        if (len)
        {
            int f, l;
            SPInt slen = (SPInt)len;
            const char* s = str;
            do {
                f = (int)ToLower((UInt32)(*(wstr++)));
                l = (int)ToLower((UInt32)(*(str++)));
            } while (--len && f && (f == l) && *str != 0);

            if (f == l && (len != 0 || *str != 0))
            {
                f = (int)slen;
                l = (int)strlen(s);
                return f - l;
            }
            return f - l;
        }
        else
            return 0;
    }
};

UInt32 SGMLCharIter::Text_SGMLCharIter_DecodeEscapedChar()
{
    if (pCurChar < pEnd)
    {
        pNextChar = pCurChar;
        if (*pNextChar == '&')
        {
            CurChar = *pNextChar;
            ++pNextChar;
            do
            {
                if (pNextChar + 5 <= pEnd)
                {
                    if (StrCompare(pNextChar, "quot;", 5) == 0)
                    {
                        CurChar = '\"';
                        pNextChar += 5;
                        break;
                    }
                    else if (StrCompare(pNextChar, "apos;", 5) == 0)
                    {
                        CurChar = '\'';
                        pNextChar += 5;
                        break;
                    }
                    else if (StrCompare(pNextChar, "nbsp;", 5) == 0)
                    {
                        CurChar = 160;
                        pNextChar += 5;
                        break;
                    }
                }
                if (pNextChar + 4 <= pEnd)
                {
                    if (StrCompare(pNextChar, "amp;", 4) == 0)
                    {
                        CurChar = '&';
                        pNextChar += 4;
                        break;
                    }
                }
                if (pNextChar + 3 <= pEnd)
                {
                    if (StrCompare(pNextChar, "lt;", 3) == 0)
                    {
                        CurChar = '<';
                        pNextChar += 3;
                        break;
                    }
                    if (StrCompare(pNextChar, "gt;", 3) == 0)
                    {
                        CurChar = '>';
                        pNextChar += 3;
                        break;
                    }
                }
                if (pNextChar + 2 <= pEnd)
                {
                    if (*pNextChar == '#')
                    {
                        const Char* psavedNext = pNextChar;
                        ++pNextChar;
                        UInt32 code = 0;
                        if (ToLower(*pNextChar == 'x'))
                        {
                            ++pNextChar;
                            while (pNextChar < pEnd && *pNextChar != ';')
                            {
                                if (!IsXDigit(*pNextChar))
                                {
                                    code = ~0u;
                                    break;
                                }
                                code <<= 4;
                                Char c = (Char)ToLower(*pNextChar);
                                if (c >= '0' && c <= '9')
                                    code |= ((c - '0') & 0xF);
                                else if (c >= 'a' && c <= 'f')
                                    code |= (((c - 'a') & 0xF) + 10);
                                ++pNextChar;
                            }
                            if (code != ~0u && *pNextChar == ';')
                                ++pNextChar;
                        }
                        else if (IsDigit(*pNextChar))
                        {
                            while (pNextChar < pEnd && *pNextChar != ';')
                            {
                                if (!IsDigit(*pNextChar))
                                {
                                    code = ~0u;
                                    break;
                                }
                                code *= 10;
                                code += (*pNextChar - '0');
                                ++pNextChar;
                            }
                            if (code != ~0u && *pNextChar == ';')
                                ++pNextChar;
                        }
                        else
                        {
                            code = ~0u;
                        }
                        if (code != ~0u)
                            CurChar = code;
                        else
                            pNextChar = psavedNext;
                    }
                    break;
                }
            } while (0);
        }
        return CurChar;
    }
    return 0;
}


}}}
}   // namespace f4m_1423e3650

// @f4 0x1423e3a70
// Scaleform::ConstructorMov<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t> >::Destruct   sf_allocator.h:359
namespace f4m_1423e3a80 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x20 and +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    First first;
    char unknown021[0x4f];
    Second second;

    void Scaleform_ConstructorMov_Destruct();
};

void Text_ParagraphFormat_dtor(Second* second);
void Text_TextFormat_dtor(First* first);

// Tears the members down, last first.
void Owner::Scaleform_ConstructorMov_Destruct()
{
    Text_ParagraphFormat_dtor(&second);
    Text_TextFormat_dtor(&first);
}
}   // namespace f4m_1423e3a80

// @f4 0x1423e3af0
// Scaleform::ConstructorMov<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t> >::DestructArray   sf_allocator.h:365
namespace f4m_1423e3b00 {
void Text_ParagraphFormat_dtor(void* member);
void Text_TextFormat_dtor(void* member);

struct PairedEntry {
    char header[0x20];
    char first[0x50];
    char second[0x28];
    ~PairedEntry()
    {
        Text_ParagraphFormat_dtor(second);
        Text_TextFormat_dtor(first);
    }
};

// src: reasoned name (destroys an array of entries from the last to the first)
void DestroyPairedEntries(PairedEntry* entries, size_t count)
{
    for (size_t i = count; i > 0; --i)
        entries[i - 1].~PairedEntry();
}
}   // namespace f4m_1423e3b00

// @f4 0x1423e4440
// Scaleform::Render::Text::SGMLElementDesc::Comparator<wchar_t>::Less   text_htmlparser.cpp:96
namespace f4m_1423e4450 {
int32_t Text_SGMLCharIter_StrCompare(void* a, void* b, void* c);

struct FUN_1423e4450_Key
{
    void* name;  // 0x00
    void* extra; // 0x08
};

// Reasoned: ordering predicate on keys.
struct FUN_1423e4450_Compare
{
    int32_t SGMLElementDesc_Comparator_Less(const FUN_1423e4450_Key* key) const;
    void* name; // 0x00
};

int32_t FUN_1423e4450_Compare::SGMLElementDesc_Comparator_Less(const FUN_1423e4450_Key* key) const
{
    return -Text_SGMLCharIter_StrCompare(key->name, name, key->extra) < 0;
}
}   // namespace f4m_1423e4450

// @f4 0x1423e4a00
// Scaleform::Render::Text::StyledText::ParseHtml   text_htmlparser.cpp:1031
namespace f4m_1423e4a10 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int Size, class Policy> class ArrayDH { public: char data[0x20]; };

class MemoryHeap
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Alloc(size_t size, const void* pinfo);
    virtual void vb();
    virtual void Free(void* ptr);
};

namespace UTF8Util
{
    size_t DecodeString(wchar_t* pbuff, const char* putf8str, long long bytesLen);
}

namespace Render { namespace Text {

class StyleManagerBase { public: virtual void v0(); };
class TextFormat { public: char pad[0x50]; };
class ParagraphFormat { public: char pad[0x28]; };

class StyledText
{
public:
    struct HTMLImageTagInfo { char pad[8]; };
    typedef ArrayDH<HTMLImageTagInfo, 2, ArrayDefaultPolicy> ImgArray;

protected:
    bool ParseHtml(const char* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                   const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt);
private:
    template <class T>
    bool ParseHtmlImpl(const T* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                       const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt);
};

} } }

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x1423e4a10
bool Scaleform::Render::Text::StyledText::ParseHtml(const char* phtml, size_t htmlSize, ImgArray* pimgInfoArr, bool multiline, bool condenseWhite,
                                                    const StyleManagerBase* pstyleMgr, const TextFormat* txtFmt, const ParagraphFormat* paraFmt)
{
    wchar_t* buf = (wchar_t*)Scaleform_Memory_pGlobalHeap->Alloc((htmlSize + 1) * sizeof(wchar_t), 0);
    size_t len = Scaleform::UTF8Util::DecodeString(buf, phtml, (long long)htmlSize);
    bool result = ParseHtmlImpl<wchar_t>(buf, len, pimgInfoArr, multiline, condenseWhite, pstyleMgr, txtFmt, paraFmt);
    Scaleform_Memory_pGlobalHeap->Free(buf);
    return result;
}
}   // namespace f4m_1423e4a10

// @f4 0x1423e4ae0
// Scaleform::Render::Text::StyledText::ParseHtml   text_htmlparser.cpp:1045
namespace f4m_1423e4af0 {
void Text_StyledText_ParseHtmlImpl(void* a, void* b, void* c, void* d, bool e, bool f);

// Reasoned: forwards to Text_StyledText_ParseHtmlImpl.
void Text_StyledText_ParseHtml(void* a, void* b, void* c, void* d, bool e, bool f)
{
    Text_StyledText_ParseHtmlImpl(a, b, c, d, e, f);
}
}   // namespace f4m_1423e4af0

// @f4 0x1423e4d80
// Scaleform::Render::Text::SGMLParser<wchar_t>::ParseStartElement   text_sgmlparser.h:686
namespace f4m_1423e4d90 {
namespace Scaleform {
namespace Render {
namespace Text {

template <class Char>
class SGMLCharIter {
public:
    const Char* pCur; // +0x00
    const Char* pNext; // +0x08
    const Char* pEnd; // +0x10
    unsigned int CurChar; // +0x18
    bool DoDecode; // +0x1C

private:
    unsigned long DecodeEscapedChar();

public:
    void NextChar() {
        pCur = pNext;
        if (DoDecode && *pCur == '&') {
            DecodeEscapedChar();
        } else if (pCur < pEnd) {
            CurChar = *pCur;
            pNext = pCur + 1;
        }
    }
};

template <class Char>
class SGMLParser {
public:
    char pad00[8];
    int State; // +0x08
    int pad0C;
    SGMLCharIter<Char> Iter; // +0x10

protected:
    void ParseName(const Char** ppname, unsigned __int64* plen);
    void SkipSpaces();

public:
    bool ParseStartTag_1423e4d90(const Char** ppname, unsigned __int64* plen);
};

template <>
bool SGMLParser<wchar_t>::ParseStartTag_1423e4d90(const wchar_t** ppname, unsigned __int64* plen) {
    if (State == 2) {
        ParseName(ppname, plen);
        if (Iter.CurChar == '>') {
            State = 0x8002;
            Iter.NextChar();
        } else if (Iter.CurChar == '/') {
            State = 6;
        } else {
            State = 7;
            SkipSpaces();
            return true;
        }
        return true;
    }
    return false;
}

}
}
}
}   // namespace f4m_1423e4d90

// @f4 0x1423e4e20
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPol   sf_array.h:519
namespace f4m_1423e4e30 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct(void* self, void* a, uint64_t b);
extern "C" void Scaleform_ConstructorMov_ConstructArray(void* self, uint64_t count);

struct Cls_1423e4e30 {
    uint8_t* data;
    uint64_t size;
    uint8_t unk10[8];
    void* unk18;
};

extern "C" void Scaleform_ArrayBase_PopBack(Cls_1423e4e30* self, uint64_t index)
{
    uint64_t oldSize = self->size;
    uint64_t diff = oldSize - index;
    Scaleform_ArrayDataBase_ResizeNoConstruct(self, self->unk18, diff);
    if (diff > oldSize) {
        uint64_t count = diff - oldSize;
        uint8_t* p = self->data + oldSize * 0x98;
        Scaleform_ConstructorMov_ConstructArray(p, count);
    }
}
}   // namespace f4m_1423e4e30

// @f4 0x1423e4e80
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPol   sf_array.h:503
namespace f4m_1423e4e90 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct(void* self, void* a, uint64_t b);
extern "C" void Text_SGMLStackElemDesc_ctor(void* self, void* a);

struct Cls_1423e4e90 {
    void* data;
    uint64_t count;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void Scaleform_ArrayBase_PushBack(Cls_1423e4e90* self, void* a)
{
    uint64_t r8 = self->count + 1;
    void* rdx = reinterpret_cast<void*>(self->unk18);
    Scaleform_ArrayDataBase_ResizeNoConstruct(self, rdx, r8);
    uint64_t n = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x98 + n * 0x98;
    if (p != nullptr) {
        Text_SGMLStackElemDesc_ctor(p, a);
    }
}
}   // namespace f4m_1423e4e90

// @f4 0x1423e4f20
// Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:306
namespace f4m_1423e4f30 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct(void* self, void* a, uint64_t b);
extern "C" void Text_SGMLStackElemDesc_ctor(void* self, void* a);

struct Cls_1423e4e90 {
    void* data;
    uint64_t count;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void Scaleform_ArrayDataDH_PushBack(Cls_1423e4e90* self, void* a)
{
    uint64_t r8 = self->count + 1;
    void* rdx = reinterpret_cast<void*>(self->unk18);
    Scaleform_ArrayDataBase_ResizeNoConstruct(self, rdx, r8);
    uint64_t n = self->count;
    uint8_t* p = static_cast<uint8_t*>(self->data) - 0x98 + n * 0x98;
    if (p != nullptr) {
        Text_SGMLStackElemDesc_ctor(p, a);
    }
}
}   // namespace f4m_1423e4f30

// @f4 0x1423e4fc0
// Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1423e4fd0 {
// Scaleform_ArrayDataBase_Reserve: 166 bytes.
// Real name (PC_PDB_2019): Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Reserve
// Declaration: void Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Reserve(void const* pheapAddr, unsigned __int64 newCapacity)
// Decorated: ?Reserve@?$ArrayDataBase@U?$SGMLStackElemDesc@_W@Text@Render@Scaleform@@U?$AllocatorDH@U?$SGMLStackElemDesc@_W@Text@Render@Scaleform@@$01@4@UArrayDefaultPolicy@4@@Scaleform@@QEAAXPEBX_K@Z
// Original source file: Scaleform/Render/Text/Text_HTMLParser.cpp
// Tag it: // src: PC_PDB_2019 0x1423e4fd0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1423e4fd0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x1423e4fd0
// Scaleform::ArrayDataBase<SGMLStackElemDesc<wchar_t>, AllocatorDH<..., 2>, ArrayDefaultPolicy>::Reserve
// (Scaleform/Render/Text/Text_HTMLParser.cpp); body as in the Scaleform SDK (SF_ArrayBase.h).

namespace Scaleform
{
    typedef size_t UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info);
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    namespace Render
    {
        namespace Text
        {
            // src: Scaleform SDK (SGMLStackElemDesc; only its size matters here)
            template <class Char>
            struct SGMLStackElemDesc
            {
                char Desc[0x98];
            };
        }
    }

    // src: Scaleform SDK (AllocatorDH: allocations from the heap passed in)
    template <class T, int SID>
    struct AllocatorDH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            AllocInfo info(SID);
            return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
        }
        static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt GetMinCapacity() const { return 0; }
        UPInt GetGranularity() const { return 4; }
        bool NeverShrinking() const { return false; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
                else
                    Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
                Policy.SetCapacity(newCapacity);
            }
        }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    template void ArrayDataBase<Render::Text::SGMLStackElemDesc<wchar_t>,
        AllocatorDH<Render::Text::SGMLStackElemDesc<wchar_t>, 2>, ArrayDefaultPolicy>::Reserve(const void*, UPInt);
}
}   // namespace f4m_1423e4fd0

// @f4 0x1423e5120
// Scaleform::ArrayDataDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:298
namespace f4m_1423e5130 {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct(void* self, void* a, void* b);
extern "C" void Scaleform_ConstructorMov_ConstructArray(void* self, uint64_t count);

struct Cls_1423e5130 {
    void* data;
    uint64_t count;
    uint64_t unk10;
    void* unk18;
};

extern "C" void Scaleform_ArrayDataDH_Resize(Cls_1423e5130* self, uint64_t index)
{
    uint64_t oldCount = self->count;
    void* p = self->unk18;
    Scaleform_ArrayDataBase_ResizeNoConstruct(self, p, reinterpret_cast<void*>(index));
    if (index > oldCount) {
        uint64_t diff = index - oldCount;
        uint8_t* base = static_cast<uint8_t*>(self->data) + oldCount * 0x98;
        Scaleform_ConstructorMov_ConstructArray(base, diff);
    }
}
}   // namespace f4m_1423e5130

// @f4 0x1423e5180
// Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,Scaleform::ArrayDefaultPolicy>::ResizeNoConst   sf_array.h:176
namespace f4m_1423e5190 {
// Element layout.  src: PDB 1.10.155
struct ParagraphFormat
{
    unsigned char pad[0x28];
};

struct TextFormat
{
    unsigned char pad[0x50];
};

struct SGMLStackElemDesc
{
    const wchar_t* pElemName;
    unsigned __int64 ElemNameSize;
    const void* pElemDesc;
    unsigned __int64 StartPos;
    TextFormat TextFmt;
    ParagraphFormat ParaFmt;
};

struct ScaleformArrayDataBase
{
    SGMLStackElemDesc* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

void Text_ParagraphFormat_dtor(ParagraphFormat* paragraphFormat);
void Text_TextFormat_dtor(TextFormat* textFormat);
void Scaleform_ArrayDataBase_Reserve(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize);

// src: PDB 1.10.155
// Scaleform::ArrayDataBase<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,
//   Scaleform::AllocatorDH<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>,2>,
//   Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct
void Scaleform_ArrayDataBase_ResizeNoConstruct(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 size = array->Size;
    unsigned __int64 oldSize = newSize;
    ScaleformArrayDataBase* self = array;
    if (newSize < size)
    {
        unsigned __int64 remaining = size - oldSize;
        SGMLStackElemDesc* data = array->Data;
        SGMLStackElemDesc* p = &data[oldSize + remaining - 1];
        if (remaining != 0)
        {
            do
            {
                Text_ParagraphFormat_dtor(&p->ParaFmt);
                Text_TextFormat_dtor(&p->TextFmt);
                --p;
            } while (--remaining);
        }
        if (oldSize < (self->Capacity >> 1))
        {
            Scaleform_ArrayDataBase_Reserve(array, pheapAddr, oldSize);
            self->Size = oldSize;
            return;
        }
        self->Size = oldSize;
        return;
    }
    if (oldSize > array->Capacity)
    {
        newSize += newSize >> 2;
        Scaleform_ArrayDataBase_Reserve(array, pheapAddr, newSize);
        self->Size = oldSize;
        return;
    }
    array->Size = oldSize;
}
}   // namespace f4m_1423e5190

// @f4 0x1423e5850
// Scaleform::Render::Text::SGMLCharIter<wchar_t>::StrCompare   text_sgmlparser.h:244
namespace f4m_1423e5860 {
// src: PC_PDB_2019 0x1423e5860 (function name, class names, parameter names)
// src: PDB 1.10.155 (members, layouts, methods of the stand-in types)
namespace Scaleform
{
    // src: PC_PDB_2019 0x14210fe70
    int SFtowlower(wchar_t charCode);

    namespace Render
    {
        namespace Text
        {
            template <class T>
            class SGMLCharIter;

            // src: PDB 1.10.155 (class, members, ToLower, both StrCompare overloads)
            template <>
            class SGMLCharIter<wchar_t>
            {
            public:
                static unsigned long ToLower(unsigned long c) { return SFtowlower(static_cast<wchar_t>(c)); }
                static int StrCompare(const wchar_t* dst, unsigned __int64 dstlen, const wchar_t* src, unsigned __int64 srclen);
                static int StrCompare(const wchar_t* wstr, const char* str, unsigned __int64 len);

                const wchar_t* pCurChar;
                const wchar_t* pNextChar;
                const wchar_t* pEnd;
                unsigned long CurChar;
                bool DoContentParsing;
            };

            int SGMLCharIter<wchar_t>::StrCompare(const wchar_t* wstr, const char* str, unsigned __int64 len)
            {
                if (len)
                {
                    int f;
                    int l;
                    __int64 slen = static_cast<__int64>(len);
                    const char* start = str;
                    do
                    {
                        f = static_cast<int>(ToLower(static_cast<unsigned long>(*(wstr++))));
                        l = static_cast<int>(ToLower(static_cast<unsigned long>(*(str++))));
                    } while (--len && f && f == l && *str != 0);

                    if (f == l && (len != 0 || *str != 0))
                    {
                        f = static_cast<int>(slen);
                        l = static_cast<int>(strlen(start));
                        return f - l;
                    }
                    return f - l;
                }
                return 0 - static_cast<int>(strlen(str));
            }
        }
    }
}
}   // namespace f4m_1423e5860
