#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_range.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/text/text_core.h"

namespace Scaleform { class MemoryHeap; class String; class StringBuffer; class WStringBuffer; struct ArrayDefaultPolicy; template <class T, class U, class V> struct ArrayData; template <class T, int U, class V> class ArrayDH; template <class T, int U, class V> class ArrayLH; template <class T, int U> struct AllocatorLH; template <class T> class RangeData; }
namespace Scaleform { namespace Render { namespace Text { class Allocator; class Paragraph; class ParagraphFormat; class StyleManagerBase; class StyledText; class TextFormat; struct ImageDesc; struct Style; }}}

namespace Scaleform {

namespace Render {

namespace Text {

struct Style : public Scaleform::NewOverrideBase<74> {
    Style(MemoryHeap *pheap) : mTextFormat(pheap) { }
    void Reset();
    Scaleform::Render::Text::TextFormat mTextFormat;  // 0x0
    Scaleform::Render::Text::ParagraphFormat mParagraphFormat;  // 0x50
};

class StyleManagerBase {
public:
    enum KeyType {
        CSS_Tag,
        CSS_Class,
        CSS_None,
    };
    virtual ~StyleManagerBase() {}
    virtual const Scaleform::Render::Text::Style * GetStyle(Scaleform::Render::Text::StyleManagerBase::KeyType, const Scaleform::String &) const = 0;
    virtual const Scaleform::Render::Text::Style * GetStyle(Scaleform::Render::Text::StyleManagerBase::KeyType, const char *, unsigned __int64) const = 0;
    virtual const Scaleform::Render::Text::Style * GetStyle(Scaleform::Render::Text::StyleManagerBase::KeyType, const wchar_t *, unsigned __int64) const = 0;
};

class Paragraph : public Scaleform::NewOverrideBase<74> {
public:
    class TextBuffer {
    public:
        TextBuffer(const Scaleform::Render::Text::Paragraph::TextBuffer &, Scaleform::Render::Text::Allocator *);
        TextBuffer() : pText(0), Size(0), Allocated(0) {}
    private:
        TextBuffer(const Scaleform::Render::Text::Paragraph::TextBuffer &);
    public:
        ~TextBuffer();
        wchar_t * ToWStr() const { return pText; }
        UPInt GetSize() const { return Size; }
        unsigned __int64 GetLength() const;
        const wchar_t * GetCharPtrAt(unsigned __int64) const;
        void SetString(Scaleform::Render::Text::Allocator *, const wchar_t *, unsigned __int64);
        void SetString(Scaleform::Render::Text::Allocator *, const char *, unsigned __int64);
        wchar_t * CreatePosition(Scaleform::Render::Text::Allocator *, unsigned __int64, unsigned __int64);
        void Remove(unsigned __int64, unsigned __int64);
        void Clear() { Size = 0; }
        void Free(Scaleform::Render::Text::Allocator *);
        static __int64 StrChr(const wchar_t *, unsigned __int64, wchar_t);
        __int64 StrChr(wchar_t);
        void StripTrailingNewLines();
        void StripTrailingNull();
        void AppendTrailingNull(Scaleform::Render::Text::Allocator *);
        static unsigned __int64 StrLen(const wchar_t *);
    private:
        wchar_t * pText;  // 0x0
        unsigned __int64 Size;  // 0x8
        unsigned __int64 Allocated;  // 0x10
    };
    struct StyledTextRun {
        StyledTextRun(const wchar_t *ptext, SPInt index, UPInt length, TextFormat *pformat) : pText(ptext), Index(index), Length(length), pFormat(pformat) { }
        StyledTextRun() : pText(0), Index(0), Length(0) { }
        StyledTextRun &Set(const wchar_t *ptext, SPInt index, UPInt length, TextFormat *pformat) {
            pText = ptext;
            Index = index;
            Length = length;
            pFormat = pformat;
            return *this;
        }
        const wchar_t * pText;  // 0x0
        __int64 Index;  // 0x8
        unsigned __int64 Length;  // 0x10
        Scaleform::Ptr<Scaleform::Render::Text::TextFormat> pFormat;  // 0x18
    };
    class FormatRunIterator {
    public:
        FormatRunIterator(const Scaleform::Render::Text::Paragraph::FormatRunIterator &);
        FormatRunIterator(const Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> > &, const Scaleform::Render::Text::Paragraph::TextBuffer &, unsigned __int64);
        FormatRunIterator(const Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> > &, const Scaleform::Render::Text::Paragraph::TextBuffer &);
        Scaleform::Render::Text::Paragraph::FormatRunIterator & operator=(const Scaleform::Render::Text::Paragraph::FormatRunIterator &);
        bool IsFinished() const { return CurTextIndex >= pText->GetSize(); }
        const Scaleform::Render::Text::Paragraph::StyledTextRun & operator*();
        const Scaleform::Render::Text::Paragraph::StyledTextRun * operator->() { return &**this; }
        void operator++(int);
        void operator++();
        void SetTextPos(unsigned __int64);
    private:
        Scaleform::Render::Text::Paragraph::StyledTextRun PlaceHolder;  // 0x0
        const Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> > * pFormatInfo;  // 0x20
        Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator FormatIterator;  // 0x28
        const Scaleform::Render::Text::Paragraph::TextBuffer * pText;  // 0x38
        unsigned __int64 CurTextIndex;  // 0x40
    };
    struct CharacterInfo {
        CharacterInfo(wchar_t, unsigned __int64, Scaleform::Render::Text::TextFormat *);
        CharacterInfo() {
            pFormat = 0;
            Index = 0;
            Character = 0;
        }
        Scaleform::Ptr<Scaleform::Render::Text::TextFormat> pFormat;  // 0x0
        unsigned __int64 Index;  // 0x8
        wchar_t Character;  // 0x10
    };
    class CharactersIterator {
    public:
        CharactersIterator(const Scaleform::Render::Text::Paragraph *, unsigned __int64);
        CharactersIterator(const Scaleform::Render::Text::Paragraph *);
        CharactersIterator(const Scaleform::Render::Text::Paragraph::TextBuffer &);
        CharactersIterator() : pFormatInfo(0), pText(0), CurTextIndex(0) { }
        bool IsFinished() const { return !pText || CurTextIndex >= pText->GetSize(); }
        const CharacterInfo &operator*() const { return const_cast<CharactersIterator *>(this)->operator*(); }
        Scaleform::Render::Text::Paragraph::CharacterInfo & operator*();
        const CharacterInfo *operator->() const { return &const_cast<CharactersIterator *>(this)->operator*(); }
        Scaleform::Render::Text::Paragraph::CharacterInfo * operator->() { return &**this; }
        void operator++(int);
        void operator++();
        void operator+=(unsigned __int64);
        const wchar_t * GetRemainingTextPtr(unsigned __int64 *) const;
        unsigned __int64 GetCurTextIndex() const { return CurTextIndex; }
    private:
        Scaleform::Render::Text::Paragraph::CharacterInfo PlaceHolder;  // 0x0
        const Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> > * pFormatInfo;  // 0x18
        Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> >::ConstIterator FormatIterator;  // 0x20
        const Scaleform::Render::Text::Paragraph::TextBuffer * pText;  // 0x30
        unsigned __int64 CurTextIndex;  // 0x38
    };
    typedef Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> > TextFormatArrayType;
    typedef Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> > TextFormatRunType;
    void SetStartIndex(unsigned __int64 aiValue) { StartIndex = aiValue; }
    Scaleform::Render::Text::TextFormat * GetTextFormatPtr(unsigned __int64) const;
    void SetFormat(Scaleform::Render::Text::Allocator *, const Scaleform::Render::Text::ParagraphFormat &);
    void SetFormat(const Scaleform::Render::Text::ParagraphFormat *);
    void AppendTermNull(Scaleform::Render::Text::Allocator *, const Scaleform::Render::Text::TextFormat *);
    void RemoveTermNull();
    bool HasTermNull() const;
    bool HasNewLine() const;
    void SetTermNullFormat();
    bool IsEmpty() const { return GetLength() == 0; }
    void MarkToReformat() { ++ModCounter; }
    CharactersIterator GetCharactersIterator(UPInt index) const { return CharactersIterator(this, index); }
    CharactersIterator GetCharactersIterator() const { return CharactersIterator(this); }
    Paragraph();
    Paragraph(const Scaleform::Render::Text::Paragraph &, Scaleform::Render::Text::Allocator *);
    Paragraph(Scaleform::Render::Text::Allocator *);
private:
    Paragraph(const Scaleform::Render::Text::Paragraph &);
public:
    ~Paragraph() { }
    Scaleform::Render::Text::Paragraph::FormatRunIterator GetIterator() const;
    Scaleform::Render::Text::Paragraph::FormatRunIterator GetIteratorAt(unsigned __int64) const;
    unsigned __int64 GetStartIndex() const { return StartIndex; }
    unsigned __int64 GetLength() const;
    UPInt GetSize() const { return Text.GetSize(); }
    unsigned __int64 GetNextIndex() const;
    wchar_t * GetText() { return Text.ToWStr(); }
    const wchar_t * GetText() const { return Text.ToWStr(); }
    wchar_t * CreatePosition(Scaleform::Render::Text::Allocator *, unsigned __int64, unsigned __int64);
    void InsertString(Allocator *pallocator, const wchar_t *pstr, UPInt pos, UPInt length = SF_MAX_UPINT);
    void InsertString(Scaleform::Render::Text::Allocator *, const wchar_t *, unsigned __int64, unsigned __int64, const Scaleform::Render::Text::TextFormat *);
    void AppendPlainText(Scaleform::Render::Text::Allocator *, const char *, unsigned __int64);
    void AppendPlainText(Scaleform::Render::Text::Allocator *, const wchar_t *, unsigned __int64);
    void Remove(unsigned __int64, unsigned __int64);
    void Clear();
    void FreeText(Allocator *pallocator) { Text.Free(pallocator); }
    void SetText(Scaleform::Render::Text::Allocator *, const wchar_t *, unsigned __int64);
    void SetTextFormat(Scaleform::Render::Text::Allocator *, const Scaleform::Render::Text::TextFormat &, unsigned __int64, unsigned __int64);
    Scaleform::Render::Text::TextFormat GetTextFormat(unsigned __int64, unsigned __int64) const;
    void ClearTextFormat(unsigned __int64, unsigned __int64);
    const Scaleform::Render::Text::ParagraphFormat * GetFormat() const { return pFormat; }
    unsigned long GetId() const { return UniqueId; }
    unsigned short GetModCounter() const { return ModCounter; }
    void Copy(Scaleform::Render::Text::Allocator *, const Scaleform::Render::Text::Paragraph &, unsigned __int64, unsigned __int64, unsigned __int64);
    void Shrink(unsigned __int64);
    void CheckIntegrity() const {}
private:
    Scaleform::Render::Text::Paragraph::TextBuffer Text;  // 0x0
    Scaleform::Ptr<Scaleform::Render::Text::ParagraphFormat> pFormat;  // 0x18
    Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>, Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >, 2, Scaleform::ArrayDefaultPolicy> > FormatInfo;  // 0x20
    unsigned __int64 StartIndex;  // 0x38
    unsigned long UniqueId;  // 0x40
    unsigned short ModCounter;  // 0x44
};

class StyledText : public Scaleform::RefCountBaseNTS<Scaleform::Render::Text::StyledText, 74> {
    friend class DocView;

public:
    class ParagraphPtrWrapper {
    public:
        ParagraphPtrWrapper(const ParagraphPtrWrapper &other) : pPara(other.pPara) { const_cast<ParagraphPtrWrapper &>(other).pPara = 0; }
        ParagraphPtrWrapper(const Paragraph *ppara) : pPara(const_cast<Paragraph *>(ppara)) { }
        ParagraphPtrWrapper(Paragraph *ppara) : pPara(ppara) { }
        ParagraphPtrWrapper() : pPara(0) {}
        ~ParagraphPtrWrapper() { delete pPara; }
        const Paragraph &operator*() const { return *pPara; }
        Paragraph &operator*() { return *pPara; }
        const Paragraph *operator->() const { return pPara; }
        Scaleform::Render::Text::Paragraph * operator->() { return pPara; }
        const Scaleform::Render::Text::Paragraph * GetPtr() const { return pPara; }
        Scaleform::Render::Text::Paragraph * GetPtr() { return pPara; }
        // TODO operator <type>: its parameters differ between instantiations
        // TODO operator <type>: its parameters differ between instantiations
        Scaleform::Render::Text::StyledText::ParagraphPtrWrapper & operator=(const Scaleform::Render::Text::StyledText::ParagraphPtrWrapper &);
        Scaleform::Render::Text::StyledText::ParagraphPtrWrapper & operator=(Scaleform::Render::Text::Paragraph *);
        Scaleform::Render::Text::StyledText::ParagraphPtrWrapper & operator=(const Scaleform::Render::Text::Paragraph *);
        bool operator==(const Paragraph *ppara) const { return pPara == ppara; }
        bool operator==(const ParagraphPtrWrapper &other) const { return pPara == other.pPara; }
    private:
        Scaleform::Render::Text::Paragraph * pPara;  // 0x0
    };
    struct HTMLImageTagInfo : public Scaleform::NewOverrideBase<74> {
        enum {
            Align_BaseLine,
            Align_Right,
            Align_Left,
        };

