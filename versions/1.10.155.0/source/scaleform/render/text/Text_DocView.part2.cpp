#include "f4_common.h"
#include <new>
#include <windows.h>
#include <stddef.h>

// @f4 0x142281f00
// Scaleform::Render::Text::DocView::DocView   text_docview.cpp:46
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142281f10 {
#define SF_NOVTABLE __declspec(novtable)

// Render::Text::DocView vftable
extern const void* const DAT_142ee00f0[];
// Render::Text::TextFilter vftable
extern const void* const DAT_142ee00a8[];
// Render::Text::DocView::DocumentText vftable
extern const void* const DAT_142ee00b8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
        explicit RefCountImpl(const void* const* vt) : RefCountImplCore(vt) {}
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    class SF_NOVTABLE RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        explicit RefCountNTSImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountNTSImplCore();

        int RefCount;
    };

    class SF_NOVTABLE RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
        explicit RefCountNTSImpl(const void* const* vt) : RefCountNTSImplCore(vt) {}
        void Release() const;
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountImpl, StatType>(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
        explicit RefCountBaseNTS(const void* const* vt) : RefCountBaseStatImpl<RefCountNTSImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    class Log : public RefCountVImpl
    {
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}

            T x, y;
        };

        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            T Width, Height;
        };

        template <class T>
        class __declspec(align(16)) RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            void SetRect(T l, T t, const Size<T>& sz) { this->x1 = l; this->y1 = t; this->x2 = l + sz.Width; this->y2 = t + sz.Height; }
        };

        class Color
        {
        public:
            struct Rgb32
            {
                UByte Blue, Green, Red, Alpha;
            };

            Color() {}
            void SetRGBA(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        struct BlurFilterParams
        {
            BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(0.0f, 0.0f), Strength(1.0f)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned Mode;
            unsigned Passes;
            float BlurX, BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        namespace Text
        {
            class Allocator;
            class FontManagerBase : public RefCountVImpl
            {
            };
            class EditorKitBase;

            struct SF_NOVTABLE TextFilter : public RefCountBaseNTS<TextFilter, 74>
            {
                __forceinline TextFilter() : RefCountBaseNTS<TextFilter, 74>(DAT_142ee00a8)
                {
                    SetDefaultShadow();
                }

                void SetDefaultShadow();

                float BlurX, BlurY, BlurStrength;
                BlurFilterParams ShadowParams;
                unsigned ShadowFlags;
                float ShadowAngle, ShadowDistance;
                UByte ShadowAlpha;
            };

            class __declspec(align(16)) LineBuffer
            {
            public:
                LineBuffer();

                char Data[96];
            };

            template <class T>
            class CachedPrimValue
            {
            public:
                CachedPrimValue() : FormatCounter(0) {}

                T Value;
                UInt16 FormatCounter;
            };

            class SF_NOVTABLE StyledText : public RefCountBaseNTS<StyledText, 74>
            {
            public:
                StyledText(Allocator* pallocator);

                char Data[56];
            };

            class SF_NOVTABLE DocView : public RefCountBase<DocView, 74>
            {
            public:
                class SF_NOVTABLE DocumentText : public StyledText
                {
                public:
                    DocumentText(DocView* pdocument, Allocator* pallocator) : StyledText(pallocator), pDocument(pdocument)
                    {
                        *reinterpret_cast<const void* const**>(this) = DAT_142ee00b8;
                    }

                    static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(74)); }
                    static void operator delete(void* p, const void* paddr);

                    DocView* pDocument;
                };
                class DocumentListener;
                struct HighlightDescLoc;
                class ImageSubstitutor;

                DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog);

                Ptr<DocumentText> pDocument;
                Ptr<FontManagerBase> pFontManager;
                Ptr<DocumentListener> pDocumentListener;
                HighlightDescLoc* pHighlight;
                ImageSubstitutor* pImageSubstitutor;
                UPInt BeginSelection;
                UPInt EndSelection;
                LineBuffer mLineBuffer;
                Rect<float> ViewRect;
                unsigned TextWidth;
                unsigned TextHeight;
                unsigned MaxLength;
                CachedPrimValue<unsigned> MaxVScroll;
                Ptr<EditorKitBase> pEditorKit;
                TextFilter Filter;
                Ptr<Log> pLog;
                unsigned long BorderColor;
                unsigned long BackgroundColor;
                UInt16 FormatCounter;
                UInt16 FontScaleFactor;
                float Outline;
                UByte Flags;
                UByte AlignProps;
                UByte FlagsEx;
                UByte RTFlags;
            };

            // src: PC_PDB_2019 0x142281f10
            DocView::DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog)
                : RefCountBase<DocView, 74>(DAT_142ee00f0), pFontManager(pfontMgr), pHighlight(0), pLog(plog), BorderColor(0), BackgroundColor(0)
            {
                pDocument = *new (this) DocumentText(this, pallocator);
                AlignProps &= 0xC0;
                FlagsEx = 0;
                RTFlags = 0;
                Flags = 0;
                FormatCounter = 1;
                FontScaleFactor = 20;
                Outline = 0;
                BeginSelection = EndSelection = ~UPInt(0);
                ViewRect.SetRect(0, 0, Size<float>(0, 0));
                RTFlags &= ~4;
                Flags |= 0x80;
                pImageSubstitutor = 0;
                MaxLength = 0;
                Filter.SetDefaultShadow();
                TextWidth = 0;
                TextHeight = 0;
            }
        }
    }
}
}   // namespace f4m_142281f10
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142283570
// Scaleform::Render::Text::GFxLineCursor::operator*   text_docview.cpp:967
namespace f4m_142283580 {
// src: PC_PDB_2019 0x142283580 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (struct template NewOverrideBase: the class operator delete frees through the global heap)
    template <int StatId>
    struct NewOverrideBase
    {
        static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->unknown060(p); }
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; the assignment from a reference takes no new reference)
    // The library declares its Ptr members forced inline (its inline macro); the assignment is written with the plain MSVC keyword here.
    template <class T>
    class Ptr
    {
    public:
        __forceinline Ptr& operator=(const T& src)
        {
            if (pObject)
                pObject->Release();
            pObject = const_cast<T*>(&src);
            return *this;
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;

            // src: PDB 1.10.155 (class Allocator: AllocateTextFormat stays in the library)
            class Allocator
            {
            public:
                TextFormat* AllocateTextFormat(const TextFormat& srcfmt);
            };

            // src: PDB 1.10.155 (class TextFormat: size 0x50; the allocator and the reference count lead, the rest is a gap named by offset)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();
                TextFormat Merge(const TextFormat& fmt) const;

                void Release() { if (--RefCount == 0) delete this; }

                Allocator* pAllocator;
                unsigned RefCount;
                size_t unknown010;
                size_t unknown018;
                size_t unknown020;
                size_t unknown028;
                size_t unknown030;
                size_t unknown038;
                size_t unknown040;
                size_t unknown048;
            };

            // src: PDB 1.10.155 (class CompositionStringBase: the slots used here carry the library's names, the destructor leads)
            class CompositionStringBase
            {
            public:
                virtual ~CompositionStringBase();
                virtual size_t GetPosition() const = 0;
                virtual size_t GetLength() const = 0;
                virtual const wchar_t* GetText() const = 0;
                virtual TextFormat* GetTextFormat(size_t pos) = 0;
                virtual Allocator* GetAllocator() const = 0;

                unsigned RefCount;
            };

            class Paragraph
            {
            public:
                // src: PDB 1.10.155 (struct CharacterInfo: size 0x18; the copy assignment stays in the library)
                struct CharacterInfo
                {
                    CharacterInfo& operator=(const CharacterInfo& src);

                    Ptr<TextFormat> pFormat;
                    size_t Index;
                    wchar_t Character;
                };

                // src: PDB 1.10.155 (class CharactersIterator: size 0x40, only the dereference is used)
                class CharactersIterator
                {
                public:
                    CharacterInfo& operator*();
                    CharacterInfo* operator->() { return &(**this); }

                    unsigned char unknown000[0x40];
                };

                size_t GetStartIndex() const { return StartIndex; }

                unsigned char unknown000[0x38];
                size_t StartIndex;
            };

            // src: PDB 1.10.155 (class RightToLeftIterator: size 0x48, only the dereference is used)
            class RightToLeftIterator
            {
            public:
                Paragraph::CharacterInfo& operator*();

                unsigned char unknown000[0x48];
            };

            // src: PDB 1.10.155 (class DocView: only the flag byte at +0x148)
            class DocView
            {
            public:
                enum DocFlags
                {
                    Flags_PasswordMode = 0x10
                };

                bool IsPasswordMode() const { return (Flags & Flags_PasswordMode) != 0; }

                unsigned char unknown000[0x148];
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (class GFxLineCursor: size 0x160, the members used here; the gaps are named by offset)
            class GFxLineCursor
            {
            public:
                bool IsRightToLeft() const { return RightToLeft; }

                const Paragraph::CharacterInfo& operator*();

                unsigned char unknown000[0x28];
                Ptr<CompositionStringBase> pComposStr;      // +0x28
                unsigned char unknown030[0x10];
                size_t ComposStrCurPos;                     // +0x40
                DocView* pDocView;                          // +0x48
                const Paragraph* pParagraph;                // +0x50
                unsigned char unknown058[0x18];
                Paragraph::CharactersIterator CharIter;     // +0x70
                Paragraph::CharacterInfo CharInfoHolder;    // +0xb0
                unsigned char unknown0c8[0x40];
                RightToLeftIterator RLCharIter;             // +0x108
                bool RightToLeft;                           // +0x150
            };

            const Paragraph::CharacterInfo& GFxLineCursor::operator*()
            {
                CharInfoHolder.Index = CharIter->Index;
                if (pComposStr && pComposStr->GetLength() > 0)
                {
                    size_t curTextPos = CharInfoHolder.Index + pParagraph->GetStartIndex();
                    if (curTextPos >= pComposStr->GetPosition())
                    {
                        if (curTextPos == pComposStr->GetPosition() && ComposStrCurPos < pComposStr->GetLength())
                        {
                            CharInfoHolder.Index = CharIter->Index + ComposStrCurPos;
                            CharInfoHolder.Character = pComposStr->GetText()[ComposStrCurPos];
                            CharInfoHolder.pFormat = *pComposStr->GetAllocator()->AllocateTextFormat(
                                CharIter->pFormat->Merge(*pComposStr->GetTextFormat(ComposStrCurPos)));
                            return CharInfoHolder;
                        }
                        else
                        {
                            CharInfoHolder.Index = CharIter->Index + pComposStr->GetLength();
                        }
                    }
                }

                if (!IsRightToLeft())
                {
                    CharInfoHolder = *CharIter;
                    if (pDocView->IsPasswordMode() && CharInfoHolder.Character != '\0')
                        CharInfoHolder.Character = '*';
                }
                else
                {
                    CharInfoHolder = *RLCharIter;
                    if (pDocView->IsPasswordMode() && CharInfoHolder.Character != '\0')
                        CharInfoHolder.Character = '*';
                }

                return CharInfoHolder;
            }
        }
    }
}
}   // namespace f4m_142283580

