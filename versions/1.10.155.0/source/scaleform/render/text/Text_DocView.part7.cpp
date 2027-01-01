#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x142282210
// Scaleform::Render::Text::GFxLineCursor::GFxLineCursor   text_docview.cpp:884
namespace f4m_142282220 {
struct Object;

struct Object
{
    void* __restrict m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    __int64 m30;
    void* __restrict m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    uint8_t m70;
    uint8_t pad71[0x3fu];
    void* mb0;
    void* mb8;
    unsigned short mc0;
    uint8_t padc2[0x6];
    void* mc8;
    int md0;
    char padd4[0x4];
    void* md8;
    void* me0;
    void* me8;
    int32_t mf0;
    uint8_t padf4[0x4];
    void* mf8;
    uint32_t m100;
    bool pad104[0x4];
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    int m128;
    unsigned int m12c;
    int m130;
    uint8_t pad134[0x4];
    void* m138;
    void* m140;
    unsigned short m148;
    bool pad14a[0x6];
    unsigned char m150;
    uint8_t pad151[0x7u];
    void* m158;
};

void Paragraph_CharactersIterator_ctor(void*, void*, int) throw();
void* Text_GFxLineCursor_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    (&apArg1->m10)[0] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    (&apArg1->m48)[0] = apArg2;
    (&apArg1->m30)[0] = -1;
    (&apArg1->m38)[0] = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m50)[0] = apArg3;
    (&apArg1->m58)[0] = 0;
    (&apArg1->m60)[0] = 0;
    (&apArg1->m68)[0] = 0;
    Paragraph_CharactersIterator_ctor(&apArg1->m70, apArg3, (0));
    (&apArg1->mb0)[0] = 0;
    (&apArg1->mb8)[0] = 0;
    (&apArg1->mc0)[0] = 0;
    (&apArg1->mc8)[0] = 0;
    apArg1->md0 = 0;
    (&apArg1->md8)[0] = 0;
    (&apArg1->me0)[0] = 0;
    (&apArg1->me8)[0] = 0;
    (&apArg1->mf0)[0] = 0;
    (&apArg1->mf8)[0] = 0;
    (&apArg1->m100)[0] = 0x3f800000;
    (&apArg1->m108)[0] = 0;
    (&apArg1->m110)[0] = 0;
    (&apArg1->m118)[0] = 0;
    (&apArg1->m120)[0] = 0;
    (&apArg1->m128)[0] = 0;
    (&apArg1->m12c)[0] = 0xffffffff;
    (&apArg1->m130)[0] = 0;
    (&apArg1->m138)[0] = 0;
    (&apArg1->m140)[0] = 0;
    (&apArg1->m148)[0] = 0;
    *(unsigned short*)(((((uint8_t*)apArg1))) + 0x151) = 0;
    *(void**)((((uint8_t*)apArg1)) + 0x158) = 0;
    apArg1->m150 = 0;
    return apArg1;
}
}   // namespace f4m_142282220

// @f4 0x142282330
// Scaleform::Render::Text::GFxLineCursor::GFxLineCursor   text_docview.cpp:869
namespace f4m_142282340 {
inline void ClearRange2(uint64_t *p)
{
    p[0] = 0;
    p[1] = 0;
    *(uint16_t *)(p + 2) = 0;
}

inline void ClearRange4(uint64_t *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    *(uint16_t *)(p + 4) = 0;
}

uint64_t * Text_GFxLineCursor_ctor_2(uint64_t *a1)
{
    *a1 = 0;
    a1[1] = 0;
    a1[2] = 0;
    a1[3] = 0;
    a1[4] = 0;
    a1[5] = 0;
    a1[7] = 0;
    a1[8] = 0;
    a1[9] = 0;
    a1[10] = 0;
    a1[0xb] = 0;
    a1[0xc] = 0;
    a1[0xd] = 0;
    a1[6] = 0xffffffffffffffff;
    ClearRange2(a1 + 0xe);
    a1[0x11] = 0;
    a1[0x12] = 0;
    a1[0x13] = 0xffffffffffffffff;
    ClearRange4(a1 + 0x14);
    a1[0x19] = 0;
    *(uint32_t *)(a1 + 0x1a) = 0;
    a1[0x1b] = 0;
    a1[0x1c] = 0;
    a1[0x1d] = 0;
    *(uint32_t *)(a1 + 0x1e) = 0;
    a1[0x1f] = 0;
    *(uint32_t *)(a1 + 0x20) = 0x3f800000;
    a1[0x21] = 0;
    a1[0x22] = 0;
    a1[0x23] = 0;
    a1[0x24] = 0;
    *(uint32_t *)(a1 + 0x25) = 0;
    *(uint32_t *)(a1 + 0x26) = 0;
    *(uint32_t *)((int64_t)a1 + 300) = 0xffffffff;
    a1[0x27] = 0;
    a1[0x28] = 0;
    *(uint16_t *)(a1 + 0x29) = 0;
    *(uint16_t *)((int64_t)a1 + 0x151) = 0;
    a1[0x2b] = 0;
    *(uint8_t *)(a1 + 0x2a) = 0;
    return a1;
}
}   // namespace f4m_142282340

// @f4 0x1422826a0
// Scaleform::Render::Text::ParagraphFormatter::ParagraphFormatter   text_docview.cpp:1137
namespace f4m_1422826b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x15f];
    unsigned char m180; // +0x180
    uint8_t pad181[0xf];
    void* m190; // +0x190
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    void* m1a8; // +0x1a8
    unsigned char m1b0; // +0x1b0
    uint8_t pad1b1[0x15f];
    unsigned char m310; // +0x310
    uint8_t pad311[0x15f];
    unsigned char m470; // +0x470
    uint8_t pad471[0x38f];
    void* m800; // +0x800
    void* m808; // +0x808
    void* m810; // +0x810
    void* m818; // +0x818
    uint8_t pad820[0x8];
    void* m828; // +0x828
    uint8_t pad830[0x430];
    void* mc60; // +0xc60
    void* mc68; // +0xc68
    void* mc70; // +0xc70
    uint8_t padc78[0xc];
    unsigned short mc84; // +0xc84
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object5
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object6
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern Object4* Scaleform_Memory_pGlobalHeap;
void* Scaleform_RefCountImpl_Release(void*);
void* Text_GFxLineCursor_ctor_2(void*);

void* Text_ParagraphFormatter_ctor(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    Text_GFxLineCursor_ctor_2(&apArg1->m20);
    void* value4;
    if (!apArg2->m10->m10)
    {
        void* result2 = Scaleform_Memory_pGlobalHeap->vf15(apArg2->m10);
        value4 = result2;
    }
    else
    {
        value4 = apArg2->m10->m10->m30;
    }
    Object6* sub = (Object6*)&apArg1->m180;
    sub->m0 = 0;
    sub->m8 = value4;
    apArg1->m190 = sub;
    (&apArg1->m1a8)[0] = 0;
    (&apArg1->m1a0)[0] = 0;
    apArg1->m198 = 0;
    if ((&apArg1->m1a8)[0] != 0)
    {
        auto t1 = apArg1->m1a8;
        Scaleform_RefCountImpl_Release(t1);
    }
    apArg1->m1a8 = 0;
    Text_GFxLineCursor_ctor_2(&apArg1->m1b0);
    Text_GFxLineCursor_ctor_2(&apArg1->m310);
    Text_GFxLineCursor_ctor_2(&apArg1->m470);
    apArg1->m828 = 0;
    apArg1->mc60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc84 = 0;
    apArg1->mc70 = apArg3;
    apArg1->m800 = 0;
    apArg1->m808 = 0;
    apArg1->m810 = 0;
    apArg1->m818 = 0;
    return apArg1;
}
}   // namespace f4m_1422826b0

// @f4 0x142282820
// Scaleform::Render::Text::TextFilter::TextFilter   text_filterdesc.h:49
namespace f4m_142282830 {
// src: PC_PDB_2019 0x142282830 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ee00a8[];
void Text_TextFilter_SetDefaultShadow(uint8_t*);

uint64_t Text_TextFilter_ctor(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 1;
    ((uint64_t*)(a0))[0] = (uint64_t)DAT_142ee00a8;
    *(uint32_t*)(a0 + 0x20) = 1;
    *(uint32_t*)(a0 + 0x24) = 0x42c80000;
    ((uint64_t*)(a0 + 0x28))[0] = (uint64_t)0x42c80000;
    *(uint32_t*)(a0 + 0x1c) = 0;
    *(uint32_t*)(a0 + 0x30) = 0;
    ((uint32_t*)(a0 + 0x34))[0] = 0x3f800000;
    *(uint32_t*)(a0 + 0x39) = 0xff0000;
    *(uint8_t*)(a0 + 0x38) = (uint8_t)0x0;
    *(uint16_t*)(a0 + 0x3d) = (uint16_t)0x0;
    *(uint8_t*)(a0 + 0x3f) = (uint8_t)0x0;
    Text_TextFilter_SetDefaultShadow(a0);
    return (uint64_t)a0;
}
}   // namespace f4m_142282830

// @f4 0x142282a60
// Scaleform::Render::Text::DocView::~DocView   text_docview.cpp:66
namespace f4m_142282a70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace Render
{
namespace Text
{

struct DocView;
struct Object2_142282a70;
struct Object3_142282a70;

struct DocView
{
    ~DocView();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    Object3_142282a70* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x87];
    void* md8; // +0xd8
    unsigned char me0; // +0xe0
    uint8_t pade1[0x4f];
    void* m130; // +0x130
};

struct Object2_142282a70
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object3_142282a70
{
    void* m0; // +0x0
};

extern Object2_142282a70* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee00f0[];
void* Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountNTSImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_RefCountNTSImpl_Release(void*);
void* Text_DocView_Close(DocView*);
void* Text_LineBuffer_dtor(void*);

// src: PC_PDB_2019 0x142282a70
DocView::~DocView()
{
    this->m0 = DAT_142ee00f0;
    Text_DocView_Close(this);
    void* value5 = this->m30;
    if (this->m30 != 0)
    {
        void* value2 = this->m30;
        Scaleform_ArrayDataBase_dtor(this->m30);
        Scaleform_Memory_pGlobalHeap->vf12(value2);
        value5 = value2;
    }
    Object3_142282a70* value6 = this->m28;
    this->m30 = 0;
    if (value6 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(value6->m0);
        Scaleform_Memory_pGlobalHeap->vf12(value6);
    }
    if (this->m130 != 0)
    {
        Scaleform_RefCountImpl_Release(this->m130);
    }
    Scaleform_RefCountNTSImplCore_dtor(&this->me0);
    if (this->md8 != 0)
    {
        Scaleform_RefCountImpl_Release(this->md8);
    }
    Text_LineBuffer_dtor(&this->m50);
    if (this->m20 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(this->m20);
    }
    if (this->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(this->m18);
    }
    if (this->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(this->m10);
    }
    Scaleform_RefCountImplCore_dtor(this);
}
}
}
}
}   // namespace f4m_142282a70

// @f4 0x142282b80
// `Scaleform::Render::Text::ParagraphFormatter::TreatBidirectionalTextInLine'::`2'::FormatDataEntry_::~FormatDataEntry_
namespace f4m_142282b90 {
namespace Scaleform {

class RefCountNTSImpl { public: void Release() const throw(); };
void Scaleform_RefCountImpl_Release(void* p) throw();

namespace Render { namespace Text {

class ParagraphFormatter
{
public:
    void TreatBidirectionalTextInLine();
};

void ParagraphFormatter::TreatBidirectionalTextInLine()
{
    struct FormatDataEntry_
    {
        FormatDataEntry_() : first(0), second(0), third(0) {}
        ~FormatDataEntry_()
        {
            if (third)
                third->Release();
            if (second)
                Scaleform_RefCountImpl_Release(second);
        }
        void* first;
        void* second;
        RefCountNTSImpl* third;
    };
    FormatDataEntry_ entry;
}

} }
}
}   // namespace f4m_142282b90

// @f4 0x142282cf0
// Scaleform::Render::Text::ParagraphFormatter::~ParagraphFormatter   text_docview.cpp:1151
namespace f4m_142282d00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
    uint8_t pad21[0x15f];
    unsigned char m180; // +0x180
    uint8_t pad181[0x27];
    void* m1a8; // +0x1a8
    unsigned char m1b0; // +0x1b0
    uint8_t pad1b1[0x15f];
    unsigned char m310; // +0x310
    uint8_t pad311[0x15f];
    unsigned char m470; // +0x470
    uint8_t pad471[0x397];
    void* m808; // +0x808
    void* m810; // +0x810
    void* m818; // +0x818
    uint8_t pad820[0x8];
    void* m828; // +0x828
    uint8_t pad830[0x430];
    void* mc60; // +0xc60
};

