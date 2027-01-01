#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1422761b0
// Scaleform::Render::Text::StyledText::CharactersIterator::CharactersIterator   text_styledtext.cpp:2325
namespace f4m_1422761c0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the free slot (0x60) is reached here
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr<C>& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        operator C*() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class RangeData
    {
    public:
        T& GetData() { return Data; }
        const T& GetData() const { return Data; }

        SPInt Index;
        UPInt Length;
        T Data;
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
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        Iterator Begin() { return Iterator(this); }
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    template <class T, class Array>
    class RangeDataArray
    {
    public:
        class ConstIterator
        {
        public:
            ConstIterator() : pArray(0), Index(-1) {}

            const RangeData<T>& operator*() const { return (*pArray)[Index]; }
            bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->GetSize(); }

            const Array* pArray;
            SPInt Index;
        };

        Array Ranges;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class ParagraphFormat;

            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }

                Allocator* pAllocator;
                unsigned RefCount;
            };

            class Paragraph
            {
            public:
                typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                struct CharacterInfo
                {
                    CharacterInfo() : Index(0), Character(0) {}
                    CharacterInfo& operator=(const CharacterInfo& ci);

                    Ptr<TextFormat> pFormat;
                    UPInt Index;
                    wchar_t Character;
                };

                class CharactersIterator
                {
                public:
                    CharactersIterator() : pFormatInfo(0), pText(0), CurTextIndex(0) {}
                    CharactersIterator(const Paragraph* pparagraph, UPInt index);

                    CharacterInfo PlaceHolder;
                    const TextFormatArrayType* pFormatInfo;
                    TextFormatArrayType::ConstIterator FormatIterator;
                    const TextBuffer* pText;
                    UPInt CurTextIndex;
                };

                UPInt GetSize() const { return Text.GetSize(); }
                CharactersIterator GetCharactersIterator(UPInt index) const { return CharactersIterator(this, index); }
                UPInt GetStartIndex() const { return StartIndex; }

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
                void AddRef() { ++RefCount; }
                void Release();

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

                class CharacterInfo
                {
                public:
                    CharacterInfo() : pParagraph(0), Character(0) {}

                    Ptr<TextFormat> pOriginalFormat;
                    UPInt Index;
                    Paragraph* pParagraph;
                    wchar_t Character;
                };

                class CharactersIterator
                {
                public:
                    CharactersIterator(StyledText* ptext, int index);

                    ParagraphsIterator Paragraphs;
                    Paragraph::CharactersIterator Characters;
                    Ptr<StyledText> pText;
                    UPInt FirstCharInParagraphIndex;
                    CharacterInfo CharInfoPlaceHolder;
                };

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

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x1422761c0
            StyledText::CharactersIterator::CharactersIterator(StyledText* ptext, int index) : pText(ptext)
            {
                UPInt indexInPara;
                Paragraphs = ptext->GetParagraphByIndex(index, &indexInPara);
                if (!Paragraphs.IsFinished())
                {
                    Paragraph* ppara = *Paragraphs;
                    FirstCharInParagraphIndex = ppara->GetStartIndex();
                    Characters = ppara->GetCharactersIterator(indexInPara);
                }
            }
        }
    }
}
}   // namespace f4m_1422761c0

// @f4 0x142276620
// Scaleform::Render::Text::Paragraph::Paragraph   text_styledtext.cpp:228
namespace f4m_142276630 {
// src: PC_PDB_2019 0x142276630 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap: the virtual slot at +0x50 allocates, the one at +0x60 frees; every slot is named by its vtable offset)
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
        virtual void* unknown050(size_t size, const void* info) = 0;
        virtual void unknown058() = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, the base of the library's heap-allocated classes)
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->unknown060(p); }
    };

    // src: PDB 1.10.155 (class template, the smart pointer: a reference is taken over without AddRef, assignment from another pointer adds one, Release on destruction)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(ObjT& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        const Ptr<ObjT>& operator=(const Ptr<ObjT>& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = src.pObject;
            return *this;
        }
        const Ptr<ObjT>& operator=(ObjT& src)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &src;
            return *this;
        }
        ObjT& operator*() const { return *pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (struct template)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, a range with its value)
    template <class T>
    class RangeData
    {
    public:
        T& GetData() { return Data; }
        void SetData(const T& data) { Data = data; }

        ptrdiff_t Index;
        size_t Length;
        T Data;
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template: the append stays in the library)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef T value_type;

        void Append(const T* const other, size_t count);
    };

    // src: PDB 1.10.155 (class template: the growable array; its copy constructor appends the other array's elements)
    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::value_type ValueType;

        ArrayBase() {}
        ArrayBase(const ArrayBase& a) { Data.Append(a.Data.Data, a.Data.Size); }

        size_t GetSize() const { return Data.Size; }
        ValueType& operator[](size_t index) { return Data.Data[index]; }

        DataT Data;
    };

    // src: PDB 1.10.155 (class template, the array of ranges with its iterator)
    template <class T, class ArrayT>
    class RangeDataArray
    {
    public:
        typedef RangeData<T> TypedRangeData;

        size_t Count() const { return Ranges.GetSize(); }
        TypedRangeData& operator[](size_t position) { return Ranges[position]; }

        class Iterator
        {
        public:
            Iterator(RangeDataArray<T, ArrayT>& arr) : pArray(&arr), Index(0) {}
            Iterator(const Iterator& it) : pArray(it.pArray), Index(it.Index) {}

            Iterator operator++(int)
            {
                Iterator it(*this);
                if (Index < (ptrdiff_t)pArray->Count())
                {
                    ++Index;
                }
                return it;
            }
            TypedRangeData& operator*() { return (*pArray)[Index]; }
            bool IsFinished() const { return Index < 0 || size_t(Index) >= pArray->Count(); }

            RangeDataArray<T, ArrayT>* pArray;
            ptrdiff_t Index;
        };

        Iterator Begin() { return Iterator(*this); }

        ArrayT Ranges;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;

            // src: PDB 1.10.155 (class TextFormat: reference count at +8; the destructor stays in the library)
            class TextFormat : public NewOverrideBase
            {
            public:
                ~TextFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                unsigned char unknown000[8];
                unsigned RefCount;
            };

            // src: PDB 1.10.155 (class ParagraphFormat: reference count at +8; the destructor stays in the library)
            class ParagraphFormat : public NewOverrideBase
            {
            public:
                ~ParagraphFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                unsigned char unknown000[8];
                unsigned RefCount;
            };

            // src: PDB 1.10.155 (class Allocator: the next paragraph id at +0x28 and the heap at +0x30; the two format lookups stay in the library)
            class Allocator
            {
            public:
                wchar_t* AllocText(size_t numChar)
                {
                    return (wchar_t*)pHeap->unknown050(numChar * sizeof(wchar_t), 0);
                }
                unsigned AllocateParagraphId() { return NewParagraphId++; }
                ParagraphFormat* AllocateParagraphFormat(const ParagraphFormat& srcfmt);
                TextFormat* AllocateTextFormat(const TextFormat& srcfmt);

                unsigned char unknown000[0x28];
                unsigned NewParagraphId;
                unsigned unknown02c;
                MemoryHeap* pHeap;
            };

            // src: PDB 1.10.155 (class Paragraph, 0x48 bytes)
            class Paragraph : public NewOverrideBase
            {
            public:
                Paragraph(const Paragraph& o, Allocator* ptextAllocator);

            private:
                typedef RangeDataArray<Ptr<TextFormat>, ArrayBase<ArrayData<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> > > TextFormatArrayType;

                // src: PDB 1.10.155 (class TextBuffer, the text with its size and capacity)
                class TextBuffer
                {
                public:
                    TextBuffer(const TextBuffer& o, Allocator* pallocator)
                    {
                        pText = pallocator->AllocText(o.Size);
                        Allocated = Size = o.Size;
                        memcpy(pText, o.pText, sizeof(wchar_t) * o.Size);
                    }

                    wchar_t* pText;
                    size_t Size;
                    size_t Allocated;
                };

                TextBuffer Text;
                Ptr<ParagraphFormat> pFormat;
                TextFormatArrayType FormatInfo;
                size_t StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            Paragraph::Paragraph(const Paragraph& o, Allocator* ptextAllocator)
                : Text(o.Text, ptextAllocator), FormatInfo(o.FormatInfo), StartIndex(o.StartIndex), ModCounter(0)
            {
                UniqueId = ptextAllocator->AllocateParagraphId();
                pFormat = *ptextAllocator->AllocateParagraphFormat(*o.pFormat);

                TextFormatArrayType::Iterator it = FormatInfo.Begin();
                for (; !it.IsFinished(); it++)
                {
                    TextFormatArrayType::TypedRangeData& rangeData = *it;
                    Ptr<TextFormat> pfmt = *ptextAllocator->AllocateTextFormat(*rangeData.GetData());
                    rangeData.SetData(pfmt);
                }
            }
        }
    }
}
}   // namespace f4m_142276630

