#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x142275b20
// Scaleform::Alg::LowerBound<Scaleform::ArrayLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2,Scaleform::ArrayDefaultPolicy>,unsigned __int64,int (__cdecl*)(Scaleform::Render::Text::Paragra   sf_alg.h:564
namespace f4m_142275b30 {
extern void Scaleform_Alg_LowerBoundSliced(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Alg_LowerBound(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  Scaleform_Alg_LowerBoundSliced((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_142275b30

// @f4 0x142275b40
// Scaleform::Alg::LowerBoundSliced<Scaleform::ArrayLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2,Scaleform::ArrayDefaultPolicy>,unsigned __int64,int (__cdecl*)(Scaleform::Render::Text::P   sf_alg.h:515
namespace f4m_142275b50 {
namespace Scaleform { namespace Render { namespace Text { struct Paragraph; } } }

struct ParagraphPtrWrapper142275b50 {
    Scaleform::Render::Text::Paragraph* ptr;
};

struct ArrayData142275b50 {
    ParagraphPtrWrapper142275b50* data;
    uint8_t pad08[0x10];
};

struct ArrayLH142275b50 {
    ArrayData142275b50 data;
};

namespace Scaleform { namespace Alg {

// src: PC_PDB_2019 0x142275b50
uint64_t LowerBoundSliced(const ArrayLH142275b50& arr, uint64_t start, uint64_t end, const uint64_t& val,
                          int (*less)(const Scaleform::Render::Text::Paragraph*, uint64_t))
{
    int64_t count = static_cast<int64_t>(end - start);
    uint64_t result = start;
    if (count > 0) {
        do {
            int64_t half = count >> 1;
            uint64_t middle = static_cast<uint64_t>(half) + result;
            Scaleform::Render::Text::Paragraph* item = arr.data.data[middle].ptr;
            if (less(item, val)) {
                result = middle + 1;
                count -= half + 1;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return result;
}

} }
}   // namespace f4m_142275b50

// @f4 0x142275e90
// Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>,Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >,2,Scaleform::ArrayDefaultPol
namespace f4m_142275ea0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append(Object*, void*, void*);

void* Scaleform_RangeDataArray_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_142275ea0

// @f4 0x142275f70
// Scaleform::Render::Text::Paragraph::CharactersIterator::CharactersIterator   text_styledtext.cpp:791
namespace f4m_142275f80 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142275f80
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
    SPInt LastIndex() const { return Index + Length - 1; }
    bool    Contains(SPInt index) const         { return (index >= Index && index <= LastIndex()); }
};
template <class T>
class RangeData : public Range
{
    T       Data;
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
    UPInt FindNearestRangeIndex(SPInt index) const;
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        friend class RangeDataArray<T, Array>;
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
        explicit ConstIterator(const RangeDataArray<T, Array>& arr) : pArray(&arr), Index(0) {}
    public:
        ConstIterator(const ConstIterator& it) : pArray(it.pArray), Index(it.Index) {}
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData* operator->() const { return &(*pArray)[Index]; }
        ConstIterator operator+(SPInt delta) const
        {
            ConstIterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
    ConstIterator Begin() const { return ConstIterator(*this); }
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;
};
template <class T, class Array>
typename RangeDataArray<T, Array>::ConstIterator RangeDataArray<T, Array>::GetIteratorByNearestIndex(SPInt index) const
{
    return Begin() + FindNearestRangeIndex(index);
}
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    void AddRef() const  ;
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
        CharacterInfo() : pFormat(0), Index(0), Character(0) {}
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        CharactersIterator(const Paragraph* pparagraph, UPInt index);
    };
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
Paragraph::CharactersIterator::CharactersIterator(const Paragraph* pparagraph, UPInt index) :
pFormatInfo(&pparagraph->FormatInfo), FormatIterator(pFormatInfo->GetIteratorByNearestIndex(index)),
pText(&pparagraph->Text), CurTextIndex(index)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains(index) && (int)index > FormatIterator->Index)
        {
            ++FormatIterator;
        }
    }
}
}}}
}   // namespace f4m_142275f80

// @f4 0x142276080
// Scaleform::Render::Text::StyledText::CharactersIterator::CharactersIterator   text_styledtext.cpp:2315
namespace f4m_142276090 {
// src: PC_PDB_2019 0x142276090
// Scaleform::Render::Text::StyledText::CharactersIterator::CharactersIterator(StyledText* ptext)

namespace Scaleform {

struct ScaleformAllocator { void** vtbl; };
typedef void (*AllocatorFreeFn)(ScaleformAllocator*, void*) throw();
extern "C" ScaleformAllocator* Scaleform_Memory_pGlobalHeap;

template <class T> class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* q) throw() { if (q) ++q->RefCount; pObject = q; }
    Ptr& operator=(T* q) throw() { if (q) ++q->RefCount; pObject = q; return *this; }
    ~Ptr() throw() {}
};

namespace Render {
namespace Text {

class TextFormat {
public:
    void** vtbl;
    long RefCount;
    ~TextFormat() throw();
};

class Paragraph {
public:
    struct CharacterInfo {
        Ptr<TextFormat> pFormat;
        unsigned __int64 Index;
        wchar_t Character;
        CharacterInfo() throw() : Index(0), Character(0) {}
        ~CharacterInfo() throw() {
            TextFormat* q = pFormat.pObject;
            if (q && --q->RefCount == 0) {
                q->~TextFormat();
                ((AllocatorFreeFn)Scaleform_Memory_pGlobalHeap->vtbl[12])(Scaleform_Memory_pGlobalHeap, q);
            }
        }
        CharacterInfo& operator=(const CharacterInfo& o) throw();
    };

    struct ConstIt {
        const void* pArray;
        long long Index;
        ConstIt() throw() : pArray(0), Index(-1) {}
        ConstIt(const void* a, long long i) throw() : pArray(a), Index(i) {}
        ConstIt& operator=(const ConstIt& o) throw() { pArray = o.pArray; Index = o.Index; return *this; }
    };
    struct TextBuffer { wchar_t* Data; unsigned __int64 Size; };

    class CharactersIterator {
    public:
        CharacterInfo PlaceHolder;
        const void* pFormatInfo;
        ConstIt FormatIterator;
        const TextBuffer* pText;
        unsigned __int64 CurTextIndex;

        CharactersIterator() throw() : pFormatInfo(0), pText(0), CurTextIndex(0) {}
        CharactersIterator(const Paragraph* p) throw()
            : PlaceHolder(), pFormatInfo(&p->FormatInfo),
              FormatIterator(&p->FormatInfo, 0), pText((const TextBuffer*)p)
        {
            CurTextIndex = 0;
        }
        ~CharactersIterator() throw() {}
    };

    char pad0[0x20];
    void* FormatInfo;
    char pad28[0x10];
    unsigned __int64 StartIndex;

    unsigned __int64 GetStartIndex() const throw() { return StartIndex; }
    CharactersIterator GetCharactersIterator() const throw() { return CharactersIterator(this); }
};

struct ParaArray {
    void* Data;
    int Size;
    char pad[0x10];
};

struct ParaIt {
    ParaArray* pArray;
    long long Index;
    bool IsFinished() const throw() {
        return !pArray || Index < 0 || Index >= (long long)pArray->Size;
    }
    Paragraph* operator*() const throw() {
        return ((Paragraph**)pArray->Data)[Index];
    }
};

class StyledText {
public:
    void* vt;
    long RefCount;
    int padC;
    char pad10[8];
    ParaArray Paragraphs;

    ParaIt GetParagraphIterator() throw() { ParaIt r = { &Paragraphs, 0 }; return r; }

    struct CharInfo {
        Ptr<TextFormat> pOriginalFormat;
        Paragraph* pParagraph;
        unsigned __int64 Index;
        wchar_t Character;
        CharInfo() throw() : Index(0), Character(0) {}
    };

    class CharactersIterator {
        ParaIt Paragraphs;
        Paragraph::CharactersIterator Characters;
        Ptr<StyledText> pText;
        unsigned __int64 FirstCharInParagraphIndex;
        CharInfo CharInfoPlaceHolder;
    public:
        CharactersIterator(StyledText* ptext) throw();
    };
};

StyledText::CharactersIterator::CharactersIterator(StyledText* ptext) throw()
    : Paragraphs(ptext->GetParagraphIterator()), pText(ptext), FirstCharInParagraphIndex(0)
{
    if (!Paragraphs.IsFinished()) {
        Paragraph* ppara = *Paragraphs;
        FirstCharInParagraphIndex = ppara->GetStartIndex();
        Characters = Paragraph::CharactersIterator(ppara);
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142276090

// @f4 0x142276490
// Scaleform::Render::Text::Paragraph::FormatRunIterator::FormatRunIterator   text_styledtext.cpp:687
namespace f4m_1422764a0 {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct SfPtr
{
    void* p;
    SfPtr() : p(0) {}
};

struct SfArrayLH
{
    struct SfRangeData* Data;
    UPInt Size;
    UPInt Allocated;
};

struct SfRangeData
{
    SPInt Index;
    UPInt Length;
    SfPtr Data;

    bool Contains(SPInt pos) const { return pos >= Index && pos <= Index + (SPInt)Length - 1; }
};

struct SfRangeDataArray
{
    SfArrayLH Ranges;

    UPInt Count() const { return Ranges.Size; }

    class ConstIterator
    {
        friend struct SfRangeDataArray;
        const SfRangeDataArray* pArray;
        SPInt Index;

        explicit ConstIterator(const SfRangeDataArray& arr) : pArray(&arr), Index(0) {}

    public:
        ConstIterator() : pArray(0), Index(-1) {}
        ConstIterator(const ConstIterator& it) : pArray(it.pArray), Index(it.Index) {}

        ConstIterator operator+(SPInt delta) const
        {
            ConstIterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = (SPInt)pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }

        const SfRangeData& operator*() const { return (*pArray)[Index]; }
        const SfRangeData* operator->() const { return &(*pArray)[Index]; }

        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }

        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
    };

    const SfRangeData& operator[](UPInt position) const { return Ranges.Data[position]; }
    ConstIterator Begin() const { return ConstIterator(*this); }
    ConstIterator GetIteratorByNearestIndex(SPInt index) const;
};

struct SfTextBuffer
{
    const wchar_t* pText;
    UPInt Size;
    UPInt Allocated;
};

struct SfStyledTextRun
{
    const wchar_t* pText;
    SPInt Index;
    UPInt Length;
    SfPtr pFormat;

    SfStyledTextRun() : pText(0), Index(0), Length(0) {}
};

class SfFormatRunIterator
{
    SfStyledTextRun PlaceHolder;
    const SfRangeDataArray* pFormatInfo;
    SfRangeDataArray::ConstIterator FormatIterator;
    const SfTextBuffer* pText;

    UPInt CurTextIndex;

public:
    SfFormatRunIterator(const SfRangeDataArray& fmts, const SfTextBuffer& textHandle, UPInt index);
};

extern "C" UPInt Scaleform_RangeDataArray_FindNearestRangeIndex(const SfRangeDataArray* fmts, SPInt index);

SfRangeDataArray::ConstIterator SfRangeDataArray::GetIteratorByNearestIndex(SPInt index) const
{
    return Begin() + (SPInt)Scaleform_RangeDataArray_FindNearestRangeIndex(this, index);
}

// src: PC_PDB_2019 0x1422764a0
SfFormatRunIterator::SfFormatRunIterator(const SfRangeDataArray& fmts, const SfTextBuffer& textHandle, UPInt index)
    : pFormatInfo(&fmts), FormatIterator(pFormatInfo->GetIteratorByNearestIndex((SPInt)index)),
      pText(&textHandle), CurTextIndex(0)
{
    if (!FormatIterator.IsFinished())
    {
        if (!FormatIterator->Contains((SPInt)index))
        {
            if ((SPInt)index > FormatIterator->Index)
            {
                CurTextIndex = (UPInt)FormatIterator->Index;
                CurTextIndex += FormatIterator->Length;
                ++FormatIterator;
            }
        }
        else
        {
            CurTextIndex = (UPInt)FormatIterator->Index;
        }
    }
}
}   // namespace f4m_1422764a0

// @f4 0x1422767c0
// Scaleform::Render::Text::Paragraph::Paragraph   text_styledtext.cpp:218
namespace f4m_1422767d0 {
namespace Scaleform {
namespace Render {
namespace Text {
class ParagraphFormat;
class TextFormat;
class TextFormatSet;
class Allocator;
class ParagraphFormatSet;
}

class Text::Allocator {
public:
    unsigned long AllocateParagraphId() { return NewParagraphId++; }

private:
    void* virtualTable;
    long refCount;
    TextFormatSet* TextFormatStorage;
    ParagraphFormatSet* ParagraphFormatStorage;
    unsigned int TextFormatStorageCap;
    unsigned int ParagraphFormatStorageCap;
    unsigned long NewParagraphId;
};

namespace Text {

class Paragraph {
public:
    explicit Paragraph(Allocator* ptextAllocator);

private:
    struct TextBuffer {
        TextBuffer() : pText(0), Size(0), Allocated(0) {}

        wchar_t* pText;
        size_t Size;
        size_t Allocated;
    };

    struct FormatArray {
        FormatArray() : Data(0), Size(0), Capacity(0) {}

        struct Range;
        Range* Data;
        size_t Size;
        size_t Capacity;
    };

    TextBuffer Text;
    ParagraphFormat* pFormat;
    FormatArray FormatInfo;
    size_t StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
};

// src: PC_PDB_2019 0x1422767d0
Paragraph::Paragraph(Allocator* ptextAllocator)
    : pFormat(0), StartIndex(0), ModCounter(0)
{
    UniqueId = ptextAllocator->AllocateParagraphId();
}
}
}
}
}   // namespace f4m_1422767d0

// @f4 0x142276800
// Scaleform::Render::Text::StyledText::ParagraphPtrWrapper::ParagraphPtrWrapper   text_styledtext.h:328
namespace f4m_142276810 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};


Object2* StyledText_ParagraphPtrWrapper_ctor(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg2->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142276810

// @f4 0x142276820
// Scaleform::Render::Text::StyledText::ParagraphPtrWrapper::ParagraphPtrWrapper   text_styledtext.h:325
namespace f4m_142276830 {
// src: PC_PDB_2019 0x142276830

namespace Scaleform
{
namespace Render
{
namespace Text
{

class Paragraph;

class StyledText
{
public:
    class ParagraphPtrWrapper
    {
    public:
        ParagraphPtrWrapper(Paragraph *ptr);

        Paragraph *pPara;   // 0x00
    };
};

StyledText::ParagraphPtrWrapper::ParagraphPtrWrapper(Paragraph *ptr)
    : pPara(ptr)
{
}

}   // namespace Text
}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_142276830

// @f4 0x142276830
// Scaleform::Render::Text::StyledText::ParagraphPtrWrapper::ParagraphPtrWrapper   text_styledtext.h:324
namespace f4m_142276840 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* StyledText_ParagraphPtrWrapper_ctor_2(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142276840

// @f4 0x142276ae0
// Scaleform::Render::Text::Paragraph::TextBuffer::TextBuffer   text_styledtext.cpp:41
namespace f4m_142276af0 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint64_t * Paragraph_TextBuffer_ctor(uint64_t *argument1,uint64_t *argument2,int64_t argument3)
{
  uint64_t value1;
  uint64_t value2;

  value2 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument3 + 0x30) + 0x50)))((uint64_t)(*(int64_t **)(argument3 + 0x30)), (uint64_t)(argument2[1] * 2), (uint64_t)(0));
  *argument1 = value2;
  value1 = argument2[1];
  argument1[1] = value1;
  argument1[2] = value1;
  memcpy((void *)(value2), (const void *)(*argument2), (size_t)(argument2[1] * 2));
  return argument1;
}
}   // namespace f4m_142276af0

// @f4 0x142276b70
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDe
namespace f4m_142276b80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayBase_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_142276b80

// @f4 0x142276bb0
// Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDefaultPolicy>::~ArrayD
namespace f4m_142276bc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayData_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_142276bc0

// @f4 0x142276c70
// Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDefaultPolicy>::~Ar   sf_array.h:94
namespace f4m_142276c80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayDataBase_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_142276c80

// @f4 0x142276cb0
// Scaleform::ArrayLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2,Scaleform::ArrayDefaul
namespace f4m_142276cc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Scaleform_ArrayLH_dtor(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_142276cc0

// @f4 0x142276de0
// Scaleform::Render::Text::Paragraph::CharacterInfo::~CharacterInfo
namespace f4m_142276df0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_TextFormat_dtor(uint64_t);

void Paragraph_CharacterInfo_dtor(int64_t *argument1)
{
  int *value1;
  int64_t value2;

  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276df0

// @f4 0x142276e20
// Scaleform::Render::Text::StyledText::CharacterInfo::~CharacterInfo
namespace f4m_142276e30 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_TextFormat_dtor(uint64_t);

void StyledText_CharacterInfo_dtor(int64_t *argument1)
{
  int *value1;
  int64_t value2;

  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276e30

// @f4 0x142276e60
// Scaleform::Render::Text::Paragraph::CharactersIterator::~CharactersIterator
namespace f4m_142276e70 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_TextFormat_dtor(uint64_t);

void Paragraph_CharactersIterator_dtor(int64_t *argument1)
{
  int *value1;
  int64_t value2;

  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276e70

// @f4 0x142276ea0
// Scaleform::Render::Text::Paragraph::FormatRunIterator::~FormatRunIterator
namespace f4m_142276eb0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_TextFormat_dtor(uint64_t);

void Paragraph_FormatRunIterator_dtor(int64_t argument1)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x18);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276eb0

// @f4 0x142276ee0
// Scaleform::Render::Text::Paragraph::~Paragraph   text_styledtext.h:245
namespace f4m_142276ef0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_ParagraphFormat_dtor(uint64_t);
extern void Scaleform_ArrayDataBase_dtor_2(uint64_t);

void Text_Paragraph_dtor(int64_t argument1)
{
  int *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_dtor_2((uint64_t)(argument1 + 0x20));
  value2 = *(int64_t *)(argument1 + 0x18);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_ParagraphFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142276ef0

// @f4 0x142276f30
// Scaleform::Render::Text::StyledText::ParagraphPtrWrapper::~ParagraphPtrWrapper   text_styledtext.h:329
namespace f4m_142276f40 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_ParagraphFormat_dtor(uint64_t);
extern void Scaleform_ArrayDataBase_dtor_2(uint64_t);

void StyledText_ParagraphPtrWrapper_dtor(int64_t *argument1)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  value2 = *argument1;
  if (value2 != 0) {
    Scaleform_ArrayDataBase_dtor_2((uint64_t)(value2 + 0x20));
    value3 = *(int64_t *)(value2 + 0x18);
    if (value3 != 0) {
      value1 = (int *)(value3 + 8);
      *value1 = *value1 + -1;
      if (*value1 == 0) {
        Text_ParagraphFormat_dtor((uint64_t)(value3));
        ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value3));
      }
    }
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
  }
  return;
}
}   // namespace f4m_142276f40

// @f4 0x142276f90
// Scaleform::Render::Text::StyledText::~StyledText   text_styledtext.h:444
namespace f4m_142276fa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    Object4* m30; // +0x30
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142edfe48[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*);
void Text_ParagraphFormat_dtor(void*);
void Text_TextFormat_dtor(void*);
void Text_StyledText_Clear(Object*);
void Scaleform_ConstructorMov_DestructArray(void*, void*);

void Text_StyledText_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142edfe48;
    Text_StyledText_Clear(apArg1);
    void* value5 = apArg1->m38;
    if (apArg1->m38 != 0)
    {
        void* value2 = apArg1->m38;
        if (--apArg1->m38->m8 == 0)
        {
            Text_TextFormat_dtor(value2);
            Scaleform_Memory_pGlobalHeap->vf12(value2);
        }
        value5 = value2;
    }
    void* value9 = apArg1->m30;
    if (apArg1->m30 != 0)
    {
        void* value6 = apArg1->m30;
        if (--apArg1->m30->m8 == 0)
        {
            Text_ParagraphFormat_dtor(value6);
            Scaleform_Memory_pGlobalHeap->vf12(value6);
        }
        value9 = value6;
    }
    Scaleform_ConstructorMov_DestructArray(apArg1->m18, apArg1->m20);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m18);
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace f4m_142276fa0

// @f4 0x142277040
// Scaleform::Render::Text::Paragraph::StyledTextRun::~StyledTextRun
namespace f4m_142277050 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_TextFormat_dtor(uint64_t);

void Paragraph_StyledTextRun_dtor(int64_t argument1)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0x18);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_TextFormat_dtor((uint64_t)(value2));
                     ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      return;
    }
  }
  return;
}
}   // namespace f4m_142277050

// @f4 0x142277080
// Scaleform::Render::Text::Paragraph::TextBuffer::~TextBuffer   text_styledtext.cpp:49
namespace f4m_142277090 {
// Empty stub: returns immediately without touching any state.
void Paragraph_TextBuffer_dtor() {
}
}   // namespace f4m_142277090