struct Object2
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_HashSetBase_dtor(void*);
void Text_GFxLineCursor_dtor(void*);
void LineBuffer_TextLineAllocator_FreeLine(void*, void*);

void Text_ParagraphFormatter_dtor(Object* apArg1)
{
    if (apArg1->mc60 != 0)
    {
        LineBuffer_TextLineAllocator_FreeLine(&apArg1->m0->ma0, apArg1->mc60);
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m808);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m810);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m818);
    if (apArg1->m828 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m828);
    }
    Text_GFxLineCursor_dtor(&apArg1->m470);
    Text_GFxLineCursor_dtor(&apArg1->m310);
    Text_GFxLineCursor_dtor(&apArg1->m1b0);
    if (apArg1->m1a8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m1a8);
    }
    Scaleform_HashSetBase_dtor(&apArg1->m180);
    Text_GFxLineCursor_dtor(&apArg1->m20);
}
}   // namespace f4m_142282d00

// @f4 0x142283100
// Scaleform::Render::Text::GFxLineCursor::operator=
namespace f4m_142283110 {
// The line cursor used while formatting a paragraph; copying it copies every member in declaration order, with
// the font and composition string references counted.

namespace Scaleform {

class RefCountVImpl
{
public:
    // AddRef and Release; the shared symbol list does not name these two yet.
    void Scaleform_RefCountImpl_AddRef();
    void Scaleform_RefCountImpl_Release();
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->Scaleform_RefCountImpl_AddRef();
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render { namespace Text {

class FontHandle : public RefCountVImpl
{
};

class CompositionStringBase : public RefCountVImpl
{
};

class DocView;
class TextFormat;

class Paragraph
{
public:
    struct CharacterInfo
    {
        CharacterInfo& operator=(const CharacterInfo& src);

        Ptr<TextFormat> pFormat;
        unsigned __int64 Index;
        wchar_t Character;
    };

    class CharactersIterator
    {
    public:
        CharacterInfo PlaceHolder;
        const Paragraph* pParagraph;
        const void* pFormatIter;
        unsigned __int64 CurTextIndex;
        unsigned __int64 FormatIndex;
        unsigned __int64 ParaLength;
    };
};

class LineBuffer
{
public:
    struct GlyphEntry;

    class GlyphInserter
    {
    public:
        GlyphInserter& operator=(const GlyphInserter& src)
        {
            pGlyphs = src.pGlyphs;
            pLine = src.pLine;
            GlyphIndex = src.GlyphIndex;
            GlyphsCount = src.GlyphsCount;
            NextGlyphIndex = src.NextGlyphIndex;
            return *this;
        }

        GlyphEntry* pGlyphs;
        void* pLine;
        unsigned GlyphIndex;
        unsigned GlyphsCount;
        unsigned NextGlyphIndex;
    };
};

class RightToLeftIterator
{
public:
    const void* pBuffer;
    const void* pBegin;
    const void* pEnd;
    const void* pCur;
    unsigned Index;
    unsigned Length;
    unsigned Pos;
    Paragraph::CharacterInfo CharInfo;
};

class GFxLineCursor
{
public:
    GFxLineCursor& operator=(const GFxLineCursor& src);

    LineBuffer::GlyphEntry* pPrevGrec;
    Ptr<FontHandle> pLastFont;
    unsigned LastCharCode;
    unsigned LastGlyphIndex;
    float LastAdvance;
    int LastGlyphWidth;
    int FirstGlyphWidth;
    unsigned long LastColor;
    Ptr<CompositionStringBase> pComposStr;
    unsigned __int64 ComposStrPosition;
    unsigned __int64 ComposStrLength;
    unsigned __int64 ComposStrCurPos;
    DocView* pDocView;
    const Paragraph* pParagraph;
    int LineWidth;
    int LineWidthWithoutTrailingSpaces;
    unsigned LineLength;
    float MaxFontAscent;
    float MaxFontDescent;
    float MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    Paragraph::CharacterInfo CharInfoHolder;
    int Indent;
    int LeftMargin;
    int RightMargin;
    LineBuffer::GlyphInserter GlyphIns;
    unsigned NumOfSpaces;
    unsigned NumOfTrailingSpaces;
    float FontScaleFactor;
    RightToLeftIterator RLCharIter;
    bool RightToLeft;
    bool LastKerning;
    bool LineHasNewLine;
    unsigned __int64 NumChars;
};

// src: PC_PDB_2019 0x142283110
GFxLineCursor& GFxLineCursor::operator=(const GFxLineCursor& src)
{
    pPrevGrec = src.pPrevGrec;
    pLastFont = src.pLastFont;
    LastCharCode = src.LastCharCode;
    LastGlyphIndex = src.LastGlyphIndex;
    LastAdvance = src.LastAdvance;
    LastGlyphWidth = src.LastGlyphWidth;
    FirstGlyphWidth = src.FirstGlyphWidth;
    LastColor = src.LastColor;
    pComposStr = src.pComposStr;
    ComposStrPosition = src.ComposStrPosition;
    ComposStrLength = src.ComposStrLength;
    ComposStrCurPos = src.ComposStrCurPos;
    pDocView = src.pDocView;
    pParagraph = src.pParagraph;
    LineWidth = src.LineWidth;
    LineWidthWithoutTrailingSpaces = src.LineWidthWithoutTrailingSpaces;
    LineLength = src.LineLength;
    MaxFontAscent = src.MaxFontAscent;
    MaxFontDescent = src.MaxFontDescent;
    MaxFontLeading = src.MaxFontLeading;
    CharIter = src.CharIter;
    CharInfoHolder = src.CharInfoHolder;
    Indent = src.Indent;
    LeftMargin = src.LeftMargin;
    RightMargin = src.RightMargin;
    GlyphIns = src.GlyphIns;
    NumOfSpaces = src.NumOfSpaces;
    NumOfTrailingSpaces = src.NumOfTrailingSpaces;
    FontScaleFactor = src.FontScaleFactor;
    RLCharIter = src.RLCharIter;
    RightToLeft = src.RightToLeft;
    LastKerning = src.LastKerning;
    LineHasNewLine = src.LineHasNewLine;
    NumChars = src.NumChars;
    return *this;
}

}}
}
}   // namespace f4m_142283110

// @f4 0x1422833d0
// Scaleform::Render::Text::RightToLeftIterator::operator=
namespace f4m_1422833e0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph
{
public:
    struct CharacterInfo
    {
        CharacterInfo& operator=(const CharacterInfo& src);
    };
};

class RightToLeftIterator
{
public:
    RightToLeftIterator& operator=(const RightToLeftIterator& __that);
    const Paragraph* pParagraph;
    const wchar_t* ParaText;
    const unsigned int* IndexMap;
    const bool* MirroredBits;
    unsigned int ParaLen;
    int Index;
    unsigned int VIndex;
    uint8_t pad2c[0x4];
    Paragraph::CharacterInfo PlaceHolder;
};
}
}
}

void Paragraph_CharacterInfo_op_assign(void*, const void*);

namespace Scaleform {
namespace Render {
namespace Text {
// src: PC_PDB_2019 0x1422833e0
RightToLeftIterator& RightToLeftIterator::operator=(const RightToLeftIterator& __that)
{
    pParagraph = __that.pParagraph;
    ParaText = __that.ParaText;
    IndexMap = __that.IndexMap;
    MirroredBits = __that.MirroredBits;
    ParaLen = __that.ParaLen;
    Index = __that.Index;
    VIndex = __that.VIndex;
    Paragraph_CharacterInfo_op_assign(&PlaceHolder, &__that.PlaceHolder);
    return *this;
}
}
}
}
}   // namespace f4m_1422833e0

// @f4 0x142283780
// Scaleform::Render::Text::RightToLeftIterator::operator*   text_docview.cpp:752
namespace f4m_142283790 {
namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap; only the slots up to Free)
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
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
        virtual void* Alloc(unsigned __int64 size, const void* info);
        virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
        virtual void Free(void* ptr);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        __forceinline Ptr& operator=(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pobj;
            return *this;
        }

        C* pObject;
    };

namespace Render
{
namespace Text
{
    // src: PC_PDB_2019 (Scaleform::Render::Text::TextFormat, reduced): non-thread-safe reference count at +8
    class TextFormat
    {
    public:
        ~TextFormat();

        static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

        void AddRef() { ++RefCount; }
        __forceinline void Release()
        {
            if (--RefCount == 0)
                delete this;
        }

        void* pAllocator;   // 00
        int RefCount;       // 08
    };

    // src: PC_PDB_2019 (Scaleform::Render::Text::Paragraph, reduced)
    class Paragraph
    {
    public:
        // src: PC_PDB_2019 (Paragraph::CharacterInfo)
        struct CharacterInfo
        {
            Ptr<TextFormat> pFormat;      // 00
            unsigned __int64 Index;       // 08
            wchar_t Character;            // 10
        };

        TextFormat* GetTextFormatPtr(unsigned __int64 index) const;
    };

    // src: PC_PDB_2019 (Scaleform::Render::Text::RightToLeftIterator)
    class RightToLeftIterator
    {
    public:
        Paragraph::CharacterInfo& operator*();

        const Paragraph* pParagraph;            // 00
        const wchar_t* ParaText;                // 08
        const unsigned int* IndexMap;           // 10
        const bool* MirroredBits;               // 18
        unsigned int ParaLen;                   // 20
        int Index;                              // 24
        unsigned int VIndex;                    // 28
        Paragraph::CharacterInfo PlaceHolder;   // 30
    };

    // src: PC_PDB_2019 0x142283790 (Scaleform/Render/Text/Text_DocView.cpp)
    Paragraph::CharacterInfo& RightToLeftIterator::operator*()
    {
        if (Index >= 0) {
            PlaceHolder.Character = ParaText[Index];
            PlaceHolder.Index = VIndex;
            PlaceHolder.pFormat = pParagraph->GetTextFormatPtr(IndexMap[Index]);
        } else {
            PlaceHolder.Character = 0;
            PlaceHolder.Index = 0;
            PlaceHolder.pFormat = 0;
        }
        return PlaceHolder;
    }
}
}
}
}   // namespace f4m_142283790

// @f4 0x142283960
// Scaleform::Render::Text::GFxLineCursor::operator+=   text_docview.cpp:910
namespace f4m_142283970 {
namespace Scaleform {
namespace Render {
namespace Text {

class CompositionStringBase {
public:
    virtual ~CompositionStringBase();
    virtual uint64_t GetPosition() const = 0;
    virtual uint64_t GetLength() const = 0;
};

class Paragraph {
public:
    class CharactersIterator {
    public:
        void* pParagraph;
        void* pTextPos;
        void* pFormatPos;
        void* pCurFormat;
        uint64_t CurTextIndex;
        uint64_t FormatRunLen;
        uint64_t FormatRunPos;
        uint64_t CurIndex;

        void operator+=(uint64_t n);
    };

    uint64_t pVtableOrBase;
    uint64_t Field08;
    uint64_t Field10;
    uint64_t Field18;
    uint64_t Field20;
    uint64_t Field28;
    uint64_t Field30;
    uint64_t StartIndex;
};

class RightToLeftIterator {
public:
    uint64_t Field00;
    uint64_t Field08;
    uint64_t Field10;
    uint64_t Field18;
    uint32_t Field20;
    int32_t CurIndex;
    uint32_t CurOffset;
    uint32_t Field2C;
    uint64_t Field30;
    uint64_t Field38;
    uint64_t Field40;