        HTMLImageTagInfo(MemoryHeap *pheap) :
            Url(pheap),
            Id(pheap),
            Width(0),
            Height(0),
            VSpace(0),
            HSpace(0),
            ParaId(~0u),
            Alignment(Align_BaseLine) {
        }
        Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> pTextImageDesc;  // 0x0
        Scaleform::StringDH Url;  // 0x8
        Scaleform::StringDH Id;  // 0x18
        unsigned int Width;  // 0x28
        unsigned int Height;  // 0x2c
        int VSpace;  // 0x30
        int HSpace;  // 0x34
        unsigned int ParaId;  // 0x38
        unsigned char Alignment;  // 0x3c
    };
    struct CharacterInfo {
        CharacterInfo() {
            pOriginalFormat = 0;
            Index = 0;
            Character = 0;
        }
        Scaleform::Ptr<Scaleform::Render::Text::TextFormat> pOriginalFormat;  // 0x0
        Scaleform::Render::Text::Paragraph * pParagraph;  // 0x8
        unsigned __int64 Index;  // 0x10
        wchar_t Character;  // 0x18
    };
    class CharactersIterator {
    public:
        CharactersIterator(Scaleform::Render::Text::StyledText *, int);
        CharactersIterator(Scaleform::Render::Text::StyledText *);
        bool IsFinished() const { return Characters.IsFinished(); }
        Scaleform::Render::Text::StyledText::CharacterInfo & operator*();
        void operator++(int);
        void operator++();
    private:
        Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::Iterator Paragraphs;  // 0x0
        Scaleform::Render::Text::Paragraph::CharactersIterator Characters;  // 0x10
        Scaleform::Ptr<Scaleform::Render::Text::StyledText> pText;  // 0x50
        unsigned __int64 FirstCharInParagraphIndex;  // 0x58
        Scaleform::Render::Text::StyledText::CharacterInfo CharInfoPlaceHolder;  // 0x60
    };
    // Finds the paragraph of a text position with a binary search.
    struct ParagraphComparator {
        static int Compare(const Paragraph *ppara, UPInt index) {
            if (index >= ppara->GetStartIndex() && index < ppara->GetStartIndex() + ppara->GetSize())
                return 0;
            return int(ppara->GetStartIndex() - index);
        }
        static int Less(const Paragraph *ppara, UPInt index) { return Compare(ppara, index) < 0; }
    };
    enum NewLinePolicy {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF,
    };
    typedef Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> HTMLImageTagInfoArray;
    typedef Scaleform::ArrayLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2, Scaleform::ArrayDefaultPolicy> ParagraphArrayType;
    typedef Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::Iterator ParagraphsIterator;
    typedef Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::ConstIterator ParagraphsConstIterator;
protected:
    virtual void OnTextInserting(UPInt, UPInt, const wchar_t *) { }
    virtual void OnTextInserting(unsigned __int64, unsigned __int64, const char *) {}
    virtual void OnTextRemoving(UPInt, UPInt) { }
    virtual void OnTextInserted(unsigned __int64, unsigned __int64, const wchar_t *) {}
    virtual void OnParagraphRemoving(const Paragraph &) { }
    virtual void OnDocumentChanged() {}
private:
    void EnsureTermNull();
public:
    StyledText(Scaleform::Render::Text::Allocator *);
    StyledText();
    virtual ~StyledText() { Clear(); }
    void Clear();
    unsigned __int64 GetLength() const;
    void SetText(const wchar_t *, unsigned __int64);
    void SetText(const char *, unsigned __int64);
    void GetText(Scaleform::WStringBuffer *, unsigned __int64, unsigned __int64) const;
    void GetText(Scaleform::WStringBuffer *) const;
    Scaleform::String & GetText(Scaleform::String *) const;
    Scaleform::String GetText() const;
    Scaleform::Render::Text::StyledText * CopyStyledText(unsigned __int64, unsigned __int64) const;
    void CopyStyledText(Scaleform::Render::Text::StyledText *, unsigned __int64, unsigned __int64) const;
    void SetHtml(const wchar_t *, unsigned __int64);
    void SetHtml(const Scaleform::String &);
    Scaleform::StringBuffer & GetHtml(Scaleform::StringBuffer *) const;
    Scaleform::String & GetHtml(Scaleform::String *) const;
    Scaleform::String GetHtml() const;
    bool GetTextAndParagraphFormat(const Scaleform::Render::Text::TextFormat **, const Scaleform::Render::Text::ParagraphFormat **, unsigned __int64);
    void GetTextAndParagraphFormat(Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::ParagraphFormat *, unsigned __int64, unsigned __int64);
    void SetTextFormat(const Scaleform::Render::Text::TextFormat &, unsigned __int64, unsigned __int64);
    void SetParagraphFormat(const Scaleform::Render::Text::ParagraphFormat &, unsigned __int64, unsigned __int64);
    void ClearTextFormat(unsigned __int64, unsigned __int64);
    void SetDefaultTextFormat(const Scaleform::Render::Text::TextFormat &);
    void SetDefaultTextFormat(const Scaleform::Render::Text::TextFormat *);
    void SetDefaultParagraphFormat(const Scaleform::Render::Text::ParagraphFormat &);
    void SetDefaultParagraphFormat(const Scaleform::Render::Text::ParagraphFormat *);
    const Scaleform::Render::Text::TextFormat * GetDefaultTextFormat() const { return pDefaultTextFormat; }
    const Scaleform::Render::Text::ParagraphFormat * GetDefaultParagraphFormat() const { return pDefaultParagraphFormat; }
    const Paragraph *GetParagraph(unsigned index) const { return index < GetParagraphsCount() ? Paragraphs[index].GetPtr() : 0; }
    unsigned GetParagraphsCount() const { return (unsigned)Paragraphs.GetSize(); }
    wchar_t * CreatePosition(unsigned __int64, unsigned __int64);
    UPInt AppendString(const wchar_t *pstr, UPInt length, const TextFormat *pdefTextFmt, const ParagraphFormat *pdefParaFmt) {
        return AppendString(pstr, length, NLP_ReplaceCRLF, pdefTextFmt, pdefParaFmt);
    }
    unsigned __int64 AppendString(const wchar_t *, unsigned __int64, Scaleform::Render::Text::StyledText::NewLinePolicy, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    unsigned __int64 AppendString(const wchar_t *, unsigned __int64, Scaleform::Render::Text::StyledText::NewLinePolicy);
    UPInt AppendString(const char *putf8str, UPInt length, const TextFormat *pdefTextFmt, const ParagraphFormat *pdefParaFmt) {
        return AppendString(putf8str, length, NLP_ReplaceCRLF, pdefTextFmt, pdefParaFmt);
    }
    unsigned __int64 AppendString(const char *, unsigned __int64, Scaleform::Render::Text::StyledText::NewLinePolicy, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    unsigned __int64 AppendString(const char *, unsigned __int64, Scaleform::Render::Text::StyledText::NewLinePolicy);
    unsigned __int64 InsertString(const wchar_t *, unsigned __int64, unsigned __int64, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    unsigned __int64 InsertString(const wchar_t *, unsigned __int64, unsigned __int64, Scaleform::Render::Text::StyledText::NewLinePolicy, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    unsigned __int64 InsertString(const wchar_t *, unsigned __int64, unsigned __int64, Scaleform::Render::Text::StyledText::NewLinePolicy);
    unsigned __int64 InsertStyledText(const Scaleform::Render::Text::StyledText &, unsigned __int64, unsigned __int64);
    void Remove(unsigned __int64, unsigned __int64);
    Scaleform::Render::Text::StyledText::CharactersIterator GetCharactersIterator();
    void SetNewLine0D() { RTFlags |= RTFlags_NewLine0D; }
    void ClearNewLine0D() { RTFlags &= ~RTFlags_NewLine0D; }
    bool IsNewLine0D() const { return (RTFlags & RTFlags_NewLine0D) != 0; }
    UByte NewLineChar() const { return (RTFlags & RTFlags_NewLine0D) ? '\r' : '\n'; }
    const char *NewLineStr() const { return (RTFlags & RTFlags_NewLine0D) ? "\r" : "\n"; }
    void CheckIntegrity() const {}
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt *pindexInParagraph = 0) const {
        return const_cast<StyledText *>(this)->GetParagraphByIndex(index, pindexInParagraph);
    }
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt *pindexInParagraph = 0);
protected:
    bool ParseHtml(const wchar_t *, unsigned __int64, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, bool, bool, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    bool ParseHtml(const char *, unsigned __int64, Scaleform::ArrayDH<Scaleform::Render::Text::StyledText::HTMLImageTagInfo, 2, Scaleform::ArrayDefaultPolicy> *, bool, bool, const Scaleform::Render::Text::StyleManagerBase *, const Scaleform::Render::Text::TextFormat *, const Scaleform::Render::Text::ParagraphFormat *);
    void RemoveParagraph(Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::Iterator &, Scaleform::Render::Text::Paragraph *);
    MemoryHeap *GetHeap() const { return !pTextAllocator ? Memory::GetHeapByAddress(this) : pTextAllocator->GetHeap(); }
    Allocator *GetAllocator() const {
        if (!pTextAllocator) {
            MemoryHeap *pheap = Memory::GetHeapByAddress(this);
            pTextAllocator = *SF_HEAP_NEW(pheap) Allocator(pheap);
        }
        return pTextAllocator;
    }
    void SetMayHaveUrl() { RTFlags |= RTFlags_MayHaveUrl; }
    void ClearMayHaveUrl() { RTFlags &= ~RTFlags_MayHaveUrl; }
    bool MayHaveUrl() const { return (RTFlags & RTFlags_MayHaveUrl) != 0; }
    ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt *pindexInParagraph = 0) const {
        return const_cast<StyledText *>(this)->GetNearestParagraphByIndex(index, pindexInParagraph);
    }
    ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt *pindexInParagraph = 0);
    ParagraphsIterator GetParagraphIterator() const { return const_cast<StyledText *>(this)->GetParagraphIterator(); }
    ParagraphsIterator GetParagraphIterator() { return Paragraphs.Begin(); }
    Scaleform::Render::Text::Paragraph * AppendNewParagraph(const Scaleform::Render::Text::ParagraphFormat *);
    Scaleform::Render::Text::Paragraph * InsertNewParagraph(Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::Iterator &, const Scaleform::Render::Text::ParagraphFormat *);
    Scaleform::Render::Text::Paragraph * AppendCopyOfParagraph(const Scaleform::Render::Text::Paragraph &);
    Scaleform::Render::Text::Paragraph * InsertCopyOfParagraph(Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2>, Scaleform::ArrayDefaultPolicy> >::Iterator &, const Scaleform::Render::Text::Paragraph &);
    const Scaleform::Render::Text::Paragraph * GetLastParagraph() const;
    Scaleform::Render::Text::Paragraph * GetLastParagraph();

        enum {
            RTFlags_MayHaveUrl = 1,
            RTFlags_NewLine0D = 2,
        };

    mutable Ptr<Allocator> pTextAllocator;
    Scaleform::ArrayLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper, 2, Scaleform::ArrayDefaultPolicy> Paragraphs;  // 0x18
    Scaleform::Ptr<Scaleform::Render::Text::ParagraphFormat> pDefaultParagraphFormat;  // 0x30
    Scaleform::Ptr<Scaleform::Render::Text::TextFormat> pDefaultTextFormat;  // 0x38
    unsigned char RTFlags;  // 0x40
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