// @f4 0x142284aa0
// Scaleform::Render::Text::DocView::CreateHighlighterManager   text_docview.cpp:3368
namespace f4m_142284ab0 {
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

namespace Render {
namespace Text {
class __declspec(align(8)) Highlighter {
public:
    Highlighter();
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
};

class DocView {
public:
    struct HighlightDescLoc {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc() {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    Highlighter* CreateHighlighterManager();
};
}
}
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x142284ab0
Scaleform::Render::Text::Highlighter* Scaleform::Render::Text::DocView::CreateHighlighterManager()
{
    if (!pHighlight) {
        AllocInfo info(0x4a);
        void* mem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        pHighlight = mem ? new (mem) HighlightDescLoc() : 0;
    }
    // HighlightManager is the first member of this standard-layout descriptor.
    return reinterpret_cast<Highlighter*>(pHighlight);
}
}   // namespace f4m_142284ab0

// @f4 0x142288fc0
// Scaleform::Render::Text::DocView::GetCursorPosInLineByOffset   text_docview.cpp:2945
namespace f4m_142288fd0 {
namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
private:
    long RefCount;
};

class RefCountNTSImpl {
public:
    void Release() const;
};

template<class T, int Stat> class RefCountBase : public RefCountVImpl {};
template<class T> struct Ptr {
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {
// Layout guess: the 16-byte alignment places Geom.HScrollOffset at its real offset.
template<class T> struct __declspec(align(16)) Rect {
    T x1, y1, x2, y2;
};
namespace Text {
class Highlighter;
class FontManagerBase;
class FontHandle : public RefCountVImpl {};
struct ImageDesc : RefCountNTSImpl {};

struct HighlightDesc {
    uint64_t StartPos, Length, Offset, AdjStartPos, GlyphNum;
    unsigned Id, BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
    HighlightDesc() : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0),
        GlyphNum(0), Id(0), BackgroundColor(0), TextColor(0), UnderlineColor(0), Flags(0) {}
};

class HighlighterPosIterator {
    const Highlighter* pHighlighter;
    uint64_t CurPos, EndPos;
    HighlightDesc CurDesc;
public:
    HighlighterPosIterator() {
        EndPos = 0;
        CurPos = 0;
    }
};

class LineBuffer {
public:
    class GlyphEntry {
    public:
        unsigned short GlyphIndex, Advance, FontSizeAndLength, Flags;
        bool HasNegativeAdvance() const { return ((Flags >> 6) & 1) != 0; }
        bool IsNewLine() const { return ((Flags >> 8) & 1) != 0; }
        int GetAdvance() const {
            return HasNegativeAdvance() ? -int(Advance) : int(Advance);
        }
    };
    union FormatDataEntry;
    class GlyphIterator {
        void UpdateDesc();
    public:
        const GlyphEntry* pGlyph;
        const GlyphEntry* pEnd;
        FormatDataEntry* pFormat;
        HighlighterPosIterator Highlight;
        unsigned Color, OriginalColor, UnderlineColor, BackgroundColor;
        Ptr<FontHandle> pFont;
        Ptr<ImageDesc> pImage;
        unsigned UnderlineStyle, Delta;

        GlyphIterator(void* glyphs, unsigned count, FormatDataEntry* format)
            : Color(0), OriginalColor(0), UnderlineColor(0), BackgroundColor(0),
              UnderlineStyle(0), Delta(0) {
            pGlyph = static_cast<GlyphEntry*>(glyphs);
            pEnd = pGlyph + count;
            pFormat = format;
            UpdateDesc();
        }
        bool IsFinished() const { return !pGlyph || pGlyph >= pEnd; }
        void operator++();
    };

    // Line header member names are inferred from their accessors.
    // Both line formats end in a variable-length run of glyph entries.
    struct LineData8 {
        unsigned ParagraphId, TextPosAndLength;
        int OffsetX, OffsetY;
        unsigned short Width, Height, ParagraphModId, BaseLineOffset;
        unsigned char NumGlyphs;
        signed char Leading;
        GlyphEntry Glyphs[1];
    };
    struct LineData32 {
        unsigned NumGlyphs, TextPos;
        int OffsetX, OffsetY, Width, Height;
        unsigned ParagraphId, TextLength;
        unsigned short ParagraphModId;
        unsigned short BaseLineOffset;
        short Leading;
        GlyphEntry Glyphs[1];
    };
    class Line {
    public:
        unsigned MemSize;
        union { LineData8 Data8; LineData32 Data32; };
        bool IsData8() const { return ((MemSize >> 31) & 1) != 0; }
        FormatDataEntry* GetFormatData() const;
        unsigned GetNumGlyphs() const { return IsData8() ? Data8.NumGlyphs : Data32.NumGlyphs; }
        GlyphIterator Begin() const {
            unsigned count = GetNumGlyphs();
            const GlyphEntry* glyphs = IsData8() ? Data8.Glyphs : Data32.Glyphs;
            return GlyphIterator(const_cast<GlyphEntry*>(glyphs), count, GetFormatData());
        }
        unsigned GetTextPos() const {
            if (!IsData8()) return Data32.TextPos;
            unsigned pos = Data8.TextPosAndLength & 0xffffff;
            return pos == 0xffffff ? ~0u : pos;
        }
    };
    Line** Lines;
    size_t Size, Capacity;
    struct {
        unsigned FirstVisibleLine;
        Rect<float> VisibleRect;
        unsigned HScrollOffset;
    } Geom;
};

class DocView : public RefCountBase<DocView,74> {
    class DocumentText;
    class DocumentListener;
    class HighlightDescLoc;
    class ImageSubstitutor;
    Ptr<DocumentText> pDocument;
    Ptr<FontManagerBase> pFontManager;
    Ptr<DocumentListener> pDocumentListener;
    HighlightDescLoc* pHighlight;
    ImageSubstitutor* pImageSubstitutor;
    uint64_t BeginSelection, EndSelection;
    LineBuffer mLineBuffer;
protected:
    unsigned __int64 GetCursorPosInLineByOffset(unsigned lineIndex, float relativeOffsetX);
};

// src: PC_PDB_2019 0x142288fd0
unsigned __int64 DocView::GetCursorPosInLineByOffset(unsigned lineIndex, float relativeOffsetX) {
    if (lineIndex >= unsigned(mLineBuffer.Size))
        return ~uint64_t(0);
    const LineBuffer::Line* line = mLineBuffer.Lines[lineIndex];
    relativeOffsetX -= float(line->IsData8() ? line->Data8.OffsetX : line->Data32.OffsetX);
    relativeOffsetX += float(mLineBuffer.Geom.HScrollOffset);

    int x = 0;
    LineBuffer::GlyphIterator git = line->Begin();
    unsigned pos = 0;
    for (; !git.IsFinished(); ++git) {
        const LineBuffer::GlyphEntry& glyph = *git.pGlyph;
        unsigned advance = glyph.GetAdvance();
        if (float(x + advance) > relativeOffsetX) {
            if (relativeOffsetX - float(x) > float(advance / 2))
                pos += glyph.FontSizeAndLength >> 12;
            break;
        }
        x += advance;
        if (!glyph.IsNewLine())
            pos += glyph.FontSizeAndLength >> 12;
    }
    return line->GetTextPos() + pos;
}
}}}
}   // namespace f4m_142288fd0