    void operator+=(unsigned int n) {
        if (CurIndex >= 0) {
            CurIndex -= static_cast<int32_t>(n);
            CurOffset += n;
        }
    }
};

class GFxLineCursor {
public:
    void operator+=(unsigned int n);

private:
    void* pPrevGrec;
    void* pLastFont;
    uint32_t LastCharCode;
    uint32_t LastGlyphIndex;
    float LastAdvance;
    int32_t LastGlyphWidth;
    int32_t FirstGlyphWidth;
    uint32_t LastColor;
    CompositionStringBase* pComposStr;
    uint64_t ComposStrPosition;
    uint64_t ComposStrLength;
    uint64_t ComposStrCurPos;
    void* pDocView;
    const Paragraph* pParagraph;
    int32_t LineWidth;
    int32_t LineWidthWithoutTrailingSpaces;
    uint32_t LineLength;
    float MaxFontAscent;
    float MaxFontDescent;
    float MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    uint64_t CharInfo0;
    uint64_t CharInfo1;
    uint64_t CharInfo2;
    int32_t Indent;
    int32_t LeftMargin;
    int32_t RightMargin;
    uint32_t MarginPad;
    uint64_t GlyphIns0;
    uint64_t GlyphIns1;
    uint64_t GlyphIns2;
    uint64_t GlyphIns3;
    uint32_t NumOfSpaces;
    uint32_t NumOfTrailingSpaces;
    float FontScaleFactor;
    uint32_t ScalePad;
    RightToLeftIterator RLCharIter;
    bool RightToLeft;
    bool LastKerning;
    bool LineHasNewLine;
    uint64_t NumChars;
};

// src: PC_PDB_2019 0x142283970
void GFxLineCursor::operator+=(unsigned int n) {
    if (pComposStr && pComposStr->GetLength() != 0) {
        uint64_t curPos = pParagraph->StartIndex + CharIter.CurIndex;
        if (curPos <= pComposStr->GetPosition()) {
            uint64_t count = n;
            uint64_t origN = n;
            if (curPos + count >= pComposStr->GetPosition()) {
                uint64_t diff = pComposStr->GetPosition() - curPos;
                if (diff < count) {
                    count = diff;
                }
                uint64_t newComposPos = ComposStrCurPos + (origN - count);
                if (newComposPos > pComposStr->GetLength()) {
                    count = ComposStrCurPos + origN - pComposStr->GetLength();
                    uint64_t composLen = pComposStr->GetLength();
                    NumChars += composLen;
                    ComposStrCurPos = composLen;
                } else {
                    ComposStrCurPos = newComposPos;
                    NumChars += origN - count;
                }
                n = static_cast<unsigned int>(count);
            }
        }
    }

    if (n != 0) {
        uint64_t delta = n;
        if (!RightToLeft) {
            CharIter += delta;
            NumChars += delta;
            return;
        }
        RLCharIter += static_cast<unsigned int>(delta);
        NumChars += delta;
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142283970

// @f4 0x142283ac0
// `Scaleform::Render::Text::ParagraphFormatter::TreatBidirectionalTextInLine'::`2'::FormatDataEntry_::`vector deleting destructor'
namespace f4m_142283ad0 {
// Scaleform release helpers and the aligned block allocator used by this destructor.
extern "C" void Scaleform_RefCountNTSImpl_Release(void* object);   // Scaleform::RefCountNTSImpl::Release
extern "C" void Scaleform_RefCountImpl_Release(void* object);   // Scaleform::RefCountVImpl::Release
extern "C" void op_delete(void* block);    // operator delete

// src: PDB 1.10.155
struct FormatDataEntry_ {
    void* reserved00;
    void* pFont;
    void* pImage;
    void* reserved18;
}; // 0x20 bytes

// src: reasoned
struct FormatDataHeader_ {
    int count;
    int reserved04;
};

void* f_2_FormatDataEntry_vector_deleting_destructor(FormatDataEntry_* object, unsigned int flags) // src: PC_PDB_2019 0x142283ad0
{
    unsigned int bits = flags;
    if ((bits & 2) != 0)
    {
        FormatDataHeader_* header = reinterpret_cast<FormatDataHeader_*>(
            reinterpret_cast<char*>(object) - 8);
        char* block = reinterpret_cast<char*>(header);
        int count = header->count;
        __int64 entryOffset = static_cast<__int64>(count) * 32 + 8;
        if (--count >= 0)
        {
            void** cursor = reinterpret_cast<void**>(
                reinterpret_cast<char*>(object) + entryOffset);
            do
            {
                void* image = cursor[-3];
                cursor -= 4;
                if (image)
                    Scaleform_RefCountNTSImpl_Release(image);
                if (*cursor)
                    Scaleform_RefCountImpl_Release(*cursor);
            } while (--count >= 0);
        }
        if ((bits & 1) != 0)
            op_delete(block);
        return block;
    }

    void* image = object->pImage;
    if (image)
        Scaleform_RefCountNTSImpl_Release(image);
    void* font = object->pFont;
    if (font)
        Scaleform_RefCountImpl_Release(font);
    if ((bits & 1) != 0)
        op_delete(object);
    return object;
}
}   // namespace f4m_142283ad0

// @f4 0x142283cd0
// Scaleform::Render::Text::DocView::HighlightDescLoc::`scalar deleting destructor'
namespace f4m_142283ce0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    void* m0; // +0x0
};

extern Object* Scaleform_Memory_pGlobalHeap;

void* DocView_HighlightDescLoc_scalar_deleting_destructor(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142283ce0

// @f4 0x142283e20
// Scaleform::Render::Text::DocView::AddHighlight   text_docview.cpp:3375
namespace f4m_142283e30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object3* vf14(void*, int, void*);
};

struct Object3
{
    uint8_t pad0[0x38];
    unsigned int m38; // +0x38
    unsigned int m3c; // +0x3c
    unsigned short m40; // +0x40
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void* Text_Highlighter_ctor(Object3*);
void* Text_Highlighter_CreateNewHighlighter(void*, void*);

bool Text_DocView_AddHighlight(Object* apArg1, void* apArg2)
{
    int tmp;
    if (apArg1->m28 == 0)
    {
        tmp = 0x4a;
        Object3* result = (Object3*)(Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0 + 0x48, &tmp));
        Object3* value4;
        if (result != 0)
        {
            Text_Highlighter_ctor(result);
            result->m38 = 0xbf800000;
            result->m3c = 0xbf800000;
            result->m40 = 0;
            value4 = result;
        }
        else
        {
            value4 = 0;
        }
        apArg1->m28 = value4;
    }
    void* result3 = Text_Highlighter_CreateNewHighlighter(apArg1->m28, apArg2);
    return (result3 != 0);
}
}   // namespace f4m_142283e30

// @f4 0x142283f00
// Scaleform::Render::Text::DocView::ImageSubstitutor::AddImageDesc   text_docview.cpp:117
namespace f4m_142283f10 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T, int Stat> struct AllocatorLH;

template <class T, class Allocator, class Policy>
struct ArrayData {
    typedef T ValueType;