// @f4 0x142277420
// Scaleform::Render::Text::Paragraph::CharacterInfo::operator=
namespace f4m_142277430 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_TextFormat_dtor(uint64_t);

int64_t * Paragraph_CharacterInfo_op_assign(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    *value1 = *value1 + 1;
  }
  value2 = *argument1;
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_TextFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
    }
  }
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  *(short *)(argument1 + 2) = (short)argument2[2];
  return argument1;
}
}   // namespace f4m_142277430

// @f4 0x142277490
// Scaleform::Render::Text::Paragraph::CharactersIterator::operator=
namespace f4m_1422774a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

void Paragraph_CharacterInfo_op_assign(void*, void*);

void* Paragraph_CharactersIterator_op_assign(Object2* apArg1, Object* apArg2)
{
    Paragraph_CharacterInfo_op_assign(apArg1, apArg2);
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m28 = apArg2->m28;
    apArg1->m30 = apArg2->m30;
    apArg1->m38 = apArg2->m38;
    return apArg1;
}
}   // namespace f4m_1422774a0

// @f4 0x1422777a0
// Scaleform::Render::Text::Paragraph::CharactersIterator::operator*   text_styledtext.cpp:802
namespace f4m_1422777b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:442).
// src: PC_PDB_2019 0x1422777b0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    __forceinline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
};
template <class T>
class RangeData : public Range
{
    T       Data;
public:
    const T& GetData() const               { return Data; }
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
public:
    ~TextFormat();
    void AddRef() const  { ++RefCount; }
    void Release() const { if (--RefCount == 0) delete this; }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        inline bool IsFinished() const { return pText == 0 || CurTextIndex >= pText->GetSize(); }
        CharacterInfo&              operator*();
    };
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
Paragraph::CharacterInfo& Paragraph::CharactersIterator::operator*()
{
    if (!IsFinished())
    {
        PlaceHolder.Character = *(pText->ToWStr() + CurTextIndex);
        PlaceHolder.Index     = CurTextIndex;
        if (!FormatIterator.IsFinished())
        {
            const TextFormatRunType& fmtRange = *FormatIterator;
            if (CurTextIndex < (UPInt)fmtRange.Index)
            {
                PlaceHolder.pFormat = 0;
            }
            else
            {
                PlaceHolder.pFormat = fmtRange.GetData();
            }
        }
        else
            PlaceHolder.pFormat = 0;
    }
    else
    {
        PlaceHolder.Character   = 0;
        PlaceHolder.Index       = CurTextIndex;
        PlaceHolder.pFormat     = 0;
    }
    return PlaceHolder;
}
}}}
}   // namespace f4m_1422777b0

// @f4 0x1422778d0
// Scaleform::Render::Text::StyledText::CharactersIterator::operator*   text_styledtext.cpp:2338
namespace f4m_1422778e0 {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat
{
public:
    ~TextFormat() throw();
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) delete this; }
    char pad00[8];
    int RefCount;       // 0x08
};

class Paragraph;

}}

template <class T>
class Ptr
{
public:
    Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    T* pObject;
};

namespace Render {
namespace Text {

class Paragraph
{
public:
    struct CharacterInfo
    {
        Ptr<TextFormat> pFormat;    // 0x00
        uint64_t Index;             // 0x08
        wchar_t Character;          // 0x10
    };
    class CharactersIterator
    {
    public:
        CharacterInfo& operator*();
        char pad[0x40];
    };
};

class StyledText
{
public:
    struct CharacterInfo
    {
        Ptr<TextFormat> pOriginalFormat;    // 0x00
        Paragraph* pParagraph;              // 0x08
        uint64_t Index;                     // 0x10
        wchar_t Character;                  // 0x18
    };

    struct ParagraphPtrWrapper
    {
        Paragraph* pPara;
    };

    struct ParagraphArray
    {
        ParagraphPtrWrapper* Data;
    };

    class CharactersIterator
    {
    public:
        CharacterInfo& operator*();

        ParagraphArray* pParagraphs;                // 0x00
        uint64_t ParagraphIndex;                    // 0x08
        Paragraph::CharactersIterator Characters;   // 0x10
        void* pText;                                // 0x50
        uint64_t FirstCharInParagraphIndex;         // 0x58
        CharacterInfo CharInfoPlaceHolder;          // 0x60
    };
};

// src: PC_PDB_2019 0x1422778e0
StyledText::CharacterInfo& StyledText::CharactersIterator::operator*()
{
    Paragraph::CharacterInfo& info = *Characters;
    CharInfoPlaceHolder.Character = info.Character;
    CharInfoPlaceHolder.Index = FirstCharInParagraphIndex + info.Index;
    CharInfoPlaceHolder.pOriginalFormat = info.pFormat;
    CharInfoPlaceHolder.pParagraph = pParagraphs->Data[ParagraphIndex].pPara;
    return CharInfoPlaceHolder;
}

}}}
}   // namespace f4m_1422778e0

// @f4 0x142277990
// Scaleform::Render::Text::Paragraph::FormatRunIterator::operator*   text_styledtext.cpp:722
namespace f4m_1422779a0 {
// src: PC_PDB_2019 0x1422779a0 (Scaleform/Render/Text/Text_StyledText.cpp); body as in the Scaleform SDK.

namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
    class MemoryHeap
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Free(void* block);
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
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    // src: Scaleform SDK (RangeData<T>)
    template <class T>
    struct RangeData
    {
        __int64 Index;     // 00
        unsigned __int64 Length;   // 08
        T Data;            // 10
    };

    namespace Render
    {
        namespace Text
        {
            // src: PC_PDB_2019 (Scaleform::Render::Text::TextFormat, reduced; RefCountBaseNTS)
            class TextFormat
            {
            public:
                ~TextFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        this->~TextFormat();
                        Scaleform_Memory_pGlobalHeap->Free(this);
                    }
                }

                void* pAllocator;   // 00
                int RefCount;       // 08
            };

            // src: Scaleform SDK (RangeDataArray<Ptr<TextFormat>>, reduced)
            struct TextFormatArray
            {
                typedef RangeData<Ptr<TextFormat> > RangeType;

                // src: Scaleform SDK (RangeDataArray::ConstIterator)
                struct ConstIterator
                {
                    bool IsFinished() const { return Index < 0 || (unsigned __int64)Index >= pArray->Size; }
                    const RangeType& operator*() const { return pArray->Data[Index]; }

                    const TextFormatArray* pArray;   // 00
                    __int64 Index;                   // 08
                };

                RangeType* Data;          // 00
                unsigned __int64 Size;    // 08
            };

            // src: PC_PDB_2019 (Scaleform::Render::Text::Paragraph)
            class Paragraph
            {
            public:
                // src: Scaleform SDK (Paragraph::TextBuffer, reduced)
                struct TextBuffer
                {
                    const wchar_t* ToWStr() const { return pText; }
                    unsigned __int64 GetSize() const { return Size; }

                    wchar_t* pText;           // 00
                    unsigned __int64 Size;    // 08
                };

                // src: PC_PDB_2019 (Paragraph::StyledTextRun)
                struct StyledTextRun
                {
                    StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt);
                    __forceinline StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len)
                    {
                        pText = ptext;
                        Index = index;
                        Length = len;
                        pFormat = 0;
                        return *this;
                    }

                    const wchar_t* pText;      // 00
                    __int64 Index;             // 08
                    unsigned __int64 Length;   // 10
                    Ptr<TextFormat> pFormat;   // 18
                };

                // src: PC_PDB_2019 (Paragraph::FormatRunIterator)
                class FormatRunIterator
                {
                public:
                    const StyledTextRun& operator*();

                    StyledTextRun PlaceHolder;                    // 00
                    const TextFormatArray* pFormatInfo;           // 20
                    TextFormatArray::ConstIterator FormatIterator;   // 28
                    const TextBuffer* pText;                      // 38
                    unsigned __int64 CurTextIndex;                // 40
                };
            };

            const Paragraph::StyledTextRun& Paragraph::FormatRunIterator::operator*()
            {
                if (!FormatIterator.IsFinished())
                {
                    const TextFormatArray::RangeType& range = *FormatIterator;
                    if (CurTextIndex < (unsigned __int64)range.Index)
                    {
                        return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex,
                                               range.Index - CurTextIndex);
                    }
                    return PlaceHolder.Set(pText->ToWStr() + range.Index, range.Index, range.Length,
                                           range.Data.GetPtr());
                }
                return PlaceHolder.Set(pText->ToWStr() + CurTextIndex, CurTextIndex, pText->GetSize() - CurTextIndex);
            }
        }
    }
}
}   // namespace f4m_1422779a0

// @f4 0x142277ca0
// Scaleform::Render::Text::Paragraph::FormatRunIterator::operator++   text_styledtext.cpp:747
namespace f4m_142277cb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142277cb0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
class Range
{
public:
    SPInt    Index;
    UPInt    Length;
};
template <class T>
class RangeData : public Range
{
    T       Data;
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef RangeData<T>                            TypedRangeData;
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    public:
        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const  { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> > TextFormatRunType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
    public:
        UPInt GetSize() const { return Size; }
    };
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat>  pFormat;
    };
    class FormatRunIterator
    {
        StyledTextRun                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    public:
        void operator++();
    };
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
void Paragraph::FormatRunIterator::operator++()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < UPInt(fmtRange.Index))
        {
            CurTextIndex = fmtRange.Index;
        }
        else
        {
            CurTextIndex += fmtRange.Length;
            ++FormatIterator;
        }
    }
    else
        CurTextIndex = pText->GetSize();
}
}}}
}   // namespace f4m_142277cb0

// @f4 0x142277d10
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDe   sf_array.h:653
namespace f4m_142277d20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x1];
    unsigned char m1; // +0x1
};


Object* ArrayBase_Iterator_op_increment(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if ((__int64)apArg1->m8 < (__int64)apArg1->m0->m8)
        {
            apArg1->m8 = (Object3*)&apArg1->m8->m1;
        }
    }
    return apArg1;
}
}   // namespace f4m_142277d20

// @f4 0x142277e30
// Scaleform::Render::Text::Paragraph::CharactersIterator::operator+=   text_styledtext.cpp:855
namespace f4m_142277e40 {
typedef unsigned __int64 UPInt_142277e40;
typedef __int64 SPInt_142277e40;

struct Object_142277e40
{
    SPInt_142277e40 Index;
    UPInt_142277e40 Length;
    void* pData;

    SPInt_142277e40 NextIndex() const { return Index + (SPInt_142277e40)Length; }
};

struct RangeArray_142277e40
{
    Object_142277e40* Data;
    UPInt_142277e40 Size;
};

struct RangeIterator_142277e40
{
    const RangeArray_142277e40* pArray;
    SPInt_142277e40 Index;

    bool IsFinished() const
    {
        return Index < 0 || (UPInt_142277e40)Index >= pArray->Size;
    }
    const Object_142277e40& operator*() const { return pArray->Data[Index]; }
    void operator++()
    {
        if (Index < (SPInt_142277e40)pArray->Size)
            ++Index;
    }
};

struct TextBuffer_142277e40
{
    wchar_t* pText;
    UPInt_142277e40 Size;

    UPInt_142277e40 GetSize() const { return Size; }
};

namespace Scaleform { namespace Render { namespace Text {

// src: PC_PDB_2019 Scaleform::Render::Text::Paragraph
class Paragraph
{
public:
    // src: PC_PDB_2019 Scaleform::Render::Text::Paragraph::CharactersIterator
    class CharactersIterator
    {
    public:
        void operator++()
        {
            if (pText && CurTextIndex < pText->GetSize())
            {
                ++CurTextIndex;
                if (!FormatIterator.IsFinished())
                {
                    const Object_142277e40& range = *FormatIterator;
                    if (CurTextIndex >= (UPInt_142277e40)range.NextIndex())
                        ++FormatIterator;
                }
            }
            else
            {
                CurTextIndex = pText->GetSize();
            }
        }
        void operator+=(UPInt_142277e40 n);

        unsigned char PlaceHolder[0x18];
        const void* pFormatInfo;
        RangeIterator_142277e40 FormatIterator;
        const TextBuffer_142277e40* pText;
        UPInt_142277e40 CurTextIndex;
    };
};

// src: PC_PDB_2019 0x142277e40
void Paragraph::CharactersIterator::operator+=(UPInt_142277e40 n)
{
    for (UPInt_142277e40 i = 0; i < n; ++i)
        operator++();
}

} } }
}   // namespace f4m_142277e40

// @f4 0x142277f50
// Scaleform::Render::Text::Paragraph::`scalar deleting destructor'
namespace f4m_142277f60 {
struct MemoryManager_142276d00;
struct RefCountedBlock_142276d00;

struct MemoryManagerVtbl_142277f60;

struct MemoryManager_142277f60
{
    MemoryManagerVtbl_142277f60* vtbl;
};

struct MemoryManagerVtbl_142277f60
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_142277f60* self, void* block);
};

struct RefBlock_142277f60
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t refCount;
};

struct Object_142277f60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefBlock_142277f60* block;
    uint64_t unk20;
    uint64_t unk28;
};

extern MemoryManager_142276d00* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_2(void* sub);
void Text_ParagraphFormat_dtor(RefCountedBlock_142276d00*);

Object_142277f60* Text_Paragraph_scalar_deleting_destructor(Object_142277f60* object, int flags)
{
    Scaleform_ArrayDataBase_dtor_2(&object->unk20);

    RefBlock_142277f60* block = object->block;
    if (block != 0 && --block->refCount == 0)
    {
        Text_ParagraphFormat_dtor(reinterpret_cast<RefCountedBlock_142276d00*>(block));
        (*reinterpret_cast<MemoryManager_142277f60**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager_142277f60**>(&Scaleform_Memory_pGlobalHeap)), block);
    }

    if (flags & 1)
        (*reinterpret_cast<MemoryManager_142277f60**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager_142277f60**>(&Scaleform_Memory_pGlobalHeap)), object);

    return object;
}
}   // namespace f4m_142277f60

// @f4 0x142278000
// Scaleform::Render::Text::StyledText::ParagraphPtrWrapper::`scalar deleting destructor'
namespace f4m_142278010 {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
    template <class T> class Ptr {
    public:
        T* pObject;
        ~Ptr() { T* p = pObject; if (p && --p->RefCount == 0) delete p; }
    };
    template <class T> class RangeData { public: char data[24]; };
    template <class T, int Stat> struct AllocatorLH { };
    struct ArrayDefaultPolicy { unsigned long long Capacity; };

    template <class T, class A, class P>
    class ArrayDataBase {
    public:
        T* Data;
        unsigned long long Size;
        P Policy;
        ~ArrayDataBase() throw();
    };

    namespace Render { namespace Text {
        class TextFormat { public: int RefCount; };
        class ParagraphFormat {
        public:
            char pad[8];
            int RefCount;
            ~ParagraphFormat() throw();
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        };

        class Paragraph {
        public:
            char pad[0x18];
            Ptr<ParagraphFormat> pFormat;
            ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> Formats;
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        };

        class StyledText {
        public:
            struct ParagraphPtrWrapper {
                Paragraph* pPara;
                                void* StyledText_ParagraphPtrWrapper_scalar_deleting_destructor(unsigned int flags);
            };
        };
    }}
}

// src: PC_PDB_2019 0x142278010
void* Scaleform::Render::Text::StyledText::ParagraphPtrWrapper::StyledText_ParagraphPtrWrapper_scalar_deleting_destructor(unsigned int flags)
{
    if (pPara)
        delete pPara;
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142278010

// @f4 0x142278190
// Scaleform::Render::Text::Allocator::AllocateParagraph   text_styledtext.cpp:28
namespace f4m_1422781a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint32_t index;
    uint16_t unknown044;
};

class Heap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual Paragraph* unknown050(uint32_t size, uint32_t alignment);
};

class Allocator
{
public:
    uint8_t unknown000[0x28];
    uint32_t nextIndex;
    Heap* allocator;
};

}
}
}

using namespace Scaleform::Render::Text;

Paragraph* Text_Allocator_AllocateParagraph(Allocator* object)
{
    Paragraph* paragraph = object->allocator->unknown050(0x48, 0);
    if (paragraph != NULL)
    {
        paragraph->unknown000 = 0;
        paragraph->unknown008 = 0;
        paragraph->unknown010 = 0;
        paragraph->unknown018 = 0;
        paragraph->unknown020 = 0;
        paragraph->unknown028 = 0;
        paragraph->unknown030 = 0;
        paragraph->unknown038 = 0;
        paragraph->unknown044 = 0;
        uint32_t index = object->nextIndex;
        object->nextIndex = index + 1;
        paragraph->index = index;
        return paragraph;
    }
    return NULL;
}
}   // namespace f4m_1422781a0

// @f4 0x1422783f0
// Scaleform::Render::Text::StyledText::AppendNewParagraph   text_styledtext.cpp:892
namespace f4m_142278400 {
// src: PC_PDB_2019 0x142278400
// Scaleform::Render::Text::StyledText::AppendNewParagraph(ParagraphFormat const*)

namespace Scaleform {
namespace Render {
namespace Text {

class Allocator;
class Paragraph;
class ParagraphFormat;
class TextFormat;
struct ParagraphFormat_142278400;

struct TextBuffer_142278400 {
    uint16_t* pText;
    uint64_t Size;
    uint64_t Allocated;
    uint64_t GetSize() const { return Size; }
    uint16_t* GetCharPtrAt(uint64_t pos) const {
        if (!pText || pos >= Size) return 0;
        return &pText[pos];
    }
    bool HasTermNull() const {
        uint64_t l = Size;
        return (l > 0 && *GetCharPtrAt(l - 1) == 0);
    }
    uint64_t GetLength() const {
        uint64_t len = Size;
        if (len > 0 && HasTermNull()) --len;
        return len;
    }
};

struct Paragraph_142278400 {
    TextBuffer_142278400 Text;
    ParagraphFormat_142278400* pFormat;
    void* FormatInfo[3];
    uint64_t StartIndex;
    uint32_t UniqueId;
    uint16_t ModCounter;
};

struct ParagraphFormat_142278400 {
    void* pAllocator;
    uint32_t RefCount;
};

struct Allocator_142278400 {
    void* pad00[6];
    uint32_t NextId;
};

struct StyledText_142278400 {
    void* pad00[2];
    void* pTextAllocator;
    void* ParagraphData;
    uint64_t ParagraphCount;
    void* ParagraphCapacity;
    void* pDefaultParagraphFormat;
    void* pDefaultTextFormat;
    unsigned char RTFlags;
};

struct RecycleContext_142278400 { void** vtable; };
struct RecycleVTable_142278400 { void* pad00[0x60 / 8]; void (*recycle)(void*, void*); };

} } }

extern "C" {
    Scaleform::Render::Text::Allocator_142278400* Text_StyledText_GetAllocator(void* styledText);
    void Scaleform_ArrayDataBase_ResizeNoConstruct(void* self, void* other, uint64_t newCount);
    void Scaleform_ArrayDataBase_dtor_2(void* obj);
    void Text_ParagraphFormat_dtor(void* format);
    void Text_Paragraph_SetFormat(void* paragraph, void* allocator, const void* format);
    extern Scaleform::Render::Text::RecycleContext_142278400* Scaleform_Memory_pGlobalHeap;
}

struct ParagraphPtrWrapper { Scaleform::Render::Text::Paragraph_142278400* ptr; };

// src: PC_PDB_2019 0x142278400
Scaleform::Render::Text::Paragraph_142278400* STyledText_AppendNewParagraph_142278400(
    Scaleform::Render::Text::StyledText_142278400* self,
    const Scaleform::Render::Text::ParagraphFormat_142278400* pdefParaFmt)
{
    using namespace Scaleform::Render::Text;
    uint64_t sz = self->ParagraphCount;
    uint64_t nextPos = 0;
    if (sz > 0)
    {
        Paragraph_142278400* ppara = ((ParagraphPtrWrapper*)self->ParagraphData)[sz - 1].ptr;
        uint64_t start = ppara->StartIndex;
        uint64_t len = ppara->Text.GetLength();
        nextPos = start + len;
    }

    Allocator_142278400* allocator = Text_StyledText_GetAllocator(self);
    void* heap = *(void**)((uint8_t*)allocator + 0x30);
    void** heapVtable = *(void***)heap;
    Paragraph_142278400* newParagraph = (Paragraph_142278400*)
        ((void* (*)(void*, uint32_t, uint32_t))heapVtable[0x50 / 8])(heap, 0x48, 0);
    Paragraph_142278400* allocated = newParagraph;
    if (allocated)
    {
        newParagraph = allocated;
        *(uint64_t*)newParagraph = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 8) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x10) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x18) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x20) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x28) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x30) = 0;
        *(uint64_t*)((uint8_t*)newParagraph + 0x38) = 0;
        *(uint16_t*)((uint8_t*)newParagraph + 0x44) = 0;
        uint32_t id = *(uint32_t*)((uint8_t*)allocator + 0x28);
        *(uint32_t*)((uint8_t*)allocator + 0x28) = id + 1;
        *(uint32_t*)((uint8_t*)newParagraph + 0x40) = id;
    }
    else
    {
        newParagraph = 0;
    }

    uint64_t newCount = self->ParagraphCount + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct(&self->ParagraphData, &self->ParagraphData, newCount);
    ParagraphPtrWrapper* slot = &((ParagraphPtrWrapper*)self->ParagraphData)[self->ParagraphCount - 1];
    if (slot)
    {
        slot->ptr = newParagraph;
    }
    else if (newParagraph)
    {
        Scaleform_ArrayDataBase_dtor_2((uint8_t*)newParagraph + 0x20);
        ParagraphFormat_142278400* fmt = newParagraph->pFormat;
        if (fmt)
        {
            if (--fmt->RefCount == 0)
            {
                Text_ParagraphFormat_dtor(fmt);
                ((RecycleVTable_142278400*)Scaleform_Memory_pGlobalHeap->vtable)->recycle(Scaleform_Memory_pGlobalHeap, fmt);
            }
        }
        ((RecycleVTable_142278400*)Scaleform_Memory_pGlobalHeap->vtable)->recycle(Scaleform_Memory_pGlobalHeap, newParagraph);
    }

    Paragraph_142278400* result = ((ParagraphPtrWrapper*)self->ParagraphData)[self->ParagraphCount - 1].ptr;
    const ParagraphFormat_142278400* format = pdefParaFmt;
    if (!format) format = (const ParagraphFormat_142278400*)self->pDefaultParagraphFormat;
    Text_Paragraph_SetFormat(result, self->pTextAllocator, format);
    result->StartIndex = nextPos;
    return result;
}
}   // namespace f4m_142278400