// @f4 0x142276880
// Scaleform::Render::Text::StyledText::StyledText   text_styledtext.cpp:885
namespace f4m_142276890 {
// src: PC_PDB_2019 0x142276890 — Scaleform::Render::Text::StyledText::StyledText

namespace Scaleform {
namespace Render {
namespace Text {

struct ParagraphFormat;
struct TextFormat;
struct Allocator;

extern char DAT_142edfe48[];

struct Heap {
    struct Vtbl {
        void* reserved[12];
        void (*Free)(void* self, void* object);
    }* vtbl;
};
extern Heap* Scaleform_Memory_pGlobalHeap;

inline void deallocate_object(void* object) {
    Heap* heap = Scaleform_Memory_pGlobalHeap;
    heap->vtbl->Free(heap, object);
}

ParagraphFormat* Text_Allocator_AllocateParagraphFormat(Allocator* allocator, const ParagraphFormat* format);
TextFormat* Text_Allocator_AllocateTextFormat(Allocator* allocator, const TextFormat* format);
void Text_ParagraphFormat_dtor(ParagraphFormat* object);
void Text_TextFormat_dtor(TextFormat* object);

struct ParagraphFormat {
    void* field0;
    uint32_t refCount;
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;

    ParagraphFormat() : field0(0), refCount(1), field10(0), field18(0), field20(0) {}
    ~ParagraphFormat() { Text_ParagraphFormat_dtor(this); }
};

struct TextFormat {
    void* vfptr;
    uint32_t refCount;
    uint8_t data[68];
};

inline void release_ref(ParagraphFormat* old) {
    if (--old->refCount == 0) {
        Text_ParagraphFormat_dtor(old);
        deallocate_object(old);
    }
}

inline void release_ref(TextFormat* old) {
    if (--old->refCount == 0) {
        Text_TextFormat_dtor(old);
        deallocate_object(old);
    }
}

template <class T>
struct Ptr {
    T* pointer;

    Ptr() : pointer(0) {}
    Ptr(T* p) { if (p) ++p->refCount; pointer = p; }

    void assign(T* value) {
        T* old = pointer;
        if (old) release_ref(old);
        pointer = value;
    }
};

struct Allocator {
    void* vfptr;
    uint32_t refCount;
    uint8_t padding[0x2c];
    TextFormat EntryTextFormat;

    ParagraphFormat* AllocateParagraphFormat(const ParagraphFormat& format) {
        return Text_Allocator_AllocateParagraphFormat(this, &format);
    }
    TextFormat* AllocateTextFormat(const TextFormat& format) {
        return Text_Allocator_AllocateTextFormat(this, &format);
    }
};

struct ParagraphArray {
    uint64_t a, b, c;
    ParagraphArray() : a(0), b(0), c(0) {}
};

struct StyledTextBase {
    void* vfptr;
    uint32_t refCount;

    StyledTextBase() : refCount(1), vfptr(DAT_142edfe48) {}
};

struct StyledText : StyledTextBase {
    Ptr<Allocator> pTextAllocator;
    ParagraphArray Paragraphs;
    Ptr<ParagraphFormat> pDefaultParagraphFormat;
    Ptr<TextFormat> pDefaultTextFormat;
    uint8_t RTFlags;