    T* Data;
    size_t Size;
    size_t Capacity;
};

template <class Data>
class ArrayBase {
    Data Storage;

public:
    size_t GetSize() const { return Storage.Size; }
    const typename Data::ValueType& operator[](size_t index) const { return Storage.Data[index]; }
    void InsertAt(size_t index, const typename Data::ValueType& value);
};

template <class T, int Stat, class Policy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, Policy> > {};

template <class T>
class Ptr {
    T* pObject;

public:
    ~Ptr();
};

namespace Alg {
template <class Array, class Value, class Compare>
size_t LowerBoundSliced(const Array& array, size_t first, size_t last, const Value& value,
                        Compare less)
{
    ptrdiff_t count = last - first;
    while (count > 0) {
        const ptrdiff_t half = count >> 1;
        const size_t middle = first + half;
        if (less(array[middle], value)) {
            first = middle + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}

template <class Array, class Value, class Compare>
size_t LowerBound(const Array& array, const Value& value, Compare less)
{
    return LowerBoundSliced(array, 0, array.GetSize(), value, less);
}
}

namespace Render {
namespace Text {

struct ImageDesc;

class DocView {
public:
    struct ImageSubstitutor {
        struct Element;
        void AddImageDesc(const Element& element);
        ImageDesc* FindImageDesc(const wchar_t* text, size_t length, size_t* foundLength);

    private:
        ArrayLH<Element, 2, ArrayDefaultPolicy> Elements;
    };
};

struct DocView::ImageSubstitutor::Element {
    wchar_t Text[20];
    Ptr<ImageDesc> Image;
    unsigned char Length;
};

class ImageSubstCmp {
public:
    struct Comparable {
        const wchar_t* Text;
        size_t Length;
    };

    static int StrCompare(const wchar_t* text, size_t length, const wchar_t* other,
                          size_t otherLength, bool prefix)
    {
        int difference;
        if (length) {
            const size_t originalLength = length;
            const size_t originalOtherLength = otherLength;
            int first;
            int second;
            do {
                first = *text++;
                second = *other++;
            } while (--length && first && first == second && --otherLength);

            if (first == second && otherLength && (!prefix || length))
                difference = static_cast<int>(originalLength - originalOtherLength);
            else
                difference = first - second;
        } else {
            difference = -static_cast<int>(otherLength);
        }
        return difference;
    }

    static int InsLess(const DocView::ImageSubstitutor::Element& element, const Comparable& value)
    {
        return -StrCompare(value.Text, value.Length, element.Text, element.Length, true) < 0;
    }
};

// src: PC_PDB_2019 0x142283f10
void DocView::ImageSubstitutor::AddImageDesc(const Element& element)
{
    if (!FindImageDesc(element.Text, element.Length, nullptr)) {
        const ImageSubstCmp::Comparable comparable = {element.Text, element.Length};
        const size_t index = Alg::LowerBound(Elements, comparable, ImageSubstCmp::InsLess);
        Elements.InsertAt(index, element);
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142283f10

// @f4 0x142284060
// Scaleform::Render::Text::DocView::AppendHtml   text_docview.cpp:519
namespace f4m_142284070 {
// src: PC_PDB_2019 0x142284070

namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class Policy = ArrayDefaultPolicy>
class ArrayDH {};

namespace Render {
namespace Text {

class StyleManagerBase;
class TextFormat;
class ParagraphFormat;

class StyledText {
public:
    struct HTMLImageTagInfo {};

protected:
    friend class DocView;
    bool ParseHtml(
        char const* putf8Str,
        unsigned __int64 utf8Len,
        ArrayDH<HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr = 0,
        bool multiline = true,
        bool condenseWhite = false,
        StyleManagerBase const* pstyleMgr = 0,
        TextFormat const* pdefTextFmt = 0,
        ParagraphFormat const* pdefParaFmt = 0);
};

class DocView {
public:
    enum
    {
        Flags_Multiline = 0x4
    };

    enum
    {
        ViewNotify_TextChange            = 0x2,
        ViewNotify_ScrollingParamsChange = 0x4
    };

    virtual ~DocView();
    virtual void OnDocumentChanged(unsigned int notifyMask);

    void AppendHtml(
        char const* putf8Str,
        unsigned __int64 utf8Len,
        bool condenseWhite,
        ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr);

    bool IsMultiline() const { return (Flags & Flags_Multiline) != 0; }

protected:
    char pad08[8];
    StyledText* pDocument;
    char pad18[328 - 24];
    unsigned char Flags;
    char pad149[336 - 329];
};

void DocView::AppendHtml(
    char const* putf8Str,
    unsigned __int64 utf8Len,
    bool condenseWhite,
    ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr)
{
    if (utf8Len == (unsigned __int64)-1)
        utf8Len = strlen(putf8Str);
    pDocument->ParseHtml(putf8Str, utf8Len, pimgInfoArr, IsMultiline(), condenseWhite);
    OnDocumentChanged(ViewNotify_TextChange | ViewNotify_ScrollingParamsChange);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142284070

// @f4 0x142284160
// Scaleform::Render::Text::DocView::AppendText   text_docview.cpp:499
namespace f4m_142284170 {
namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

enum NewLinePolicy
{
    NEW_LINE_POLICY_0 = 0,
    NEW_LINE_POLICY_1 = 1
};

class StyledText
{
public:
    uint64_t GetLength() const;
    bool GetTextAndParagraphFormat(TextFormat const** textFormat, ParagraphFormat const** paragraphFormat, uint64_t index);
    uint64_t AppendString(char const* text, uint64_t len, NewLinePolicy policy);
    uint64_t AppendString(char const* text, uint64_t len, NewLinePolicy policy, TextFormat const* textFormat, ParagraphFormat const* paragraphFormat);
};

class DocView_284170
{
public:
    uint8_t pad00[0x10];
    StyledText* pDocument;
    uint8_t pad18[0x133];
    uint8_t FlagsEx;

    void AppendText(char const* putf8Str, unsigned __int64 utf8Len);
};

}
}
}

uint64_t Text_StyledText_GetLength(Scaleform::Render::Text::StyledText* styledText);
bool Text_StyledText_GetTextAndParagraphFormat(Scaleform::Render::Text::StyledText* styledText,
    Scaleform::Render::Text::TextFormat const** textFormat,
    Scaleform::Render::Text::ParagraphFormat const** paragraphFormat,
    uint64_t index);
uint64_t Text_StyledText_AppendString(Scaleform::Render::Text::StyledText* styledText, char const* text, uint64_t len,
    Scaleform::Render::Text::NewLinePolicy policy);
uint64_t Text_StyledText_AppendString_2(Scaleform::Render::Text::StyledText* styledText, char const* text, uint64_t len,
    Scaleform::Render::Text::NewLinePolicy policy,
    Scaleform::Render::Text::TextFormat const* textFormat,
    Scaleform::Render::Text::ParagraphFormat const* paragraphFormat);

// src: PC_PDB_2019 0x142284170
void Scaleform::Render::Text::DocView_284170::AppendText(char const* putf8Str, unsigned __int64 utf8Len)
{
    Scaleform::Render::Text::TextFormat const* ptxtfmt;
    Scaleform::Render::Text::ParagraphFormat const* pparafmt;
    uint64_t length = Text_StyledText_GetLength(pDocument);

    if (length != 0 && Text_StyledText_GetTextAndParagraphFormat(pDocument, &ptxtfmt, &pparafmt, length - 1))
    {
        uint64_t textFormat = *(uint64_t*)&ptxtfmt;
        uint64_t paragraphFormat = *(uint64_t*)&pparafmt;
        *(uint64_t*)(uint8_t*)&ptxtfmt = textFormat;
        *(uint64_t*)(uint8_t*)&pparafmt = paragraphFormat;
        Text_StyledText_AppendString_2(pDocument, putf8Str, utf8Len,
            (Scaleform::Render::Text::NewLinePolicy)((~(FlagsEx >> 3)) & 1), ptxtfmt, pparafmt);
    }
    else
    {
        Text_StyledText_AppendString(pDocument, putf8Str, utf8Len,
            (Scaleform::Render::Text::NewLinePolicy)((~(FlagsEx >> 3)) & 1));
    }

    void** vtable = *(void***)this;
    ((void (__fastcall *)(DocView_284170*, int))vtable[1])(this, 6);
}
}   // namespace f4m_142284170

// @f4 0x142284220
// Scaleform::Render::Text::DocView::AppendText   text_docview.cpp:487
namespace f4m_142284230 {
// src: PC_PDB_2019 0x142284230
// Scaleform::Render::Text::DocView::AppendText: append a string using the formats of the document's last character
// (when there is one), then tell the view the text changed.

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText
{
public:
    enum NewLinePolicy
    {
        NLP_ReplaceCRLF,
        NLP_CompressCRLF
    };

    unsigned __int64 GetLength() const;
    bool GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt,
        unsigned __int64 pos);
    unsigned __int64 AppendString(const wchar_t* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy);
    unsigned __int64 AppendString(const wchar_t* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
};

class DocView
{
public:
    class DocumentText : public StyledText
    {
    };

    enum ViewNotificationMasks
    {
        ViewNotify_SignificantTextChange = 0x2,
        ViewNotify_TextChange = 0x4
    };

    enum RTFlagsType
    {
        RTFlags_ReplaceCRLF = 0x8
    };

    virtual ~DocView();
    virtual void OnDocumentChanged(unsigned notifyMask);

    StyledText::NewLinePolicy GetNewLinePolicy() const
    {
        return (RTFlags & RTFlags_ReplaceCRLF) ? StyledText::NLP_ReplaceCRLF : StyledText::NLP_CompressCRLF;
    }

    void AppendText(const wchar_t* pwStr, unsigned __int64 strLen);

    int RefCount;                   // 08 (RefCountImpl)
    DocumentText* pDocument;        // 10 (Ptr<DocumentText>)
    char Fields18[0x14b - 0x18];
    unsigned char RTFlags;          // 14B
};

void DocView::AppendText(const wchar_t* pwStr, unsigned __int64 strLen)
{
    const TextFormat* ptextFmt;
    const ParagraphFormat* pparaFmt;
    unsigned __int64 len = pDocument->GetLength();
    if (len > 0 && pDocument->GetTextAndParagraphFormat(&ptextFmt, &pparaFmt, len - 1))
        pDocument->AppendString(pwStr, strLen, GetNewLinePolicy(), ptextFmt, pparaFmt);
    else
        pDocument->AppendString(pwStr, strLen, GetNewLinePolicy());
    OnDocumentChanged(ViewNotify_SignificantTextChange | ViewNotify_TextChange);
}

}
}
}
}   // namespace f4m_142284230

// @f4 0x142284860
// Scaleform::Render::Text::DocView::ClearWordWrap   text_docview.cpp:2874
namespace f4m_142284870 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct DocViewLayout
{
    uint8_t unknown000[0x148];
    uint8_t Flags;
    uint8_t unknown149[2];
    uint8_t RTFlags;
};

void Text_DocView_ClearWordWrap(DocViewLayout* object)
{
    uint8_t flags = object->Flags;
    if ((flags & 8) != 0)
    {
        object->Flags = flags & 0xf7;
        object->RTFlags |= 2;
    }
}
}   // namespace f4m_142284870

// @f4 0x142284880
// Scaleform::Render::Text::DocView::Close   text_docview.cpp:540
namespace f4m_142284890 {
// src: PC_PDB_2019 0x142284890

extern "C" void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {}

    void Clear() {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    bool operator!() const { return pObject == 0; }
};

namespace Render {
namespace Text {

class LineBuffer {
public:
    struct LineArray {
        void* Data;
        unsigned int Size;
        unsigned int Capacity;
    } Lines;
    char pad[0x44 - sizeof(LineArray)];
    unsigned char DummyLineFlag;
    char pad2[96 - 0x45];

    void RemoveLines(unsigned int start, unsigned int count);

    void Clear() {
        unsigned char& f = DummyLineFlag;
        f |= 1;
        RemoveLines(0, Lines.Size);
    }
};

class FontManagerBase;

class DocView {
public:
    class DocumentText : public RefCountNTSImpl {};
    class DocumentListener : public RefCountNTSImpl {};
    class EditorKitBase {
    public:
        void Release() {
            Scaleform_RefCountImpl_Release(this);
        }
    };

    void* vfptr;
    uint64_t pad08;
    Ptr<DocumentText> pDocument;
    Ptr<FontManagerBase> pFontManager;
    Ptr<DocumentListener> pDocumentListener;
    void* pHighlight;
    void* pImageSubstitutor;
    uint64_t BeginSelection;
    uint64_t EndSelection;
    uint64_t pad48;
    LineBuffer mLineBuffer;
    char ViewRect[16];
    unsigned int TextWidth;
    unsigned int TextHeight;
    unsigned int MaxLength;
    char MaxVScroll[12];
    Ptr<EditorKitBase> pEditorKit;
    char Filter[80];
    void* pLog;
    unsigned long BorderColor;
    unsigned long BackgroundColor;
    unsigned short FormatCounter;
    unsigned short FontScaleFactor;
    float Outline;
    unsigned char Flags;
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;
    char padEnd[4];

    void Close();
};

void DocView::Close() {
    if (!pDocument)
        return;

    pDocument.Clear();
    pDocumentListener.Clear();
    pEditorKit.Clear();
    mLineBuffer.Clear();
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142284890

// @f4 0x142284970
// Scaleform::Render::Text::DocView::ContainsNonLeftAlignment   text_docview.cpp:552
namespace f4m_142284980 {
// src: PC_PDB_2019 0x142284980
// Walks the document's lines and reports the first one that is not left-aligned.

namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class Format
			{
			public:
				bool IsNonLeftAligned() const { return (m_usFlags & 0x600) != 0; }

				unsigned char m_unk0[0x22];     // 0x0
				unsigned short m_usFlags;       // 0x22
			};

			class Line
			{
			public:
				unsigned char m_unk0[0x18];     // 0x0
				Format* pFormat;                // 0x18
			};

			class DocView
			{
			public:
				class DocumentText
				{
				public:
					Line* GetLine(unsigned int i) const { return (i < m_uiLineCount) ? m_pLines[i] : 0; }

					unsigned char m_unk0[0x18];     // 0x0
					Line** m_pLines;                // 0x18
					unsigned int m_uiLineCount;     // 0x20
				};

				bool ContainsNonLeftAlignment() const;

			private:
				unsigned char m_unk0[0x10];     // 0x0
				DocumentText* pDocument;        // 0x10
			};

			bool DocView::ContainsNonLeftAlignment() const
			{
				unsigned int uiCount = pDocument->m_uiLineCount;
				unsigned int i = 0;

				while (i < uiCount)
				{
					Line* pLine = pDocument->GetLine(i);

					if (pLine->pFormat->IsNonLeftAligned())
						return true;

					i++;
				}

				return false;
			}
		}
	}
}
}   // namespace f4m_142284980

// @f4 0x1422853d0
// Scaleform::Render::Text::ImageSubstCmp::Equals   text_docview.cpp:111
namespace f4m_1422853e0 {
struct FixedWStr {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct WStrRef {
    const unsigned short* pStr; // +0x00
    unsigned __int64 Len;       // +0x08
};

static inline int CompareWStr2(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int EqualWStr_1422853e0(const FixedWStr& a, const WStrRef& b) {
    return CompareWStr2(b.pStr, b.Len, a.Data, a.Len) == 0;
}
}   // namespace f4m_1422853e0

// @f4 0x142285fc0
// Scaleform::Render::Text::DocView::ImageSubstitutor::FindImageDesc   text_docview.cpp:131
namespace f4m_142285fd0 {
// src: PC_PDB_2019 0x142285fd0
// Scaleform::Render::Text::DocView::ImageSubstitutor::FindImageDesc

namespace Scaleform {
namespace Render {
namespace Text {

struct ImageDesc;

namespace DocView {

struct ImageSubstitutor {
    struct Element {
        wchar_t SubString[20];
        ImageDesc* pImageDesc;
        unsigned char SubStringLen;
    };

    struct ElementArray {
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    ElementArray Elements;

    // Compares the text (limited to n1 characters) with a substring of n2 characters.
    static int CompareSubString(const wchar_t* p1, unsigned __int64 n1, const wchar_t* p2, unsigned __int64 n2)
    {
        int r;
        unsigned __int64 a = n1;
        unsigned __int64 len = n2;
        if (n1 != 0) {
            unsigned __int64 total = len;
            int c1, c2;
            do {
                c1 = *p1++;
                c2 = *p2++;
                if (--a == 0 || c1 == 0 || c1 != c2) break;
            } while (--len != 0);
            if (c1 != c2 || len == 0) r = c1 - c2;
            else r = (int)n1 - (int)total;
        } else {
            r = -(int)len;
        }
        return r;
    }

    ImageDesc* FindImageDesc(const wchar_t* pstr, unsigned __int64 maxlen, unsigned __int64* ptextLen);
};

ImageDesc* ImageSubstitutor::FindImageDesc(const wchar_t* pstr, unsigned __int64 maxlen, unsigned __int64* ptextLen)
{
    unsigned __int64 index = 0;
    __int64 count = Elements.Size;
    while (count > 0) {
        __int64 half = count >> 1;
        unsigned __int64 mid = index + half;
        Element& e = Elements.Data[mid];
        if (-CompareSubString(pstr, maxlen, e.SubString, e.SubStringLen) < 0) {
            index = mid + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    if (index < Elements.Size) {
        Element& e = Elements.Data[index];
        if (CompareSubString(pstr, maxlen, e.SubString, e.SubStringLen) == 0) {
            if (ptextLen) *ptextLen = Elements.Data[index].SubStringLen;
            return Elements.Data[index].pImageDesc;
        }
    }
    return 0;
}

}
}
}
}
}   // namespace f4m_142285fd0

// @f4 0x142288650
// Scaleform::Render::Text::ParagraphFormatter::GetActualFontSize   text_docview.cpp:1318
namespace f4m_142288660 {
extern float DAT_142c54428;
extern float DAT_142c48d60;

struct SubA_142288660
{
    uint8_t unk00[0x46];
    uint16_t unk46;
};

struct SubB_142288660
{
    uint8_t unk00[0x28];
    float unk28;
};

struct SubC_142288660
{
    uint8_t unk00[0x142];
    uint16_t unk142;
    uint8_t unk144[0x14b - 0x144];
    uint8_t unk14b;
};

struct Obj_142288660
{
    SubC_142288660* unk00;
    uint8_t unk08[0x198 - 0x08];
    SubA_142288660* unk198;
    uint8_t unk1a0[0x1a8 - 0x1a0];
    SubB_142288660* unk1a8;
};

float Text_ParagraphFormatter_GetActualFontSize(Obj_142288660* obj)
{
    float scale = DAT_142c54428;
    float result = (float)(int)obj->unk198->unk46 * scale;
    float factor = obj->unk1a8->unk28;
    if (factor != DAT_142c48d60)
        result *= factor;
    if ((obj->unk00->unk14b & 4) != 0)
        result *= (float)(int)obj->unk00->unk142 * scale;
    return result;
}
}   // namespace f4m_142288660

// @f4 0x1422887f0
// Scaleform::Render::Text::DocView::GetBottomVScroll   text_docview.cpp:3329
namespace f4m_142288800 {
namespace Scaleform { namespace Render { namespace Text {

class LineBuffer {
public:
    class Line;
    Line** lines;
    size_t count;
    uint8_t pad10[0x10];
    unsigned int firstVisibleLine;
    uint8_t pad24[0x20];
    uint8_t geometryFlags;
    unsigned int GetVScrollOffsetInFixp() const;
    bool IsLineVisible(unsigned int lineIndex, float offset) const;

    class Iterator {
    public:
        Iterator(const LineBuffer* owner, unsigned int n, float dy)
            : buffer(owner), context(0), index(n), offset(dy), isStatic((owner->geometryFlags & 4) != 0) {}
        bool IsFinished() const {
            return !buffer || index >= buffer->count || static_cast<int>(index) < 0;
        }
        bool IsVisible() const { return isStatic || buffer->IsLineVisible(index, offset); }
        Iterator& operator++() {
            if (index < buffer->count) ++index;
            return *this;
        }
        const LineBuffer* buffer;
        const void* context;
        unsigned int index;
        float offset;
        bool isStatic;
    };
    Iterator BeginVisible() const {
        return Iterator(this, firstVisibleLine, -static_cast<float>(GetVScrollOffsetInFixp()));
    }
};

class DocView {
public:
    uint8_t pad00[0x50];
    LineBuffer mLineBuffer;
    bool ForceReformat();
    unsigned int GetBottomVScroll();
};

// src: PC_PDB_2019 0x142288800
unsigned int DocView::GetBottomVScroll()
{
    ForceReformat();
    LineBuffer::Iterator it = mLineBuffer.BeginVisible();
    unsigned int bottom = 0;
    for (; !it.IsFinished() && it.IsVisible(); ++it)
        bottom = it.index;
    return bottom;
}
}}}
}   // namespace f4m_142288800

// @f4 0x1422896a0
// Scaleform::Render::Text::DocView::GetFirstCharInParagraph   text_docview.cpp:3318
namespace f4m_1422896b0 {
struct Container_1422896b0
{
    uint64_t unk00;
    uint64_t unk08;
    void* data;
};

struct Object_1422896b0
{
    uint64_t unk00;
    int32_t count;
};

struct LookupResult_1422896b0
{
    Object_1422896b0* entry;
    int64_t index;
};

void Text_StyledText_GetParagraphByIndex(void* data, LookupResult_1422896b0* result, void* key, int64_t* outOffset);

int64_t Text_DocView_GetFirstCharInParagraph(Container_1422896b0* self, void* key)
{
    LookupResult_1422896b0 result;
    int64_t offset = -1;

    Text_StyledText_GetParagraphByIndex(self->data, &result, key, &offset);

    if (result.entry == 0 || result.index < 0 || result.index >= (int64_t)result.entry->count)
        return -1;

    return (int64_t)key - offset;
}
}   // namespace f4m_1422896b0

// @f4 0x142289a30
// Scaleform::Render::Text::DocView::GetLineIndexAtPoint   text_docview.cpp:3102
namespace f4m_142289a40 {
namespace Scaleform {
namespace Render {
namespace Text {

class LineBuffer
{
public:
    class Line;

    class Iterator
    {
    public:
        Iterator() throw() : pLineBuffer(0), pLine(0), Index(0) {}
        bool IsFinished() const { return !pLineBuffer || Index >= pLineBuffer->LinesSize; }
        unsigned GetIndex() const { return Index; }
        LineBuffer* pLineBuffer;
        Line* pLine;
        unsigned Index;
    };

    Iterator FindLineAtYOffset(float yoffset) throw();
    unsigned GetVScrollOffsetInFixp() const throw();

    Line** LinesData;       // 0x00
    uint64_t LinesSize;     // 0x08
};

class DocView
{
public:
    unsigned int GetLineIndexAtPoint(float x, float y);
    void Format() throw();

    char pad00[0x50];
    LineBuffer mLineBuffer;         // 0x50
    char pad60[0x14b - 0x50 - sizeof(LineBuffer)];
    unsigned char RTFlags;          // 0x14b
};

// src: PC_PDB_2019 0x142289a40
unsigned int DocView::GetLineIndexAtPoint(float x, float y)
{
    if (RTFlags & 3)
    {
        Format();
        RTFlags &= 0xfc;
    }
    LineBuffer::Iterator it = mLineBuffer.FindLineAtYOffset(y + (float)mLineBuffer.GetVScrollOffsetInFixp());
    if (!it.IsFinished())
    {
        int idx = (int)it.GetIndex();
        if (idx >= 0)
            return idx;
    }
    return ~0u;
}

}
}
}
}   // namespace f4m_142289a40

// @f4 0x142289ab0
// Scaleform::Render::Text::DocView::GetLineIndexOfChar   text_docview.cpp:3115
namespace f4m_142289ac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace Render { namespace Text {

struct Line
{
    uint8_t unknown000[8];
    uint64_t count;
};

class LineBuffer
{
public:
    class Iterator
    {
    public:
        Line* line;
        uint8_t unknown008[8];
        uint32_t index;
        uint8_t unknown014[0xc];
    };
    Iterator FindLineByTextPos(uint64_t textPos);
    uint8_t unknown000[0x50];
};

class DocView
{
public:
    void Format();
    uint8_t unknown000[0x50];
    LineBuffer lineBuffer;
    uint8_t unknown0a0[0xab];
    uint8_t flags014b;
};

}}}

uint32_t Text_DocView_GetLineIndexOfChar(Scaleform::Render::Text::DocView* object, uint64_t charPos)
{
    if ((object->flags014b & 3) != 0)
    {
        object->Format();
        object->flags014b &= 0xfc;
    }
    Scaleform::Render::Text::LineBuffer::Iterator result = object->lineBuffer.FindLineByTextPos(charPos);
    if (result.line != NULL)
    {
        uint32_t index = result.index;
        if ((uint64_t)index < result.line->count)
        {
            if ((int32_t)index >= 0)
                return index;
        }
    }
    return 0xffffffff;
}
}   // namespace f4m_142289ac0

// @f4 0x142289b10
// Scaleform::Render::Text::DocView::GetLineLength   text_docview.cpp:3139
namespace f4m_142289b20 {
namespace Scaleform {
namespace Render {
namespace Text {

class LineBuffer {
public:
    struct Line {
        uint32_t sizeAndFlags;
        union {
            struct { uint8_t pad[7]; uint8_t length; } shortLine;
            struct { uint8_t pad[28]; uint32_t length; } longLine;
        };
        enum { Compact = 1 };
        uint8_t HeaderFlags() const { return static_cast<uint8_t>(sizeAndFlags >> 31); }
        bool HasNewLine() const;
        unsigned int GetLength() const {
            return (HeaderFlags() & Compact) ? shortLine.length : longLine.length;
        }
    };
    Line** lines;
    size_t count;
    uint8_t bufferPadding[0x34];
    uint8_t geometryFlags;

    class Iterator {
    public:
        Iterator(LineBuffer* owner, unsigned int lineIndex)
            : buffer(owner), context(0), index(lineIndex), offset(0),
              isStatic(owner && (owner->geometryFlags & 4) != 0)
        {}
        bool IsFinished() const
        {
            return !buffer || index >= buffer->count || static_cast<int>(index) < 0;
        }
        Line* operator->() const { return buffer->lines[index]; }
        LineBuffer* buffer;
        const void* context;
        unsigned int index;
        int offset;
        bool isStatic;
    };
    Iterator GetLine(unsigned int n)
    {
        Iterator it(this, n);
        return Iterator(it);
    }
};

class DocView {
public:
    uint8_t pad00[0x50];
    LineBuffer mLineBuffer;
    uint8_t pad98[0x14b - 0x98];
    uint8_t RTFlags;
    void Format();
    unsigned __int64 GetLineLength(unsigned int lineIndex, bool* phasNewLine);
};

// src: PC_PDB_2019 0x142289b20
unsigned __int64 DocView::GetLineLength(unsigned int lineIndex, bool* phasNewLine)
{
    if (RTFlags & 3) {
        Format();
        RTFlags &= ~3;
    }
    LineBuffer::Iterator it = mLineBuffer.GetLine(lineIndex);
    if (!it.IsFinished()) {
        if (phasNewLine)
            *phasNewLine = it->HasNewLine();
        return it->GetLength();
    }
    if (phasNewLine)
        *phasNewLine = false;
    return static_cast<size_t>(-1);
}
}}}
}   // namespace f4m_142289b20

// @f4 0x142289cd0
// Scaleform::Render::Text::DocView::GetLineOffset   text_docview.cpp:3127
namespace f4m_142289ce0 {
namespace Scaleform { namespace Render { namespace Text {
class LineBuffer {
public:
    class Line {
    public:
        bool IsData8() const { return ((Flags >> 31) & 1) != 0; }
        unsigned GetTextPos() const {
            if (IsData8()) {
                unsigned pos = TextPos & 0xffffff;
                return (pos == 0xffffff) ? ~0u : pos;
            }
            return TextPos;
        }
        unsigned Flags;
        unsigned pad04;
        unsigned TextPos;   // 08
    };
    size_t GetSize() const { return Size; }
    const Line* operator[](unsigned i) const { return Lines[i]; }
    Line** Lines;
    size_t Size;
};
class DocView {
public:
    void Format();
    size_t GetLineOffset(unsigned lineIndex);
    bool IsReformatReq() const { return (RTFlags & 3) != 0; }
    void ClearReformatReq() { RTFlags &= ~3; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    LineBuffer mLineBuffer;   // 50
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint16_t unk148;
    uint8_t unk14a;
    uint8_t RTFlags;          // 14b
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x142289ce0
size_t DocView::GetLineOffset(unsigned lineIndex) {
    if (IsReformatReq()) {
        Format();
        ClearReformatReq();
    }
    const LineBuffer* plines = &mLineBuffer;
    if (plines && lineIndex < plines->GetSize() && static_cast<int>(lineIndex) >= 0)
        return (*plines)[lineIndex]->GetTextPos();
    return ~static_cast<size_t>(0);
}
}   // namespace f4m_142289ce0

// @f4 0x142289ef0
// Scaleform::Render::Text::DocView::GetMaxHScrollValue   text_docview.cpp:2767
namespace f4m_142289f00 {
namespace Scaleform {
namespace Render {
namespace Text {

class EditorKitBase {
public:
    virtual ~EditorKitBase();
    virtual void Reserved1();
    virtual bool IsReadOnly() const = 0;
};

struct RectF {
    float x1;
    float y1;
    float x2;
    float y2;
};

class DocView {
public:
    uint8_t pad00[0x80];
    RectF visibleRect;
    uint8_t pad90[0x30];
    unsigned int TextWidth;
    uint8_t padC4[0x14];
    EditorKitBase* pEditorKit;
    uint8_t padE0[0x68];
    unsigned char Flags;

    unsigned int GetMaxHScrollValue() const;
};

// src: PC_PDB_2019 0x142289f00
unsigned int DocView::GetMaxHScrollValue() const {
    if (Flags & 8) {
        return 0;
    }

    int extra = (pEditorKit && !pEditorKit->IsReadOnly()) ? 1200 : 0;
    float textWidth = (TextWidth != 0) ? static_cast<float>(TextWidth) : 0.0f;
    float maxHScroll = textWidth - (visibleRect.x2 - visibleRect.x1) + static_cast<float>(extra);
    return static_cast<unsigned int>((maxHScroll < 0.0f) ? 0.0f : maxHScroll);
}

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142289f00

// @f4 0x14228a2c0
// Scaleform::Render::Text::DocView::GetParagraphLength   text_docview.cpp:3176
namespace f4m_14228a2d0 {
struct LookupResult_1422896b0;
struct Object_142289840;

struct Container_14228a2d0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x133];
    uint8_t flags;              
};

struct Object_14228a2d0 {
    void** items;               
    int32_t count;              
};

struct Handle_14228a2d0 {
    Object_14228a2d0* array;     
    int64_t index;              
};
void Text_DocView_Format(Object_142289840*);
void Text_StyledText_GetParagraphByIndex(void*,LookupResult_1422896b0*,void*,int64_t*);
int64_t Text_Paragraph_GetLength(void* item);

int64_t Text_DocView_GetParagraphLength(Container_14228a2d0* container, void* arg)
{
    if ((container->flags & 3) != 0)
    {
        Text_DocView_Format((Object_142289840*)container);
        container->flags &= 0xfc;
    }

    Handle_14228a2d0 handle;
    void* out = 0;
    Text_StyledText_GetParagraphByIndex(container->unk10, (LookupResult_1422896b0*)&handle, arg, (int64_t*)&out);

    Object_14228a2d0* array = handle.array;
    if (array != 0)
    {
        int64_t index = handle.index;
        if (index >= 0 && index < array->count)
        {
            void* item = array->items[index];
            return Text_Paragraph_GetLength(item);
        }
    }
    return -1;
}
}   // namespace f4m_14228a2d0

// @f4 0x14228a450
// Scaleform::Render::Text::DocView::GetSelectionBackgroundColor   text_docview.cpp:3500
namespace f4m_14228a460 {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        Red = red;
        Green = green;
        Blue = blue;
        Alpha = alpha;
    }

    unsigned long ToColor32() const { return *reinterpret_cast<const unsigned long*>(this); }
};

namespace Text {
struct HighlightInfo {
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned Flags;

    enum { BackgroundColorFlag = 0x08 };

    Color GetBackgroundColor() const
    {
        return Flags & BackgroundColorFlag ? BackgroundColor : Color(0, 0, 0, 0);
    }
};

struct HighlightDesc {
    size_t StartPos;
    size_t Length;
    ptrdiff_t Offset;
    size_t AdjStartPos;
    size_t GlyphNum;
    unsigned Id;
    HighlightInfo Info;
};

class DocView {
protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    unsigned long GetSelectionBackgroundColor() const;
};

// src: PC_PDB_2019 0x14228a460
unsigned long DocView::GetSelectionBackgroundColor() const
{
    const HighlightDesc* selection = GetSelectionHighlighterDesc();
    return selection ? selection->Info.GetBackgroundColor().ToColor32() : 0xFF000000UL;
}
}
}
}
}   // namespace f4m_14228a460

// @f4 0x14228a4a0
// Scaleform::Render::Text::DocView::GetSelectionHighlighterDesc   text_docview.cpp:3416
namespace f4m_14228a4b0 {
struct HighlightDesc {
};

struct HighlightDescLoc : HighlightDesc {
};

struct DocView_28a4b0 {
    uint8_t pad0[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad1[0x11b];
    uint8_t RTFlags;

    HighlightDesc* GetSelectionHighlighterDesc();
};

struct Manager {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual HighlightDescLoc* create(DocView_28a4b0* object, uint32_t type, uint32_t* out);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

extern "C" void Text_Highlighter_ctor(HighlightDescLoc* object);
extern "C" HighlightDesc* Text_DocView_GetSelectionHighlighterDesc(DocView_28a4b0* object);

// src: PC_PDB_2019 0x14228a4b0
HighlightDesc* DocView_28a4b0::GetSelectionHighlighterDesc()
{
    if (RTFlags & 0x40) {
        return nullptr;
    }

    if (!pHighlight) {
        uint32_t local = 0x4a;
        HighlightDescLoc* created = Scaleform_Memory_pGlobalHeap->create(this, 0x48, &local);
        if (created) {
            Text_Highlighter_ctor(created);
            *(float*)((uint8_t*)created + 0x38) = -1.0f;
            *(uint16_t*)((uint8_t*)created + 0x40) = 0;
            *(float*)((uint8_t*)created + 0x3c) = -1.0f;
        } else {
            created = nullptr;
        }
        pHighlight = created;
    }

    return Text_DocView_GetSelectionHighlighterDesc(this);
}
}   // namespace f4m_14228a4b0

// @f4 0x14228a530
// Scaleform::Render::Text::DocView::GetSelectionHighlighterDesc   text_docview.cpp:3397
namespace f4m_14228a540 {
namespace Scaleform {
namespace Render {
namespace Text {

struct HighlightInfo
{
    unsigned int BackColor;
    unsigned int Color;
    unsigned int Style;
    unsigned char Type;
};

struct HighlightDesc
{
    uint64_t StartPos;
    uint64_t Length;
    int64_t Offset;
    uint64_t AdjStartPos;
    uint64_t GlyphNum;
    unsigned int Id;
    HighlightInfo Info;
};

class Highlighter
{
public:
    HighlightDesc* GetHighlighterPtr(unsigned int id);
    HighlightDesc* CreateHighlighter(const HighlightDesc& desc);
};

class DocView
{
    char basePart[16];
    void* pDocument;
    void* pFontManager;
    void* pDocumentListener;
    Highlighter* pHighlight;
    char middlePart[283];
    unsigned char RTFlags;

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;
};

// src: PC_PDB_2019 0x14228a540
HighlightDesc* DocView::GetSelectionHighlighterDesc() const
{
    if (!pHighlight || (RTFlags & 0x40))
        return 0;

    HighlightDesc* desc = pHighlight->GetHighlighterPtr(0x7fffffffu);
    if (desc)
        return desc;

    HighlightDesc newDesc;
    newDesc.Offset = -1;
    newDesc.AdjStartPos = 0;
    newDesc.GlyphNum = 0;
    newDesc.Info.Style = 0;
    newDesc.StartPos = 0;
    newDesc.Length = 0;
    newDesc.Id = 0x7fffffffu;
    newDesc.Info.BackColor = 0xff000000u;
    newDesc.Info.Color = 0xffffffffu;
    newDesc.Info.Type = 0x18;
    return pHighlight->CreateHighlighter(newDesc);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228a540

// @f4 0x14228a5b0
// Scaleform::Render::Text::DocView::GetSelectionTextColor   text_docview.cpp:3508
namespace f4m_14228a5c0 {
namespace Scaleform {
namespace Render {
class Color {
    unsigned char Blue, Green, Red, Alpha;

public:
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        Red = red;
        Green = green;
        Blue = blue;
        Alpha = alpha;
    }

    unsigned long ToColor32() const { return *reinterpret_cast<const unsigned long*>(this); }
};

namespace Text {
struct HighlightInfo {
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned Flags;

    enum { BackgroundColorFlag = 0x08 };

    Color GetBackgroundColor() const
    {
        return Flags & BackgroundColorFlag ? BackgroundColor : Color(0, 0, 0, 0);
    }
};

struct HighlightDesc {
    size_t StartPos;
    size_t Length;
    ptrdiff_t Offset;
    size_t AdjStartPos;
    size_t GlyphNum;
    unsigned Id;
    HighlightInfo Info;
};

class DocView {
protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    unsigned long GetSelectionTextColor() const;
};

// src: PC_PDB_2019 0x14228a5c0
unsigned long DocView::GetSelectionTextColor() const
{
    const HighlightDesc* selection = GetSelectionHighlighterDesc();
    return selection ? selection->Info.GetBackgroundColor().ToColor32() : 0xFFFFFFFFUL;
}
}
}
}
}   // namespace f4m_14228a5c0

// @f4 0x14228b460
// Scaleform::Render::Text::ParagraphFormatter::InitCustomWordWrapping   text_docview.cpp:1271
namespace f4m_14228b470 {
// src: PC_PDB_2019 0x14228b470 (function name, class names)
// src: PDB 1.10.155 (member and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    };

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class DocView;

            // src: PDB 1.10.155 (member, AllocText)
            class Allocator
            {
            public:
                wchar_t* AllocText(unsigned __int64 numChar) { return static_cast<wchar_t*>(pHeap->Alloc(numChar * sizeof(wchar_t), 0)); }

                uint8_t unknown000[0x30];
                MemoryHeap* pHeap;
            };

            // src: PDB 1.10.155 (GetAllocator)
            class StyledText
            {
                friend class DocView;

            protected:
                Allocator* GetAllocator() const;
            };

            // src: PDB 1.10.155 (slots)
            class CompositionStringBase
            {
            public:
                virtual ~CompositionStringBase();
                virtual void unknown008();
                virtual void unknown010();
                virtual const wchar_t* GetText() const = 0;
            };

            // src: PDB 1.10.155 (members, GetText, GetStartIndex, GetLength)
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    wchar_t* ToWStr() const { return pText; }

                    wchar_t* pText;
                    uint8_t unknown008[0x10];
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                unsigned __int64 GetStartIndex() const { return StartIndex; }
                unsigned __int64 GetLength() const;

                TextBuffer Text;
                uint8_t unknown018[0x20];
                unsigned __int64 StartIndex;
            };

            // src: PDB 1.10.155 (members, DocumentText, DocumentListener, GetAllocator)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                };

                class DocumentListener
                {
                public:
                    // 1: the listener formats lines itself
                    bool DoesHandleLineFormat() const { return (HandlersMask & 1) != 0; }

                    uint8_t unknown000[0x10];
                    unsigned char HandlersMask;
                };

                Allocator* GetAllocator() { return pDocument->GetAllocator(); }

                uint8_t unknown000[0x10];
                Ptr<DocumentText> pDocument;
                uint8_t unknown018[0x8];
                Ptr<DocumentListener> pDocumentListener;
            };

            // src: PDB 1.10.155 (members)
            class GFxLineCursor
            {
            public:
                uint8_t unknown000[0x28];
                Ptr<CompositionStringBase> pComposStr;
                unsigned __int64 ComposStrPosition;
                unsigned __int64 ComposStrLength;
                uint8_t unknown040[0x120];
            };

            // src: PDB 1.10.155 (members, InitCustomWordWrapping)
            class ParagraphFormatter
            {
            public:
                void InitCustomWordWrapping();

                DocView* pDocView;
                const Paragraph* pParagraph;
                uint8_t unknown010[0x10];
                GFxLineCursor LineCursor;
                uint8_t unknown180[0x46c];
                bool HasLineFormatHandler;
                wchar_t TextBufForCustomFormat[256];
                wchar_t* pTextBufForCustomFormat;
                unsigned __int64 TextBufLen;
            };

            void ParagraphFormatter::InitCustomWordWrapping()
            {
                HasLineFormatHandler = (pDocView->pDocumentListener && pDocView->pDocumentListener->DoesHandleLineFormat());
                pTextBufForCustomFormat = 0;

                // the line format handler gets the paragraph's text with the composition string put in
                if (HasLineFormatHandler)
                {
                    unsigned __int64 size = pParagraph->GetLength();
                    bool composing = (LineCursor.ComposStrPosition >= pParagraph->GetStartIndex() &&
                                      LineCursor.ComposStrPosition <= pParagraph->GetStartIndex() + pParagraph->GetLength());
                    if (composing)
                    {
                        size = pParagraph->GetLength() + LineCursor.ComposStrLength;
                    }

                    // the formatter's own buffer when the text fits, a heap one otherwise
                    wchar_t* buffer;
                    if (size < sizeof(TextBufForCustomFormat) / sizeof(TextBufForCustomFormat[0]))
                    {
                        buffer = TextBufForCustomFormat;
                    }
                    else
                    {
                        buffer = pDocView->GetAllocator()->AllocText(size + 1);
                    }

                    const wchar_t* text = pParagraph->GetText();
                    if (composing && LineCursor.ComposStrLength > 0)
                    {
                        unsigned __int64 offset = LineCursor.ComposStrPosition - pParagraph->GetStartIndex();
                        memcpy(buffer, text, offset * sizeof(wchar_t));
                        text += offset;
                        memcpy(buffer + offset, LineCursor.pComposStr->GetText(), LineCursor.ComposStrLength * sizeof(wchar_t));
                        memcpy(buffer + offset + LineCursor.ComposStrLength, text, (pParagraph->GetLength() - offset) * sizeof(wchar_t));
                    }
                    else
                    {
                        memcpy(buffer, text, size * sizeof(wchar_t));
                    }
                    buffer[size] = 0;
                    pTextBufForCustomFormat = buffer;
                    TextBufLen = size;
                }
            }
        }
    }
}
}   // namespace f4m_14228b470

// @f4 0x14228b970
// Scaleform::Render::Text::ImageSubstCmp::InsLess   text_docview.cpp:103
namespace f4m_14228b980 {
struct FixedWStr {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct WStrRef {
    const unsigned short* pStr; // +0x00
    unsigned __int64 Len;       // +0x08
};

static inline int CompareWStr(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2 && len1)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int LessWStr_14228b980(const FixedWStr& a, const WStrRef& b) {
    return (-CompareWStr(b.pStr, b.Len, a.Data, a.Len)) < 0;
}
}   // namespace f4m_14228b980

// @f4 0x14228bbb0
// Scaleform::Render::Text::WordWrapHelper::IsAsianChar   text_wwhelper.h:56
namespace f4m_14228bbc0 {
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class WordWrapHelper
			{
			public:
				enum { WWT_NoHangulWrap = 4 };
				static bool IsAsianChar(unsigned wwMode, wchar_t c);

			private:
				static bool InRange(wchar_t c, wchar_t lo, wchar_t hi) { return static_cast<wchar_t>(c - lo) <= static_cast<wchar_t>(hi - lo); }
			};

			// src: PC_PDB_2019 0x14228bbc0
			bool WordWrapHelper::IsAsianChar(unsigned wwMode, wchar_t c)
			{
				if (wwMode & WWT_NoHangulWrap) {
					if (InRange(c, 0x1100, 0x11FF) || InRange(c, 0x3130, 0x318F) || InRange(c, 0xAC00, 0xD7A3))
						return false;
				}
				return InRange(c, 0x1100, 0x11FF) || InRange(c, 0x3000, 0xD7AF) || InRange(c, 0xF900, 0xFAFF) || InRange(c, 0xFF00, 0xFFDC);
			}
		}
	}
}
}   // namespace f4m_14228bbc0

// @f4 0x14228bd10
// Scaleform::Render::Text::GFxLineCursor::IsFinished   text_docview.cpp:900
namespace f4m_14228bd20 {
struct Target_14228bd20
{
    uint8_t unk00[0xa0];
    void* unkA0;                      
    uint64_t unkA8;                   
    uint8_t unkB0[0x12c - 0xb0];
    int32_t unk12C;                   
    uint8_t unk130[0x150 - 0x130];
    uint8_t unk150;                   
};

bool Text_GFxLineCursor_IsFinished(Target_14228bd20* target)
{
    if (target->unk150 == 0)
    {
        void* block = target->unkA0;
        if (block != 0)
        {
            void* end = *(void**)((char*)block + 8);
            if (target->unkA8 < (uint64_t)end)
                return false;
        }

        return true;
    }

    if (target->unk12C < 0)
        return true;

    return false;
}
}   // namespace f4m_14228bd20

// @f4 0x14228bdb0
// Scaleform::Render::Text::RightToLeftIterator::IsFinished   text_docview.cpp:749
namespace f4m_14228bdc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x24];
    int m24; // +0x24
};


bool Text_RightToLeftIterator_IsFinished(Object* apArg1)
{
    return (apArg1->m24 < 0);
}
}   // namespace f4m_14228bdc0

// @f4 0x14228bdc0
// Scaleform::Render::Text::GFxLineCursor::IsInsideComposStr   text_docview.cpp:950
namespace f4m_14228bdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    uint8_t pad48[0x8];
    Object3* m50;
    uint8_t pad58[0x18];
    unsigned char m70;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    virtual void* vf2();
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38;
};

struct Object4
{
    uint8_t pad0[0x8];
    __int64 m8;
};

Object4* Paragraph_CharactersIterator_op_times(void*);

bool Text_GFxLineCursor_IsInsideComposStr(Object* apArg1)
{
    if (apArg1->m28 != 0)
    {
        if (apArg1->m28->vf2() != 0)
        {
            Object4* value = Paragraph_CharactersIterator_op_times(&apArg1->m70);
            void* rbx = (uint8_t*)apArg1->m50->m38 + value->m8;
            if ((void*)rbx >= (void*)apArg1->m28->vf1())
            {
                if ((void*)apArg1->m40 < (void*)apArg1->m28->vf2())
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_14228bdd0

// @f4 0x14228be60
// Scaleform::Render::Text::WordWrapHelper::IsLineBreakOpportunityAt   text_wwhelper.h:95
namespace f4m_14228be70 {
// Deciding whether a line may break between two characters: after white space, around Asian characters or after a
// hyphen, unless the next character is white space or the characters forbid starting or ending a line.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

namespace Render { namespace Text {

class WordWrapHelper
{
public:
    enum
    {
        Cannot_Start_Line = 1,
        Cannot_End_Line = 2
    };

    static bool IsAsianChar(unsigned wwMode, wchar_t c);
    static bool FindCharWithFlags(unsigned wwMode, wchar_t c, unsigned charBreakFlags);
    static bool IsLineBreakOpportunityAt(unsigned wwMode, wchar_t prevChar, wchar_t curChar);
};

// src: PC_PDB_2019 0x14228be70
bool WordWrapHelper::IsLineBreakOpportunityAt(unsigned wwMode, wchar_t prevChar, wchar_t curChar)
{
    if (prevChar == 0)
        return false;
    return (SFiswspace(prevChar) || IsAsianChar(wwMode, curChar) || IsAsianChar(wwMode, prevChar) || prevChar == '-') &&
           !SFiswspace(curChar) && !FindCharWithFlags(wwMode, curChar, Cannot_Start_Line) &&
           !FindCharWithFlags(wwMode, prevChar, Cannot_End_Line);
}

}}
}
}   // namespace f4m_14228be70

// @f4 0x14228bfd0
// Scaleform::Render::Text::WordWrapHelper::IsNonStartingChar   text_wwhelper.h:72
namespace f4m_14228bfe0 {
extern "C" const unsigned short Scaleform_UnicodeSpaceBits[];

namespace Scaleform {
static int IsSpaceCharacter(wchar_t character)
{
    const unsigned page = Scaleform_UnicodeSpaceBits[character >> 8];
    if (!page)
        return 0;
    if (page == 1)
        return 1;
    const unsigned bits = Scaleform_UnicodeSpaceBits[page + ((character >> 4) & 15)];
    return (bits & (1u << (character & 15))) != 0;
}
namespace Render { namespace Text {
class WordWrapHelper {
public:
    static bool FindCharWithFlags(unsigned mode, wchar_t character, unsigned flags);
    static bool IsNonStartingChar(unsigned mode, wchar_t character);
};

// src: PC_PDB_2019 0x14228bfe0
bool WordWrapHelper::IsNonStartingChar(unsigned mode, wchar_t character)
{
    return IsSpaceCharacter(character) || FindCharWithFlags(mode, character, 1);
}
}}}
}   // namespace f4m_14228bfe0

// @f4 0x14228c6a0
// Scaleform::Render::Text::ImageSubstCmp::Less   text_docview.cpp:107
namespace f4m_14228c6b0 {
struct FixedWStr {
    unsigned short Data[24]; // +0x00
    unsigned char Len;       // +0x30
};

struct WStrRef {
    const unsigned short* pStr; // +0x00
    unsigned __int64 Len;       // +0x08
};

static inline int CompareWStr2(const unsigned short* s1, unsigned __int64 len1, const unsigned short* s2, unsigned __int64 len2) {
    if (len1) {
        int ilen2 = static_cast<int>(len2);
        int ilen1 = static_cast<int>(len1);
        unsigned int c1, c2;
        do {
            c1 = *s1++;
            c2 = *s2++;
            --len1;
        } while (len1 && c1 && c1 == c2 && --len2);
        if (c1 == c2 && len2)
            return ilen1 - ilen2;
        return static_cast<int>(c1) - static_cast<int>(c2);
    }
    return -static_cast<int>(len2);
}

int LessWStr_14228c6b0(const FixedWStr& a, const WStrRef& b) {
    return (-CompareWStr2(b.pStr, b.Len, a.Data, a.Len)) < 0;
}
}   // namespace f4m_14228c6b0

// @f4 0x14228c7e0
// Scaleform::Render::Text::DocView::OnDocumentParagraphRemoving   text_docview.cpp:627
namespace f4m_14228c7f0 {
namespace Scaleform { namespace Render { namespace Text {

struct Paragraph
{
    char pad[0x40];
    uint32_t UniqueId;
};

struct Line
{
    uint32_t Flags;
    uint32_t ParagraphId;
    uint32_t Invalid;
    char pad[0x10];
    uint32_t ParaId2;
    bool IsData() const { return (Flags >> 31) & 1; }
    uint32_t GetParagraphId() const { return IsData() ? ParagraphId : ParaId2; }
    void Invalidate() { if (IsData()) Invalid |= 0xffffff; else Invalid = 0xffffffff; }
};

struct LineBuffer
{
    Line** Lines;
    uint64_t Size;
    struct Iterator
    {
        LineBuffer* pBuf;
        unsigned Index;
        Iterator(LineBuffer* b) : pBuf(b), Index(0) {}
        bool IsFinished() const { return !pBuf || (uint64_t)Index >= pBuf->Size || (int)Index < 0; }
        Line* GetLine() const { return pBuf->Lines[Index]; }
        void Next() { if ((uint64_t)Index < pBuf->Size) ++Index; }
    };
};

class DocView
{
public:
    char pad[0x48];
    LineBuffer mLineBuffer;
    char pad2[0x14b - 0x60];
    uint8_t RTFlags;
    virtual void OnDocumentParagraphRemoving(const Paragraph& para);
};

// src: PC_PDB_2019 0x14228c7f0
void DocView::OnDocumentParagraphRemoving(const Paragraph& para)
{
    LineBuffer::Iterator it(&mLineBuffer);
    bool found = false;
    while (!it.IsFinished())
    {
        Line* line = it.GetLine();
        if (para.UniqueId == line->GetParagraphId())
        {
            found = true;
            line->Invalidate();
        }
        else if (found)
            break;
        it.Next();
    }
    RTFlags |= 1;
}

}}}
}   // namespace f4m_14228c7f0

// @f4 0x14228d010
// Scaleform::Render::Text::DocView::SetAutoSizeX   text_docview.cpp:2847
namespace f4m_14228d020 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

void Text_DocView_SetAutoSizeX(uint8_t* object)
{
    uint8_t flags = object[0x148];
    if ((flags & 1) == 0)
    {
        object[0x148] = flags | 1;
        object[0x14b] |= 2;
    }
}
}   // namespace f4m_14228d020

// @f4 0x14228d030
// Scaleform::Render::Text::DocView::SetAutoSizeY   text_docview.cpp:2856
namespace f4m_14228d040 {
struct Object_14228d040 {
    char pad00[0x148];
    uint8_t flags148;   
    char pad149[0x14b - 0x149];
    uint8_t flags14b;   
};

void Text_DocView_SetAutoSizeY(Object_14228d040* object)
{
    if ((object->flags148 & 2) == 0) {
        object->flags148 |= 2;
        object->flags14b |= 2;
    }
}
}   // namespace f4m_14228d040

// @f4 0x14228d0b0
// Scaleform::Render::GlyphParam::SetBitmapFont   render_glyphparam.h:144
namespace f4m_14228d0c0 {
namespace Scaleform { namespace Render {

struct FontCacheHandle;

struct GlyphParam
{
    FontCacheHandle* pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;

    void SetBitmapFont(bool f);
};

// src: PC_PDB_2019 0x14228d0c0
void GlyphParam::SetBitmapFont(bool f)
{
    if (f)
    {
        struct { unsigned short bits : 16; } v;
        v.bits = Flags;
        v.bits = (unsigned short)(v.bits & 0xfff9);
        v.bits = (unsigned short)(v.bits | 0x101);
        Flags = (unsigned short)v.bits;
    }
    else
    {
        Flags &= 0xfeff;
    }
}

}}
}   // namespace f4m_14228d0c0

// @f4 0x14228d850
// Scaleform::Render::Text::DocView::SetSelection   text_docview.cpp:3425
namespace f4m_14228d860 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object5* m28;
    uint8_t pad30[0x8];
    void* m38;
    void* m40;
    uint8_t pad48[0x103];
    unsigned char m14b;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object3* vf14(void*, int, void*);
};

struct Object3
{
    uint8_t pad0[0x38];
    unsigned int m38;
    unsigned int m3c;
    unsigned short m40;
};

struct Object4
{
    void* m0;
    void* m8;
};

struct Object5
{
    uint8_t pad0[0x30];
    unsigned short m30;
};

extern Object2* Scaleform_Memory_pGlobalHeap;
Object4* Text_DocView_GetSelectionHighlighterDesc(Object*);
Object3* Text_Highlighter_ctor(Object3*);

void Text_DocView_SetSelection(Object* apArg1, void* apArg2, void* apArg3, bool highlightSelection)
{
    int tmp;
    apArg1->m38 = apArg2;
    apArg1->m40 = apArg3;
    if (highlightSelection)
    {
        if (apArg1->m28 == 0)
        {
            tmp = 0x4a;
            Object3* result = Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0 + 0x48, &tmp);
            Object3* value4;
            if (result != 0)
            {
                Text_Highlighter_ctor(result);
                result->m38 = 0xbf800000;
                result->m3c = 0xbf800000;
                result->m40 = 0;
                value4 = result;
            }
            else
            {
                value4 = 0;
            }
            apArg1->m28 = (Object5*)value4;
        }
        if (apArg3 < apArg2)
        {
            void* value = apArg3;
            apArg3 = apArg2;
            apArg2 = value;
        }
        if ((apArg1->m14b & 0x40) == 0)
        {
            if (apArg1->m28 == 0)
            {
                tmp = 0x4a;
                Object3* result3 = Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0x48, &tmp);
                Object3* value10;
                if (result3 != 0)
                {
                    Text_Highlighter_ctor(result3);
                    result3->m38 = 0xbf800000;
                    result3->m3c = 0xbf800000;
                    result3->m40 = 0;
                    value10 = result3;
                }
                else
                {
                    value10 = 0;
                }
                apArg1->m28 = (Object5*)value10;
            }
            Object4* result5 = Text_DocView_GetSelectionHighlighterDesc(apArg1);
            uint64_t length = (uint8_t*)apArg3 - (uint8_t*)apArg2;
            if (result5->m0 != apArg2 || result5->m8 != (void*)length)
            {
                result5->m0 = apArg2;
                result5->m8 = (void*)length;
                apArg1->m28->m30 = 0;
            }
        }
    }
}
}   // namespace f4m_14228d860

// @f4 0x14228d980
// Scaleform::Render::Text::DocView::SetSelectionBackgroundColor   text_docview.cpp:3474
namespace f4m_14228d990 {
extern "C" void* Text_Highlighter_ctor(void* p);

namespace Scaleform
{
struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo& info);
};

namespace Render
{
struct Color
{
    struct Rgb32
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    };

    union
    {
        Rgb32 Channels;
        uint32_t Raw;
    };

    Color& operator=(const Color& other)
    {
        Raw = other.Raw;
        return *this;
    }
    explicit Color(uint32_t packed) : Raw(packed) {}
    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    uint32_t ToColor32() const { return Raw; }
};

namespace Text
{
struct HighlightInfo
{
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    uint8_t Flags;
    enum { BackgroundColorFlag = 8 };

    Color GetBackgroundColor() const
    {
        return (Flags & BackgroundColorFlag) ? BackgroundColor : Color(0, 0, 0, 0);
    }
    void SetBackgroundColor(unsigned long value)
    {
        Flags |= BackgroundColorFlag;
        BackgroundColor = Color(value);
    }
};

struct HighlightDesc
{
    uint8_t pad00[0x2c];
    HighlightInfo Info;
};

struct __declspec(align(8)) Highlighter
{
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
    uint8_t pad32[6];

    Highlighter() { Text_Highlighter_ctor(this); }
    void Invalidate()
    {
        Valid = false;
        HasUnderline = 0;
    }
};

class DocView
{
public:
    struct __declspec(align(8)) HighlightDescLoc
    {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc()
        {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad30[0x11b];
    uint8_t RTFlags;

    void SetSelectionBackgroundColor(unsigned long color);
};
}
}
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14228d990
void Scaleform::Render::Text::DocView::SetSelectionBackgroundColor(unsigned long color)
{
    if ((RTFlags & 0x40) != 0)
        return;

    if (pHighlight == 0)
    {
        AllocInfo info(0x4a);
        HighlightDescLoc* mem = (HighlightDescLoc*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        HighlightDescLoc* highlight;
        if (mem != 0)
        {
            Text_Highlighter_ctor(mem);
            mem->HScrollOffset = -1.0f;
            mem->FormatCounter = 0;
            mem->VScrollOffset = -1.0f;
            highlight = mem;
        }
        else
        {
            highlight = 0;
        }
        pHighlight = highlight;
    }

    HighlightDesc* desc = GetSelectionHighlighterDesc();
    HighlightInfo& info = desc->Info;
    if (info.GetBackgroundColor().ToColor32() != color)
    {
        info.SetBackgroundColor(color);
        pHighlight->HighlightManager.Invalidate();
    }
}
}   // namespace f4m_14228d990

// @f4 0x14228da50
// Scaleform::Render::Text::DocView::SetSelectionTextColor   text_docview.cpp:3487
namespace f4m_14228da60 {
extern "C" void* Text_Highlighter_ctor(void* p);

namespace Scaleform
{
struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo& info);
};

namespace Render
{
struct Color
{
    struct Rgb32
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    };

    union
    {
        Rgb32 Channels;
        uint32_t Raw;
    };

    Color& operator=(const Color& other)
    {
        Raw = other.Raw;
        return *this;
    }
    explicit Color(uint32_t packed) : Raw(packed) {}
    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    uint32_t ToColor32() const { return Raw; }
};

namespace Text
{
struct HighlightInfo
{
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    uint8_t Flags;
    enum { TextColorFlag = 0x10 };

    Color GetTextColor() const
    {
        return (Flags & TextColorFlag) ? TextColor : Color(0, 0, 0, 0);
    }
    void SetTextColor(unsigned long value)
    {
        Flags |= TextColorFlag;
        TextColor = Color(value);
    }
};

struct HighlightDesc
{
    uint8_t pad00[0x2c];
    HighlightInfo Info;
};

struct __declspec(align(8)) Highlighter
{
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
    uint8_t pad32[6];

    Highlighter() { Text_Highlighter_ctor(this); }
    void Invalidate()
    {
        Valid = false;
        HasUnderline = 0;
    }
};

class DocView
{
public:
    struct __declspec(align(8)) HighlightDescLoc
    {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc()
        {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad30[0x11b];
    uint8_t RTFlags;

    void SetSelectionTextColor(unsigned long color);
};
}
}
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x14228da60
void Scaleform::Render::Text::DocView::SetSelectionTextColor(unsigned long color)
{
    if ((RTFlags & 0x40) != 0)
        return;

    if (pHighlight == 0)
    {
        AllocInfo info(0x4a);
        HighlightDescLoc* mem = (HighlightDescLoc*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        HighlightDescLoc* highlight;
        if (mem != 0)
        {
            Text_Highlighter_ctor(mem);
            mem->HScrollOffset = -1.0f;
            mem->FormatCounter = 0;
            mem->VScrollOffset = -1.0f;
            highlight = mem;
        }
        else
        {
            highlight = 0;
        }
        pHighlight = highlight;
    }

    HighlightDesc* desc = GetSelectionHighlighterDesc();
    HighlightInfo& info = desc->Info;
    if (info.GetTextColor().ToColor32() != color)
    {
        info.SetTextColor(color);
        pHighlight->HighlightManager.Invalidate();
    }
}
}   // namespace f4m_14228da60

// @f4 0x14228dfa0
// Scaleform::Render::Text::DocView::SetWordWrap   text_docview.cpp:2865
namespace f4m_14228dfb0 {
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class DocView
			{
			public:
				enum { Flags_WordWrap = 0x08 };
				enum { RTFlags_ReformatReq = 0x02 };

				void SetWordWrap();
				bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
				void SetReformatReq() { RTFlags |= RTFlags_ReformatReq; }

				uint8_t unk000[0x148];
				uint8_t Flags;     // 148
				uint8_t unk149[2];
				uint8_t RTFlags;   // 14B
			};

			// src: PC_PDB_2019 0x14228dfb0
			void DocView::SetWordWrap()
			{
				if (!IsWordWrap()) {
					Flags |= Flags_WordWrap;
					SetReformatReq();
				}
			}
		}
	}
}
}   // namespace f4m_14228dfb0

// @f4 0x14228dfd0
// Scaleform::Render::Text::ImageSubstCmp::StrCompare   text_docview.cpp:83
namespace f4m_14228dfe0 {
namespace Scaleform {
namespace Render {
namespace Text {

struct ImageSubstCmp {
    static int StrCompare(const wchar_t* dst, unsigned __int64 dstlen, const wchar_t* src,
                          unsigned __int64 srclen, bool insertion);
};

}
}
}

// src: PC_PDB_2019 0x14228dfe0
int Scaleform::Render::Text::ImageSubstCmp::StrCompare(const wchar_t* dst, unsigned __int64 dstlen,
                                                       const wchar_t* src, unsigned __int64 srclen,
                                                       bool insertion)
{
    if (dstlen != 0)
    {
        int dstDiff = (int)dstlen;
        int srcDiff = (int)srclen;
        int a = 0, b = 0;

        do
        {
            a = *dst++;
            b = *src++;
            if (--dstlen == 0 || a == 0)
                break;
            if (a != b)
                return a - b;
        } while (--srclen != 0);

        if (a != b)
            return a - b;
        if (srclen == 0 || (insertion && dstlen == 0))
            return a - b;
        return dstDiff - srcDiff;
    }
    return -(int)srclen;
}
}   // namespace f4m_14228dfe0

// @f4 0x14228e090
// Scaleform::Render::Text::GFxLineCursor::TrackFontParams   text_docview.cpp:1033
namespace f4m_14228e0a0 {
extern const float DAT_142ee0198;  // default ascent (960)
extern const float DAT_142c4b1c4;  // default descent (64)

namespace Scaleform
{
	namespace Alg { template <class T> inline T Max(T a, T b) { return (a > b) ? a : b; } }

	namespace Render
	{
		class Font
		{
		public:
			float GetAscent() const { return Ascent != 0 ? Ascent : DAT_142ee0198; }
			float GetDescent() const { return Descent != 0 ? Descent : DAT_142c4b1c4; }
			float GetLeading() const { return Leading; }
			uint8_t unk00[0x10];
			float Ascent;   // 10
			float Descent;  // 14
			float Leading;  // 18
		};

		namespace Text
		{
			class GFxLineCursor
			{
			public:
				void TrackFontParams(Font* pfont, float scale);
				uint8_t unk00[0x64];
				float MaxFontAscent;   // 64
				float MaxFontDescent;  // 68
				float MaxFontLeading;  // 6C
			};

			// src: PC_PDB_2019 0x14228e0a0
			void GFxLineCursor::TrackFontParams(Font* pfont, float scale)
			{
				float ascent = pfont->Ascent;
				float descent = pfont->Descent;
				if (ascent == 0)
					ascent = DAT_142ee0198;
				if (descent == 0)
					descent = DAT_142c4b1c4;
				MaxFontAscent = Alg::Max(MaxFontAscent, ascent * scale);
				MaxFontDescent = Alg::Max(MaxFontDescent, descent * scale);
				MaxFontLeading = Alg::Max(MaxFontLeading, pfont->GetLeading() * scale);
			}
		}
	}
}
}   // namespace f4m_14228e0a0

// @f4 0x14228e4e0
// Scaleform::Render::Text::DocView::UpdateHighlight   text_docview.cpp:3389
namespace f4m_14228e4f0 {
struct Object2
{
    uint8_t pad0[0x30];
    uint8_t m30;    // +0x30
    uint8_t m31;    // +0x31
};

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;    // +0x28
    uint8_t pad30[0x11b];
    uint8_t m14b;    // +0x14b
};

void Text_DocView_UpdateHighlight(Object* apArg1)
{
    Object2* obj2 = apArg1->m28;
    if (obj2 != nullptr && (apArg1->m14b & 0x40) == 0)
    {
        obj2->m30 = 0;
        obj2->m31 = 0;
    }
}
}   // namespace f4m_14228e4f0