// @f4 0x142278570
// Scaleform::Render::Text::Paragraph::AppendPlainText   text_styledtext.cpp:481
namespace f4m_142278580 {
// src: PC_PDB_2019 0x142278580
// Scaleform::Render::Text::Paragraph::AppendPlainText(Allocator*, char const*, UPInt)
// Recovered from upstream: Scaleform/Render/Text/Text_StyledText.cpp

namespace Scaleform {

template<class T> class Ptr { void* p; };
template<class T> class RangeData {};
struct ArrayDefaultPolicy {};
template<class T, unsigned N, class P> class ArrayLH {};
template<class T, class A> class RangeDataArray {
    unsigned char storage[24];
public:
    void ExpandRange(long long, unsigned long long);
};

namespace UTF8Util {
    long long GetLength(char const*, long long);
    unsigned long long DecodeString(wchar_t*, char const*, long long);
}

namespace Render { namespace Text {

class Allocator;
class TextFormat;

class Paragraph {
    class TextBuffer {
    public:
        wchar_t* pText;
        unsigned long long Size;
        unsigned long long Allocated;
        wchar_t* CreatePosition(Allocator*, unsigned long long, unsigned long long);

        unsigned long long GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(unsigned long long pos) const
        {
            if (!pText || pos >= Size) return 0;
            return &pText[pos];
        }
    };
    TextBuffer Text;
    unsigned long long pFormat;
    RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
    unsigned long long StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;

    bool HasTermNull() const
    {
        unsigned long long l = Text.GetSize();
        return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
    }
    unsigned long long GetSize() const { return Text.GetSize(); }
    unsigned long long GetLength() const
    {
        unsigned long long len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
    wchar_t* CreatePosition(Allocator* pallocator, unsigned long long pos, unsigned long long length)
    {
        if (length == 0) return 0;
        wchar_t* p = Text.CreatePosition(pallocator, pos, length);
        FormatInfo.ExpandRange((long long)pos, length);
        ++ModCounter;
        return p;
    }

public:
    void AppendPlainText(Allocator*, char const*, unsigned long long);
};

void Paragraph::AppendPlainText(Allocator* pallocator, char const* putf8str, unsigned long long utf8StrSize)
{
    if (utf8StrSize > 0)
    {
        unsigned long long length;
        if (utf8StrSize == (unsigned long long)-1)
            length = (unsigned long long)UTF8Util::GetLength(putf8str, -1);
        else
            length = (unsigned long long)UTF8Util::GetLength(putf8str, (long long)utf8StrSize);

        wchar_t* p = CreatePosition(pallocator, GetLength(), length);
        if (p)
        {
            UTF8Util::DecodeString(p, putf8str, (long long)utf8StrSize);
            ++ModCounter;
        }
    }
}

} } } // Render::Text::Scaleform
}   // namespace f4m_142278580

// @f4 0x142278640
// Scaleform::Render::Text::Paragraph::AppendPlainText   text_styledtext.cpp:463
namespace f4m_142278650 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278650
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    void ExpandRange(SPInt startPos, UPInt length);
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const;
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
        static UPInt StrLen(const wchar_t* ptext);
    };
public:
    bool HasTermNull() const;
public:
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1);
    void AppendPlainText(Allocator* pallocator, const wchar_t* pstr, UPInt length = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
const wchar_t* Paragraph::TextBuffer::GetCharPtrAt(UPInt pos) const
{
    if (!pText || pos >= Size)
        return 0;
    return &pText[pos];
}
UPInt Paragraph::TextBuffer::StrLen(const wchar_t* ptext)
{
    UPInt i = 0;
    while (ptext[i] != 0)
        ++i;
    return i;
}
// @f4-second-body 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (length == 0)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
}
void Paragraph::AppendPlainText(Allocator* pallocator, const wchar_t* pstr, UPInt length)
{
    if (length > 0)
    {
        if (length == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
            length = TextBuffer::StrLen(pstr);
        wchar_t* p = CreatePosition(pallocator, GetLength(), length);
        if (p)
        {
            memcpy(p, pstr, length * sizeof(wchar_t));
            ++ModCounter;
        }
    }
}
bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}
// @f4-second-body 0x14227c8a0
UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}
}}}
}   // namespace f4m_142278650

// @f4 0x142278720
// Scaleform::Render::Text::StyledText::AppendString   text_styledtext.cpp:1005
namespace f4m_142278730 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText {
public:
    enum NewLinePolicy {
        NewLinePolicy_None
    };

    uint8_t unknown000[0x30];
    const ParagraphFormat* pDefaultParagraphFormat;
    const TextFormat* pDefaultTextFormat;
    uint8_t unknown040[0x8];

    uint64_t AppendString(const char* putf8String, uint64_t stringSize, NewLinePolicy newLinePolicy, const TextFormat* pTextFormat, const ParagraphFormat* pParagraphFormat);
};

}
}
}

using Scaleform::Render::Text::StyledText;

uint64_t Text_StyledText_AppendString(StyledText* object, const char* putf8String, uint64_t stringSize, StyledText::NewLinePolicy newLinePolicy)
{
    const Scaleform::Render::Text::ParagraphFormat* paragraphFormat = object->pDefaultParagraphFormat;
    const Scaleform::Render::Text::TextFormat* textFormat = object->pDefaultTextFormat;
    return object->AppendString(putf8String, stringSize, newLinePolicy, textFormat, paragraphFormat);
}
}   // namespace f4m_142278730

// @f4 0x142278740
// Scaleform::Render::Text::StyledText::AppendString   text_styledtext.cpp:1015
namespace f4m_142278750 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278750
typedef __int64 ptrdiff_t;
extern "C" void* memmove(void* dst, const void* src, size_t count);
extern "C" size_t strlen(const char* str);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void* __stdcall Realloc(void *p, UPInt newSize)         { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
inline UPInt __cdecl SFstrlen(const char* str)
{
    return strlen(str);
}
}
namespace Scaleform {
namespace UTF8Util {
    UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
    inline UInt32 DecodeNextChar(const char** putf8Buffer)
    {
        UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
        if (ch == 0)
            (*putf8Buffer)--;
        return ch;
    }
}
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    UPInt       GetLength() const;
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    void ExpandRange(SPInt startPos, UPInt length);
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8       FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16       PresentMask;
public:
    bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
public:
    wchar_t* AllocText(UPInt numChar)
    {
        return (wchar_t*)Scaleform::Memory::AllocInHeap((pHeap),(numChar * sizeof(wchar_t)));
    }
    wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
    {
        (oldLength);
        if (!pstr) return AllocText(newLength);
        return (wchar_t*)Scaleform::Memory::Realloc((pstr),(newLength*sizeof(wchar_t)));
    }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
        inline const wchar_t* GetCharPtrAt(UPInt pos) const { if (!pText || pos >= Size) return 0; return &pText[pos]; }
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
    };
public:
    void SetStartIndex(UPInt i) { StartIndex = i; }
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void RemoveTermNull();
    inline bool HasTermNull() const { UPInt l = Text.GetSize(); return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0'); }
public:
    UPInt GetStartIndex() const { return StartIndex; }
    // src: Scaleform GFx 4.3.28 Src/Render/Text/Text_StyledText.cpp (inlined in game listing; no call)
    inline UPInt GetLength() const { UPInt len = GetSize(); if (len > 0 && HasTermNull()) --len; return len; }
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t*       GetText()        { return Text.ToWStr(); }
    // src: Scaleform GFx 4.3.28 Src/Render/Text/Text_StyledText.cpp (inlined in game listing; no call)
    inline wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1) { if (length == 0) return 0; wchar_t* p = Text.CreatePosition(pallocator, pos, length); FormatInfo.ExpandRange(pos, length); ++ModCounter; return p; }
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt AppendString(const char* putf8String, UPInt stringSize,
        NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
    bool IsNewLine0D() const   { return (RTFlags & (RTFlags_NewLine0D)) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
    void CheckIntegrity() const {}
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    inline Paragraph* GetLastParagraph() { ParagraphsIterator paraIter = Paragraphs.Last(); if (!paraIter.IsFinished()) return paraIter->GetPtr(); return 0; }
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte                           RTFlags;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {

UPInt StyledText::AppendString(const char* putf8String, UPInt stringSize,
                                  NewLinePolicy newLinePolicy,
                                  const TextFormat* pdefTextFmt,
                                  const ParagraphFormat* pdefParaFmt)
{
    const char* pbegin = putf8String;
    if (stringSize == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
        stringSize = SFstrlen(putf8String);
    const char* pend = pbegin + stringSize;
    UInt32 uniChar = 0;
    UPInt totalAppenededLen = 0;
    UPInt curOffset;
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        curOffset = 0;
    else
        curOffset = ppara->GetStartIndex();
    OnTextInserting(curOffset, stringSize, putf8String);
    unsigned i = 0;
    do
    {
        UPInt posInPara;
        UPInt startOffset = curOffset;
        if (i++ > 0 || ppara == 0)
        {
            ppara = AppendNewParagraph(pdefParaFmt);
            posInPara = 0;
            ppara->SetStartIndex(startOffset);
        }
        else
        {
            ppara->RemoveTermNull();
            posInPara = ppara->GetLength();
        }
        UPInt paraLength = 0;
        const char* pstr = pbegin;
        UInt32 prevUniChar = uniChar;
        for (uniChar = ~0u; pstr < pend && uniChar != 0; )
        {
            UInt32 newUniChar = UTF8Util::DecodeNextChar(&pstr);
            if (newLinePolicy == NLP_CompressCRLF && prevUniChar == '\r' && paraLength == 0)
            {
                prevUniChar = ~0u;
                if (newUniChar == '\n')
                {
                    ++pbegin;
                    continue;
                }
            }
            uniChar = newUniChar;
            if (uniChar == '\n' || uniChar == '\r')
                break;
            ++paraLength;
        }
        if (uniChar == '\n' || uniChar == '\r')
            ++paraLength;
        if (paraLength > 0)
        {
            wchar_t* pwstr = ppara->CreatePosition(pTextAllocator, posInPara, paraLength);
            pstr = pbegin;
            for (uniChar = ~0u; pstr < pend && uniChar != 0; )
            {
                uniChar = UTF8Util::DecodeNextChar(&pstr);
                if (uniChar == '\r' || uniChar == '\n')
                    uniChar = NewLineChar();
                *pwstr++ = (wchar_t)uniChar;
                if (uniChar == NewLineChar())
                    break;
            }
            ppara->SetTextFormat(pTextAllocator, *pdefTextFmt, posInPara, Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
            pbegin = pstr;
            curOffset += paraLength + posInPara;
            totalAppenededLen += paraLength;
        }
    } while(pbegin < pend && uniChar != 0);
    if (uniChar == NewLineChar())
        ppara = AppendNewParagraph(pdefParaFmt);
    ppara->AppendTermNull(pTextAllocator, pdefTextFmt);
    if (pdefTextFmt->IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
    return totalAppenededLen;
}
}}}
}   // namespace f4m_142278750

// @f4 0x142278a70
// Scaleform::Render::Text::StyledText::AppendString   text_styledtext.cpp:1113
namespace f4m_142278a80 {
namespace Scaleform { namespace Render { namespace Text {

class TextFormat;
class ParagraphFormat;

class StyledText
{
public:
    enum NewLinePolicy
    {
        NewLine_None,
        NewLine_Default
    };

    unsigned __int64 AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy,
                                  TextFormat const* pTextFormat, ParagraphFormat const* pParagraphFormat);
    unsigned __int64 AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy);

    void* unk00;
    void* unk08;
    void* pTextAllocator;
    void* unk18;
    void* unk20;
    void* unk28;
    ParagraphFormat* pDefaultParagraphFormat;
    TextFormat* pDefaultTextFormat;
    unsigned char RTFlags;
};

} } }

// src: PC_PDB_2019 0x142278a80
unsigned __int64 Scaleform::Render::Text::StyledText::AppendString(wchar_t const* pstr, unsigned __int64 length, NewLinePolicy newLinePolicy)
{
    ParagraphFormat const* pParagraphFormat = pDefaultParagraphFormat;
    TextFormat const* pTextFormat = pDefaultTextFormat;
    return AppendString(pstr, length, newLinePolicy, pTextFormat, pParagraphFormat);
}
}   // namespace f4m_142278a80

// @f4 0x142278a90
// Scaleform::Render::Text::StyledText::AppendString   text_styledtext.cpp:1122
namespace f4m_142278aa0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142278aa0
typedef __int64 ptrdiff_t;
extern "C" void* memmove(void* dst, const void* src, size_t count);
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void* __stdcall Realloc(void *p, UPInt newSize)         { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
UPInt    __cdecl SFwcslen(const wchar_t* str);
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    UPInt       GetLength() const;
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    void ExpandRange(SPInt startPos, UPInt length);
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8       FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16       PresentMask;
public:
    bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    struct HashFunctor
    {
    };
};
template <class T>
class PtrCompare
{
};
class Allocator : public RefCountBaseNTS<Allocator, StatRender_Text_Mem>
{
protected:
    typedef HashSetLH<PtrCompare<TextFormat*>, TextFormat::HashFunctor,
                       TextFormat::HashFunctor, StatRender_Text_Mem> TextFormatStorageType;
    typedef HashSetLH<PtrCompare<ParagraphFormat*>, ParagraphFormat::HashFunctor,
                       ParagraphFormat::HashFunctor, StatRender_Text_Mem> ParagraphFormatStorageType;
    TextFormatStorageType       TextFormatStorage;
    ParagraphFormatStorageType  ParagraphFormatStorage;
    unsigned                    TextFormatStorageCap;
    unsigned                    ParagraphFormatStorageCap;
    UInt32                      NewParagraphId;
    MemoryHeap*                 pHeap;
public:
    wchar_t* AllocText(UPInt numChar)
    {
        return (wchar_t*)Scaleform::Memory::AllocInHeap((pHeap),(numChar * sizeof(wchar_t)));
    }
    wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
    {
        (oldLength);
        if (!pstr) return AllocText(newLength);
        return (wchar_t*)Scaleform::Memory::Realloc((pstr),(newLength*sizeof(wchar_t)));
    }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        wchar_t* ToWStr() const
        {
            return pText;
        }
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const;
        wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length);
    };
public:
    void SetStartIndex(UPInt i) { StartIndex = i; }
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void RemoveTermNull();
    bool HasTermNull() const;
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    wchar_t*       GetText()        { return Text.ToWStr(); }
    wchar_t* CreatePosition(Allocator* pallocator, UPInt pos, UPInt length = 1);
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt AppendString(const wchar_t* pstr, UPInt length,
        NewLinePolicy newLinePolicy,
        const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);
    bool IsNewLine0D() const   { return (RTFlags & (RTFlags_NewLine0D)) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
    void CheckIntegrity() const {}
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    Paragraph*       GetLastParagraph();
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte                           RTFlags;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
const wchar_t* Paragraph::TextBuffer::GetCharPtrAt(UPInt pos) const
{
    if (!pText || pos >= Size)
        return 0;
    return &pText[pos];
}
// @f4-second-body 0x14227a350
wchar_t* Paragraph::TextBuffer::CreatePosition
(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (Allocated < Size + length)
    {
        pText = pallocator->ReallocText(pText, Allocated, Size + length);
        Allocated = Size + length;
    }
    if (Size - pos > 0)
    {
        memmove(pText + pos + length, pText + pos, (Size - pos)*sizeof(wchar_t));
    }
    Size += length;
    return pText + pos;
}
// @f4-second-body 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, UPInt pos, UPInt length)
{
    if (length == 0)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
}
bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}
// @f4-second-body 0x14227c8a0
UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}
Paragraph* StyledText::GetLastParagraph()
{
    ParagraphsIterator paraIter = Paragraphs.Last();
    if (!paraIter.IsFinished())
    {
        return paraIter->GetPtr();
    }
    return 0;
}
UPInt StyledText::AppendString(const wchar_t* pstr, UPInt length,
                                  NewLinePolicy newLinePolicy,
                                  const TextFormat* pdefTextFmt,
                                  const ParagraphFormat* pdefParaFmt)
{
    UInt32 uniChar = 0;
    if (length == Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
        length = SFwcslen(pstr);
    const wchar_t* pend = pstr + length;
    UPInt curOffset;
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        curOffset = 0;
    else
        curOffset = ppara->GetStartIndex();
    OnTextInserting(curOffset, length, pstr);
    UPInt totalAppenededLen = 0;
    unsigned i = 0;
    do
    {
        UPInt posInPara;
        UPInt startOffset = curOffset;
        if (i++ > 0 || ppara == 0)
        {
            ppara = AppendNewParagraph(pdefParaFmt);
            posInPara = 0;
            ppara->SetStartIndex(startOffset);
        }
        else
        {
            ppara->RemoveTermNull();
            posInPara = ppara->GetLength();
            if (posInPara == 0 && pdefParaFmt)
            {
                ppara->SetFormat(pTextAllocator, *pdefParaFmt);
            }
        }
        UPInt paraLength = 0;
        if (newLinePolicy == NLP_CompressCRLF && uniChar == '\r' && pstr[0] == '\n')
        {
            ++pstr;
            --length;
            if (length == 0)
                break;
        }
        for(; paraLength < length; ++paraLength)
        {
            uniChar = pstr[paraLength];
            if (uniChar == '\n' || uniChar == '\r' || uniChar == '\0')
                break;
        }
        if (uniChar == '\n' || uniChar == '\r')
            ++paraLength;
        wchar_t* pwstr = ppara->CreatePosition(pTextAllocator, posInPara, paraLength);
        memcpy(pwstr, pstr, paraLength * sizeof(wchar_t));
        pstr += paraLength;
        length -= paraLength;
        if ((uniChar == '\n' || uniChar == '\r') && uniChar != NewLineChar())
        {
            UPInt l = ppara->GetLength();
            if (l > 0)
            {
                wchar_t* p = ppara->GetText();
                p[l - 1] = NewLineChar();
            }
            uniChar = NewLineChar();
        }
        ppara->SetTextFormat(pTextAllocator, *pdefTextFmt, posInPara, Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
        curOffset += paraLength + posInPara;
        totalAppenededLen += paraLength;
    } while(pstr < pend && uniChar != '\0');
    if (uniChar == NewLineChar())
        ppara = AppendNewParagraph(pdefParaFmt);
    ppara->AppendTermNull(pTextAllocator, pdefTextFmt);
    if (pdefTextFmt->IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
    return totalAppenededLen;
}
}}}
}   // namespace f4m_142278aa0

// @f4 0x142278e50
// Scaleform::Render::Text::Paragraph::AppendTermNull   text_styledtext.cpp:502
namespace f4m_142278e60 {
// src: PC_PDB_2019 0x142278e60
// Scaleform::Render::Text::Paragraph::AppendTermNull(Allocator*, const TextFormat*)
// Recovered from upstream Scaleform/Render/Text/Text_StyledText.cpp

namespace Scaleform {
namespace Render {
namespace Text {

class Allocator;
class TextFormat;

class TextFormat
{
public:
    void* unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
};

struct FormatAllocator_142278e60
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
    virtual void deallocate(TextFormat* format);
};

extern FormatAllocator_142278e60* Scaleform_Memory_pGlobalHeap;

void Text_TextFormat_dtor(TextFormat* format);

struct RangeData_142278e60
{
    uint64_t start;
    uint64_t count;
    TextFormat* format;
};

struct RangeDataArray_142278e60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Count() const { return unk08; }
};

class Paragraph
{
    wchar_t* pText;
    uint64_t Size;
    uint64_t Allocated;
    uint64_t pFormat;
    RangeDataArray_142278e60 FormatInfo;
    uint64_t StartIndex;
    uint32_t UniqueId;
    uint16_t ModCounter;

