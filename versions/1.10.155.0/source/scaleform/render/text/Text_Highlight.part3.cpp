#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1423e76f0
// Scaleform::Render::Text::HighlighterPosIterator::HighlighterPosIterator   text_highlight.cpp:516
namespace f4m_1423e7700 {
// src: PC_PDB_2019 0x1423e7700
extern "C" void Text_HighlighterPosIterator_InitCurDesc(void* self);

struct Reader
{
    volatile void* source;    // 0x00
    volatile void* buffer;    // 0x08
    volatile uint64_t size;   // 0x10
    volatile int64_t position;// 0x18
    volatile void* chunk;     // 0x20
    volatile int64_t chunkEnd;// 0x28
    volatile void* fields[4]; // 0x30..0x47
    volatile uint8_t failed;  // 0x50

    Reader* init(void* s, void* b, uint64_t n);
};

Reader* Reader::init(void* s, void* b, uint64_t n)
{
    source = s;
    buffer = b;
    size = n;
    position = -1;
    chunkEnd = -1;
    chunk = 0;
    fields[0] = 0;
    fields[1] = 0;
    fields[2] = 0;
    fields[3] = 0;
    failed = 0;
    Text_HighlighterPosIterator_InitCurDesc(this);
    return this;
}
}   // namespace f4m_1423e7700

// @f4 0x1423e7740
// Scaleform::Render::Text::HighlighterRangeIterator::HighlighterRangeIterator   text_highlight.cpp:436
namespace f4m_1423e7750 {
namespace Scaleform
{
namespace Render
{
namespace Text
{
class Highlighter
{
public:
    unsigned char m_pad_0000[56];
};

class HighlightDesc
{
public:
    HighlightDesc();

    unsigned __int64 StartPos;                              // +0x00
    unsigned __int64 EndPos;                                // +0x08
    unsigned __int64 StyleId;                               // +0x10
    unsigned __int64 Length;                                // +0x18
    unsigned __int64 RangeStart;                            // +0x20
    unsigned __int64 RangeEnd;                              // +0x28
    unsigned __int64 Overlap;                               // +0x30
    bool Valid;                                             // +0x38
    unsigned char m_pad_0039[7];                            // +0x39
};

class HighlighterRangeIterator
{
public:
    HighlighterRangeIterator(Highlighter const* pmanager, unsigned __int64 startPos, unsigned int flags);

private:
    void InitCurDesc();

public:
    Highlighter const* pManager;                            // +0x00
    unsigned __int64 CurTextPos;                            // +0x08
    unsigned __int64 CurRangeIndex;                         // +0x10
    HighlightDesc CurDesc;                                  // +0x18
    unsigned int Flags;                                     // +0x58
};
}
}
}

// src: PC_PDB_2019 0x1423e7750
Scaleform::Render::Text::HighlightDesc::HighlightDesc()
    : StartPos(~static_cast<unsigned __int64>(0))
    , EndPos(0)
    , StyleId(~static_cast<unsigned __int64>(0))
    , Length(0)
    , RangeStart(0)
    , RangeEnd(0)
    , Overlap(0)
    , Valid(false)
{
}

Scaleform::Render::Text::HighlighterRangeIterator::HighlighterRangeIterator(Scaleform::Render::Text::Highlighter const* pmanager,
                                                                          unsigned __int64 startPos, unsigned int flags)
    : pManager(pmanager)
    , CurTextPos(startPos)
    , CurRangeIndex(0)
    , CurDesc()
    , Flags(flags)
{
    InitCurDesc();
}
}   // namespace f4m_1423e7750