    // src: PC_PDB_2019 0x142276890
    StyledText(Allocator* pallocator);
};

StyledText::StyledText(Allocator* pallocator)
    : pTextAllocator(pallocator), RTFlags(0)
{
    pDefaultParagraphFormat.assign(pallocator->AllocateParagraphFormat(ParagraphFormat()));
    pDefaultTextFormat.assign(pallocator->AllocateTextFormat(pallocator->EntryTextFormat));
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142276890

// @f4 0x142276990
// Scaleform::Render::Text::StyledText::StyledText   text_styledtext.cpp:877
namespace f4m_1422769a0 {
// src: PC_PDB_2019 0x1422769a0 (declaration types; members are read and written at byte offsets)
// Scaleform::Render::Text::StyledText::StyledText(void) (symbols file)

extern uint8_t DAT_142edfe48[];     // Scaleform::Render::Text::StyledText::`vftable'

namespace Scaleform {

// src: RTTI
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* Alloc(uint64_t size, uint32_t flags);     // 0x50
    virtual void v58();
    virtual void Free(void* p);                             // 0x60
    virtual void v68();
    virtual void v70();
    virtual MemoryHeap* GetAllocHeap(const void* p);        // 0x78
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;    // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

namespace Render {
namespace Text {

// RefCountNTSImplCore: the reference count starts at 1.
struct RefCountNTSImplCore1422769a0
{
    const void* vt;
    int RefCount;

    RefCountNTSImplCore1422769a0() : RefCount(1) {}
};

// RefCountBaseNTS<StyledText, StatRender_Text_Mem>
struct RefCountBase1422769a0 : RefCountNTSImplCore1422769a0
{
    RefCountBase1422769a0() { vt = DAT_142edfe48; }
};

// Non-virtual reference-counted object freed from the global heap.
template<class T>
struct NTSRef1422769a0
{
    void* unk00;
    int RefCount;

    void Release()
    {
        if (--RefCount == 0) {
            ((T*)this)->~T();
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

// src: RTTI
class ParagraphFormat : public NTSRef1422769a0<ParagraphFormat>
{
public:
    ParagraphFormat() { unk00 = 0; RefCount = 1; unk10 = 0; unk18 = 0; unk20 = 0; }
    ~ParagraphFormat();

    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

// src: RTTI
class TextFormat : public NTSRef1422769a0<TextFormat>
{
public:
    TextFormat(MemoryHeap* heap);
    ~TextFormat();

    uint8_t pad10[0x40];
};

template<class C>
class Ptr
{
public:
    C* pObject;

    Ptr() : pObject(0) {}

    void Adopt(C* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
    }
};

// ArrayLH<ParagraphPtrWrapper>
struct ParagraphArray1422769a0
{
    void* Data;
    uint64_t Size;
    uint64_t Capacity;

    ParagraphArray1422769a0() : Data(0), Size(0), Capacity(0) {}
};

// src: RTTI
class StyledText : public RefCountBase1422769a0
{
public:
    StyledText();

    ParagraphArray1422769a0 Paragraphs;     // 0x10
    Ptr<void> unk28;                        // 0x28
    Ptr<ParagraphFormat> pDefaultParagraphFormat;   // 0x30
    Ptr<TextFormat> pDefaultTextFormat;     // 0x38
    bool unk40;                             // 0x40
};

StyledText::StyledText() : unk40(false)
{
    MemoryHeap* heap = Scaleform_Memory_pGlobalHeap->GetAllocHeap(this);
    void* mem = heap->Alloc(sizeof(ParagraphFormat), 0);
    pDefaultParagraphFormat.Adopt(mem ? new (mem) ParagraphFormat() : 0);
    mem = heap->Alloc(sizeof(TextFormat), 0);
    pDefaultTextFormat.Adopt(mem ? new (mem) TextFormat(heap) : 0);
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422769a0

// @f4 0x142277b10
// Scaleform::Render::Text::StyledText::CharactersIterator::operator++   text_styledtext.cpp:2348
namespace f4m_142277b20 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the free slot (0x60) is reached here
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Ptr<C>& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        operator C*() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class RangeData
    {
    public:
        T& GetData() { return Data; }
        const T& GetData() const { return Data; }

        SPInt NextIndex() const { return Index + Length; }

        SPInt Index;
        UPInt Length;
        T Data;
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
            Iterator operator+(int delta) const { return Iterator(pArray, CurIndex + delta); }
            void operator++()
            {
                if (pArray)
                {
                    if (CurIndex < (SPInt)pArray->GetSize())
                        ++CurIndex;
                }
            }
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

            SelfType* pArray;
            SPInt CurIndex;
        };

        Iterator Begin() { return Iterator(this); }
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    template <class T, class Array>
    class RangeDataArray
    {
    public:
        class ConstIterator
        {
        public:
            ConstIterator() : pArray(0), Index(-1) {}
            ConstIterator(const Array* parr, SPInt idx = 0) : pArray(parr), Index(idx) {}

            void operator++()
            {
                if (Index < (SPInt)pArray->GetSize())
                    ++Index;
            }

            const RangeData<T>& operator*() const { return (*pArray)[Index]; }
            bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->GetSize(); }

            const Array* pArray;
            SPInt Index;
        };

        ConstIterator Begin() const { return ConstIterator(&Ranges); }

        Array Ranges;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class ParagraphFormat;

            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();

                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }

                Allocator* pAllocator;
                unsigned RefCount;
            };

            class Paragraph
            {
            public:
                typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }

                    wchar_t* pText;
                    UPInt Size;
                    UPInt Allocated;
                };

                struct CharacterInfo
                {
                    CharacterInfo() : Index(0), Character(0) {}
                    __declspec(noalias) CharacterInfo& operator=(const CharacterInfo& ci);

                    Ptr<TextFormat> pFormat;
                    UPInt Index;
                    wchar_t Character;
                };

                class CharactersIterator
                {
                public:
                    CharactersIterator() : pFormatInfo(0), pText(0), CurTextIndex(0) {}
                    CharactersIterator(const Paragraph* pparagraph)
                        : pFormatInfo(&pparagraph->FormatInfo), FormatIterator(pparagraph->FormatInfo.Begin()), pText(&pparagraph->Text),
                          CurTextIndex(0)
                    {
                    }
                    CharactersIterator(const Paragraph* pparagraph, UPInt index);

                    bool IsFinished() const { return !pText || CurTextIndex >= pText->GetSize(); }
                    void operator++()
                    {
                        if (!IsFinished())
                        {
                            ++CurTextIndex;
                            if (!FormatIterator.IsFinished())
                            {
                                if (CurTextIndex >= UPInt((*FormatIterator).NextIndex()))
                                    ++FormatIterator;
                            }
                        }
                        else
                            CurTextIndex = pText->GetSize();
                    }

                    CharacterInfo PlaceHolder;
                    const TextFormatArrayType* pFormatInfo;
                    TextFormatArrayType::ConstIterator FormatIterator;
                    const TextBuffer* pText;
                    UPInt CurTextIndex;
                };

                UPInt GetSize() const { return Text.GetSize(); }
                CharactersIterator GetCharactersIterator() const { return CharactersIterator(this); }
                UPInt GetStartIndex() const { return StartIndex; }

                TextBuffer Text;
                void* pFormat;
                TextFormatArrayType FormatInfo;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            // stand-in for RefCountBaseNTS<StyledText,74>
            class StyledTextBase
            {
            public:
                virtual ~StyledTextBase();
                void AddRef() { ++RefCount; }
                void Release();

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

                class CharacterInfo
                {
                public:
                    CharacterInfo() : pParagraph(0), Character(0) {}

                    Ptr<TextFormat> pOriginalFormat;
                    UPInt Index;
                    Paragraph* pParagraph;
                    wchar_t Character;
                };

                class CharactersIterator
                {
                public:
                    CharactersIterator(StyledText* ptext, int index);

                    void operator++();

                    ParagraphsIterator Paragraphs;
                    Paragraph::CharactersIterator Characters;
                    Ptr<StyledText> pText;
                    UPInt FirstCharInParagraphIndex;
                    CharacterInfo CharInfoPlaceHolder;
                };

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

                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x142277b20
            void StyledText::CharactersIterator::operator++()
            {
                ++Characters;
                if (Characters.IsFinished())
                {
                    ++Paragraphs;
                    if (!Paragraphs.IsFinished())
                    {
                        Paragraph* ppara = *Paragraphs;
                        FirstCharInParagraphIndex = ppara->GetStartIndex();
                        Characters = ppara->GetCharactersIterator();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142277b20

// @f4 0x142278140
// Scaleform::Render::Text::Allocator::AllocateParagraph   text_styledtext.cpp:33
namespace f4m_142278150 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace Text {

class Paragraph;
class Allocator;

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
    virtual void* unknown050(uint64_t size, uint32_t flags);
};

class Allocator
{
public:
    uint8_t unknown000[0x30];
    Heap* heap;
};

class Paragraph
{
public:
    Paragraph(const Paragraph& source, Allocator* allocator);
};

}
}
}

Scaleform::Render::Text::Paragraph* Text_Allocator_AllocateParagraph(Scaleform::Render::Text::Allocator* allocator, const Scaleform::Render::Text::Paragraph& source)
{
    Scaleform::Render::Text::Heap* heap = allocator->heap;
    void* memory = heap->unknown050(0x48, 0);
    if (memory != NULL)
        return new (memory) Scaleform::Render::Text::Paragraph(source, allocator);
    return NULL;
}
}   // namespace f4m_142278150

// @f4 0x1422782b0
// Scaleform::Render::Text::StyledText::AppendCopyOfParagraph   text_styledtext.cpp:913
namespace f4m_1422782c0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void* Alloc(UPInt size, UPInt align);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap*) { Scaleform_Memory_pGlobalHeap->Free(p); }
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        ~ArrayDataBase();

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            T* p = this->Data + this->Size - 1;
            if (p)
                ::new (p) T(val);
        }
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        typedef ArrayData<T, AllocatorLH<T, SID>, SizePolicy> DataType;

        UPInt GetSize() const { return Data.Size; }
        T& operator[](UPInt index) { return Data.Data[index]; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        void PushBack(const T& val) { Data.PushBack(val); }

        DataType Data;
    };

    template <class T>
    class RangeData
    {
    public:
        SPInt Index;
        UPInt Length;
        T Data;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;

            class ParagraphFormat : public NewOverrideBase<74>
            {
            public:
                ~ParagraphFormat();

                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }

                void* unk00;
                int RefCount;
            };

            class Allocator;

            class Paragraph : public NewOverrideBase<74>
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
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

                Paragraph(const Paragraph& o, Allocator* pallocator);
                ~Paragraph() {}

                UPInt GetStartIndex() const { return StartIndex; }
                void SetStartIndex(UPInt i) { StartIndex = i; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    return HasTermNull() ? Text.GetSize() - 1 : Text.GetSize();
                }

                TextBuffer Text;
                Ptr<ParagraphFormat> pFormat;
                ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> FormatInfo;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            class AllocatorBase
            {
            public:
                virtual ~AllocatorBase();

                int RefCount;
            };

            class Allocator : public AllocatorBase
            {
            public:
                MemoryHeap* GetHeap() const { return pHeap; }
                Paragraph* AllocateParagraph(const Paragraph& srcPara) { return new (GetHeap()) Paragraph(srcPara, this); }

                void* unk10[4];
                MemoryHeap* pHeap;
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
                class ParagraphPtrWrapper
                {
                public:
                    ParagraphPtrWrapper(Paragraph* ppara = 0) : pPara(ppara) {}
                    ParagraphPtrWrapper(const ParagraphPtrWrapper& ptr) : pPara(ptr.pPara) { const_cast<ParagraphPtrWrapper&>(ptr).pPara = 0; }
                    ~ParagraphPtrWrapper() { delete pPara; }

                    Paragraph* operator->() const { return pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);

            protected:
                Allocator* GetAllocator() const;

            public:
                void* pTextAllocator;
                ArrayLH<ParagraphPtrWrapper> Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x1422782c0
            Paragraph* StyledText::AppendCopyOfParagraph(const Paragraph& srcPara)
            {
                UPInt newStartIndex = 0;
                if (Paragraphs.GetSize() > 0)
                {
                    Paragraph* plastPara = Paragraphs[Paragraphs.GetSize() - 1];
                    newStartIndex = plastPara->GetStartIndex() + plastPara->GetLength();
                }
                Allocator* pallocator = GetAllocator();
                Paragraph* ppara = pallocator->AllocateParagraph(srcPara);
                Paragraphs.PushBack(ppara);
                ppara = Paragraphs[Paragraphs.GetSize() - 1];
                ppara->SetStartIndex(newStartIndex);
                return ppara;
            }
        }
    }
}
}   // namespace f4m_1422782c0

// @f4 0x1422791e0
// Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>,Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >,2,Scaleform::ArrayDefaultPol   sf_range.h:882
namespace f4m_1422791f0 {
// src: PC_PDB_2019 0x1422791f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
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
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator==, operator=)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            pObject = original.pObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        bool operator==(const Ptr& compared) const { return pObject == compared.pObject; }

        const Ptr& operator=(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = original.pObject;
            return *this;
        }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (base, member, destructor, AddRef, Release)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();

                void AddRef() const { ++RefCount; }
                void Release() const
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                uint8_t unknown000[0x8];
                mutable unsigned int RefCount;
            };
        }
    }

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, ConstructArray, DestructArray, CopyArrayBackward): elements that may be moved
    // in memory, built and destroyed one by one
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place) { ::new (place) T; }
        static void Construct(void* place, const T& original) { ::new (place) T(original); }

        static void ConstructArray(void* place, unsigned __int64 number)
        {
            T* next = static_cast<T*>(place);
            for (unsigned __int64 done = 0; done < number; ++done, ++next)
                Construct(next);
        }

        // destroys number elements, the last one first
        static void DestructArray(T* first, unsigned __int64 number)
        {
            T* last = first + (number - 1);
            for (unsigned __int64 done = 0; done < number; ++done)
            {
                last->~T();
                --last;
            }
        }