    uint64_t GetSize() const { return Size; }
    const wchar_t* GetCharPtrAt(uint64_t pos) const
    {
        if (!pText || pos >= Size) return 0;
        return &pText[pos];
    }
    bool HasTermNull() const
    {
        uint64_t l = GetSize();
        return (l > 0 && *GetCharPtrAt(l - 1) == 0);
    }
    uint64_t GetLength() const
    {
        uint64_t len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
public:
    void AppendTermNull(Allocator* allocator, const TextFormat* format);
};

wchar_t* Paragraph_TextBuffer_CreatePosition(Paragraph* paragraph, Allocator* allocator, uint64_t position, uint64_t count);
void Scaleform_RangeDataArray_ExpandRange(RangeDataArray_142278e60* ranges, int64_t start, uint64_t count);
void Scaleform_RangeDataArray_SetRange(RangeDataArray_142278e60* ranges, const RangeData_142278e60* range);
TextFormat* Text_Allocator_AllocateTextFormat(Allocator* allocator, const TextFormat* format);

void Paragraph::AppendTermNull(Allocator* allocator, const TextFormat* format)
{
    if (!HasTermNull())
    {
        uint64_t pos = GetLength();
        wchar_t* p = Paragraph_TextBuffer_CreatePosition(this, allocator, pos, 1);
        Scaleform_RangeDataArray_ExpandRange(&FormatInfo, (int64_t)pos, 1);
        ++ModCounter;
        if (p)
        {
            *p = 0;
            if (FormatInfo.Count() == 0 && format)
            {
                TextFormat* newFormat = Text_Allocator_AllocateTextFormat(allocator, format);
                RangeData_142278e60 range;
                range.start = pos;
                range.count = 1;
                TextFormat* kept = newFormat;
                if (kept) ++kept->refCount;
                range.format = kept;
                Scaleform_RangeDataArray_SetRange(&FormatInfo, &range);
                TextFormat* released = range.format;
                if (released)
                {
                    if (--released->refCount == 0)
                    {
                        Text_TextFormat_dtor(released);
                        Scaleform_Memory_pGlobalHeap->deallocate(released);
                    }
                }
                if (kept)
                {
                    if (--kept->refCount == 0)
                    {
                        Text_TextFormat_dtor(kept);
                        Scaleform_Memory_pGlobalHeap->deallocate(kept);
                    }
                }
            }
        }
    }
}

} } }
}   // namespace f4m_142278e60

// @f4 0x142278fb0
// Scaleform::Render::Text::Paragraph::TextBuffer::AppendTrailingNull   text_styledtext.cpp:188
namespace f4m_142278fc0 {
namespace Scaleform { namespace Render { namespace Text {

class Allocator;

class Paragraph
{
public:
    class TextBuffer
    {
    public:
        wchar_t* CreatePosition(Allocator* pallocator, unsigned __int64 pos, unsigned __int64 length);
        void AppendTrailingNull(Allocator* pallocator);

        wchar_t* pText;                 // 0x00
        unsigned __int64 Size;          // 0x08
        unsigned __int64 Allocated;     // 0x10
    };
};

// src: PC_PDB_2019 0x142278fc0
void Paragraph::TextBuffer::AppendTrailingNull(Allocator* pallocator)
{
    if (Size != 0 && Size < Allocated)
    {
        pText[Size] = 0;
        ++Size;
    }
    else
    {
        wchar_t* p = CreatePosition(pallocator, Size, 1);
        if (p)
            *p = 0;
    }
}

}}}
}   // namespace f4m_142278fc0

// @f4 0x142279060
// Scaleform::Render::Text::Paragraph::Clear   text_styledtext.cpp:246
namespace f4m_142279070 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_2(uint64_t, uint64_t, uint64_t);

void Text_Paragraph_Clear(int64_t argument1)
{
  *(uint64_t *)(argument1 + 8) = 0;
  Scaleform_ArrayDataBase_ResizeNoConstruct_2((uint64_t)(argument1 + 0x20), (uint64_t)(argument1 + 0x20), (uint64_t)(0));
  *(short *)(argument1 + 0x44) = *(short *)(argument1 + 0x44) + 1;
  return;
}
}   // namespace f4m_142279070

// @f4 0x142279090
// Scaleform::Render::Text::StyledText::Clear   text_styledtext.cpp:2364
namespace f4m_1422790a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual __int64 s15(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};
struct vc2 {
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual __int64 alloc(int, int);
};
struct vc3 {
    volatile __int64 m0; // +0x0
    volatile int m8; // +0x8
    volatile __int64 m10; // +0x10
    volatile __int64 m18; // +0x18
};

extern unsigned char DAT_142eb0d80[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
void Scaleform_RefCountNTSImpl_Release(__int64);
void Text_TextFormat_ctor(__int64, __int64);
void Scaleform_ArrayDataBase_ResizeNoConstruct(__int64, __int64, int);

void Text_StyledText_Clear(__int64 a0)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1021;
    __int64 v1039;
    __int64 v1048;
    __int64 v1064;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1099;
    unsigned int v1100;
    __int64 v1101;
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a0));
    v1012 = (unsigned int)((unsigned int)(v1010));
    if (v1009 != (__int64)0) {
        v1013 = (__int64)((__int64)DAT_142eb0d80);
        do {
            if ((__int64)*(__int64*)((char*)(v1011) + 16) == v1010) {
                v1014 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                v1015 = (__int64)(v1011);
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1021 = (__int64)((vc0*)(v1014))->s15((__int64)(v1015));
                v1039 = ((vc2*)v1021)->alloc(144, 0);
                v1048 = (__int64)(v1039);
                if (v1039 != (__int64)0) {
                    vc3* fmt = (vc3*)v1039;
                    fmt->m8 = 1;
                    fmt->m0 = v1013;
                    fmt->m10 = v1010;
                    (&fmt->m18)[0] = v1010;
                    *(int*)((char*)(v1039) + 32) = (int)((int)100);
                    *(int*)((char*)(v1039) + 36) = (int)((int)100);
                    *(int*)((char*)(v1039) + 40) = (int)((int)1);
                    *(__int64*)((char*)(v1039) + 48) = (__int64)(v1021);
                    Text_TextFormat_ctor((__int64)(v1039 + (__int64)56), (__int64)(v1021));
                    *(unsigned char*)((char*)(v1048) + 136) = (unsigned char)((unsigned char)(v1010));
                } else {
                    v1048 = (__int64)(v1010);
                }
                v1064 = (__int64)(*(__int64*)((char*)(v1011) + 16));
                if (v1064 != (__int64)0) {
                    Scaleform_RefCountNTSImpl_Release((__int64)(v1064));
                }
                *(__int64*)((char*)(v1011) + 16) = (__int64)(v1048);
            }
            v1078 = (__int64)(*(__int64*)((char*)(v1011) + 24));
            v1079 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
            v1080 = (__int64)(*(__int64*)((char*)(v1078) + (v1012)*8));
            v1081 = (__int64)(*(__int64*)((char*)(v1079)));
            v1082 = (__int64)(*(__int64*)((char*)(v1080)));
            ((vc1*)(v1079))->s12((__int64)(v1082));
            v1012 = (__int64)(v1012 + (__int64)1);
            *(__int64*)((char*)(v1080)) = (__int64)(v1010);
            *(__int64*)((char*)(v1080) + 16) = (__int64)(v1010);
            *(__int64*)((char*)(v1080) + 8) = (__int64)(v1010);
        } while ((unsigned __int64)(v1012) < (unsigned __int64)(v1009));
    }
    v1099 = (__int64)(v1011 + (__int64)24);
    v1100 = (unsigned int)((unsigned int)0);
    v1101 = (__int64)(v1099);
    Scaleform_ArrayDataBase_ResizeNoConstruct((__int64)(v1099), (__int64)(v1101), (int)((int)(v1100)));
    *(unsigned char*)((char*)(v1011) + 64) &= (unsigned char)254;
    return;
}
}   // namespace f4m_1422790a0

// @f4 0x142279820
// Scaleform::Render::Text::StyledText::ClearTextFormat   text_styledtext.cpp:1337
namespace f4m_142279830 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0)
            {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val))
                {
                    first = middle + 1;
                    len = len - half - 1;
                }
                else
                    len = half;
            }
            return (UPInt)first;
        }

        template <class Array, class Value, class Less>
        UPInt LowerBound(const Array& arr, const Value& val, Less less)
        {
            return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
        }
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                void ClearTextFormat(UPInt startPos, UPInt endPos);
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
                void* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return const_cast<StyledText*>(this)->GetParagraphByIndex(index, pindexInParagraph);
                }

                void ClearTextFormat(UPInt startPos, UPInt endPos);

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x142279830
            void StyledText::ClearTextFormat(UPInt startPos, UPInt endPos)
            {
                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
                UPInt runLen = endPos - startPos;
                for (; !paraIter.IsFinished(); ++paraIter)
                {
                    Paragraph* ppara = *paraIter;
                    UPInt paraLength = ppara->GetLength();
                    UPInt endIndexInPara = indexInPara + runLen;
                    if (endIndexInPara > paraLength)
                        endIndexInPara = paraLength;
                    if (endIndexInPara == paraLength)
                    {
                        if (ppara->HasTermNull())
                        {
                            ++endIndexInPara;
                            if (runLen != ~(UPInt)0)
                                ++runLen;
                        }
                    }
                    ppara->ClearTextFormat(indexInPara, endIndexInPara);
                    runLen -= endIndexInPara - indexInPara;
                    indexInPara = 0;
                }
            }
        }
    }
}
}   // namespace f4m_142279830

// @f4 0x142279f10
// Scaleform::Render::Text::StyledText::CopyStyledText   text_styledtext.cpp:1774
namespace f4m_142279f20 {
// Minimal stand-ins for the allocator and styled-text objects used here.
class AllocatorHeap;
class StyledText;

class AllocatorHeap {
public:
    virtual void* slot0();
    virtual void* slot1();
    virtual void* slot2();
    virtual void* slot3();
    virtual void* slot4();
    virtual void* slot5();
    virtual void* slot6();
    virtual void* slot7();
    virtual void* slot8();
    virtual void* slot9();
    virtual void* Alloc(uint32_t size, uint32_t align);
};

class Allocator {
    char reserved[0x30];
public:
    AllocatorHeap* heap;
};

class StyledText {
    char reserved[72];
};

extern "C" {
Allocator* Text_StyledText_GetAllocator(const StyledText* self);
void* Text_StyledText_ctor(void* memory, Allocator* allocator);
void Text_StyledText_CopyStyledText(const StyledText* self, StyledText* copy, uint64_t startPos, uint64_t endPos);
}

StyledText* Text_StyledText_CopyStyledText_2(const StyledText* self, uint64_t startPos, uint64_t endPos)
{
    Allocator* allocator = Text_StyledText_GetAllocator(self);
    void* memory = allocator->heap->Alloc(0x48, 0);
    StyledText* copy = memory ? static_cast<StyledText*>(Text_StyledText_ctor(memory, allocator)) : 0;
    Text_StyledText_CopyStyledText(self, copy, startPos, endPos);
    return copy;
}
}   // namespace f4m_142279f20

// @f4 0x142279f90
// Scaleform::Render::Text::StyledText::CopyStyledText   text_styledtext.cpp:1782
namespace f4m_142279fa0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }

        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0)
            {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val))
                {
                    first = middle + 1;
                    len = len - half - 1;
                }
                else
                    len = half;
            }
            return (UPInt)first;
        }

        template <class Array, class Value, class Less>
        UPInt LowerBound(const Array& arr, const Value& val, Less less)
        {
            return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
        }
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }
        Iterator Last() { return Iterator(this, (SPInt)GetSize() - 1); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class ParagraphFormat;

            class Paragraph
            {
            public:
                void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt len);
                ParagraphFormat* GetFormat() const { return pFormat; }
                bool HasNewLine() const
                {
                    UPInt l = Text.GetSize();
                    if (l > 0)
                    {
                        wchar_t c = *Text.GetCharPtrAt(l - 1);
                        return c == '\n' || c == '\r';
                    }
                    return false;
                }

                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
                ParagraphFormat* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return const_cast<StyledText*>(this)->GetParagraphByIndex(index, pindexInParagraph);
                }

                enum
                {
                    RTFlags_HasUrl = 1
                };

                void Clear();
                void CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const;

            protected:
                virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
                virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
                virtual void OnTextInserted(UPInt startPos, UPInt length, const wchar_t* ptxt);

                Allocator* GetAllocator() const;
                Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);

            private:
                void EnsureTermNull();

            public:

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x142279fa0
            void StyledText::CopyStyledText(StyledText* pdest, UPInt startPos, UPInt endPos) const
            {
                if (endPos == ~(UPInt)0)
                    endPos = GetLength();
                UPInt len = endPos - startPos;
                pdest->Clear();
                pdest->OnTextInserting(startPos, len, "");

                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
                if (!paraIter.IsFinished())
                {
                    if (indexInPara != 0)
                    {
                        const Paragraph* psrcPara = *paraIter;
                        Paragraph* pdestPara = pdest->AppendNewParagraph(psrcPara->GetFormat());
                        UPInt lenToCopy = Alg::Min(psrcPara->GetLength() - indexInPara, len);
                        pdestPara->Copy(pdest->GetAllocator(), *psrcPara, indexInPara, 0, lenToCopy);
                        len -= lenToCopy;
                        ++paraIter;
                    }
                    for (; !paraIter.IsFinished() && len > 0; ++paraIter)
                    {
                        UPInt paraLen = (*paraIter)->GetLength();
                        if (paraLen > len)
                        {
                            const Paragraph* psrcPara = *paraIter;
                            Paragraph* pdestPara = pdest->AppendNewParagraph(psrcPara->GetFormat());
                            pdestPara->Copy(pdest->GetAllocator(), *psrcPara, 0, 0, len);
                            break;
                        }
                        pdest->AppendCopyOfParagraph(**paraIter);
                        len -= paraLen;
                    }
                }

                ParagraphsIterator lastParaIt = pdest->Paragraphs.Last();
                if (!lastParaIt.IsFinished())
                {
                    Paragraph* plastPara = *lastParaIt;
                    if (plastPara && plastPara->HasNewLine())
                        pdest->AppendNewParagraph(plastPara->GetFormat());
                }
                pdest->EnsureTermNull();
                if (RTFlags & RTFlags_HasUrl)
                    pdest->RTFlags |= RTFlags_HasUrl;
            }
        }
    }
}
}   // namespace f4m_142279fa0

// @f4 0x14227a2c0
// Scaleform::Render::Text::Paragraph::CreatePosition   text_styledtext.cpp:413
namespace f4m_14227a2d0 {
namespace Scaleform {

struct ArrayDefaultPolicy;
template <class T> class Ptr;
template <class T> class RangeData;
template <class T, int Stat, class Policy> class ArrayLH;

template <class T, class Array>
class RangeDataArray
{
public:
    void ExpandRange(int64_t position, uint64_t length);
    char data[0x18];
};

namespace Render { namespace Text {

class Allocator;
class TextFormat;

typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > RangeDataArray_TextFormat;

class Paragraph
{
public:
    class TextBuffer
    {
    public:
        wchar_t* CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length);
        char data[0x18];
    };

    wchar_t* CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length);

    TextBuffer Text;                        // 0x00
    void* pFormat;                          // 0x18
    RangeDataArray_TextFormat FormatInfo;   // 0x20
    uint64_t StartIndex;                    // 0x38
    uint32_t UniqueId;                      // 0x40
    uint16_t ModCounter;                    // 0x44
};

// src: PC_PDB_2019 0x14227a2d0
wchar_t* Paragraph::CreatePosition(Allocator* pallocator, uint64_t pos, uint64_t length)
{
    if (!length)
        return 0;
    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange(pos, length);
    ++ModCounter;
    return p;
}

}}}
}   // namespace f4m_14227a2d0

// @f4 0x14227a340
// Scaleform::Render::Text::Paragraph::TextBuffer::CreatePosition   text_styledtext.cpp:111
namespace f4m_14227a350 {
struct Heap_14227a350 {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 flags) = 0;   // src: CommonLibF4
    virtual void* Realloc(void* oldData, unsigned __int64 size) = 0;          // src: CommonLibF4
};

struct Allocator_14227a350 {
    unsigned char reserved[0x30];
    Heap_14227a350* pHeap;  // src: PDB 1.10.155
};

struct TextBuffer_14227a350 {
    wchar_t* pText;              // src: PDB 1.10.155
    unsigned __int64 Size;       // src: PDB 1.10.155
    unsigned __int64 Allocated;  // src: PDB 1.10.155
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;
void memmove_f(unsigned __int64, unsigned __int64, unsigned __int64);

// Scaleform::Render::Text::Paragraph::TextBuffer::CreatePosition  // src: PC_PDB_2019 0x14227a350
wchar_t* Paragraph_TextBuffer_CreatePosition(TextBuffer_14227a350* buffer, Allocator_14227a350* allocator, unsigned __int64 pos, unsigned __int64 length)
{
    unsigned __int64 size = buffer->Size;
    unsigned __int64 newEnd = size + length;
    if (buffer->Allocated < newEnd)
    {
        wchar_t* oldText = buffer->pText;
        void* newText;
        if (oldText == nullptr)
            newText = allocator->pHeap->Alloc(newEnd * 2, 0);
        else
            newText = ((Heap_14227a350*)Scaleform_Memory_pGlobalHeap)->Realloc(oldText, newEnd * 2);
        buffer->pText = (wchar_t*)newText;
        buffer->Allocated = buffer->Size + length;
    }
    unsigned __int64 remaining = buffer->Size - pos;
    if (remaining != 0)
        memmove_f((unsigned __int64)(buffer->pText + pos + length), (unsigned __int64)(buffer->pText + pos), remaining * 2);
    wchar_t* text = buffer->pText;
    buffer->Size += length;
    return text + pos;
}
}   // namespace f4m_14227a350

// @f4 0x14227a420
// Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper>::Destruct   sf_allocator.h:359
namespace f4m_14227a430 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_ParagraphFormat_dtor(uint64_t);
extern void Scaleform_ArrayDataBase_dtor_2(uint64_t);

void Scaleform_ConstructorMov_Destruct_2(int64_t *argument1)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  value2 = *argument1;
  if (value2 != 0) {
    Scaleform_ArrayDataBase_dtor_2((uint64_t)(value2 + 0x20));
    value3 = *(int64_t *)(value2 + 0x18);
    if (value3 != 0) {
      value1 = (int *)(value3 + 8);
      *value1 = *value1 + -1;
      if (*value1 == 0) {
        Text_ParagraphFormat_dtor((uint64_t)(value3));
        ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value3));
      }
    }
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
  }
  return;
}
}   // namespace f4m_14227a430

// @f4 0x14227a580
// Scaleform::Render::Text::StyledText::EnsureTermNull   text_styledtext.cpp:1261
namespace f4m_14227a590 {
__int64 Text_StyledText_AppendNewParagraph(__int64, int, __int64);
__int64 Text_Paragraph_AppendTermNull(__int64, __int64, __int64);

__int64 Text_StyledText_EnsureTermNull(__int64 obj)
{
    __int64 value;
    __int64 ptr;
    __int64 value2;
    __int64 result;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 ptr2;
    unsigned short value6;
    value = *(__int64*)((char*)obj + 0x20);
    ptr = obj + 24;
    value2 = value - 1;
    if (ptr != 0) {
        if (value2 >= 0) {
            if (value2 < *(int*)((char*)ptr + 8)) {
                result = *(__int64*)((char*)*(__int64*)ptr + value2 * 8);
                if (result != 0) goto done;
            }
        }
    }
    result = Text_StyledText_AppendNewParagraph(obj, 0, ptr);
    if (result == 0) goto done3;
    done:
    value3 = *(__int64*)((char*)result + 8);
    if (value3 != 0) {
        value4 = *(__int64*)result;
        value5 = value3 + -1;
        if (value4 != 0) {
            if ((unsigned __int64)value5 < (unsigned __int64)value3) {
                ptr2 = value4 + (value5 << 1);
                goto done2;
            }
        }
        ptr2 = 0;
        done2:
        value6 = *(unsigned short*)ptr2;
        if (value6 == 10) goto done3;
        if (value6 == 13) goto done3;
    }
    return Text_Paragraph_AppendTermNull(result, *(__int64*)((char*)obj + 0x10), *(__int64*)((char*)obj + 0x38));
    done3:
    return result;
}
}   // namespace f4m_14227a590

// @f4 0x14227a840
// Scaleform::Render::Text::Paragraph::TextBuffer::Free   text_styledtext.cpp:55
namespace f4m_14227a850 {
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
    void* m8; // +0x8
    void* m10; // +0x10
};

extern Object* Scaleform_Memory_pGlobalHeap;

int Paragraph_TextBuffer_Free(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
    apArg1->m0 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    return 0;
}
}   // namespace f4m_14227a850

// @f4 0x14227a880
// Scaleform::Render::Text::Paragraph::FreeText   text_styledtext.h:272
namespace f4m_14227a890 {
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
    void* m8; // +0x8
    void* m10; // +0x10
};