// @f4 0x1423e7920
// Scaleform::Render::Text::HighlighterRangeIterator::operator++   text_highlight.cpp:497
namespace f4m_1423e7930 {
extern "C" void Text_HighlighterRangeIterator_InitCurDesc(void* obj);

struct TargetStruct
{
    void* vtable;
    uint8_t unk08[0x08];
    void* unk10;
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" void Text_HighlighterRangeIterator_op_increment(TargetStruct* self)
{
    void* vtable = self->vtable;
    void** vtable_ptr = (void**)vtable;
    void* val = vtable_ptr[1];

    if (self->unk10 < val)
    {
        if (self->unk38 != nullptr)
        {
            Text_HighlighterRangeIterator_InitCurDesc(self);
        }
    }
}
}   // namespace f4m_1423e7930

// @f4 0x1423e7960
// Scaleform::Render::Text::Highlighter::Add   text_highlight.cpp:248
namespace f4m_1423e7970 {
namespace Scaleform { namespace Render { namespace Text {
struct HighlightDesc
{
    unsigned long long StartPos;
    unsigned long long Length;
    long long Offset;
    unsigned long long AdjStartPos;
    unsigned long long GlyphNum;
    unsigned int Id;
    unsigned int Info;
    char unk30[16];
};
class Highlighter
{
public:
    HighlightDesc* Data;
    unsigned long long Size;
    unsigned long long Policy;
    unsigned int LastId;
    unsigned long long CorrectionPos;
    unsigned long long CorrectionLen;
    bool Valid;
    char HasUnderline;
    HighlightDesc* CreateNewHighlighter(HighlightDesc* p);
    void Text_Highlighter_Add(HighlightDesc& merge);
};
// src: PC_PDB_2019 0x1423e7970
void Highlighter::Text_Highlighter_Add(HighlightDesc& merge)
{
    unsigned long long mergeEnd = merge.StartPos + merge.Length;
    bool merged = false;
    unsigned long long n = Size;
    for (unsigned long long i = 0; i < n; ++i)
    {
        HighlightDesc& desc = Data[i];
        unsigned long long descEnd = desc.StartPos + desc.Length;
        if (desc.StartPos <= merge.StartPos && merge.StartPos <= descEnd)
        {
            if (mergeEnd > descEnd)
            {
                merged = true;
                desc.Length += mergeEnd - descEnd;
                desc.GlyphNum = desc.Length;
                Valid = false;
                HasUnderline = 0;
            }
        }
        else if (desc.StartPos > merge.StartPos && desc.StartPos < mergeEnd)
        {
            unsigned long long d = desc.StartPos - merge.StartPos;
            merged = true;
            desc.StartPos -= d;
            desc.AdjStartPos = desc.StartPos;
            desc.Length += d;
            desc.GlyphNum = desc.Length;
            Valid = false;
            HasUnderline = 0;
            if (descEnd <= mergeEnd)
            {
                desc.Length += mergeEnd - descEnd;
                desc.GlyphNum = desc.Length;
            }
        }
    }
    if (!merged)
        CreateNewHighlighter(&merge);
}
}}}
}   // namespace f4m_1423e7970

// @f4 0x1423e7c40
// Scaleform::Render::Text::Highlighter::CreateHighlighter   text_highlight.cpp:123
namespace f4m_1423e7c50 {
struct Object_1423e7c50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t key;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
};

struct Container_1423e7c50 {
    Object_1423e7c50* entries;
    int64_t count;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk30_hi;
};

void* Text_Highlighter_GetHighlighterPtr(Container_1423e7c50* container, uint32_t key);
void Scaleform_ArrayBase_InsertAt(Container_1423e7c50* container, int64_t index, Object_1423e7c50* item);

Object_1423e7c50* Text_Highlighter_CreateHighlighter(Container_1423e7c50* container, Object_1423e7c50* item)
{
    container->unk30 = 0x0; container->unk30_hi = 0x0;
    uint32_t key = item->key;
    if (!Text_Highlighter_GetHighlighterPtr(container, key))
    {
        int64_t count = container->count;
        int64_t low = 0;
        while (count > 0)
        {
            int64_t half = count >> 1;
            int64_t mid = half + low;
            if ((int32_t)(container->entries[mid].key - key) < 0)
            {
                low = mid + 1;
                count = count - half - 1;
            }
            else
            {
                count = half;
            }
        }
        Scaleform_ArrayBase_InsertAt(container, low, item);
        return &container->entries[low];
    }
    return 0;
}
}   // namespace f4m_1423e7c50

// @f4 0x1423e7d00
// Scaleform::Render::Text::Highlighter::CreateNewHighlighter   text_highlight.cpp:104
namespace f4m_1423e7d10 {
// src: PC_PDB_2019 0x1423e7d10
// Scaleform::Render::Text::Highlighter::CreateNewHighlighter

namespace Scaleform
{
namespace Render
{
namespace Text
{
struct HighlightDesc
{
    uint64_t StartPos;
    uint64_t Length;
    uint64_t AdjStartPos;
    uint64_t GlyphNum;
    uint64_t Info0;
    uint32_t Id;          // +0x28
    uint32_t Info1;
    uint64_t Info2;
    uint64_t Info3;
};

struct HighlightArray
{
    HighlightDesc* Data;
    size_t Size;
    size_t Policy;