        static void CopyArrayBackward(T* to, const T* from, unsigned __int64 number) { memmove(to, from, number * sizeof(T)); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > previousSize)
                Allocation::ConstructArray(this->Data + previousSize, newSize - previousSize);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], InsertAt, RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        // grows the array by one, moves the elements from index on up by one and builds a copy of val at index
        void InsertAt(unsigned __int64 index, const T& val)
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
            {
                Allocation::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
            }
            Allocation::Construct(Data.Data + index, val);
        }

        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, constructors and the helpers named below)
    class Range
    {
    public:
        Range() : Index(0), Length(0) {}
        Range(__int64 first, unsigned __int64 number) { SetRange(first, number); }
        Range(const Range& original) { SetRange(original); }

        void SetRange(__int64 first, unsigned __int64 number)
        {
            Index = first;
            Length = number;
        }
        void SetRange(const Range& original) { SetRange(original.Index, original.Length); }

        // moves the start forward by up to the whole length; the end stays where it was
        __int64 MoveIndex(__int64 steps)
        {
            if (steps > __int64(Length))
                steps = __int64(Length);
            Index += steps;
            Length = unsigned __int64(Length - steps);
            return Index;
        }

        // shortens the range from its end, never below empty
        unsigned __int64 ShrinkRange(unsigned __int64 amount)
        {
            if (amount > Length)
                Length = 0;
            else
                Length -= amount;
            return Length;
        }

        __int64 MoveRange(__int64 steps)
        {
            Index += steps;
            return Index;
        }

        unsigned __int64 ExpandRange(unsigned __int64 amount)
        {
            Length += amount;
            return Length;
        }

        __int64 NextIndex() const { return Index + Length; }
        __int64 LastIndex() const { return Index + Length - 1; }
        bool IsEmpty() const { return Length == 0; }

        bool Contains(__int64 where) const { return where >= Index && where <= LastIndex(); }
        bool Contains(const Range& inner) const { return inner.Index >= Index && inner.LastIndex() <= LastIndex(); }

        // zero inside the range, otherwise the distance to it: positive before it, negative after it
        int CompareTo(__int64 where) const
        {
            if (Contains(where))
                return 0;
            if (where < Index)
                return int(Index - where);
            else
                return int(LastIndex() - where);
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, constructors, GetData, IsDataEqual)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData() : Range() {}
        RangeData(__int64 first, unsigned __int64 number, const T& value) : Range(first, number), Data(value) {}

        T& GetData() { return Data; }
        bool IsDataEqual(const T& compared) const { return Data == compared; }

    private:
        T Data;
    };

    template <class T, class ArrayType> class RangeDataArray;

    // src: PDB 1.10.155 (member, Count, FindNearestRangeIndex, ClearRange, Iterator and its members)
    template <>
    class RangeDataArray<Ptr<Render::Text::TextFormat>,
                         ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >
    {
        // binary search for the range holding index, else the last range that starts before it
        unsigned __int64 FindNearestRangeIndex(__int64 index) const
        {
            const unsigned __int64 total = Count();
            if (total == 0)
            {
                return 0;
            }

            unsigned __int64 low = 0;
            unsigned __int64 high = total - 1;
            unsigned __int64 best = 0;

            while (low < high && high != (unsigned __int64)-1)
            {
                unsigned __int64 mid = (low + high) / 2;
                int order = Ranges[mid].CompareTo(index);
                if (order == 0)
                {
                    return mid;
                }
                if (order < 0)
                {
                    best = low;
                    low = mid + 1;
                }
                else
                    high = mid - 1;
            }

            if (low == high && Ranges[low].CompareTo(index) == 0)
                return low;
            while (best < high && Ranges[best + 1].CompareTo(index) < 0)
                ++best;
            return best;
        }

    public:
        typedef RangeData<Ptr<Render::Text::TextFormat> > RangeType;

        ArrayLH<RangeType, 2, ArrayDefaultPolicy> Ranges;

        unsigned __int64 Count() const { return Ranges.GetSize(); }
        RangeType& operator[](unsigned __int64 slot) { return Ranges[slot]; }

        void ClearRange(__int64 startPos, unsigned __int64 length);

        // a position in the array: Index runs from -1 (before the first range) to Count() (past the last one)
        class Iterator
        {
            friend class RangeDataArray;

            RangeDataArray* pArray;
            __int64 Index;

            explicit Iterator(RangeDataArray& owner) : pArray(&owner), Index(0) {}

            void InsertBefore(const RangeType& range) { pArray->Ranges.InsertAt(Index, range); }
            void InsertAfter(const RangeType& range) { pArray->Ranges.InsertAt(Index + 1, range); }
            void Remove()
            {
                if (Index >= 0 && unsigned __int64(Index) < pArray->Count())
                    pArray->Ranges.RemoveAt(Index);
            }

        public:
            Iterator(const Iterator& original) : pArray(original.pArray), Index(original.Index) {}
            Iterator() : pArray(0), Index(-1) {}

            Iterator& operator++()
            {
                if (Index < __int64(pArray->Count()))
                    ++Index;
                return *this;
            }
            Iterator& operator--()
            {
                if (Index >= 0)
                    --Index;
                return *this;
            }
            RangeType& operator*() { return (*pArray)[Index]; }
            RangeType* operator->() { return &(*pArray)[Index]; }

            // clamped to the first and the last range
            Iterator operator+(__int64 offset) const
            {
                Iterator moved(*this);
                if (Index + offset < 0)
                    moved.Index = 0;
                else if (unsigned __int64(Index + offset) >= pArray->Count())
                    moved.Index = pArray->Count() - 1;
                else
                    moved.Index += offset;
                return moved;
            }

            bool IsFinished() const { return Index < 0 || unsigned __int64(Index) >= pArray->Count(); }
        };

        Iterator Begin() { return Iterator(*this); }
        Iterator GetIteratorByNearestIndex(__int64 index) { return Begin() + FindNearestRangeIndex(index); }
    };


    // Clears the positions startPos to startPos + length - 1 (length all ones: to the end): the ranges inside are
    // dropped and the ones it overlaps are cut back, a range it falls inside split in two; nothing else moves.
    void RangeDataArray<Ptr<Render::Text::TextFormat>,
                        ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >::
        ClearRange(__int64 startPos, unsigned __int64 length)
    {
        if (Count() > 0)
        {
            Iterator it = GetIteratorByNearestIndex(startPos);
            // the source records a removal point it never reads; the game's code keeps the comparison it decides
            Iterator cutPoint;

            if (length == (unsigned __int64)-1)
                length = 0x7FFFFFFFFFFFFFFF - startPos;

            RangeType cleared(startPos, length, Ptr<Render::Text::TextFormat>());
            if (it->Contains(cleared))
            {
                if (it->Index == cleared.Index)
                {
                    // same start: the old range keeps what follows, or goes when nothing does
                    it->MoveIndex(cleared.Length);
                    cutPoint = it;
                    if (it->IsEmpty())
                        it.Remove();
                    else
                        ++it;
                }
                else if (it->NextIndex() > cleared.NextIndex())
                {
                    // strictly inside: the old range becomes a head and a tail around the gap
                    RangeType r = *it;
                    __int64 oldEnd = it->NextIndex();
                    it->ShrinkRange(oldEnd - cleared.Index);
                    r.MoveIndex(it->Length + cleared.Length);
                    ++it;
                    cutPoint = it;
                    it.InsertBefore(r);
                    ++it;
                }
                else
                {
                    // same end: the old range keeps what precedes the gap
                    it->ShrinkRange(cleared.Length);
                    cutPoint = ++it;
                    ++it;
                }
            }
            else if (it->Contains(cleared.Index))
            {
                // the cleared span starts inside this range and runs past its end
                it->ShrinkRange(it->NextIndex() - cleared.Index);
                cutPoint = ++it;
                ++it;
            }
            else
            {
                // the cleared span starts in a gap
                if (it->CompareTo(cleared.Index) > 0)
                {
                    cutPoint = it;
                    ++it;
                }
                else
                {
                    cutPoint = ++it;
                }
            }

            // drop every range the span covers completely
            while (!it.IsFinished() && cleared.Contains(*it))
            {
                it.Remove();
            }
            // cut the start of the range the span ends inside
            if (!it.IsFinished() && it->Contains(cleared.NextIndex() - 1))
            {
                it->MoveIndex(cleared.NextIndex() - it->Index);
            }
        }
    }
}
}   // namespace f4m_1422791f0

// @f4 0x14227a4f0
// Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::ParagraphPtrWrapper>::DestructArray   sf_allocator.h:365
namespace f4m_14227a500 {
namespace Scaleform
{
	class MemoryHeap
	{
	public:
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
		virtual void v10();
		virtual void v11();
		virtual void Free(void* p);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Memory::pGlobalHeap

namespace Scaleform
{
	struct Memory
	{
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	struct NewOverrideBase
	{
		void operator delete(void* p) { Memory::Free(p); }
	};

	template <class C> class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		C* pObject;
	};

	struct ArrayDefaultPolicy;
	template <class T, int SID> struct AllocatorLH;
	template <class T> struct RangeData;

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		~ArrayDataBase();

		T*       Data;      // 00
		uint64_t Size;      // 08
		uint64_t Capacity;  // 10
	};

	namespace Render
	{
		namespace Text
		{
			class TextFormat;

			class ParagraphFormat : public NewOverrideBase
			{
			public:
				~ParagraphFormat();
				void Release()
				{
					if (--RefCount == 0)
						delete this;
				}

				uint64_t unk00;     // 00
				int32_t  RefCount;  // 08
			};

			class Paragraph : public NewOverrideBase
			{
			public:
				uint64_t                 unk00;       // 00
				uint64_t                 unk08;       // 08
				uint64_t                 unk10;       // 10
				Ptr<ParagraphFormat>     pFormat;     // 18
				ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> FormatInfo;  // 20
			};

			class StyledText
			{
			public:
				class ParagraphPtrWrapper
				{
				public:
					~ParagraphPtrWrapper() { delete pPara; }

					Paragraph* pPara;  // 00
				};
			};
		}
	}

	template <class T>
	struct ConstructorMov
	{
		static void DestructArray(T* p, size_t count);
	};