extern Object* Scaleform_Memory_pGlobalHeap;

int Text_Paragraph_FreeText(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
    apArg1->m0 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    return 0;
}
}   // namespace f4m_14227a890

// @f4 0x14227a9a0
// Scaleform::Render::Text::Paragraph::GetCharactersIterator   text_styledtext.h:237
namespace f4m_14227a9b0 {
void Paragraph_CharactersIterator_ctor(void*, void*);

void* Text_Paragraph_GetCharactersIterator(void* apArg1, void* apArg2)
{
    Paragraph_CharactersIterator_ctor(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_14227a9b0

// @f4 0x14227aa10
// Scaleform::Render::Text::StyledText::GetHtml   text_styledtext.cpp:1482
namespace f4m_14227aa20 {
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_String_ctor(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_ctor(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern uint64_t Text_StyledText_GetHtml(uint64_t, uint64_t);

uint64_t Text_StyledText_GetHtml_2(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint8_t buffer38 [48];

  Scaleform_StringBuffer_ctor((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
  value1 = Text_StyledText_GetHtml((uint64_t)(argument1), (uint64_t)(buffer38));
  Scaleform_String_ctor((uint64_t)(argument2), (uint64_t)(value1));
  Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  return argument2;
}
}   // namespace f4m_14227aa20

// @f4 0x14227aa70
// Scaleform::Render::Text::StyledText::GetHtml   text_styledtext.cpp:1488
namespace f4m_14227aa80 {
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_String_op_assign_2(uint64_t, uint64_t);
extern uint64_t Text_StyledText_GetHtml(uint64_t, uint64_t);

uint64_t Text_StyledText_GetHtml_3(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint8_t buffer38 [48];

  Scaleform_StringBuffer_ctor((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
  value1 = Text_StyledText_GetHtml((uint64_t)(argument1), (uint64_t)(buffer38));
  Scaleform_String_op_assign_2((uint64_t)(argument2), (uint64_t)(value1));
  Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  return argument2;
}
}   // namespace f4m_14227aa80

// @f4 0x14227c710
// Scaleform::Render::Text::Paragraph::GetIterator   text_styledtext.cpp:403
namespace f4m_14227c720 {
namespace Scaleform
{
namespace Render
{
namespace Text
{
class Paragraph
{
public:
    class StyledTextRun
    {
    public:
        StyledTextRun() : m_a(0), m_b(0), m_c(0), m_d(0)
        {
        }

        unsigned __int64 m_a;                               // +0x00
        unsigned __int64 m_b;                               // +0x08
        unsigned __int64 m_c;                               // +0x10
        unsigned __int64 m_d;                               // +0x18
    };

    class RangeDataArrayConstIterator
    {
    public:
        explicit RangeDataArrayConstIterator(void const* pArray) : m_pArray(pArray), m_uiIndex(0)
        {
        }

        void const* m_pArray;                               // +0x00
        unsigned __int64 m_uiIndex;                         // +0x08
    };

    class FormatRunIterator
    {
    public:
        explicit FormatRunIterator(Paragraph const& rParagraph)
            : PlaceHolder()
            , pFormatInfo(rParagraph.FormatInfo)
            , FormatIterator(rParagraph.FormatInfo)
            , pText(rParagraph.m_pad_0000)
            , CurTextIndex(0)
        {
        }

        StyledTextRun PlaceHolder;                          // +0x00
        void const* pFormatInfo;                            // +0x20
        RangeDataArrayConstIterator FormatIterator;         // +0x28
        void const* pText;                                  // +0x38
        unsigned __int64 CurTextIndex;                      // +0x40
    };

    FormatRunIterator GetIterator() const;

    unsigned char m_pad_0000[0x20];                         // +0x00 Text + pFormat
    unsigned char FormatInfo[0x18];                         // +0x20
};
}
}
}

// src: PC_PDB_2019 0x14227c720
Scaleform::Render::Text::Paragraph::FormatRunIterator Scaleform::Render::Text::Paragraph::GetIterator() const
{
    return FormatRunIterator(*this);
}
}   // namespace f4m_14227c720

// @f4 0x14227c740
// Scaleform::Render::Text::Paragraph::GetIteratorAt   text_styledtext.cpp:408
namespace f4m_14227c750 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Paragraph_FormatRunIterator_ctor(void*, void*, Object*, void*);

void* Text_Paragraph_GetIteratorAt(Object* apArg1, void* apArg2, void* apArg3)
{
    Paragraph_FormatRunIterator_ctor(apArg2, &apArg1->m20, apArg1, apArg3);
    return apArg2;
}
}   // namespace f4m_14227c750

// @f4 0x14227c830
// Scaleform::Render::Text::StyledText::GetLastParagraph   text_styledtext.cpp:984
namespace f4m_14227c840 {
struct FUN_14227c840_Entry
{
    uint64_t value;
};

struct FUN_14227c840_Array
{
    FUN_14227c840_Entry* entries;
    int64_t count;
};

struct FUN_14227c840_Object
{
    uint8_t unknown000[0x18];
    FUN_14227c840_Array array;
};

uint64_t Text_StyledText_GetLastParagraph(FUN_14227c840_Object* object)
{
    int64_t index = object->array.count - 1;
    FUN_14227c840_Array* array = &object->array;
    if (array != nullptr && index >= 0 && index < (int32_t)array->count)
        return array->entries[index].value;
    return 0;
}
}   // namespace f4m_14227c840

// @f4 0x14227c860
// Scaleform::Render::Text::StyledText::GetLastParagraph   text_styledtext.cpp:994
namespace f4m_14227c870 {
struct FUN_14227c840_Entry
{
    uint64_t value;
};

struct FUN_14227c840_Array
{
    FUN_14227c840_Entry* entries;
    int64_t count;
};

struct FUN_14227c840_Object
{
    uint8_t unknown000[0x18];
    FUN_14227c840_Array array;
};

uint64_t Text_StyledText_GetLastParagraph_2(FUN_14227c840_Object* object)
{
    int64_t index = object->array.count - 1;
    FUN_14227c840_Array* array = &object->array;
    if (array != nullptr && index >= 0 && index < (int32_t)array->count)
        return array->entries[index].value;
    return 0;
}
}   // namespace f4m_14227c870

// @f4 0x14227c890
// Scaleform::Render::Text::Paragraph::GetLength   text_styledtext.cpp:549
namespace f4m_14227c8a0 {
// src: PC_PDB_2019 0x14227c8a0 Scaleform::Render::Text::Paragraph::GetLength (Text_StyledText.obj)
// Q14: hand-shaped from library claim L0724 (flipped compound return); the true arm re-reads Size,
// which gives the game's separate decrement instead of reusing len - 1.
struct TextBuffer
{
    wchar_t* pText;
    uint64_t Size;

    const wchar_t* GetCharPtrAt(uint64_t pos) const
    {
        if (!pText || pos >= Size)
            return 0;
        return &pText[pos];
    }
};

uint64_t Text_Paragraph_GetLength(const TextBuffer* self)
{
    uint64_t len = self->Size;
    if (len && *self->GetCharPtrAt(len - 1) == 0)
        return self->Size - 1;
    return len;
}
}   // namespace f4m_14227c8a0

// @f4 0x14227c8c0
// Scaleform::Render::Text::StyledText::GetLength   text_styledtext.cpp:1687
namespace f4m_14227c8d0 {
namespace Scaleform { namespace Render { namespace Text {
class Paragraph {
public:
    struct TextBuffer {
        const wchar_t* GetCharPtrAt(size_t pos) const { return (pText && pos < Size) ? pText + pos : 0; }
        size_t GetSize() const { return Size; }
        wchar_t* pText;   // 00
        size_t Size;      // 08
    };
    size_t GetLength() const {
        size_t len = Text.GetSize();
        if (HasTermNull())
            --len;
        return len;
    }
    bool HasTermNull() const {
        size_t sz = Text.GetSize();
        return sz > 0 && *Text.GetCharPtrAt(sz - 1) == 0;
    }
    TextBuffer Text;
};
template <class T>
struct ArrayLHView {
    struct ConstIterator {
        ConstIterator(const ArrayLHView* p, intptr_t i) : pArray(p), CurIndex(i) {}
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->Size; }
        void operator++() {
            if (pArray) {
                if (CurIndex < (intptr_t)pArray->Size)
                    ++CurIndex;
            }
        }
        const T& operator*() const { return pArray->Data[CurIndex]; }
        const ArrayLHView* pArray;
        intptr_t CurIndex;
    };
    ConstIterator Begin() const { return ConstIterator(this, 0); }
    T* Data;
    size_t Size;
    size_t Capacity;
};
class StyledText {
public:
    size_t GetLength() const;
    uint64_t unk00, unk08, unk10;
    ArrayLHView<Paragraph*> Paragraphs;   // 18
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14227c8d0
size_t StyledText::GetLength() const {
    size_t length = 0;
    ArrayLHView<Paragraph*>::ConstIterator it = Paragraphs.Begin();
    for (; !it.IsFinished(); ++it) {
        const Paragraph* ppara = *it;
        length += ppara->GetLength();
    }
    return length;
}
}   // namespace f4m_14227c8d0

// @f4 0x14227c930
// Scaleform::Render::Text::Paragraph::TextBuffer::GetLength   text_styledtext.cpp:204
namespace f4m_14227c940 {
namespace Scaleform {
namespace Render {
namespace Text {

struct Paragraph
{
    struct TextBuffer
    {
        wchar_t* pText;
        unsigned __int64 Size;
        unsigned __int64 Allocated;

        unsigned __int64 GetLength() const;
    };
};

// src: PC_PDB_2019 0x14227c940
unsigned __int64 Paragraph::TextBuffer::GetLength() const
{
    int n = (int)Size;
    if (n > 0 && pText[n - 1] == 0)
        return Size - 1;
    return Size;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14227c940

// @f4 0x14227c960
// Scaleform::Render::Text::StyledText::GetNearestParagraphByIndex   text_styledtext.cpp:1244
namespace f4m_14227c970 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0)
            {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val))
                {
                    first = middle + 1;
                    len = len - half - 1;
                }
                else
                    len = half;
            }
            return (UPInt)first;
        }

        template <class Array, class Value, class Less>
        UPInt LowerBound(const Array& arr, const Value& val, Less less)
        {
            return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
        }
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
                void* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return const_cast<StyledText*>(this)->GetParagraphByIndex(index, pindexInParagraph);
                }

                void GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const;
                ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph);

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227c970
            StyledText::ParagraphsIterator StyledText::GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
            {
                UPInt size = Paragraphs.GetSize();
                if (size > 0)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i == size)
                        --i;
                    ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                    if (pindexInParagraph)
                        *pindexInParagraph = index - (*it)->GetStartIndex();
                    return it;
                }
                return ParagraphsIterator();
            }
        }
    }
}
}   // namespace f4m_14227c970

// @f4 0x14227ca40
// Scaleform::Render::Text::StyledText::GetParagraphByIndex   text_styledtext.cpp:1231
namespace f4m_14227ca50 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::GetParagraphByIndex
// src: PC_PDB_2019 0x14227ca50
namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long           SPInt;

namespace Alg {

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

}

namespace Render {
namespace Text {

class Paragraph
{
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetSize() const       { return Text.Size; }

private:
    struct TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    } Text;
    char pad1[32];
    UPInt StartIndex;
};

template<class T> class ArrayLH
{
public:
    class Iterator
    {
        ArrayLH* pArray;
        SPInt    CurIndex;
    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(ArrayLH* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator operator+(int n) const { return Iterator(pArray, CurIndex + n); }
        T& operator*() const { return (*pArray)[CurIndex]; }
        T* operator->() const { return &(*pArray)[CurIndex]; }
    };

    T*      pData;
    UPInt   Size;
    UPInt   Capacity;

    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return pData[i]; }
    const T& operator[](UPInt i) const { return pData[i]; }
    Iterator Begin() { return Iterator(this); }
};

class ParagraphPtrWrapper
{
    mutable Paragraph* pPara;
public:
    ParagraphPtrWrapper() : pPara(0) {}
    Paragraph* GetPtr() { return pPara; }
    const Paragraph* GetPtr() const { return pPara; }
    operator const Paragraph*() const { return pPara; }
};

class StyledText
{
public:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };

    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;

    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);

private:
    char                    pad0[16];
    void*                   pTextAllocator;
    ParagraphArrayType      Paragraphs;
};

StyledText::ParagraphsIterator StyledText::GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
    {
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
            *pindexInParagraph = index - it->GetPtr()->GetStartIndex();
        return it;
    }
    return ParagraphsIterator();
}

}
}
}
}   // namespace f4m_14227ca50

// @f4 0x14227cb30
// Scaleform::Render::Text::StyledText::GetParagraphByIndex   text_styledtext.h:564
namespace f4m_14227cb40 {
void Text_StyledText_GetParagraphByIndex(void*, void*);

void* Text_StyledText_GetParagraphByIndex_2(void* apArg1, void* apArg2)
{
    Text_StyledText_GetParagraphByIndex(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14227cb40

// @f4 0x14227cbe0
// Scaleform::Render::Text::Paragraph::CharactersIterator::GetRemainingTextPtr   text_styledtext.cpp:863
namespace f4m_14227cbf0 {
// src: reasoned (peek: the slice holds data and length; report the remainder and point past the used run.
//              lengths are the pack's declared unsigned __int64, which is why the guard is jae, not jge)

struct Slice
{
    wchar_t* m_data;     // +0x00
    uint64_t m_len;      // +0x08
};

struct Holder
{
    uint8_t  pad00[0x30];
    Slice*   m_slice;    // +0x30
    uint64_t m_count;    // +0x38
};

wchar_t const* Paragraph_CharactersIterator_GetRemainingTextPtr(Holder const* self, uint64_t* out)
{
    if (self->m_slice == 0 || self->m_count >= self->m_slice->m_len)
    {
        *out = 0;
        return 0;
    }

    if (out)
        *out = self->m_slice->m_len - self->m_count;

    return self->m_slice->m_data + self->m_count;
}
}   // namespace f4m_14227cbf0

// @f4 0x14227cc40
// Scaleform::Render::Text::Paragraph::GetSize   text_styledtext.h:254
namespace f4m_14227cc50 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Text_Paragraph_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Text_Paragraph_GetSize()
{
    return form;
}
}   // namespace f4m_14227cc50

// @f4 0x14227cc50
// Scaleform::Render::Text::Paragraph::TextBuffer::GetSize   text_styledtext.h:104
namespace f4m_14227cc60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Paragraph_TextBuffer_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Paragraph_TextBuffer_GetSize()
{
    return form;
}
}   // namespace f4m_14227cc60

// @f4 0x14227cc70
// Scaleform::Render::Text::Paragraph::GetText   text_styledtext.h:258
namespace f4m_14227cc80 {
__int64 Text_Paragraph_GetText(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14227cc80

// @f4 0x14227cc80
// Scaleform::Render::Text::Paragraph::GetText   text_styledtext.h:257
namespace f4m_14227cc90 {
// Scaleform::Render::Text::Paragraph layout from the development-build symbols.
namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph {
public:
    // TextBuffer holds the paragraph's wide-character text; its first member is
    // the pointer returned by GetText().
    struct TextBuffer {
        wchar_t const* pData;
    };

    TextBuffer Text;

    wchar_t const* GetText() const;
};

// src: PC_PDB_2019 0x14227cc90
wchar_t const* Paragraph::GetText() const {
    return Text.pData;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14227cc90

// @f4 0x14227cc90
// Scaleform::Render::Text::StyledText::GetText   text_styledtext.cpp:1700
namespace f4m_14227cca0 {
void Scaleform_String_ctor_2(void*, void*);
void Text_StyledText_GetText(void*, void*);

void* Text_StyledText_GetText_2(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_2(apArg2, apArg2);
    Text_StyledText_GetText(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14227cca0

// @f4 0x14227ccd0
// Scaleform::Render::Text::StyledText::GetText   text_styledtext.cpp:1707
namespace f4m_14227cce0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class String
    {
    public:
        void operator=(const char* pstr);
        void AppendString(const wchar_t* pstr, SPInt len = -1);

        void* pData;
    };

    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        class ConstIterator
        {
        public:
            ConstIterator(const ArrayLH* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            const T& operator*() const { return (*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            const ArrayLH* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt index) const { return Data[index]; }
        ConstIterator Begin() const { return ConstIterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class ParagraphFormat;
            class TextFormat;

            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;

                String& GetText(String* retStr) const;

                Ptr<Allocator> pTextAllocator;
                ParagraphArray Paragraphs;
                Ptr<ParagraphFormat> pDefaultParagraphFormat;
                Ptr<TextFormat> pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227cce0
            String& StyledText::GetText(String* retStr) const
            {
                *retStr = "";
                ParagraphArray::ConstIterator paraIter = Paragraphs.Begin();
                for (; !paraIter.IsFinished(); ++paraIter)
                {
                    const Paragraph& para = **paraIter;
                    const wchar_t* ptext = para.GetText();
                    retStr->AppendString(ptext, para.GetLength());
                }
                return *retStr;
            }
        }
    }
}
}   // namespace f4m_14227cce0

// @f4 0x14227cd70
// Scaleform::Render::Text::StyledText::GetText   text_styledtext.cpp:1722
namespace f4m_14227cd80 {
extern "C" void* memcpy(void* dst, const void* src, size_t n);
extern "C" unsigned __int64 Text_StyledText_GetLength(const void* thisPtr);
extern "C" bool Scaleform_WStringBuffer_Resize(void* thisPtr, unsigned __int64 newSize);

namespace Scaleform {

class WStringBuffer
{
public:
    bool Resize(unsigned __int64 newSize);
    wchar_t* pText;
    unsigned __int64 Length;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template<class T, int N> struct AllocatorLH {};

template<class T, class A, class P>
struct ArrayData
{
    T* Data;
    unsigned __int64 Size;
    P Policy;
};

template<class D>
class ArrayBase
{
public:
    unsigned __int64 GetSize() const { return Data.Size; }

    class Iterator
    {
    public:
        Iterator(const ArrayBase* a) : pArray(a), Index(0) {}
        bool IsFinished() const { return !pArray || Index < 0 || Index >= (__int64)(int)pArray->GetSize(); }
        void operator++() { if (Index < (__int64)pArray->GetSize()) ++Index; }
        const typename D::Type& operator*() const { return pArray->Data.Data[Index]; }
        const ArrayBase* pArray;
        __int64 Index;
    };

    D Data;
};

namespace Render { namespace Text {

class Paragraph
{
public:
    wchar_t* pText;
    unsigned __int64 Size;

    wchar_t* At(unsigned __int64 i) const
    {
        if (!pText || i >= Size)
            return 0;
        return pText + i;
    }
};

class StyledText
{
public:
    struct ParagraphPtrWrapper
    {
        Paragraph* pPara;
    };
    template<class T, class A, class P>
    struct Data2 : ArrayData<T, A, P> { typedef T Type; };
    typedef ArrayBase<Data2<ParagraphPtrWrapper, AllocatorLH<ParagraphPtrWrapper, 2>, ArrayDefaultPolicy> > ParagraphsArray;

    unsigned __int64 GetLength() const;
    void GetText(WStringBuffer* pBuffer) const;

    char pad[0x18];
    ParagraphsArray Paragraphs;
};

// src: PC_PDB_2019 0x14227cd80
void StyledText::GetText(WStringBuffer* pBuffer) const
{
    unsigned __int64 length = GetLength();
    pBuffer->Resize(length + 1);
    ParagraphsArray::Iterator it(&Paragraphs);
    unsigned __int64 position = 0;
    for (; !it.IsFinished(); ++it)
    {
        const Paragraph* paragraph = (*it).pPara;
        wchar_t* text = paragraph->pText;
        unsigned __int64 size = paragraph->Size;
        if (size)
        {
            if (*paragraph->At(size - 1) == 0)
                size = paragraph->Size - 1;
        }
        memcpy(pBuffer->pText + position, text, size * sizeof(wchar_t));
        position += size;
    }
    pBuffer->pText[position] = 0;
}

}}}
}   // namespace f4m_14227cd80

// @f4 0x14227ce40
// Scaleform::Render::Text::StyledText::GetText   text_styledtext.cpp:1742
namespace f4m_14227ce50 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0)
            {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val))
                {
                    first = middle + 1;
                    len = len - half - 1;
                }
                else
                    len = half;
            }
            return (UPInt)first;
        }

        template <class Array, class Value, class Less>
        UPInt LowerBound(const Array& arr, const Value& val, Less less)
        {
            return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
        }
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextBuffer Text;
                void* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return const_cast<StyledText*>(this)->GetParagraphByIndex(index, pindexInParagraph);
                }

                void GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const;

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227ce50
            void StyledText::GetText(WStringBuffer* pBuffer, UPInt startPos, UPInt endPos) const
            {
                if (endPos == ~(UPInt)0)
                    endPos = GetLength();
                UPInt len = endPos - startPos;
                pBuffer->Resize(len + 1);

                UPInt indexInParagraph = 0;
                ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInParagraph);
                UPInt nextPos = 0;
                for (; !paraIter.IsFinished() && len > 0; ++paraIter)
                {
                    const Paragraph& para = **paraIter;
                    UPInt lengthToCopy = para.GetLength() - indexInParagraph;
                    if (lengthToCopy > len)
                        lengthToCopy = len;
                    memcpy(pBuffer->GetBuffer() + nextPos, para.GetText() + indexInParagraph, lengthToCopy * sizeof(wchar_t));
                    nextPos += lengthToCopy;
                    len -= lengthToCopy;
                    indexInParagraph = 0;
                }
                pBuffer->GetBuffer()[nextPos] = 0;
            }
        }
    }
}
}   // namespace f4m_14227ce50