    size_t GetSize() const { return Size; }
    const HighlightDesc& operator[](size_t index) const { return Data[index]; }
    HighlightDesc& operator[](size_t index) { return Data[index]; }

    void Scaleform_ArrayBase_InsertAt(size_t index, const HighlightDesc& val); // ArrayBase::InsertAt
};

inline bool IdLess(const HighlightDesc& desc, unsigned id)
{
    return static_cast<int>(desc.Id - id) < 0;
}

inline size_t LowerBoundSliced(const HighlightArray& arr, size_t start, size_t end, unsigned val)
{
    intptr_t first = static_cast<intptr_t>(start);
    intptr_t len = static_cast<intptr_t>(end - start);
    intptr_t half;
    intptr_t middle;
    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (IdLess(arr[middle], val))
        {
            first = middle + 1;
            len = len - half - 1;
        }
        else
            len = half;
    }
    return static_cast<size_t>(first);
}

inline size_t LowerBound(const HighlightArray& arr, unsigned val)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val);
}

class Highlighter
{
public:
    HighlightArray Highlighters; // +0x00
    unsigned LastId;             // +0x18
    uint32_t CorrectionData;
    uint64_t CursorData;
    uint64_t StateData;
    bool Valid;                  // +0x30
    bool HasUnderline;           // +0x31

    const HighlightDesc* GetHighlighterPtr(unsigned id) const
    {
        size_t i = LowerBound(Highlighters, id);
        if (i < Highlighters.GetSize() && Highlighters[i].Id == id)
            return &Highlighters[i];
        return 0;
    }

    HighlightDesc* Text_Highlighter_CreateNewHighlighter(HighlightDesc* pdesc);
};

HighlightDesc* Highlighter::Text_Highlighter_CreateNewHighlighter(HighlightDesc* pdesc)
{
    Valid = false;
    HasUnderline = false;
    unsigned id;
    do
    {
        id = ++LastId;
    } while (GetHighlighterPtr(id) != 0);
    pdesc->Id = id;
    size_t i = LowerBound(Highlighters, id);
    Highlighters.Scaleform_ArrayBase_InsertAt(i, *pdesc);
    return &Highlighters[i];
}
}
}
}
}   // namespace f4m_1423e7d10

// @f4 0x1423e8000
// Scaleform::Render::Text::Highlighter::GetHighlighterPtr   text_highlight.cpp:139
namespace f4m_1423e8010 {
// One record of a sorted table: 64 bytes, ordered by the 32-bit key kept at +0x28. Nothing
// else about the record is read here, so the bytes around the key are left as they are (Q5).
struct KeyedRecord
{
    uint8_t opaque00[0x28]; // +0x00
    int32_t key;            // +0x28
    uint8_t opaque2c[0x14]; // +0x2c
};

// The table itself: a block of records and how many there are.
struct KeyedRecordTable
{
    KeyedRecord* records; // +0x00
    size_t count;         // +0x08
};

// The record carrying `key`, or nothing when the table holds no such key. The records are
// ordered by key, so the search is the usual halving one over the record indices: each step
// compares the record in the middle of what is left and keeps the half that can still hold
// the key, and the first index whose key is not less than the one wanted is the only
// candidate left.
KeyedRecord* Text_Highlighter_GetHighlighterPtr(KeyedRecordTable* table, int32_t key)
{
    size_t first = 0;
    ptrdiff_t remaining = table->count;

    while (remaining > 0) {
        ptrdiff_t half = remaining >> 1;
        size_t middle = first + half;

        // Ordering is by the difference of the keys, which is what decides the half to keep.
        if (table->records[middle].key - key < 0) {
            first = middle + 1;
            remaining -= half + 1;
        } else {
            remaining = half;
        }
    }

    // Only the record at that index can carry the key, and it does only if its key equals it.
    if (first < table->count && table->records[first].key == key) {
        return &table->records[first];
    }
    return 0;
}
}   // namespace f4m_1423e8010