	// src: PC_PDB_2019 0x14227a500
	template <>
	void ConstructorMov<Render::Text::StyledText::ParagraphPtrWrapper>::DestructArray(Render::Text::StyledText::ParagraphPtrWrapper* p, size_t count)
	{
		p += count - 1;
		for (size_t i = 0; i < count; ++i, --p)
			p->~ParagraphPtrWrapper();
	}
}
}   // namespace f4m_14227a500

// @f4 0x14227cff0
// Scaleform::Render::Text::StyledText::GetTextAndParagraphFormat   text_styledtext.cpp:1370
namespace f4m_14227d000 {
namespace Scaleform {
class MemoryHeap {
public:
  struct Dispatch {
    void *preceding[15];
    MemoryHeap *(*GetAllocHeap)(MemoryHeap *, const void *);
  } *ops;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
namespace Render {
namespace Text {
class TextFormat {
public:
  void *pAllocator;
  unsigned RefCount;
  struct StringDH {
    size_t Data;
    MemoryHeap *pHeap;
  } FontList, Url;
  void *pImageDesc, *pFontHandle;
  unsigned long ColorV;
  short LetterSpacing;
  unsigned short FontSize;
  unsigned char FormatFlags;
  unsigned short PresentMask;
  explicit TextFormat(MemoryHeap *);
  ~TextFormat();
  TextFormat &operator=(const TextFormat &);
  TextFormat Intersection(const TextFormat &) const;
};
class ParagraphFormat {
public:
  void *pAllocator;
  unsigned RefCount;
  unsigned *pTabStops;
  short BlockIndent, Indent, Leading, LeftMargin, RightMargin;
  unsigned short PresentMask;
  ParagraphFormat()
      : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0),
        Leading(0), LeftMargin(0), RightMargin(0), PresentMask(0) {}
  ~ParagraphFormat();
  ParagraphFormat &operator=(const ParagraphFormat &);
  ParagraphFormat Intersection(const ParagraphFormat &) const;
};
class Paragraph {
public:
  struct TextBuffer {
    wchar_t *pText;
    size_t Size, Capacity;
    wchar_t *GetCharPtr(size_t i) const {
      return pText && i < Size ? pText + i : 0;
    }
  } Text;
  ParagraphFormat *pFormat;
  char FormatInfo[24];
  size_t StartIndex;
  size_t GetLength() const {
    size_t n = Text.Size;
    if (n && !*Text.GetCharPtr(n - 1))
      n = Text.Size - 1;
    return n;
  }
  int CompareTo(size_t pos) const {
    size_t start = StartIndex;
    if (pos >= start && pos < start + Text.Size)
      return 0;
    return int(start - pos);
  }
  TextFormat GetTextFormat(size_t, size_t) const;
};
class StyledText {
  char allocatorState[24];
  struct ParagraphArray {
    struct ParagraphPtrWrapper {
      Paragraph *pObject;
      operator Paragraph *() const { return pObject; }
    };
    ParagraphPtrWrapper *Data;
    size_t Size, Capacity;
    struct Iterator {
      const ParagraphArray *array;
      __int64 index;
      Iterator(const ParagraphArray *a = 0, __int64 i = -1)
          : array(a), index(i) {}
      bool IsFinished() const {
        return !array || index < 0 || index >= int(array->Size);
      }
      void operator++() {
        if (index < __int64(array->Size))
          ++index;
      }
      Paragraph *operator*() const { return array->Data[index].pObject; }
    };

  } Paragraphs;
  ParagraphArray::Iterator Find(size_t pos, size_t *indexInPara) const {
    const ParagraphArray &array = Paragraphs;
    __int64 first = 0, count = array.Size;
    while (count > 0) {
      __int64 half = count >> 1, mid = first + half;
      if (array.Data[mid].pObject->CompareTo(pos) < 0) {
        first = mid + 1;
        count -= half + 1;
      } else
        count = half;
    }
    if (size_t(first) < Paragraphs.Size &&
        Paragraphs.Data[first].pObject->CompareTo(pos) == 0) {
      ParagraphArray::Iterator result(&Paragraphs, int(first));
      *indexInPara = pos - (*result)->StartIndex;
      return result;
    }
    return ParagraphArray::Iterator();
  }

public:
  void GetTextAndParagraphFormat(TextFormat *, ParagraphFormat *, size_t,
                                 size_t);
};
// src: PC_PDB_2019 0x14227d000
void StyledText::GetTextAndParagraphFormat(TextFormat *pdestTextFmt,
                                           ParagraphFormat *pdestParaFmt,
                                           size_t startPos, size_t endPos) {
  size_t length = endPos - startPos, indexInPara;
  ParagraphArray::Iterator paraIter = Find(startPos, &indexInPara);
  TextFormat finalTextFmt(
      Scaleform_Memory_pGlobalHeap->ops->GetAllocHeap(Scaleform_Memory_pGlobalHeap, this));
  ParagraphFormat finalParaFmt;
  unsigned textCount = 0, paraCount = 0;
  while (length && !paraIter.IsFinished()) {
    Paragraph *para = *paraIter;
    const size_t paraLength = para->GetLength();
    size_t count = length < paraLength ? length : paraLength;
    if (!count)
      break;
    if (textCount++ == 0)
      finalTextFmt = para->GetTextFormat(indexInPara, indexInPara + count);
    else
      finalTextFmt = para->GetTextFormat(indexInPara, indexInPara + count)
                         .Intersection(finalTextFmt);
    if (!indexInPara && para->pFormat) {
      if (paraCount++ == 0)
        finalParaFmt = *para->pFormat;
      else
        finalParaFmt = para->pFormat->Intersection(finalParaFmt);
    }
    length -= count;
    ++paraIter;
  }
  if (pdestTextFmt)
    *pdestTextFmt = finalTextFmt;
  if (pdestParaFmt)
    *pdestParaFmt = finalParaFmt;
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14227d000

// @f4 0x14227da90
// Scaleform::Render::Text::StyledText::InsertCopyOfParagraph   text_styledtext.cpp:960
namespace f4m_14227daa0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void* Alloc(UPInt size, UPInt align);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap*) { Scaleform_Memory_pGlobalHeap->Free(p); }
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        ~ArrayDataBase();

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef T ValueType;

        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            for (UPInt i = oldSize; i < newSize; ++i)
                ::new (this->Data + i) T();
        }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;
        typedef ArrayBase<ArrayData> SelfType;

        class Iterator
        {
        public:
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
            SPInt GetIndex() const { return CurIndex; }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        void InsertAt(UPInt index, const ValueType& val = ValueType())
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
                memmove(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(ValueType));
            ::new (Data.Data + index) ValueType(val);
        }

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    template <class T>
    class RangeData
    {
    public:
        SPInt Index;
        UPInt Length;
        T Data;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;

            class ParagraphFormat : public NewOverrideBase<74>
            {
            public:
                ~ParagraphFormat();

                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }

                void* unk00;
                int RefCount;
            };

            class Allocator;

            class Paragraph : public NewOverrideBase<74>
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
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

                Paragraph(const Paragraph& o, Allocator* pallocator);
                ~Paragraph() {}

                UPInt GetStartIndex() const { return StartIndex; }
                void SetStartIndex(UPInt i) { StartIndex = i; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    return HasTermNull() ? Text.GetSize() - 1 : Text.GetSize();
                }

                TextBuffer Text;
                Ptr<ParagraphFormat> pFormat;
                ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> FormatInfo;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            class AllocatorBase
            {
            public:
                virtual ~AllocatorBase();

                int RefCount;
            };

            class Allocator : public AllocatorBase
            {
            public:
                MemoryHeap* GetHeap() const { return pHeap; }
                Paragraph* AllocateParagraph(const Paragraph& srcPara) { return new (GetHeap()) Paragraph(srcPara, this); }

                void* unk10[4];
                MemoryHeap* pHeap;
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
                class ParagraphPtrWrapper
                {
                public:
                    ParagraphPtrWrapper(Paragraph* ppara = 0) : pPara(ppara) {}
                    ParagraphPtrWrapper(const ParagraphPtrWrapper& ptr) : pPara(ptr.pPara) { const_cast<ParagraphPtrWrapper&>(ptr).pPara = 0; }
                    ~ParagraphPtrWrapper() { delete pPara; }

                    Paragraph* operator->() const { return pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

            protected:
                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);
                Paragraph* InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara);
                Allocator* GetAllocator() const;