// @f4 0x14227d310
// Scaleform::Render::Text::StyledText::GetTextAndParagraphFormat   text_styledtext.cpp:1416
namespace f4m_14227d320 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class WStringBuffer
    {
    public:
        bool Resize(UPInt size);
        wchar_t* GetBuffer() const { return pText; }

        wchar_t* pText;
        UPInt Length;
        UPInt Reserved;
    };

    namespace Alg
    {
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0)
            {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val))
                {
                    first = middle + 1;
                    len = len - half - 1;
                }
                else
                    len = half;
            }
            return (UPInt)first;
        }

        template <class Array, class Value, class Less>
        UPInt LowerBound(const Array& arr, const Value& val, Less less)
        {
            return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
        }
    }

    template <class T>
    class ArrayLH
    {
    public:
        typedef ArrayLH<T> SelfType;

        class Iterator
        {
        public:
            Iterator() : pArray(0), CurIndex(-1) {}
            Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

            T& operator*() const { return (*pArray)[CurIndex]; }
            T* operator->() const { return &(*pArray)[CurIndex]; }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
        Iterator Begin() { return Iterator(this); }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;
            class ParagraphFormat;

            class Paragraph
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
                    const wchar_t* ToWStr() const { return pText; }
                    const wchar_t* GetCharPtrAt(UPInt pos) const
                    {
                        if (!pText || pos >= Size)
                            return 0;
                        return pText + pos;
                    }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                const wchar_t* GetText() const { return Text.ToWStr(); }
                UPInt GetSize() const { return Text.GetSize(); }
                UPInt GetStartIndex() const { return StartIndex; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    UPInt len = Text.GetSize();
                    if (HasTermNull())
                        --len;
                    return len;
                }

                TextFormat* GetTextFormatPtr(UPInt pos) const;
                ParagraphFormat* GetFormat() const { return pFormat; }

                TextBuffer Text;
                ParagraphFormat* pFormat;
                void* unk20;
                void* unk28;
                void* unk30;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();

                int RefCount;
            };

            class StyledText : public StyledTextBase
            {
            public:
                struct ParagraphPtrWrapper
                {
                    Paragraph* operator->() const { return pPara; }
                    Paragraph& operator*() const { return *pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

                struct ParagraphComparator
                {
                    static int Compare(const ParagraphPtrWrapper& p, UPInt index)
                    {
                        const Paragraph* ppara = p.operator->();
                        UPInt startIndex = ppara->GetStartIndex();
                        if (index >= startIndex && index < startIndex + ppara->GetSize())
                            return 0;
                        return int(startIndex - index);
                    }
                    static bool Less(const ParagraphPtrWrapper& p, UPInt index) { return Compare(p, index) < 0; }
                };

                UPInt GetLength() const;

                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
                {
                    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
                    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
                    {
                        ParagraphsIterator it = Paragraphs.Begin() + (int)i;
                        if (pindexInParagraph)
                            *pindexInParagraph = index - (*it)->GetStartIndex();
                        return it;
                    }
                    return ParagraphsIterator();
                }
                ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph) const
                {
                    return const_cast<StyledText*>(this)->GetParagraphByIndex(index, pindexInParagraph);
                }

                bool GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt, UPInt index);
                const ParagraphFormat* GetDefaultParagraphFormat() const { return pDefaultParagraphFormat; }
                const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                ParagraphFormat* pDefaultParagraphFormat;
                TextFormat* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227d320
            bool StyledText::GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** ppdestParaFmt, UPInt index)
            {
                UPInt indexInPara;
                ParagraphsIterator paraIter = GetParagraphByIndex(index, &indexInPara);
                const TextFormat* ptextfmt = 0;
                const ParagraphFormat* pparafmt = 0;
                bool rv = false;
                if (!paraIter.IsFinished())
                {
                    Paragraph* ppara = paraIter->operator->();
                    ptextfmt = ppara->GetTextFormatPtr(indexInPara);
                    pparafmt = ppara->GetFormat();
                    rv = true;
                }
                if (!ptextfmt)
                    ptextfmt = GetDefaultTextFormat();
                if (!pparafmt)
                    pparafmt = GetDefaultParagraphFormat();
                if (ppdestTextFmt)
                    *ppdestTextFmt = ptextfmt;
                if (ppdestParaFmt)
                    *ppdestParaFmt = pparafmt;
                return rv;
            }
        }
    }
}
}   // namespace f4m_14227d320

// @f4 0x14227d9d0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDe   sf_array.h:597
namespace f4m_14227d9e0 {
void* memmove_f(void* dst, const void* src, size_t count);   // memmove (statically linked)

namespace Scaleform {
struct ArrayDefaultPolicy {
};
template <class T, int SID>
struct AllocatorLH {
    static void Construct(T* p) { ::new (p) T(); }
    static void Construct(T* p, const T& src) { ::new (p) T(src); }
    static void ConstructArray(T* p, size_t count) {
        for (size_t i = 0; i < count; ++i, ++p)
            Construct(p);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;          // 00
    size_t Size;      // 08
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

template <class ArrayDataT>
class ArrayBase {
public:
    typedef typename ArrayDataT::ValueType ValueType;
    void InsertAt(size_t index, const ValueType& val);
    ArrayDataT Data;
};

namespace Render { namespace Text {
class Paragraph;
class StyledText {
public:
    class ParagraphPtrWrapper {
    public:
        ParagraphPtrWrapper() : pPara(0) {}
        ParagraphPtrWrapper(const ParagraphPtrWrapper& o) : pPara(o.pPara) { const_cast<ParagraphPtrWrapper&>(o).pPara = 0; }
        Paragraph* pPara;
    };
};
}}
}

typedef Scaleform::Render::Text::StyledText::ParagraphPtrWrapper ParaPtr;
typedef Scaleform::AllocatorLH<ParaPtr, 2> ParaAllocator;

namespace Scaleform {
template <>
struct ArrayData<ParaPtr, ParaAllocator, ArrayDefaultPolicy> : ArrayDataBase<ParaPtr, ParaAllocator, ArrayDefaultPolicy> {
    typedef ParaPtr ValueType;
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            ParaAllocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
}

typedef Scaleform::ArrayData<ParaPtr, ParaAllocator, Scaleform::ArrayDefaultPolicy> ParaArrayData;

// src: PC_PDB_2019 0x14227d9e0
template <>
void Scaleform::ArrayBase<ParaArrayData>::InsertAt(size_t index, const ParaPtr& val) {
    Data.Resize(Data.Size + 1);
    if (index < Data.Size - 1)
        memmove_f(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(ParaPtr));
    ParaAllocator::Construct(Data.Data + index, val);
}
}   // namespace f4m_14227d9e0

// @f4 0x14227dd30
// Scaleform::Render::Text::Paragraph::InsertString   text_styledtext.h:263
namespace f4m_14227dd40 {
struct TextBuffer_14227efb0;

struct StringTable_14227dd40
{
    uint8_t unk00[0x20];       
    uint8_t unk20[0x24];       
    uint16_t count;            
};

wchar_t* Paragraph_TextBuffer_CreatePosition(void* table, void* context, const wchar_t* name, int64_t length);
void Scaleform_RangeDataArray_ExpandRange(void* entries, const wchar_t* name, int64_t length);
extern "C" void Text_Paragraph_SetTermNullFormat(TextBuffer_14227efb0*);

void Text_Paragraph_InsertString(StringTable_14227dd40* table, void* context, const wchar_t* text, const wchar_t* name, int64_t length)
{
    if (length == 0)
        return;

    if (length == -1)
    {
        int64_t index = 0;
        while (text[index] != 0)
            ++index;
        length = index;
    }

    if (length == 0)
        return;

    wchar_t* buffer = Paragraph_TextBuffer_CreatePosition(table, context, name, length);
    Scaleform_RangeDataArray_ExpandRange(table->unk20, name, length);
    ++table->count;

    if (buffer != 0)
    {
        memcpy(buffer, text, (size_t)(length * 2));
        Text_Paragraph_SetTermNullFormat(reinterpret_cast<TextBuffer_14227efb0*>(table));
        ++table->count;
    }
}
}   // namespace f4m_14227dd40

// @f4 0x14227ddf0
// Scaleform::Render::Text::Paragraph::InsertString   text_styledtext.cpp:438
namespace f4m_14227de00 {
// src: PC_PDB_2019 0x14227de00

namespace Scaleform {

template<class T> class Ptr { public: T* pObject; };
template<class T> class RangeData {
public:
    unsigned __int64 StartIndex;
    unsigned __int64 Length;
    T Value;
};
struct ArrayDefaultPolicy {};
template<class T, unsigned N, class P> class ArrayLH {};
template<class T, class A> class RangeDataArray {
    unsigned char storage[24];
public:
    void ExpandRange(long long, unsigned __int64);
    void SetRange(RangeData<T> const&);
};

namespace Render { namespace Text {

class Allocator;

class TextFormat {
public:
    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned char pad10[32];
    void* pImageDesc;
    void* pFontHandle;
    unsigned long ColorV;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
    ~TextFormat();
};

class Paragraph {
    class TextBuffer {
    public:
        wchar_t* pText;
        unsigned __int64 Size;
        unsigned __int64 Allocated;
        wchar_t* CreatePosition(Allocator*, unsigned __int64, unsigned __int64);
    };
    TextBuffer Text;
    void* pFormat;
    RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
    unsigned __int64 StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
public:
    void SetTermNullFormat();
    void InsertString(Allocator*, wchar_t const*, unsigned __int64, unsigned __int64, TextFormat const*);
};

extern "C" void* const Scaleform_Memory_pGlobalHeap;

void Paragraph::InsertString(Allocator* pallocator, wchar_t const* pstr,
                             unsigned __int64 pos, unsigned __int64 length,
                             TextFormat const* pnewFmt)
{
    if (length == 0)
        return;

    if (length == (unsigned __int64)-1)
    {
        unsigned __int64 len = 0;
        while (pstr[len])
            ++len;
        length = len;
    }

    if (length == 0)
        return;

    wchar_t* p = Text.CreatePosition(pallocator, pos, length);
    FormatInfo.ExpandRange((long long)pos, length);
    ++ModCounter;
    if (p == 0)
        return;

    memcpy(p, pstr, length + length);
    if (pnewFmt)
    {
        ++((TextFormat*)pnewFmt)->RefCount;
        ++((TextFormat*)pnewFmt)->RefCount;
        RangeData<Ptr<TextFormat> > range;
        range.StartIndex = pos;
        range.Length = length;
        range.Value.pObject = (TextFormat*)pnewFmt;
        FormatInfo.SetRange(range);

        TextFormat* pRangeFmt = range.Value.pObject;
        if (pRangeFmt != 0)
        {
            if (--pRangeFmt->RefCount == 0)
            {
                pRangeFmt->~TextFormat();
                void* alloc = Scaleform_Memory_pGlobalHeap;
                void** vtable = *(void***)alloc;
                ((void (*)(void*, void*))vtable[0xc])(alloc, pRangeFmt);
            }
        }
        if (--((TextFormat*)pnewFmt)->RefCount == 0)
        {
            ((TextFormat*)pnewFmt)->~TextFormat();
            void* alloc = Scaleform_Memory_pGlobalHeap;
            void** vtable = *(void***)alloc;
            ((void (*)(void*, void*))vtable[0xc])(alloc, (TextFormat*)pnewFmt);
        }
    }
    SetTermNullFormat();
    ++ModCounter;
}

} // Text
} // Render
} // Scaleform
}   // namespace f4m_14227de00

// @f4 0x14227df10
// Scaleform::Render::Text::StyledText::InsertString   text_styledtext.cpp:1844
namespace f4m_14227df20 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template<class T>
    struct ArrayLHStandIn
    {
        T*    Data;
        UPInt Size;
        UPInt Capacity;
    };

    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    namespace Render { namespace Text
    {
        class Allocator;
        class TextFormat;
        class ParagraphFormat;

        class StyledText : public RefCountNTSImplCore
        {
        public:
            enum NewLinePolicy
            {
                NLP_ReplaceCRLF,
                NLP_IgnoreCRLF,
                NLP_CompressCRLF
            };

            class ParagraphPtrWrapper;

            UPInt InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy);
            UPInt InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy,
                               const TextFormat* pdefTextFmt, const ParagraphFormat* pdefParaFmt);

            Ptr<Allocator>                      pTextAllocator;
            ArrayLHStandIn<ParagraphPtrWrapper> Paragraphs;
            Ptr<ParagraphFormat>                pDefaultParagraphFormat;
            Ptr<TextFormat>                     pDefaultTextFormat;
            uint8_t                             RTFlags;
        };

        // Inserts with the default text and paragraph formats.
        // src: PC_PDB_2019 0x14227df20
        UPInt StyledText::InsertString(const wchar_t* pstr, UPInt pos, UPInt length, NewLinePolicy newLinePolicy)
        {
            return InsertString(pstr, pos, length, newLinePolicy, pDefaultTextFormat.GetPtr(), pDefaultParagraphFormat.GetPtr());
        }
    } }
}
}   // namespace f4m_14227df20

// @f4 0x14227e600
// Scaleform::Render::Text::StyledText::InsertStyledText   text_styledtext.cpp:2011
namespace f4m_14227e610 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::InsertStyledText
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_Alg.h (inline helpers inlined by the game in this function)
// src: PC_PDB_2019 0x14227e610
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned char    UByte;

enum StatBasicValues
{
    StatGroup_Default = 0,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1
};

enum GStatRenderer
{
    StatRender_Default        = 64,
    StatRender_Mem,
    StatRender_MeshStaging_Mem,
    StatRender_RenderPipeline_Mem,
    StatRender_MeshCacheMgmt_Mem,
    StatRender_RenderBuffer_Mem,
    StatRender_TreeCache_Mem,
    StatRender_TextureManager_Mem,
    StatRender_MatrixPool_Mem,
    StatRender_Text_Mem,
    StatRender_Font_Mem
};

namespace Alg {

template <typename T>
const T PMin(const T a, const T b)
{
    return (a < b) ? a : b;
}

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

}

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorLH
{
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T            ValueType;
    typedef Allocator    AllocatorType;
    typedef SizePolicy   SizePolicyType;

    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
};

template<class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType     ValueType;
    typedef typename ArrayData::AllocatorType AllocatorType;
    typedef ArrayBase<ArrayData>              SelfType;

    UPInt GetSize() const { return Data.Size; }

    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }

    class Iterator
    {
        SelfType* pArray;
        SPInt     CurIndex;
    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        Iterator operator+(int delta) const
        {
            return Iterator(pArray, CurIndex + delta);
        }
        ValueType& operator*() const { return (*pArray)[CurIndex]; }
        ValueType* operator->() const { return &(*pArray)[CurIndex]; }

        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

        SPInt GetIndex() const { return CurIndex; }
    };

    void PushBack(const ValueType& value);
    void InsertAt(UPInt index, const ValueType& value);

    Iterator Begin() { return Iterator(this); }
    Iterator Last()  { return Iterator(this, (SPInt)GetSize() - 1); }

protected:
    ArrayData Data;
};

template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};

template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

template<class T>
struct RangeData
{
    char Pad[16];
};

template<class T, class Array>
class RangeDataArray
{
public:
    Array Ranges;
};

namespace Render {
namespace Text {

class TextFormat
{
public:
    void Release() const;
};

class ParagraphFormat
{
public:
    void Release() const;
};

class Paragraph;

class Allocator
{
public:
    void Release() const;
    Paragraph* AllocateParagraph();
    Paragraph* AllocateParagraph(const Paragraph& para);
};

class Paragraph
{
    class TextBuffer
    {
public:
        ~TextBuffer();
    private:
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const
        {
            if (!pText || pos >= Size)
                return 0;
            return &pText[pos];
        }
    };

    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

public:
    ~Paragraph();
    void SetStartIndex(UPInt i) { StartIndex = i; }

    bool HasTermNull() const;
    bool HasNewLine() const;

    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const { return Text.GetSize(); }

    const ParagraphFormat* GetFormat() const { return pFormat.GetPtr(); }

    void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt length);
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    void Remove(UPInt startPos, UPInt endPos);
    void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);
    void Shrink(UPInt delta);

private:
    TextBuffer          Text;
    Ptr<ParagraphFormat> pFormat;
    TextFormatArrayType FormatInfo;
    UPInt               StartIndex;
    unsigned int        UniqueId;
    unsigned short      ModCounter;
};

class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        ParagraphPtrWrapper() : pPara(0) {}
        ParagraphPtrWrapper(Paragraph* ptr) : pPara(ptr) {}
        ~ParagraphPtrWrapper() { delete pPara; }
        Paragraph* GetPtr() { return pPara; }
        const Paragraph* GetPtr() const { return pPara; }
        Paragraph* operator->() { return pPara; }
        const Paragraph* operator->() const { return pPara; }
        operator Paragraph*() { return pPara; }
        operator const Paragraph*() const { return pPara; }
    };

    typedef ArrayLH<ParagraphPtrWrapper> ParagraphArrayType;
    typedef ParagraphArrayType::Iterator ParagraphsIterator;

private:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };

public:
    UPInt GetLength() const;
    UPInt InsertStyledText(const StyledText& text, UPInt pos, UPInt length);

    void CheckIntegrity() const {}

protected:
    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt) {}

    void SetMayHaveUrl() { RTFlags |= RTFlags_MayHaveUrl; }
    bool MayHaveUrl() const { return (RTFlags & RTFlags_MayHaveUrl) != 0; }

    ParagraphsIterator GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
    ParagraphsIterator GetParagraphIterator() { return Paragraphs.Begin(); }
    ParagraphsIterator GetParagraphIterator() const { return const_cast<StyledText*>(this)->Paragraphs.Begin(); }

    Allocator* GetAllocator() const;

    Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
    Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);
    Paragraph* InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt = 0);
    Paragraph* InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara);

    Paragraph* GetLastParagraph();
    void EnsureTermNull();

protected:
    mutable Ptr<Allocator>       pTextAllocator;
    ParagraphArrayType           Paragraphs;
    Ptr<ParagraphFormat>         pDefaultParagraphFormat;
    Ptr<TextFormat>              pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte RTFlags;
};

inline bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}

inline bool Paragraph::HasNewLine() const
{
    UPInt l = Text.GetSize();
    if (l > 0)
    {
        wchar_t c = *Text.GetCharPtrAt(l - 1);
        return (c == '\r' || c == '\n');
    }
    return false;
}

inline UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}

inline void Paragraph::Shrink(UPInt delta)
{
    UPInt len = GetSize();
    delta = Alg::PMin(delta, len);
    Remove(len - delta, len);
}

inline StyledText::ParagraphsIterator StyledText::GetNearestParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    if (Paragraphs.GetSize() > 0)
    {
        UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
        if (i == Paragraphs.GetSize())
            --i;
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
        {
            *pindexInParagraph = index - (*it)->GetStartIndex();
        }
        return it;
    }
    return ParagraphsIterator();
}

inline Paragraph* StyledText::GetLastParagraph()
{
    ParagraphsIterator paraIter = Paragraphs.Last();
    if (!paraIter.IsFinished())
    {
        return paraIter->GetPtr();
    }
    return 0;
}

inline void StyledText::EnsureTermNull()
{
    Paragraph* ppara = GetLastParagraph();
    if (!ppara)
        ppara = AppendNewParagraph();
    if (ppara && !ppara->HasNewLine())
    {
        ppara->AppendTermNull(pTextAllocator, pDefaultTextFormat);
    }
}

// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp:891 AppendNewParagraph,
// :912 AppendCopyOfParagraph, :932 InsertNewParagraph, :958 InsertCopyOfParagraph
// (defined in this TU before InsertStyledText, as in the real file; asserts stripped as in shipping)
Paragraph* StyledText::AppendNewParagraph(const ParagraphFormat* pdefParaFmt)
{
    UPInt sz = Paragraphs.GetSize();
    UPInt nextPos = 0;
    if (sz > 0)
    {
        Paragraph* ppara = Paragraphs[sz - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.PushBack(GetAllocator()->AllocateParagraph());

    sz = Paragraphs.GetSize();
    Paragraph* ppara = Paragraphs[sz - 1];
    ppara->SetFormat(pTextAllocator, (pdefParaFmt == 0) ? *pDefaultParagraphFormat : *pdefParaFmt);
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::AppendCopyOfParagraph(const Paragraph& srcPara)
{
    UPInt sz = Paragraphs.GetSize();
    UPInt nextPos = 0;
    if (sz > 0)
    {
        Paragraph* ppara = Paragraphs[sz - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.PushBack(GetAllocator()->AllocateParagraph(srcPara));

    sz = Paragraphs.GetSize();
    Paragraph* ppara = Paragraphs[sz - 1];
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt)
{
    if (iter.IsFinished())
        return AppendNewParagraph(pdefParaFmt);

    UPInt index = UPInt(iter.GetIndex());
    UPInt nextPos = 0;
    if (index > 0)
    {
        Paragraph* ppara = Paragraphs[index - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.InsertAt(index, GetAllocator()->AllocateParagraph());

    Paragraph* ppara = Paragraphs[index];
    ppara->SetFormat(pTextAllocator, (pdefParaFmt == 0) ? *pDefaultParagraphFormat : *pdefParaFmt);
    ppara->SetStartIndex(nextPos);
    return ppara;
}

Paragraph* StyledText::InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara)
{
    if (iter.IsFinished())
        return AppendCopyOfParagraph(srcPara);

    UPInt index = UPInt(iter.GetIndex());
    UPInt nextPos = 0;
    if (index > 0)
    {
        Paragraph* ppara = Paragraphs[index - 1];
        nextPos = ppara->GetStartIndex() + ppara->GetLength();
    }

    Paragraphs.InsertAt(index, GetAllocator()->AllocateParagraph(srcPara));

    Paragraph* ppara = Paragraphs[index];
    ppara->SetStartIndex(nextPos);
    return ppara;
}

UPInt StyledText::InsertStyledText(const StyledText& text, UPInt pos, UPInt length)
{
    UPInt textLen = text.GetLength();
    if (length == ~UPInt(0) || length > textLen)
        length = textLen;
    if (length == 0 || text.Paragraphs.GetSize() == 0)
        return 0;
    OnTextInserting(pos, length, "");

    UPInt indexInPara = 0;
    ParagraphsIterator destParaIter = GetNearestParagraphByIndex(pos, &indexInPara);

    if (destParaIter.IsFinished())
    {
        AppendNewParagraph();
        destParaIter = GetParagraphIterator();
        indexInPara = 0;
    }

    UPInt nextParaStartingPos = (!destParaIter.IsFinished()) ? (*destParaIter)->GetStartIndex() : 0;
    if (text.Paragraphs.GetSize() == 1)
    {
        Paragraph* pdestPara = *destParaIter;
        const Paragraph* psrcPara = text.Paragraphs[0];
        pdestPara->Copy(pTextAllocator, *psrcPara, 0, indexInPara, psrcPara->GetLength());
        if (indexInPara == 0)
            pdestPara->SetFormat(pTextAllocator, *psrcPara->GetFormat());

        nextParaStartingPos += pdestPara->GetSize();
        ++destParaIter;
    }
    else
    {
        UPInt remainedLen = length;
        ParagraphsIterator srcParaIter = text.GetParagraphIterator();
        Paragraph* ppara = *destParaIter;
        ParagraphsIterator newParaIter = destParaIter;
        ++newParaIter;
        Paragraph& newPara = *InsertNewParagraph(newParaIter, ppara->GetFormat());

        newPara.Copy(pTextAllocator, *ppara, indexInPara, 0, ppara->GetSize() - indexInPara);

        UPInt remLen = ppara->GetSize();
        remLen -= indexInPara;

        Paragraph* psrcPara = *srcParaIter;
        ppara->Copy(pTextAllocator, *psrcPara, 0, indexInPara, psrcPara->GetLength());
        remainedLen -= psrcPara->GetLength();
        if (indexInPara == 0)
        {
            ppara->SetFormat(pTextAllocator, *psrcPara->GetFormat());
        }

        if (remLen > 0)
        {
            ppara->Shrink(remLen);
        }
        nextParaStartingPos += ppara->GetLength();

        ++destParaIter;
        ++srcParaIter;
        for (; !srcParaIter.IsFinished() && remainedLen > 0; ++srcParaIter, ++destParaIter)
        {
            const Paragraph* psrcPara = *srcParaIter;
            UPInt lenInPara = psrcPara->GetLength();

            if (lenInPara > remainedLen || (lenInPara == remainedLen && !psrcPara->HasNewLine()))
            {
                newPara.Copy(pTextAllocator, *psrcPara, 0, 0, lenInPara);
                newPara.SetFormat(pTextAllocator, *psrcPara->GetFormat());
                break;
            }
            InsertCopyOfParagraph(destParaIter, *psrcPara);
            remainedLen -= lenInPara;
            nextParaStartingPos += lenInPara;
        }
        newPara.SetStartIndex(nextParaStartingPos);
        nextParaStartingPos += newPara.GetLength();
        ++destParaIter;
    }

    for (; !destParaIter.IsFinished(); ++destParaIter)
    {
        Paragraph* ppara = *destParaIter;
        if (ppara->GetStartIndex() == nextParaStartingPos)
            break;
        ppara->SetStartIndex(nextParaStartingPos);
        nextParaStartingPos += ppara->GetSize();
    }
    EnsureTermNull();
    if (text.MayHaveUrl())
        SetMayHaveUrl();
    CheckIntegrity();
    return length;
}

}
}
}
}   // namespace f4m_14227e610

// @f4 0x14227ed20
// Scaleform::Render::Text::StyledText::ParagraphComparator::Less   text_styledtext.h:436
namespace f4m_14227ed30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            class Paragraph
            {
            public:
                uint8_t unknown000[0x8];
                uint64_t unknown008;
                uint8_t unknown010[0x28];
                uint64_t unknown038;
            };
        }
    }
}

int StyledText_ParagraphComparator_Less(const Scaleform::Render::Text::Paragraph* paragraph, unsigned __int64 index)
{
    uint64_t start = paragraph->unknown038;
    int cmp;
    if (index >= start && index < start + paragraph->unknown008)
        cmp = 0;
    else
        cmp = (int)(start - index);
    return cmp < 0;
}
}   // namespace f4m_14227ed30

// @f4 0x14227ed90
// Scaleform::Render::Text::StyledText::NewLineChar   text_styledtext.h:546
namespace f4m_14227eda0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};


int Text_StyledText_NewLineChar(Object* apArg1)
{
    return ((apArg1->m40 & 2) != 0 ? 0xd : 0xa);
}
}   // namespace f4m_14227eda0

// @f4 0x14227edd0
// Scaleform::Render::Text::StyledText::OnParagraphRemoving   text_styledtext.cpp:2285
namespace f4m_14227ede0 {
// Empty stub: returns immediately without touching any state.
void Text_StyledText_OnParagraphRemoving() {
}
}   // namespace f4m_14227ede0

// @f4 0x14227ee00
// Scaleform::Render::Text::StyledText::OnTextInserting   text_styledtext.cpp:2229
namespace f4m_14227ee10 {
// Empty stub: returns immediately without touching any state.
void Text_StyledText_OnTextInserting_2() {
}
}   // namespace f4m_14227ee10

// @f4 0x14227ee10
// Scaleform::Render::Text::StyledText::OnTextRemoving   text_styledtext.cpp:2234
namespace f4m_14227ee20 {
// Empty stub: returns immediately without touching any state.
void Text_StyledText_OnTextRemoving() {
}
}   // namespace f4m_14227ee20

// @f4 0x14227ee20
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDe   sf_array.h:503
namespace f4m_14227ee30 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack(int64_t *argument1,uint64_t *argument2)
{
  uint64_t *value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (uint64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
    *argument2 = 0;
  }
  return;
}
}   // namespace f4m_14227ee30

// @f4 0x14227ee70
// Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDefaultPolicy>::PushBac   sf_array.h:242
namespace f4m_14227ee80 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack(int64_t *argument1,uint64_t *argument2)
{
  uint64_t *value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value1 = (uint64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
    *argument2 = 0;
  }
  return;
}
}   // namespace f4m_14227ee80

// @f4 0x14227efa0
// Scaleform::Render::Text::Paragraph::Remove   text_styledtext.cpp:557
namespace f4m_14227efb0 {
struct TextOperation_14227efb0
{
    uint64_t unk00;              
};

struct TextBuffer_14227efb0
{
    uint16_t* text;              
    size_t length;               
    uint64_t unk10;              
    uint64_t unk18;              
    TextOperation_14227efb0 operation;  
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint32_t unk40;              
    uint16_t revision;           
};

extern "C" void Scaleform_RangeDataArray_RemoveRange(TextOperation_14227efb0* operation, size_t index, size_t count);
extern "C" void Text_Paragraph_SetTermNullFormat(TextBuffer_14227efb0* buffer);
extern "C" void memmove_f(void* dest, const void* src, size_t count);

void Text_Paragraph_Remove(TextBuffer_14227efb0* buffer, size_t index, size_t count)
{
    size_t removeCount = count;
    if (count == (size_t)-1)
        removeCount |= count;
    else
    {
        removeCount = count - index;
        if (removeCount == 0)
            return;
    }

    size_t length = buffer->length;
    if (index < length)
    {
        size_t end = index + removeCount;
        if (end >= length)
            buffer->length = index;
        else
        {
            uint16_t* text = buffer->text;
            memmove_f(text + index, text + end, (length - removeCount - index) * 2);
            buffer->length -= removeCount;
        }
    }

    Scaleform_RangeDataArray_RemoveRange(&buffer->operation, index, removeCount);
    Text_Paragraph_SetTermNullFormat(buffer);
    ++buffer->revision;
}
}   // namespace f4m_14227efb0

// @f4 0x14227f440
// Scaleform::Render::Text::Paragraph::TextBuffer::Remove   text_styledtext.cpp:131
namespace f4m_14227f450 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TextBuffer
{
    uint16_t* data;
    uint64_t count;
};

void memmove_f(void* destination, const void* source, uint64_t count);

void Paragraph_TextBuffer_Remove(TextBuffer* object, uint64_t index, uint64_t removeCount)
{
    if (index < object->count)
    {
        uint64_t end = index + removeCount;
        if (end >= object->count)
        {
            object->count = index;
            return;
        }
        uint16_t* data = object->data;
        uint64_t remaining = (object->count - index - removeCount) * 2;
        memmove_f(data + index, data + end, remaining);
        object->count -= removeCount;
    }
}
}   // namespace f4m_14227f450

// @f4 0x14227f560
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDe   sf_array.h:578
namespace f4m_14227f570 {
struct PtrArray_14227f570 {
    void** data;       
    uint64_t size;     
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(PtrArray_14227f570* array, PtrArray_14227f570* self, uint64_t index);
void Scaleform_ConstructorMov_Destruct_2(void** slot);
extern "C" void memmove_f(void*, const void*, size_t);

void Scaleform_ArrayBase_RemoveAt(PtrArray_14227f570* array, uint64_t index)
{
    if (array->size == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct(array, array, 0);
        return;
    }

    Scaleform_ConstructorMov_Destruct_2(&array->data[index]);

    void** dest = &array->data[index];
    memmove_f(dest, dest + 1, (array->size - index) * 8 - 8);
    --array->size;
}
}   // namespace f4m_14227f570

// @f4 0x14227f5d0
// Scaleform::Render::Text::StyledText::RemoveParagraph   text_styledtext.cpp:2132
namespace f4m_14227f5e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, void*);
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
    virtual void vf12(void*);
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayBase_RemoveAt(void*, void*);

void Text_StyledText_RemoveParagraph(Object* apArg1, Object4* apArg2, Object3* apArg3)
{
    apArg1->vf5(apArg3, apArg3);
    Scaleform_Memory_pGlobalHeap->vf12(apArg3->m0);
    apArg3->m0 = 0;
    apArg3->m10 = 0;
    apArg3->m8 = 0;
    if (apArg2->m0 != 0 && (__int64)apArg2->m8 >= 0)
    {
        if ((__int64)apArg2->m8 < (__int64)(__int64)apArg2->m0->m8)
        {
            Scaleform_ArrayBase_RemoveAt(apArg2->m0, apArg2->m8);
        }
    }
}
}   // namespace f4m_14227f5e0

// @f4 0x14227f970
// Scaleform::Render::Text::Paragraph::RemoveTermNull   text_styledtext.cpp:522
namespace f4m_14227f980 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    template <class C> class Ptr { public: C* pObject; };
    struct ArrayDefaultPolicy { UPInt Capacity; };
    template <class T, int SID, class SizePolicy> class ArrayLH { public: T* Data; UPInt Size; SizePolicy Policy; };
    template <class T> class RangeData { public: SPInt Index; UPInt Length; T Data; };

    template <class T, class Array>
    class RangeDataArray
    {
    public:
        void RemoveRange(SPInt startPos, UPInt length);
        Array Ranges;
    };

    namespace Render { namespace Text {

    class TextFormat;
    class ParagraphFormat;

    class Paragraph
    {
    public:
        class TextBuffer
        {
        public:
            wchar_t* pText;
            UPInt Size;
            UPInt Allocated;

            UPInt GetSize() const { return Size; }
            const wchar_t* GetCharPtrAt(UPInt pos) const
            {
                if (pText && pos < Size)
                    return &pText[pos];
                return 0;
            }
            void StripTrailingNull()
            {
                if (Size > 0 && pText[Size - 1] == 0)
                    --Size;
            }
        };

        bool HasTermNull() const
        {
            UPInt sz = Text.GetSize();
            return sz > 0 && *Text.GetCharPtrAt(sz - 1) == 0;
        }
        UPInt GetLength() const
        {
            UPInt sz = Text.GetSize();
            if (sz > 0 && HasTermNull())
                --sz;
            return sz;
        }

        void RemoveTermNull();

        TextBuffer Text;
        Ptr<ParagraphFormat> pFormat;
        RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> >, 2, ArrayDefaultPolicy> > FormatInfo;
        UPInt StartIndex;
        unsigned long UniqueId;
        unsigned short ModCounter;
    };

    // src: PC_PDB_2019 0x14227f980
    void Paragraph::RemoveTermNull()
    {
        if (HasTermNull())
        {
            FormatInfo.RemoveRange(GetLength(), 1);
            Text.StripTrailingNull();
        }
    }

    }}
}
}   // namespace f4m_14227f980

// @f4 0x14227fb40
// Scaleform::Render::Text::Style::Reset   text_styledtext.cpp:2375
namespace f4m_14227fb50 {
struct RefCountedBlock_142276d00;

struct Object_14227fb50;

struct Object_14227fb50
{
    uint8_t pad0[0x18];
    void* m18; 
    uint8_t pad20[0x30];
    unsigned char m50; 
};

struct StackObj20_14227fb50
{
    void* m0; 
    int m8; 
    uint8_t padc[0x4]; 
    void* m10; 
    uint64_t m18; 
    int m20; 
    uint8_t pad24[0x2c]; 
};

void* Text_TextFormat_ctor(void*, void*);
void Text_ParagraphFormat_dtor(RefCountedBlock_142276d00*);
void Text_TextFormat_dtor(RefCountedBlock_142276d00*);
void* Text_ParagraphFormat_op_assign(void*, void*);
void* Text_TextFormat_op_assign(Object_14227fb50*, void*);

void Text_Style_Reset(Object_14227fb50* apArg1)
{
    __unaligned StackObj20_14227fb50 tmp;
    void* result = Text_TextFormat_ctor(&tmp, apArg1->m18);
    Text_TextFormat_op_assign(apArg1, result);
    Text_TextFormat_dtor((RefCountedBlock_142276d00*)&tmp);
    tmp.m0 = 0;
    tmp.m8 = 1;
    tmp.m10 = 0;
    tmp.m18 = 0;
    tmp.m20 = 0;
    Text_ParagraphFormat_op_assign(&apArg1->m50, &tmp);
    Text_ParagraphFormat_dtor((RefCountedBlock_142276d00*)&tmp);
}
}   // namespace f4m_14227fb50

// @f4 0x14227fc20
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDe   sf_array.h:458
namespace f4m_14227fc30 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_14227fc30

// @f4 0x14227fcf0
// Scaleform::ArrayData<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14227fd00 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_14227fd00

// @f4 0x14227fdf0
// Scaleform::ArrayDataBase<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,Scaleform::AllocatorLH<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper,2>,Scaleform::ArrayDefaultPolicy>::Res   sf_array.h:176
namespace f4m_14227fe00 {
// src: PC_PDB_2019 0x14227fe00
// Scaleform ArrayDataBase<ParagraphPtrWrapper, AllocatorLH>::ResizeNoConstruct: shrinking destroys the dropped elements
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace Render
{
namespace Text
{
namespace StyledText
{
class ParagraphPtrWrapper
{
public:
    void* data;
};
}
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef Render::Text::StyledText::ParagraphPtrWrapper StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorLH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_14227fe00

// @f4 0x14227fe90
// Scaleform::Render::Text::Paragraph::StyledTextRun::Set   text_styledtext.h:160
namespace f4m_14227fea0 {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
    template <class T> class Ptr {
    public:
        T* pObject;
        Ptr& operator=(T* p)
        {
            if (p) ++p->RefCount;
            T* old = pObject;
            if (old && --old->RefCount == 0) delete old;
            pObject = p;
            return *this;
        }
    };

    namespace Render { namespace Text {
        class TextFormat {
        public:
            char pad[8];
            unsigned int RefCount;
            ~TextFormat() throw();
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        };

        class Paragraph {
        public:
            struct StyledTextRun {
                const wchar_t* pText;
                __int64 Index;
                unsigned __int64 Length;
                Ptr<TextFormat> pFormat;
                StyledTextRun& Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt);
            };
        };
    }}
}

// src: PC_PDB_2019 0x14227fea0
Scaleform::Render::Text::Paragraph::StyledTextRun& Scaleform::Render::Text::Paragraph::StyledTextRun::Set(const wchar_t* ptext, __int64 index, unsigned __int64 len, TextFormat* pfmt)
{
    pText = ptext;
    Index = index;
    Length = len;
    if (pfmt) ++pfmt->RefCount;
    TextFormat* old = pFormat.pObject;
    if (old && --old->RefCount == 0) delete old;
    pFormat.pObject = pfmt;
    return *this;
}
}   // namespace f4m_14227fea0

// @f4 0x14227ff90
// Scaleform::Render::Text::StyledText::SetDefaultParagraphFormat   text_styledtext.cpp:1457
namespace f4m_14227ffa0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_ParagraphFormat_dtor(uint64_t);
extern uint64_t Text_Allocator_AllocateParagraphFormat(uint64_t, uint64_t);
extern uint64_t Text_StyledText_GetAllocator(void);

void Text_StyledText_SetDefaultParagraphFormat(int64_t argument1,uint64_t argument2)
{
  int *value1;
  int64_t value2;
  uint64_t value3;

  value3 = Text_StyledText_GetAllocator();
  value3 = Text_Allocator_AllocateParagraphFormat((uint64_t)(value3), (uint64_t)(argument2));
  value2 = *(int64_t *)(argument1 + 0x30);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_ParagraphFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      *(uint64_t *)(argument1 + 0x30) = value3;
      return;
    }
  }
  *(uint64_t *)(argument1 + 0x30) = value3;
  return;
}
}   // namespace f4m_14227ffa0

// @f4 0x142280010
// Scaleform::Render::Text::StyledText::SetDefaultParagraphFormat   text_styledtext.cpp:1476
namespace f4m_142280020 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_ParagraphFormat_dtor(uint64_t);

void Text_StyledText_SetDefaultParagraphFormat_2(int64_t argument1,int64_t argument2)
{
  int *value1;
  int64_t value2;

  if (argument2 != 0) {
    *(int *)(argument2 + 8) = *(int *)(argument2 + 8) + 1;
  }
  value2 = *(int64_t *)(argument1 + 0x30);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_ParagraphFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
      *(int64_t *)(argument1 + 0x30) = argument2;
      return;
    }
  }
  *(int64_t *)(argument1 + 0x30) = argument2;
  return;
}
}   // namespace f4m_142280020

// @f4 0x142280190
// Scaleform::Render::Text::StyledText::SetDefaultTextFormat   text_styledtext.cpp:1463
namespace f4m_1422801a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Text_TextFormat_dtor(uint64_t);
extern uint64_t Text_TextFormat_GetImageDesc(uint64_t);
extern void Text_StyledText_SetDefaultTextFormat(uint64_t, uint64_t);

void Text_StyledText_SetDefaultTextFormat_2(int64_t argument1,int64_t argument2)
{
  int *value1;
  int64_t value2;

  value2 = Text_TextFormat_GetImageDesc((uint64_t)(argument2));
  if (value2 != 0) {
    Text_StyledText_SetDefaultTextFormat((uint64_t)(argument1), (uint64_t)(argument2));
    return;
  }
  if (argument2 != 0) {
    *(int *)(argument2 + 8) = *(int *)(argument2 + 8) + 1;
  }
  value2 = *(int64_t *)(argument1 + 0x38);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      Text_TextFormat_dtor((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value2));
    }
  }
  *(int64_t *)(argument1 + 0x38) = argument2;
  return;
}
}   // namespace f4m_1422801a0