// @f4 0x1423e8080
// Scaleform::Render::Text::Highlighter::GetPosIterator   text_highlight.cpp:180
namespace f4m_1423e8090 {
// permuter: matched under flags: /O2 /GS /MD /GR

extern void Text_HighlighterPosIterator_InitCurDesc(uint64_t);

uint64_t * Text_Highlighter_GetPosIterator(uint64_t argument1,uint64_t * argument2,uint64_t argument3,uint64_t argument4)
{
  *argument2 = argument1;
  *(argument2 + 1) = argument3;
  *(argument2 + 2) = argument4;
  argument2[3] = 0xffffffffffffffff;
  argument2[5] = 0xffffffffffffffff;
  argument2[4u] = 0;
  argument2[6] = 0;
  argument2[7] = 0;
  argument2[8] = 0;
  argument2[9] = 0;
  *(uint8_t *)(argument2 + 10) = 0;
  Text_HighlighterPosIterator_InitCurDesc((uint64_t)(argument2));
  return argument2;
}
}   // namespace f4m_1423e8090

// @f4 0x1423e80d0
// Scaleform::Render::Text::Highlighter::GetRangeIterator   text_highlight.cpp:185
namespace f4m_1423e80e0 {
namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;

struct HighlightDesc
{
    HighlightDesc() throw()
        : Id(UPInt(-1)), Flags(0), StartPos(UPInt(-1)), Length(0), Info0(0), Info1(0), Info2(0), Valid(false)
    {
    }
    UPInt Id;           // 0x00
    UPInt Flags;        // 0x08
    UPInt StartPos;     // 0x10
    UPInt Length;       // 0x18
    UPInt Info0;        // 0x20
    UPInt Info1;        // 0x28
    UPInt Info2;        // 0x30
    bool Valid;         // 0x38
};

class Highlighter;

class HighlighterRangeIterator
{
public:
    HighlighterRangeIterator(const Highlighter* pmanager, UPInt startPos, unsigned int flags) throw()
        : pManager(pmanager), CurTextPos(startPos), CurRangeIndex(0), Flags(flags)
    {
        InitCurDesc();
    }

private:
    void InitCurDesc() throw();

    const Highlighter* pManager;    // 0x00
    UPInt CurTextPos;               // 0x08
    UPInt CurRangeIndex;            // 0x10
    HighlightDesc CurDesc;          // 0x18
    unsigned int Flags;             // 0x58
};

class Highlighter
{
public:
    HighlighterRangeIterator GetRangeIterator(UPInt startPos, unsigned int flags) const;
};

// src: PC_PDB_2019 0x1423e80e0
HighlighterRangeIterator Highlighter::GetRangeIterator(UPInt startPos, unsigned int flags) const
{
    return HighlighterRangeIterator(this, startPos, flags);
}

} } }
}   // namespace f4m_1423e80e0

// @f4 0x1423e81b0
// Scaleform::Render::Text::Highlighter::HasUnderlineHighlight   text_highlight.cpp:226
namespace f4m_1423e81c0 {
namespace Scaleform { namespace Render {
class Color { public: uint32_t raw; };
namespace Text {
struct HighlightInfo {
    Color background, text, underline;
    unsigned char flags;
};
struct HighlightDesc {
    size_t start, length;
    ptrdiff_t offset;
    size_t adjustedStart, glyphCount;
    unsigned id;
    HighlightInfo info;
};
class Highlighter {
    HighlightDesc* highlights;
    size_t count;
    signed char& UnderlineCache() const {
        return *reinterpret_cast<signed char*>(reinterpret_cast<char*>(const_cast<Highlighter*>(this)) + 0x31);
    }
public:
    bool HasUnderlineHighlight() const;
};

// src: PC_PDB_2019 0x1423e81c0
bool Highlighter::HasUnderlineHighlight() const
{
    if (!UnderlineCache()) {
        UnderlineCache() = -1;
        for (size_t i = 0; i < count; ++i) {
            if (highlights[i].info.flags & 7) {
                UnderlineCache() = 1;
                break;
            }
        }
    }
    return UnderlineCache() == 1;
}
}}}
}   // namespace f4m_1423e81c0

// @f4 0x1423e85d0
// Scaleform::Render::Text::Highlighter::IsAnyCharSelected   text_highlight.cpp:416
namespace f4m_1423e85e0 {
struct Entry
{
    uint64_t start;
    uint64_t length;
    uint8_t unknown010[0x30];
};

struct Object
{
    Entry* entries;
    uint64_t count;
};

bool Text_Highlighter_IsAnyCharSelected(Object* object, uint64_t position, uint64_t size)
{
    uint64_t count = object->count;
    uint64_t index = 0;
    if (count != 0)
    {
        Entry* entry = object->entries;
        do
        {
            uint64_t start = entry->start;
            if (start > position)
            {
                if (start < size)
                    return true;
            }
            else
            {
                uint64_t end = entry->length + start;
                if (position < end)
                    return true;
                if (start >= position)
                {
                    if (start < size)
                        return true;
                }
            }
            ++index;
            ++entry;
        } while (index < count);
    }
    return false;
}
}   // namespace f4m_1423e85e0