            public:
                void* pTextAllocator;
                ParagraphArray Paragraphs;
                void* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227daa0
            Paragraph* StyledText::InsertCopyOfParagraph(ParagraphsIterator& iter, const Paragraph& srcPara)
            {
                if (iter.IsFinished())
                    return AppendCopyOfParagraph(srcPara);
                UPInt index = iter.GetIndex();
                UPInt newStartIndex = 0;
                if (index != 0)
                {
                    Paragraph* pprevPara = Paragraphs[index - 1];
                    newStartIndex = pprevPara->GetStartIndex() + pprevPara->GetLength();
                }
                Allocator* pallocator = GetAllocator();
                Paragraph* ppara = pallocator->AllocateParagraph(srcPara);
                Paragraphs.InsertAt(index, ppara);
                ppara = Paragraphs[index];
                ppara->SetStartIndex(newStartIndex);
                return ppara;
            }
        }
    }
}
}   // namespace f4m_14227daa0

// @f4 0x14227dbe0
// Scaleform::Render::Text::StyledText::InsertNewParagraph   text_styledtext.cpp:934
namespace f4m_14227dbf0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void* Alloc(UPInt size, UPInt align);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap*) { Scaleform_Memory_pGlobalHeap->Free(p); }
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        ~ArrayDataBase();

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef T ValueType;

        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            for (UPInt i = oldSize; i < newSize; ++i)
                ::new (this->Data + i) T();
        }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;
        typedef ArrayBase<ArrayData> SelfType;

        class Iterator
        {
        public:
            bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
            SPInt GetIndex() const { return CurIndex; }

            SelfType* pArray;
            SPInt CurIndex;
        };

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        void InsertAt(UPInt index, const ValueType& val = ValueType())
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
                memmove(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(ValueType));
            ::new (Data.Data + index) ValueType(val);
        }

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    template <class T>
    class RangeData
    {
    public:
        SPInt Index;
        UPInt Length;
        T Data;
    };

    namespace Render
    {
        namespace Text
        {
            class TextFormat;

            class ParagraphFormat : public NewOverrideBase<74>
            {
            public:
                ~ParagraphFormat();

                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }

                void* unk00;
                int RefCount;
            };

            class Allocator;

            class Paragraph : public NewOverrideBase<74>
            {
            public:
                class TextBuffer
                {
                public:
                    UPInt GetSize() const { return Size; }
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

                Paragraph(const Paragraph& o, Allocator* pallocator);
                ~Paragraph() {}

                void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);

                UPInt GetStartIndex() const { return StartIndex; }
                void SetStartIndex(UPInt i) { StartIndex = i; }
                bool HasTermNull() const
                {
                    UPInt l = Text.GetSize();
                    return (l > 0 && *Text.GetCharPtrAt(l - 1) == 0);
                }
                UPInt GetLength() const
                {
                    return HasTermNull() ? Text.GetSize() - 1 : Text.GetSize();
                }

                TextBuffer Text;
                Ptr<ParagraphFormat> pFormat;
                ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> FormatInfo;
                UPInt StartIndex;
                unsigned UniqueId;
                unsigned short ModCounter;
            };

            class AllocatorBase
            {
            public:
                virtual ~AllocatorBase();

                int RefCount;
            };

            class Allocator : public AllocatorBase
            {
            public:
                MemoryHeap* GetHeap() const { return pHeap; }
                Paragraph* AllocateParagraph();

                void* unk10[4];
                MemoryHeap* pHeap;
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
                class ParagraphPtrWrapper
                {
                public:
                    ParagraphPtrWrapper(Paragraph* ppara = 0) : pPara(ppara) {}
                    ParagraphPtrWrapper(const ParagraphPtrWrapper& ptr) : pPara(ptr.pPara) { const_cast<ParagraphPtrWrapper&>(ptr).pPara = 0; }
                    ~ParagraphPtrWrapper() { delete pPara; }

                    Paragraph* operator->() const { return pPara; }
                    operator Paragraph*() const { return pPara; }

                    Paragraph* pPara;
                };

                typedef ArrayLH<ParagraphPtrWrapper> ParagraphArray;
                typedef ParagraphArray::Iterator ParagraphsIterator;

            protected:
                Paragraph* AppendCopyOfParagraph(const Paragraph& srcPara);
                Paragraph* AppendNewParagraph(const ParagraphFormat* pdefParaFmt = 0);
                Paragraph* InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt = 0);
                Allocator* GetAllocator() const;

            public:
                Allocator* pTextAllocator;
                ParagraphArray Paragraphs;
                ParagraphFormat* pDefaultParagraphFormat;
                void* pDefaultTextFormat;
                unsigned char RTFlags;
            };

            // src: PC_PDB_2019 0x14227dbf0
            Paragraph* StyledText::InsertNewParagraph(ParagraphsIterator& iter, const ParagraphFormat* pdefParaFmt)
            {
                if (iter.IsFinished())
                    return AppendNewParagraph(pdefParaFmt);
                UPInt index = iter.GetIndex();
                UPInt newStartIndex = 0;
                if (index > 0)
                {
                    Paragraph* pprevPara = Paragraphs[index - 1];
                    newStartIndex = pprevPara->GetStartIndex() + pprevPara->GetLength();
                }
                Paragraphs.InsertAt(index, GetAllocator()->AllocateParagraph());
                Paragraph* ppara = Paragraphs[index];
                if (!pdefParaFmt)
                    pdefParaFmt = pDefaultParagraphFormat;
                ppara->SetFormat(pTextAllocator, *pdefParaFmt);
                ppara->SetStartIndex(newStartIndex);
                return ppara;
            }
        }
    }
}
}   // namespace f4m_14227dbf0

// @f4 0x14227f630
// Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>,Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >,2,Scaleform::ArrayDefaultPol   sf_range.h:758
namespace f4m_14227f640 {
// src: PC_PDB_2019 0x14227f640 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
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
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator==, operator=)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            pObject = original.pObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        bool operator==(const Ptr& compared) const { return pObject == compared.pObject; }

        const Ptr& operator=(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = original.pObject;
            return *this;
        }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (base, member, destructor, AddRef, Release)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();

                void AddRef() const { ++RefCount; }
                void Release() const
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                uint8_t unknown000[0x8];
                mutable unsigned int RefCount;
            };
        }
    }

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, ConstructArray, DestructArray, CopyArrayBackward): elements that may be moved
    // in memory, built and destroyed one by one
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place) { ::new (place) T; }
        static void Construct(void* place, const T& original) { ::new (place) T(original); }

        static void ConstructArray(void* place, unsigned __int64 number)
        {
            T* next = static_cast<T*>(place);
            for (unsigned __int64 done = 0; done < number; ++done, ++next)
                Construct(next);
        }

        // destroys number elements, the last one first
        static void DestructArray(T* first, unsigned __int64 number)
        {
            T* last = first + (number - 1);
            for (unsigned __int64 done = 0; done < number; ++done)
            {
                last->~T();
                --last;
            }
        }

        static void CopyArrayBackward(T* to, const T* from, unsigned __int64 number) { memmove(to, from, number * sizeof(T)); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > previousSize)
                Allocation::ConstructArray(this->Data + previousSize, newSize - previousSize);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], InsertAt, RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        // grows the array by one, moves the elements from index on up by one and builds a copy of val at index
        void InsertAt(unsigned __int64 index, const T& val)
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
            {
                Allocation::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
            }
            Allocation::Construct(Data.Data + index, val);
        }

        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, constructors and the helpers named below)
    class Range
    {
    public:
        Range() : Index(0), Length(0) {}
        Range(__int64 first, unsigned __int64 number) { SetRange(first, number); }
        Range(const Range& original) { SetRange(original); }

        void SetRange(__int64 first, unsigned __int64 number)
        {
            Index = first;
            Length = number;
        }
        void SetRange(const Range& original) { SetRange(original.Index, original.Length); }

        // moves the start forward by up to the whole length; the end stays where it was
        __int64 MoveIndex(__int64 steps)
        {
            if (steps > __int64(Length))
                steps = __int64(Length);
            Index += steps;
            Length = unsigned __int64(Length - steps);
            return Index;
        }

        // shortens the range from its end, never below empty
        unsigned __int64 ShrinkRange(unsigned __int64 amount)
        {
            if (amount > Length)
                Length = 0;
            else
                Length -= amount;
            return Length;
        }

        __int64 MoveRange(__int64 steps)
        {
            Index += steps;
            return Index;
        }

        unsigned __int64 ExpandRange(unsigned __int64 amount)
        {
            Length += amount;
            return Length;
        }

        __int64 NextIndex() const { return Index + Length; }
        __int64 LastIndex() const { return Index + Length - 1; }
        bool IsEmpty() const { return Length == 0; }

        bool Contains(__int64 where) const { return where >= Index && where <= LastIndex(); }
        bool Contains(const Range& inner) const { return inner.Index >= Index && inner.LastIndex() <= LastIndex(); }

        // zero inside the range, otherwise the distance to it: positive before it, negative after it
        int CompareTo(__int64 where) const
        {
            if (Contains(where))
                return 0;
            if (where < Index)
                return int(Index - where);
            else
                return int(LastIndex() - where);
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, constructors, GetData, IsDataEqual)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData() : Range() {}
        RangeData(__int64 first, unsigned __int64 number, const T& value) : Range(first, number), Data(value) {}

        T& GetData() { return Data; }
        bool IsDataEqual(const T& compared) const { return Data == compared; }

    private:
        T Data;
    };

    template <class T, class ArrayType> class RangeDataArray;

    // src: PDB 1.10.155 (member, Count, FindNearestRangeIndex, RemoveRange, Iterator and its members)
    template <>
    class RangeDataArray<Ptr<Render::Text::TextFormat>,
                         ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >
    {
        // binary search for the range holding index, else the last range that starts before it
        unsigned __int64 FindNearestRangeIndex(__int64 index) const
        {
            const unsigned __int64 total = Count();
            if (total == 0)
            {
                return 0;
            }

            unsigned __int64 low = 0;
            unsigned __int64 high = total - 1;
            unsigned __int64 best = 0;

            while (low < high && high != (unsigned __int64)-1)
            {
                unsigned __int64 mid = (low + high) / 2;
                int order = Ranges[mid].CompareTo(index);
                if (order == 0)
                {
                    return mid;
                }
                if (order < 0)
                {
                    best = low;
                    low = mid + 1;
                }
                else
                    high = mid - 1;
            }

            if (low == high && Ranges[low].CompareTo(index) == 0)
                return low;
            while (best < high && Ranges[best + 1].CompareTo(index) < 0)
                ++best;
            return best;
        }

    public:
        typedef RangeData<Ptr<Render::Text::TextFormat> > RangeType;

        ArrayLH<RangeType, 2, ArrayDefaultPolicy> Ranges;

        unsigned __int64 Count() const { return Ranges.GetSize(); }
        RangeType& operator[](unsigned __int64 slot) { return Ranges[slot]; }

        void RemoveRange(__int64 startPos, unsigned __int64 length);

        // a position in the array: Index runs from -1 (before the first range) to Count() (past the last one)
        class Iterator
        {
            friend class RangeDataArray;

            RangeDataArray* pArray;
            __int64 Index;

            explicit Iterator(RangeDataArray& owner) : pArray(&owner), Index(0) {}

            void InsertBefore(const RangeType& range) { pArray->Ranges.InsertAt(Index, range); }
            void InsertAfter(const RangeType& range) { pArray->Ranges.InsertAt(Index + 1, range); }
            void Remove()
            {
                if (Index >= 0 && unsigned __int64(Index) < pArray->Count())
                    pArray->Ranges.RemoveAt(Index);
            }

        public:
            Iterator(const Iterator& original) : pArray(original.pArray), Index(original.Index) {}
            Iterator() : pArray(0), Index(-1) {}

            Iterator& operator++()
            {
                if (Index < __int64(pArray->Count()))
                    ++Index;
                return *this;
            }
            Iterator& operator--()
            {
                if (Index >= 0)
                    --Index;
                return *this;
            }
            RangeType& operator*() { return (*pArray)[Index]; }
            RangeType* operator->() { return &(*pArray)[Index]; }

            // clamped to the first and the last range
            Iterator operator+(__int64 offset) const
            {
                Iterator moved(*this);
                if (Index + offset < 0)
                    moved.Index = 0;
                else if (unsigned __int64(Index + offset) >= pArray->Count())
                    moved.Index = pArray->Count() - 1;
                else
                    moved.Index += offset;
                return moved;
            }

            bool IsFinished() const { return Index < 0 || unsigned __int64(Index) >= pArray->Count(); }
        };

        Iterator Begin() { return Iterator(*this); }
        Iterator GetIteratorByNearestIndex(__int64 index) { return Begin() + FindNearestRangeIndex(index); }
    };


    // Removes the positions startPos to startPos + length - 1 (length all ones: to the end): the ranges inside are
    // dropped, the ones it overlaps are cut back, the two ranges meeting at the cut are joined when they hold the
    // same data, and every range after the cut moves back by length.
    void RangeDataArray<Ptr<Render::Text::TextFormat>,
                        ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >::
        RemoveRange(__int64 startPos, unsigned __int64 length)
    {
        if (Count() > 0)
        {
            Iterator it = GetIteratorByNearestIndex(startPos);
            Iterator removalPoint;

            if (length == (unsigned __int64)-1)
                length = 0x7FFFFFFFFFFFFFFF - startPos;

            RangeType removed(startPos, length, Ptr<Render::Text::TextFormat>());
            RangeType& nearest = *it;
            if (nearest.Contains(removed))
            {
                if (nearest.Index == removed.Index)
                {
                    // same start: the old range keeps what follows
                    nearest.MoveIndex(removed.Length);
                    if (nearest.IsEmpty())
                        it.Remove();
                    removalPoint = it;
                }
                else if (nearest.NextIndex() > removed.NextIndex())
                {
                    // strictly inside: the old range just gets shorter
                    nearest.ShrinkRange(removed.Length);
                    if (nearest.IsEmpty())
                        it.Remove();
                    else
                        ++it;
                    removalPoint = it;
                }
                else
                {
                    // same end: the old range keeps what precedes the cut
                    nearest.ShrinkRange(removed.Length);
                    removalPoint = ++it;
                    ++it;
                }
            }
            else if (nearest.Contains(removed.Index))
            {
                // the cut starts inside this range and runs past its end
                nearest.ShrinkRange(nearest.NextIndex() - removed.Index);
                if (nearest.IsEmpty())
                    it.Remove();
                else
                    ++it;
                removalPoint = it;
            }
            else
            {
                // the cut starts in a gap
                if (nearest.CompareTo(removed.Index) > 0)
                {
                    removalPoint = it;
                }
                else
                {
                    removalPoint = ++it;
                }
            }

            // drop every range the cut covers completely
            while (!it.IsFinished() && removed.Contains(*it))
            {
                it.Remove();
            }
            // cut the start of the range the cut ends inside
            if (!it.IsFinished() && it->Contains(removed.NextIndex() - 1))
            {
                it->MoveIndex(removed.NextIndex() - it->Index);
            }

            // join the ranges that now meet at the cut when they hold the same data
            Iterator before = removalPoint;
            --before;
            if (!before.IsFinished() && !removalPoint.IsFinished() &&
                before->NextIndex() == removalPoint->Index - __int64(length) &&
                before->IsDataEqual(removalPoint->GetData()))
            {
                before->ExpandRange(removalPoint->Length);
                removalPoint.Remove();
            }

            // move every range after the cut back
            for (; !removalPoint.IsFinished(); ++removalPoint)
            {
                removalPoint->MoveRange(-__int64(length));
            }
        }
    }
}
}   // namespace f4m_14227f640