// @f4 0x1422802d0
// Scaleform::Render::Text::Paragraph::SetFormat   text_styledtext.cpp:397
namespace f4m_1422802e0 {
class SysAllocator
{
public:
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
    virtual void Free(void* apMemory);
};
extern SysAllocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace Text {

class ParagraphFormat
{
public:
    ~ParagraphFormat() throw();
    void Release() throw()
    {
        if (--RefCount == 0)
        {
            this->~ParagraphFormat();
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    void* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;
};

class Paragraph
{
public:
    void SetFormat(const ParagraphFormat* pfmt);
    char Text[24];
    struct FmtPtr {
        ParagraphFormat* pObject;
        void SetPtr(ParagraphFormat* p) throw() {
            if (p) p->RefCount++;
            if (pObject) pObject->Release();
            pObject = p;
        }
    } pFormat;
    char FormatInfo[24];
    unsigned __int64 StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
};

// src: PC_PDB_2019 0x1422802e0
void Paragraph::SetFormat(const ParagraphFormat* pfmt)
{
    pFormat.SetPtr(const_cast<ParagraphFormat*>(pfmt));
    ++ModCounter;
}

} } }
}   // namespace f4m_1422802e0

// @f4 0x142280340
// Scaleform::Render::Text::StyledText::SetParagraphFormat   text_styledtext.cpp:1307
namespace f4m_142280350 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::SetParagraphFormat
// src: PC_PDB_2019 0x142280350

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned char UByte;

extern "C" void* memmove(void* dst, const void* src, UPInt count);

namespace Scaleform {

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, void* info);
    virtual void* v0b();
    virtual void Free(void* p);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Memory {
public:
    static inline void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <int Stat>
class NewOverrideBase {
public:
    void operator delete(void* p) { Memory::Free(p); }
};

namespace Alg {
template <typename T> inline const T PMin(const T a, const T b)
{
    return (a < b) ? a : b;
}

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    int RefCount;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl {
};

template <class C>
class Ptr {
protected:
    C* pObject;
public:
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline operator C* () const { return pObject; }
    inline C* GetPtr() const { return pObject; }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
private:
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH
{
    enum { StatId = SID };
    static void Free(void* p) { Memory::Free(p); }
    static void Destruct(T* p)
    {
        p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;

    ~ArrayDataBase();
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;

    void Resize(UPInt newSize)
    {
        BaseType::ResizeNoConstruct(this, newSize);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    typedef ArrayBase<ArrayData>                SelfType;

    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }

    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }

    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }

    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;

    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        Iterator operator+(int delta) const
        {
            return Iterator(pArray, CurIndex + delta);
        }
        ValueType& operator*() const    { return  (*pArray)[CurIndex]; }
        ValueType* operator->() const   { return &(*pArray)[CurIndex]; }

        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

        void Remove()
        {
            if (!IsFinished())
                pArray->RemoveAt(CurIndex);
        }
    };

    Iterator Begin() { return Iterator(this); }

    ArrayData Data;
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH :
    public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

template <class T>
class RangeData
{
public:
    T       Data;
    SPInt   Index;
    UPInt   Length;
};

template <class T, class Array>
class RangeDataArray
{
public:
    Array Ranges;
};

namespace Render { namespace Text {

class TextFormat;
class Allocator;

class ParagraphFormat : public NewOverrideBase<2>
{
    Allocator* pAllocator;
    mutable unsigned RefCount;
public:
    ~ParagraphFormat();
    void Release() const { if (--RefCount == 0) delete this; }
};

class Paragraph : public NewOverrideBase<2>
{
    friend class StyledText;

    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        ~TextBuffer() {}

        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const
        {
            if (!pText || pos >= Size)
                return 0;
            return &pText[pos];
        }
        void Free(Allocator* pallocator);
    };
public:
    ~Paragraph() {}

    void SetStartIndex(UPInt i) { StartIndex = i; }
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetSize() const       { return Text.GetSize(); }

    bool HasTermNull() const
    {
        UPInt l = Text.GetSize();
        return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
    }
    UPInt GetLength() const
    {
        UPInt len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    void Remove(UPInt startPos, UPInt endPos);
    void FreeText(Allocator* pallocator) { Text.Free(pallocator); }
    void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt length);

    void CheckIntegrity() const {}

private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};

// Allocator::FreeText(pstr) is SF_HEAP_FREE(pHeap, pstr), i.e. Memory::Free(pstr).
inline void Paragraph::TextBuffer::Free(Allocator* pallocator)
{
    Memory::Free(pText);
    pText = 0;
    Size = Allocated = 0;
}

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        ~ParagraphPtrWrapper() { delete pPara; }

        Paragraph& operator*() { return *pPara; }
        const Paragraph& operator*() const { return *pPara; }

        Paragraph* operator-> () { return pPara; }
        const Paragraph* operator-> () const { return pPara; }

        Paragraph* GetPtr() { return pPara; }
        const Paragraph* GetPtr() const { return pPara; }

        operator Paragraph*()                { return pPara; }
        operator const Paragraph*() const    { return pPara; }
    };

    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;

private:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };
    void EnsureTermNull();
public:
    UPInt GetLength() const;

    void SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos, UPInt endPos);

    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
    void CheckIntegrity() const {}

    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
    virtual void OnTextRemoving(UPInt startPos, UPInt length);
    virtual void OnTextInserted(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnParagraphRemoving(const Paragraph& para);
    virtual void OnDocumentChanged();
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    UByte                   RTFlags;
};

StyledText::ParagraphsIterator StyledText::GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
    {
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
            *pindexInParagraph = index - it->GetPtr()->GetStartIndex();
        return it;
    }
    return ParagraphsIterator();
}

void StyledText::SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos, UPInt endPos)
{
    UPInt indexInPara, endIndexInPara;
    ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
    UPInt runLen = endPos - startPos;
    while(!paraIter.IsFinished())
    {
        Paragraph* ppara = *paraIter;
        if (indexInPara == 0)
        {
            ppara->SetFormat(pTextAllocator, fmt);
        }
        if (runLen == 0)
            break;
        UPInt paraLength = ppara->GetLength();
        if (runLen > paraLength)
            endIndexInPara = indexInPara + paraLength - indexInPara;
        else
            endIndexInPara = indexInPara + runLen;
        runLen -= (endIndexInPara - indexInPara);
        indexInPara = 0;
        ++paraIter;
    }
    CheckIntegrity();
}

}}} // Scaleform::Render::Text
}   // namespace f4m_142280350

// @f4 0x1422809e0
// Scaleform::Render::Text::Paragraph::TextBuffer::SetString   text_styledtext.cpp:70
namespace f4m_1422809f0 {
struct Object_1422809f0 {
    char* data;                                      
    size_t length;                                   
    size_t capacity;                                 
};

struct Allocator_1422809f0 {
    virtual void unk00() = 0;                        
    virtual void unk08() = 0;                        
    virtual void unk10() = 0;                        
    virtual void unk18() = 0;                        
    virtual void unk20() = 0;                        
    virtual void unk28() = 0;                        
    virtual void unk30() = 0;                        
    virtual void unk38() = 0;                        
    virtual void unk40() = 0;                        
    virtual void unk48() = 0;                        
    virtual char* unk50(size_t size, uint32_t flags) = 0; 
    virtual char* unk58(char* oldData, size_t size) = 0;  
};

struct Context_1422809f0 {
    uint64_t unk00;                                  
    uint64_t unk08;                                  
    uint64_t unk10;                                  
    uint64_t unk18;                                  
    uint64_t unk20;                                  
    uint64_t unk28;                                  
    Allocator_1422809f0* allocator;                  
};

extern "C" Allocator_1422809f0* Scaleform_Memory_pGlobalHeap;
size_t Scaleform_UTF8Util_GetLength(const char* str, size_t length);
void Scaleform_UTF8Util_DecodeString(char* dest, const char* src, size_t length);

void Paragraph_TextBuffer_SetString(Object_1422809f0* buffer, Context_1422809f0* context, const char* str, size_t length)
{
    size_t count;
    if (length == (size_t)-1) {
        count = Scaleform_UTF8Util_GetLength(str, strlen(str));
    } else {
        count = length;
    }
    if (buffer->capacity < count) {
        char* newData;
        if (buffer->data == 0)
            newData = context->allocator->unk50(count * 2, 0);
        else
            newData = Scaleform_Memory_pGlobalHeap->unk58(buffer->data, count * 2);
        buffer->data = newData;
        buffer->capacity = count;
    }
    if (count != 0)
        Scaleform_UTF8Util_DecodeString(buffer->data, str, length);
    buffer->length = count;
}
}   // namespace f4m_1422809f0

// @f4 0x142280aa0
// Scaleform::Render::Text::Paragraph::TextBuffer::SetString   text_styledtext.cpp:92
namespace f4m_142280ab0 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Paragraph_TextBuffer_SetString_2(int64_t *argument1,int64_t argument2,short *argument3,uint64_t argument4)
{
  short value1;
  int64_t value2;

  if (argument4 == 0xffffffffffffffff) {
    argument4 = 0;
    value1 = *argument3;
    while (value1 != 0) {
      argument4 = argument4 + 1;
      value1 = argument3[argument4];
    }
  }
  if ((uint64_t)argument1[2] < argument4) {
    if (*argument1 == 0) {
      value2 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument2 + 0x30) + 0x50)))((uint64_t)(*(int64_t **)(argument2 + 0x30)), (uint64_t)(argument4 * 2), (uint64_t)(0));
    }
    else {
      value2 = ((Callback3R)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x58)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1), (uint64_t)(argument4 * 2));
    }
    *argument1 = value2;
    argument1[2] = argument4;
  }
  if (argument4 != 0) {
    memcpy((void *)(*argument1), (const void *)(argument3), (size_t)(argument4 * 2));
  }
  argument1[1] = argument4;
  return;
}
}   // namespace f4m_142280ab0

// @f4 0x142280b40
// Scaleform::Render::Text::Paragraph::SetTermNullFormat   text_styledtext.cpp:424
namespace f4m_142280b50 {
namespace Scaleform {
template<class T> class Ptr { T* pObject; };
template<class T> class RangeData;
struct ArrayDefaultPolicy;
template<class T, int Stat, class Policy> class ArrayLH {
    T* Data;
    size_t Size, Capacity;
};
template<class T, class Array = ArrayLH<RangeData<T>, 2, ArrayDefaultPolicy> > class RangeDataArray {
    Array Ranges;
public:
    void ExpandRange(__int64 pos, size_t length);
    void RemoveRange(__int64 pos, size_t length);
};
namespace Render { namespace Text {
class ParagraphFormat;
class TextFormat;
class Paragraph {
    struct TextBuffer {
        wchar_t* pText;
        size_t Size, Capacity;
        const wchar_t* GetCharPtr(size_t index) const {
            return pText && index < Size ? pText + index : 0;
        }
        // Q14: Both queries take a local copy of the buffer size.
        bool HasTermNull() const {
            const size_t size = Size;
            return size && *GetCharPtr(size - 1) == 0;
        }
        size_t GetLength() const {
            const size_t size = Size;
            return HasTermNull() ? size - 1 : size;
        }
    } Text;
    Ptr<ParagraphFormat> pFormat;
    RangeDataArray<Ptr<TextFormat> > FormatInfo;
    size_t StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
public:
    void SetTermNullFormat();
};

// src: PC_PDB_2019 0x142280b50
void Paragraph::SetTermNullFormat()
{
    if (Text.HasTermNull()) {
        const size_t pos = Text.GetLength();
        FormatInfo.ExpandRange(pos, 1);
        FormatInfo.RemoveRange(pos + 1, 1);
    }
}
} } }
}   // namespace f4m_142280b50

// @f4 0x142280bd0
// Scaleform::Render::Text::Paragraph::SetText   text_styledtext.cpp:253
namespace f4m_142280be0 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef ptrdiff_t SPInt;

	const UPInt SF_MAX_UPINT = ~(UPInt)0;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

	inline UPInt SFwcslen(const wchar_t* str)
	{
		UPInt i = 0;
		while (str[i] != 0)
			++i;
		return i;
	}

	namespace Render
	{
		namespace Text
		{
			class Allocator
			{
			public:
				wchar_t* AllocText(UPInt numChar) { return (wchar_t*)pHeap->Alloc(numChar * sizeof(wchar_t)); }
				wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
				{
					(void)oldLength;
					return (wchar_t*)Scaleform_Memory_pGlobalHeap->Realloc(pstr, newLength * sizeof(wchar_t));
				}

				virtual ~Allocator();
				int RefCount;
				void* TextFormatStorage;
				void* ParagraphFormatStorage;
				unsigned int TextFormatStorageCap;
				unsigned int ParagraphFormatStorageCap;
				unsigned long NewParagraphId;
				MemoryHeap* pHeap;
			};

			class ParagraphFormat;

			class Paragraph
			{
			public:
				class TextBuffer
				{
				public:
					void SetString(Allocator* pallocator, const wchar_t* pstr, UPInt length)
					{
						if (length == SF_MAX_UPINT)
							length = SFwcslen(pstr);
						if (Allocated < length)
						{
							pText = (!pText) ? pallocator->AllocText(length) : pallocator->ReallocText(pText, Allocated, length);
							Allocated = length;
						}
						if (length > 0)
							memcpy(pText, pstr, length * sizeof(wchar_t));
						Size = length;
					}

					wchar_t* pText;
					UPInt Size;
					UPInt Allocated;
				};

				void SetText(Allocator* pallocator, const wchar_t* pstring, UPInt length);

				TextBuffer Text;
				ParagraphFormat* pFormat;
				void* FormatInfo[3];
				UPInt StartIndex;
				unsigned long UniqueId;
				unsigned short ModCounter;
			};

			// src: PC_PDB_2019 0x142280be0
			void Paragraph::SetText(Allocator* pallocator, const wchar_t* pstring, UPInt length)
			{
				if (length != SF_MAX_UPINT)
				{
					// stop at a terminating zero inside the given length
					for (SPInt i = (SPInt)length - 1; i >= 0; --i)
					{
						if (pstring[i] == 0)
						{
							length = (UPInt)i;
							break;
						}
					}
				}
				Text.SetString(pallocator, pstring, length);
				++ModCounter;
			}
		}
	}
}
}   // namespace f4m_142280be0

// @f4 0x142280c90
// Scaleform::Render::Text::StyledText::SetText   text_styledtext.cpp:1219
namespace f4m_142280ca0 {
extern void Text_StyledText_AppendString_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void Text_StyledText_Clear(void);

void Text_StyledText_SetText(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  Text_StyledText_Clear();
  Text_StyledText_AppendString_2((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(1), (uint64_t)(*(uint64_t *)(argument1 + 0x38)), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_142280ca0

// @f4 0x142280cf0
// Scaleform::Render::Text::StyledText::SetText   text_styledtext.cpp:1225
namespace f4m_142280d00 {
extern void Text_StyledText_AppendString_3(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void Text_StyledText_Clear(void);

void Text_StyledText_SetText_2(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  Text_StyledText_Clear();
  Text_StyledText_AppendString_3((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(1), (uint64_t)(*(uint64_t *)(argument1 + 0x38)), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_142280d00

// @f4 0x142281160
// Scaleform::Render::Text::StyledText::SetTextFormat   text_styledtext.cpp:1272
namespace f4m_142281170 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142281170
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform { namespace Alg {
template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        Iterator operator+(int delta) const
        {
            return Iterator(pArray, CurIndex + delta);
        }
        ValueType& operator*() const    { ((void)0); return  (*pArray)[CurIndex]; }
        ValueType* operator->() const   { ((void)0); return &(*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Begin() { return Iterator(this); }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
public:
    UPInt       GetLength() const;
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8       FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16       PresentMask;
public:
    bool IsUrlSet() const       { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const;
    };
public:
    bool HasTermNull() const;
public:
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UPInt GetSize() const       { return Text.GetSize(); }
    void SetTextFormat(Allocator* pallocator, const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        Paragraph* GetPtr() { return pPara; }
        operator Paragraph*()                { return pPara; }
        operator const Paragraph*() const    { return pPara; }
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
private:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };
public:
    void SetTextFormat(const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    void CheckIntegrity() const {}
public:
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
protected:
    void SetMayHaveUrl()        { RTFlags |= RTFlags_MayHaveUrl; }
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte                           RTFlags;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
const wchar_t* Paragraph::TextBuffer::GetCharPtrAt(UPInt pos) const
{
    if (!pText || pos >= Size)
        return 0;
    return &pText[pos];
}
bool Paragraph::HasTermNull() const
{
    UPInt l = Text.GetSize();
    return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
}
// @f4-second-body 0x14227c8a0
UPInt Paragraph::GetLength() const
{
    UPInt len = GetSize();
    if (len > 0 && HasTermNull())
        --len;
    return len;
}
// @f4-second-body 0x14227ca50
StyledText::ParagraphsIterator StyledText::GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
    {
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
            *pindexInParagraph = index - it->GetPtr()->GetStartIndex();
        return it;
    }
    return ParagraphsIterator();
}
void StyledText::SetTextFormat(const TextFormat& fmt, UPInt startPos, UPInt endPos)
{
    UPInt indexInPara, endIndexInPara;
    ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
    UPInt runLen = endPos - startPos;
    while(!paraIter.IsFinished())
    {
        Paragraph* ppara = *paraIter;
        UPInt paraLength = ppara->GetLength();
        if (indexInPara + runLen > paraLength)
            endIndexInPara = indexInPara + paraLength - indexInPara;
        else
            endIndexInPara = indexInPara + runLen;
        if (endIndexInPara == paraLength && ppara->HasTermNull())
        {
            ++endIndexInPara;
            if (runLen != Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
                ++runLen;
        }
        ppara->SetTextFormat(pTextAllocator, fmt, indexInPara, endIndexInPara);
        runLen -= (endIndexInPara - indexInPara);
        indexInPara = 0;
        ++paraIter;
    }
    if (fmt.IsUrlSet())
        SetMayHaveUrl();
    CheckIntegrity();
}
}}}
}   // namespace f4m_142281170

// @f4 0x142281360
// Scaleform::Render::Text::Paragraph::FormatRunIterator::SetTextPos   text_styledtext.cpp:770
namespace f4m_142281370 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, Paragraph::FormatRunIterator::SetTextPos
// src: PC_PDB_2019 0x142281370
namespace Scaleform {

typedef unsigned long long UPInt;
typedef long long           SPInt;

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

template<class T> class ArrayLH
{
public:
    T*      pData;
    UPInt   Size;
    UPInt   Capacity;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return pData[i]; }
    const T& operator[](UPInt i) const { return pData[i]; }
};

namespace Render {
namespace Text {

class TextFormat;

class TextBuffer
{
public:
    const wchar_t* pText;
    UPInt          Size;
    UPInt          Allocated;
    UPInt GetSize() const { return Size; }
};

template<class T> class RangeData
{
public:
    SPInt   Index;
    UPInt   Length;
    T       Data;
};

template<class T> class RangeDataArray
{
public:
    typedef RangeData<T> TypedRangeData;
    ArrayLH<TypedRangeData> Ranges;

    UPInt Count() const { return Ranges.GetSize(); }
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }

    class ConstIterator
    {
        const RangeDataArray* pArray;
        SPInt                 Index;
    public:
        ConstIterator() : pArray(0), Index(-1) {}
        explicit ConstIterator(const RangeDataArray& arr) : pArray(&arr), Index(0) {}

        ConstIterator& operator++()
        {
            if (Index < (SPInt)pArray->Count())
                ++Index;
            return *this;
        }
        const TypedRangeData& operator*() const { return (*pArray)[Index]; }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };

    ConstIterator Begin() const { return ConstIterator(*this); }
};

class Paragraph
{
public:
    struct StyledTextRun
    {
        const wchar_t*  pText;
        SPInt           Index;
        UPInt           Length;
        Ptr<TextFormat> pFormat;
    };

    typedef RangeDataArray<Ptr<TextFormat> > TextFormatArrayType;
    typedef RangeData<Ptr<TextFormat> >      TextFormatRunType;

    class FormatRunIterator
    {
        StyledTextRun                               PlaceHolder;
        const TextFormatArrayType*                  pFormatInfo;
        TextFormatArrayType::ConstIterator          FormatIterator;
        const TextBuffer*                           pText;
        UPInt                                       CurTextIndex;

    public:
        bool IsFinished() const { return CurTextIndex >= pText->GetSize(); }
        const StyledTextRun& Paragraph_FormatRunIterator_op_times();
        void operator++();
        void SetTextPos(UPInt newTextPos);
    };
};

void Paragraph::FormatRunIterator::operator++()
{
    if (!FormatIterator.IsFinished())
    {
        const TextFormatRunType& fmtRange = *FormatIterator;
        if (CurTextIndex < UPInt(fmtRange.Index))
        {
            CurTextIndex = fmtRange.Index;
        }
        else
        {
            CurTextIndex += fmtRange.Length;
            ++FormatIterator;
        }
    }
    else
        CurTextIndex = pText->GetSize();
}

void Paragraph::FormatRunIterator::SetTextPos(UPInt newTextPos)
{
    while (!IsFinished())
    {
        const StyledTextRun& stRun = Paragraph_FormatRunIterator_op_times();
        if (stRun.Index >= (SPInt)newTextPos)
            break;
        operator++();
    }
}

}
}
}
}   // namespace f4m_142281370