// @f4 0x1423e8640
// Scaleform::Render::Text::HighlightInfo::IsEqualWithFlags   text_highlight.cpp:68
namespace f4m_1423e8650 {
// src: PC_PDB_2019 0x1423e8650

namespace Scaleform {
namespace Render {

// Four packed channels compared as one 32-bit word.
struct Color
{
    Color() { G = 0; B = 0; R = 0; A = 0; }
    unsigned int Value() const { return *(const unsigned int*)this; }
    bool operator==(Color c) const { return Value() == c.Value(); }
    bool operator!=(Color c) const { return Value() != c.Value(); }

    unsigned char R;
    unsigned char G;
    unsigned char B;
    unsigned char A;
};

namespace Text {

struct HighlightInfo
{
    bool IsEqualWithFlags(const HighlightInfo& right, unsigned int flags);

    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Flags;
};

bool HighlightInfo::IsEqualWithFlags(const HighlightInfo& right, unsigned int flags)
{
    // The three colour presence bits are compared as a group.
    if (flags & 7)
    {
        if (((Flags ^ right.Flags) & 7) != 0)
            return false;
    }

    if (flags & 8)
    {
        unsigned char theirs = (right.Flags >> 3) & 1;
        unsigned char mine = (Flags >> 3) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.BackgroundColor : Color();
        if ((mine ? BackgroundColor : Color()) != rc)
            return false;
    }

    if (flags & 0x10)
    {
        unsigned char theirs = (right.Flags >> 4) & 1;
        unsigned char mine = (Flags >> 4) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.TextColor : Color();
        if ((mine ? TextColor : Color()) != rc)
            return false;
    }

    if (flags & 0x20)
    {
        unsigned char theirs = (right.Flags >> 5) & 1;
        unsigned char mine = (Flags >> 5) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.UnderlineColor : Color();
        if ((mine ? UnderlineColor : Color()) != rc)
            return false;
    }

    return true;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423e8650

// @f4 0x1423e87a0
// Scaleform::Render::Text::HighlighterRangeIterator::IsFinished   text_highlight.cpp:506
namespace f4m_1423e87b0 {
struct FUN_1423e87b0_Data
{
    uint64_t unk00;
    uint64_t size; // 0x08
};

// Reasoned: whether the position (0x10) is at the end of the data, or nothing is pending (0x38).
struct FUN_1423e87b0_Reader
{
    bool Text_HighlighterRangeIterator_IsFinished() const;

    FUN_1423e87b0_Data* data;     // 0x00
    uint64_t            unk08;
    uint64_t            position; // 0x10
    uint8_t             unk18[0x20];
    void*               pending;  // 0x38
};

bool FUN_1423e87b0_Reader::Text_HighlighterRangeIterator_IsFinished() const
{
    if (position >= data->size || !pending)
        return true;
    return false;
}
}   // namespace f4m_1423e87b0

// @f4 0x1423e87d0
// Scaleform::Render::Text::IdComparator::Less   text_highlight.cpp:31
namespace f4m_1423e87e0 {
// Reasoned: whether the stamp at 0x28 is before the given one (wrap-around compare).
struct FUN_1423e87e0_Object
{
    int32_t Text_IdComparator_Less(int32_t stamp) const;

    uint8_t unk00[0x28];
    int32_t current; // 0x28
};

int32_t FUN_1423e87e0_Object::Text_IdComparator_Less(int32_t stamp) const
{
    return current - stamp < 0;
}
}   // namespace f4m_1423e87e0

// @f4 0x1423e87e0
// Scaleform::Render::Text::HighlightInfo::Prepend   text_highlight.cpp:54
namespace f4m_1423e87f0 {
namespace Scaleform {

template <int Stat>
class NewOverrideBase
{
};

namespace Render {

class Color
{
public:
    Color(const Color& c) : Raw(c.Raw) {}
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
    unsigned int Raw;
};

namespace Text {

struct HighlightInfo : public NewOverrideBase<74>
{
    enum
    {
        Flag_UnderlineStyle_Mask = 0x7,
        Flag_Background          = 0x8,
        Flag_TextColor           = 0x10,
        Flag_UnderlineColor      = 0x20
    };
    enum UnderlineStyle
    {
        Underline_None = 0,
        Underline_Single = 1,
        Underline_Thick = 2,
        Underline_Dotted = 3,
        Underline_DitheredSingle = 4,
        Underline_DitheredThick = 5
    };

    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Flags;

    UnderlineStyle GetUnderlineStyle() const { return (UnderlineStyle)(Flags & Flag_UnderlineStyle_Mask); }
    bool HasUnderlineStyle() const { return (Flags & Flag_UnderlineStyle_Mask) != 0; }
    Color GetBackgroundColor() const { return BackgroundColor; }
    bool HasBackgroundColor() const { return (Flags & Flag_Background) != 0; }
    Color GetTextColor() const { return TextColor; }
    bool HasTextColor() const { return (Flags & Flag_TextColor) != 0; }
    Color GetUnderlineColor() const { return UnderlineColor; }
    bool HasUnderlineColor() const { return (Flags & Flag_UnderlineColor) != 0; }
    void SetUnderlineStyle(UnderlineStyle us) { Flags &= ~Flag_UnderlineStyle_Mask; Flags |= (us & Flag_UnderlineStyle_Mask); }
    void SetBackgroundColor(const Color& c) { Flags |= Flag_Background; BackgroundColor = c; }
    void SetTextColor(const Color& c) { Flags |= Flag_TextColor; TextColor = c; }
    void SetUnderlineColor(const Color& c) { Flags |= Flag_UnderlineColor; UnderlineColor = c; }

    void Prepend(const HighlightInfo& mergee);
};

// src: PC_PDB_2019 0x1423e87f0
void HighlightInfo::Prepend(const HighlightInfo& mergee)
{
    if (mergee.HasUnderlineStyle())
        SetUnderlineStyle(mergee.GetUnderlineStyle());
    if (mergee.HasBackgroundColor())
        SetBackgroundColor(mergee.GetBackgroundColor());
    if (mergee.HasTextColor())
        SetTextColor(mergee.GetTextColor());
    if (mergee.HasUnderlineColor())
        SetUnderlineColor(mergee.GetUnderlineColor());
}

}}}
}   // namespace f4m_1423e87f0

// @f4 0x1423e8c60
// Scaleform::ArrayData<Scaleform::Render::Text::HighlightDesc,Scaleform::AllocatorLH<Scaleform::Render::Text::HighlightDesc,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1423e8c70 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h) for text highlight descriptors.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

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
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render {
class Color
{
public:
    Color() : Raw(0) {}
    Color(const Color& c) : Raw(c.Raw) {}

    unsigned Raw;
};

namespace Text {
struct HighlightInfo
{
    HighlightInfo() : Flags(0), Style(0) {}

    unsigned Flags;   // field names not known
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Style;
};

struct HighlightDesc
{
    HighlightDesc() : StartPos(~UPInt(0)), Length(0), Offset(~UPInt(0)), AdjStartPos(0), AdjLength(0) {}

    UPInt StartPos;
    UPInt Length;
    UPInt Offset;
    UPInt AdjStartPos;
    UPInt AdjLength;
    HighlightInfo Info;
};
} }

// src: PC_PDB_2019 0x1423e8c70
template void ArrayData<Render::Text::HighlightDesc, AllocatorLH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);

}
}   // namespace f4m_1423e8c70

// @f4 0x1423e8e20
// Scaleform::Render::Text::Highlighter::SetSelectColor   text_highlight.cpp:405
namespace f4m_1423e8e30 {
// 64-byte record; the dword at +0x2C is set for every record at once.
struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2C;
    uint64_t unk30;
    uint64_t unk38;
};

// Array of records with two state bytes after it.
struct RecordList {
    void Text_Highlighter_SetSelectColor(const uint32_t& value);

    Record* records;
    size_t count;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

// Stores value into every record, then clears both state bytes.
void RecordList::Text_Highlighter_SetSelectColor(const uint32_t& value)
{
    size_t total = count;
    for (size_t i = 0; i < total; ++i)
        records[i].unk2C = value;
    unk30 = 0;
    unk31 = 0;
}
}   // namespace f4m_1423e8e30