// @f4 0x142280080
// Scaleform::Render::Text::StyledText::SetDefaultTextFormat   text_styledtext.cpp:1444
namespace f4m_142280090 {
// src: PC_PDB_2019 0x142280090 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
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
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { ++RefCount; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, operator=); the assignments are forced inline, as the library declares them
    template <class T>
    class Ptr
    {
    public:
        __forceinline const Ptr& operator=(T* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        // takes over the reference the caller hands in
        __forceinline const Ptr& operator=(T& robj)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &robj;
            return *this;
        }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;

            // src: PDB 1.10.155 (base)
            struct HTMLImageTagDesc : public RefCountNTSImpl
            {
            };

            // src: PDB 1.10.155 (base, members, constructor, destructor, AddRef, Release, GetImageDesc, SetImageDesc)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                TextFormat(const TextFormat& src, Allocator* pallocator = 0);
                ~TextFormat();

                void AddRef() const { ++RefCount; }
                void Release() const
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                HTMLImageTagDesc* GetImageDesc() const;

                // 0x200: the image bit of the present mask
                void SetImageDesc(HTMLImageTagDesc* pimage)
                {
                    pImageDesc = pimage;
                    PresentMask |= 0x200;
                }

                Allocator* pAllocator;
                mutable unsigned int RefCount;
                uint8_t unknown00c[0x24];
                Ptr<HTMLImageTagDesc> pImageDesc;
                uint8_t unknown038[0x12];
                unsigned short PresentMask;
                uint8_t unknown04c[0x4];
            };

            // src: PDB 1.10.155 (AllocateTextFormat)
            class Allocator
            {
            public:
                TextFormat* AllocateTextFormat(const TextFormat& srcfmt);
            };

            // src: PDB 1.10.155 (members, GetAllocator, SetDefaultTextFormat)
            class StyledText
            {
            public:
                void SetDefaultTextFormat(const TextFormat& defaultTextFmt);

                uint8_t unknown000[0x38];
                Ptr<TextFormat> pDefaultTextFormat;

            protected:
                Allocator* GetAllocator() const;
            };

            void StyledText::SetDefaultTextFormat(const TextFormat& defaultTextFmt)
            {
                // the default format keeps no image
                if (defaultTextFmt.GetImageDesc())
                {
                    TextFormat textfmt = defaultTextFmt;
                    textfmt.SetImageDesc(0);
                    pDefaultTextFormat = *GetAllocator()->AllocateTextFormat(textfmt);
                }
                else
                {
                    pDefaultTextFormat = *GetAllocator()->AllocateTextFormat(defaultTextFmt);
                }
            }
        }
    }
}
}   // namespace f4m_142280090

// @f4 0x142280210
// Scaleform::Render::Text::Paragraph::SetFormat   text_styledtext.cpp:386
namespace f4m_142280220 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
extern "C++" MemoryHeap* Scaleform_Memory_pGlobalHeap;
template <class C>
class Ptr {
public:
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator=(const Ptr& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
    C* pObject;
};
namespace Render { namespace Text {
class ParagraphFormat {
public:
    ~ParagraphFormat();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) { this->~ParagraphFormat(); Scaleform_Memory_pGlobalHeap->Free(this); } }
    ParagraphFormat Merge(const ParagraphFormat& fmt) const;
    uint64_t unk00;
    int RefCount;   // 08
    uint8_t rest[0x24];
};
class Allocator { public: ParagraphFormat* AllocateParagraphFormat(const ParagraphFormat& srcfmt); };
class Paragraph {
public:
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    uint64_t unk00, unk08, unk10;
    Ptr<ParagraphFormat> pFormat;   // 18
    uint64_t unk20, unk28, unk30, unk38;
    uint32_t unk40;
    uint16_t ModCounter;            // 44
};
}}
}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x142280220
void Paragraph::SetFormat(Allocator* pallocator, const ParagraphFormat& fmt) {
    ParagraphFormat* pnewFmt;
    if (pFormat)
        pnewFmt = pallocator->AllocateParagraphFormat(pFormat->Merge(fmt));
    else
        pnewFmt = pallocator->AllocateParagraphFormat(fmt);
    Scaleform::Ptr<ParagraphFormat> pfmt = *pnewFmt;
    pFormat = pfmt;
    ++ModCounter;
}
}   // namespace f4m_142280220

// @f4 0x1422804c0
// Scaleform::RangeDataArray<Scaleform::Ptr<Scaleform::Render::Text::TextFormat>,Scaleform::ArrayLH<Scaleform::RangeData<Scaleform::Ptr<Scaleform::Render::Text::TextFormat> >,2,Scaleform::ArrayDefaultPol   sf_range.h:549
namespace f4m_1422804d0 {
// src: PC_PDB_2019 0x1422804d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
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
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator==, operator=)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            pObject = original.pObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        bool operator==(const Ptr& compared) const { return pObject == compared.pObject; }

        const Ptr& operator=(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = original.pObject;
            return *this;
        }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (base, member, destructor, AddRef, Release)
            class TextFormat : public NewOverrideBase<74>
            {
            public:
                ~TextFormat();

                void AddRef() const { ++RefCount; }
                void Release() const
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                uint8_t unknown000[0x8];
                mutable unsigned int RefCount;
            };
        }
    }

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, ConstructArray, DestructArray, CopyArrayBackward): elements that may be moved
    // in memory, built and destroyed one by one
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place) { ::new (place) T; }
        static void Construct(void* place, const T& original) { ::new (place) T(original); }

        static void ConstructArray(void* place, unsigned __int64 number)
        {
            T* next = static_cast<T*>(place);
            for (unsigned __int64 done = 0; done < number; ++done, ++next)
                Construct(next);
        }

        // destroys number elements, the last one first
        static void DestructArray(T* first, unsigned __int64 number)
        {
            T* last = first + (number - 1);
            for (unsigned __int64 done = 0; done < number; ++done)
            {
                last->~T();
                --last;
            }
        }

        static void CopyArrayBackward(T* to, const T* from, unsigned __int64 number) { memmove(to, from, number * sizeof(T)); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > previousSize)
                Allocation::ConstructArray(this->Data + previousSize, newSize - previousSize);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], InsertAt, RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        // grows the array by one, moves the elements from index on up by one and builds a copy of val at index
        void InsertAt(unsigned __int64 index, const T& val)
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
            {
                Allocation::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
            }
            Allocation::Construct(Data.Data + index, val);
        }

        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, copy constructor and the helpers named below)
    class Range
    {
    public:
        Range() : Index(0), Length(0) {}
        Range(const Range& original) { SetRange(original); }

        void SetRange(__int64 first, unsigned __int64 number)
        {
            Index = first;
            Length = number;
        }
        void SetRange(const Range& original) { SetRange(original.Index, original.Length); }

        // moves the start forward by up to the whole length; the end stays where it was
        __int64 MoveIndex(__int64 steps)
        {
            if (steps > __int64(Length))
                steps = __int64(Length);
            Index += steps;
            Length = unsigned __int64(Length - steps);
            return Index;
        }

        // shortens the range from its end, never below empty
        unsigned __int64 ShrinkRange(unsigned __int64 amount)
        {
            if (amount > Length)
                Length = 0;
            else
                Length -= amount;
            return Length;
        }

        unsigned __int64 ExpandRange(unsigned __int64 amount)
        {
            Length += amount;
            return Length;
        }

        __int64 NextIndex() const { return Index + Length; }
        __int64 LastIndex() const { return Index + Length - 1; }
        bool IsEmpty() const { return Length == 0; }

        bool Contains(__int64 where) const { return where >= Index && where <= LastIndex(); }
        bool Contains(const Range& inner) const { return inner.Index >= Index && inner.LastIndex() <= LastIndex(); }

        // zero inside the range, otherwise the distance to it: positive before it, negative after it
        int CompareTo(__int64 where) const
        {
            if (Contains(where))
                return 0;
            if (where < Index)
                return int(Index - where);
            else
                return int(LastIndex() - where);
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, GetData, IsDataEqual)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData() : Range() {}

        T& GetData() { return Data; }
        bool IsDataEqual(const T& compared) const { return Data == compared; }

    private:
        T Data;
    };

    template <class T, class ArrayType> class RangeDataArray;

    // src: PDB 1.10.155 (member, Count, FindNearestRangeIndex, SetRange, Iterator and its members)
    template <>
    class RangeDataArray<Ptr<Render::Text::TextFormat>,
                         ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >
    {
        // binary search for the range holding index, else the last range that starts before it
        unsigned __int64 FindNearestRangeIndex(__int64 index) const
        {
            const unsigned __int64 total = Count();
            if (total == 0)
            {
                return 0;
            }

            unsigned __int64 low = 0;
            unsigned __int64 high = total - 1;
            unsigned __int64 best = 0;

            while (low < high && high != (unsigned __int64)-1)
            {
                unsigned __int64 mid = (low + high) / 2;
                int order = Ranges[mid].CompareTo(index);
                if (order == 0)
                {
                    return mid;
                }
                if (order < 0)
                {
                    best = low;
                    low = mid + 1;
                }
                else
                    high = mid - 1;
            }

            if (low == high && Ranges[low].CompareTo(index) == 0)
                return low;
            while (best < high && Ranges[best + 1].CompareTo(index) < 0)
                ++best;
            return best;
        }

    public:
        typedef RangeData<Ptr<Render::Text::TextFormat> > RangeType;

        ArrayLH<RangeType, 2, ArrayDefaultPolicy> Ranges;

        unsigned __int64 Count() const { return Ranges.GetSize(); }
        RangeType& operator[](unsigned __int64 slot) { return Ranges[slot]; }

        void SetRange(const RangeType& range);

        // a position in the array: Index runs from -1 (before the first range) to Count() (past the last one)
        class Iterator
        {
            friend class RangeDataArray;

            RangeDataArray* pArray;
            __int64 Index;

            explicit Iterator(RangeDataArray& owner) : pArray(&owner), Index(0) {}

            void InsertBefore(const RangeType& range) { pArray->Ranges.InsertAt(Index, range); }
            void InsertAfter(const RangeType& range) { pArray->Ranges.InsertAt(Index + 1, range); }
            void Remove()
            {
                if (Index >= 0 && unsigned __int64(Index) < pArray->Count())
                    pArray->Ranges.RemoveAt(Index);
            }

        public:
            Iterator(const Iterator& original) : pArray(original.pArray), Index(original.Index) {}
            Iterator() : pArray(0), Index(-1) {}

            Iterator& operator++()
            {
                if (Index < __int64(pArray->Count()))
                    ++Index;
                return *this;
            }
            Iterator& operator--()
            {
                if (Index >= 0)
                    --Index;
                return *this;
            }
            RangeType& operator*() { return (*pArray)[Index]; }
            RangeType* operator->() { return &(*pArray)[Index]; }

            // clamped to the first and the last range
            Iterator operator+(__int64 offset) const
            {
                Iterator moved(*this);
                if (Index + offset < 0)
                    moved.Index = 0;
                else if (unsigned __int64(Index + offset) >= pArray->Count())
                    moved.Index = pArray->Count() - 1;
                else
                    moved.Index += offset;
                return moved;
            }

            bool IsFinished() const { return Index < 0 || unsigned __int64(Index) >= pArray->Count(); }
        };

        Iterator Begin() { return Iterator(*this); }
        Iterator GetIteratorByNearestIndex(__int64 index) { return Begin() + FindNearestRangeIndex(index); }
    };

    // Gives the positions range.Index to range.NextIndex() - 1 the data of range: the ranges it covers are dropped,
    // the ones it overlaps are cut back (the one it falls inside is split in two), and the new range is joined with a
    // neighbour that ends or starts at its edge and holds the same data.
    void RangeDataArray<Ptr<Render::Text::TextFormat>,
                        ArrayLH<RangeData<Ptr<Render::Text::TextFormat> >, 2, ArrayDefaultPolicy> >::
        SetRange(const RangeType& range)
    {
        if (Count() > 0)
        {
            Iterator it = GetIteratorByNearestIndex(range.Index);
            Iterator insertionPoint;

            if (it->Contains(range))
            {
                if (it->Index == range.Index)
                {
                    // same start: the old range keeps what follows the new one, or is replaced when nothing does
                    it->MoveIndex(range.Length);
                    if (it->IsEmpty())
                        *it = range;
                    else
                        it.InsertBefore(range);
                    insertionPoint = it;
                    ++it;
                }
                else if (it->NextIndex() > range.NextIndex())
                {
                    // strictly inside: the old range becomes a head and a tail around the new one
                    RangeType r = *it;
                    __int64 oldEnd = it->NextIndex();
                    it->ShrinkRange(oldEnd - range.Index);
                    r.MoveIndex(it->Length + range.Length);
                    it.InsertAfter(range);
                    ++it;
                    insertionPoint = it;
                    it.InsertAfter(r);
                    ++it;
                }
                else
                {
                    // same end: the old range keeps what precedes the new one
                    it->ShrinkRange(range.Length);
                    insertionPoint = ++it;
                    it.InsertBefore(range);
                    ++it;
                }
            }
            else if (it->Contains(range.Index))
            {
                // the new range starts inside this one and runs past its end
                it->ShrinkRange(it->NextIndex() - range.Index);
                insertionPoint = ++it;
                it.InsertBefore(range);
                ++it;
            }
            else
            {
                // the new range starts in a gap, before or after the nearest range
                if (it->CompareTo(range.Index) > 0)
                {
                    it.InsertBefore(range);
                    insertionPoint = it;
                }
                else
                {
                    it.InsertAfter(range);
                    insertionPoint = ++it;
                }
                ++it;
            }

            // drop every range the new one covers completely
            while (!it.IsFinished() && range.Contains(*it))
            {
                it.Remove();
            }
            // cut the start of the range the new one ends inside
            if (!it.IsFinished() && it->Contains(range.NextIndex() - 1))
            {
                it->MoveIndex(range.NextIndex() - it->Index);
            }

            // join with the range before: drop it when it was emptied, extend it when it ends here with the same data
            Iterator firstRangeIt = insertionPoint;
            --firstRangeIt;
            if (!firstRangeIt.IsFinished())
            {
                if (firstRangeIt->IsEmpty())
                {
                    --insertionPoint;
                    firstRangeIt.Remove();
                }
                else if (firstRangeIt->NextIndex() == range.Index && firstRangeIt->IsDataEqual(insertionPoint->GetData()))
                {
                    firstRangeIt->ExpandRange(range.Length);
                    insertionPoint.Remove();
                    insertionPoint = firstRangeIt;
                }
            }

            // the same with the range after
            Iterator following = insertionPoint;
            ++following;
            if (!following.IsFinished())
            {
                if (following->IsEmpty())
                    following.Remove();
                else if (insertionPoint->NextIndex() == following->Index && insertionPoint->IsDataEqual(following->GetData()))
                {
                    insertionPoint->ExpandRange(following->Length);
                    following.Remove();
                }
            }
        }
        else
        {
            Begin().InsertBefore(range);
        }
    }
}
}   // namespace f4m_1422804d0

