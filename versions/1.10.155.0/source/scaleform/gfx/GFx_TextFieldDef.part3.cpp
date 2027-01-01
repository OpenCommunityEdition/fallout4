#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x1422f7360
// Scaleform::GFx::Clipboard::Clipboard   gfx_textfielddef.cpp:334
namespace f4m_1422f7370 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142ee8d50[];

struct RefCountImplCore
{
    void* volatile vftable;
    uint32_t volatile RefCount;
};

struct State : RefCountImplCore
{
    uint32_t volatile StateType;
};

struct WStringBuffer
{
    uint64_t volatile Data;
    uint64_t volatile Length;
    uint64_t volatile Capacity;
    uint64_t volatile Extra;
};

struct Clipboard : State
{
    WStringBuffer PlainText;
    void* volatile pStyledText;

    Clipboard* GFx_Clipboard_ctor();
};

Clipboard* Clipboard::GFx_Clipboard_ctor()
{
    StateType = 0x19;
    vftable = (void*)DAT_142d274a0;
    RefCount = 1;
    vftable = (void*)DAT_142ee8d50;
    PlainText.Data = 0;
    PlainText.Length = 0;
    PlainText.Capacity = 0;
    PlainText.Extra = 0;
    pStyledText = 0;
    return this;
}
}   // namespace f4m_1422f7370

// @f4 0x1422f73d0
// Scaleform::GFx::TextFieldDef::TextFieldDef   gfx_textfielddef.cpp:45
namespace f4m_1422f73e0 {
// Scaleform::GFx::Resource vftable
extern const void* const DAT_142eafc20[];
// Scaleform::GFx::TextFieldDef vftable
extern const void* const DAT_142ee8db0[];

namespace Scaleform
{
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            T Width, Height;
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(T left, T top, const Size<T>& sz) : x1(left), y1(top), x2(left + sz.Width), y2(top + sz.Height) {}
            void SetRect(T left, T top, const Size<T>& sz)
            {
                x2 = left + sz.Width;
                y2 = top + sz.Height;
                x1 = left;
                y1 = top;
            }

            T x1, y1, x2, y2;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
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
    }

    namespace GFx
    {
        class ResourceLib;
        class FontResource;

        // Stand-in without virtuals: the game's Resource vftable (DAT_142eafc20) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            Resource() : vfptr(DAT_142eafc20)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceId
        {
        public:
            enum
            {
                InvalidId = 1 << 18
            };

            ResourceId() : Id(InvalidId) {}
            ResourceId(unsigned id) : Id(id) {}

            unsigned Id;
        };

        template <class T>
        class ResourcePtr
        {
        public:
            enum HandleType
            {
                RP_Ptr,
                RP_Index
            };

            ResourcePtr() : HType(RP_Ptr), pResource(0) {}
            ResourcePtr(T* p) : HType(RP_Ptr), pResource(p) {}

            HandleType HType;
            T* pResource;
        };

        class CharacterDef : public Resource
        {
        public:
            CharacterDef() {}

            ResourceId Id;
        };

        struct TextFieldDef : public CharacterDef
        {
            enum alignment
            {
                ALIGN_LEFT
            };

            TextFieldDef();

            ResourcePtr<FontResource> pFont;
            ResourceId FontId;
            StringLH FontClass;
            Render::Rect<float> TextRect;
            float TextHeight;
            Render::Color ColorV;
            int MaxLength;
            float LeftMargin;
            float RightMargin;
            float Indent;
            float Leading;
            StringLH DefaultText;
            StringLH VariableName;
            unsigned short Flags;
            alignment Alignment;
        };

        // src: PC_PDB_2019 0x1422f73e0
        TextFieldDef::TextFieldDef()
            : pFont((vfptr = DAT_142ee8db0, (FontResource*)0)), FontId(0), TextHeight(1.0f), MaxLength(0), LeftMargin(0), RightMargin(0), Indent(0), Leading(0), Flags(0), Alignment(ALIGN_LEFT)
        {
            ColorV.SetRGBA(0, 0, 0, 255);
            TextRect.SetRect(0, 0, Render::Size<float>(0, 0));
        }
    }
}
}   // namespace f4m_1422f73e0

// @f4 0x1422f77c0
// Scaleform::GFx::TextKeyMap::AddKeyEntry   gfx_textfielddef.cpp:213
namespace f4m_1422f77d0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    typedef T ValueType;
    T* Data;
    size_t Size;
    size_t Policy;
};

template <class ArrayDataType>
class ArrayBase : public ArrayDataType {
public:
    typedef typename ArrayDataType::ValueType ValueType;
    void InsertAt(size_t index, const ValueType& val);

    template <class Key, class Less>
    size_t LowerBound(const Key& key, Less less) const {
        int64_t first = 0;
        int64_t count = static_cast<int64_t>(this->Size);
        while (count > 0) {
            int64_t step = count >> 1;
            int64_t mid = first + step;
            if (less(this->Data[mid], key)) {
                first = mid + 1;
                count -= step + 1;
            } else {
                count = step;
            }
        }
        return static_cast<size_t>(first);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > {
};

namespace GFx {

class State {
public:
    virtual ~State();
    uint8_t pad08[16];
};

class TextKeyMap : public State {
public:
    enum KeyAction {};
    enum KeyState {};

    struct KeyMapEntry {
        KeyAction Action;
        unsigned int KeyCode;
        unsigned int SpecKeysPressed;
        KeyState mState;
    };

    void AddKeyEntry(const KeyMapEntry& keyMapEntry);

    Array<KeyMapEntry, 2, ArrayDefaultPolicy> Map;
};

struct KeyMapEntryLess {
    bool operator()(const TextKeyMap::KeyMapEntry& a, const TextKeyMap::KeyMapEntry& b) const {
        return static_cast<int32_t>(a.KeyCode - b.KeyCode) < 0;
    }
};

// src: PC_PDB_2019 0x1422f77d0
void TextKeyMap::AddKeyEntry(const KeyMapEntry& keyMapEntry) {
    size_t idx = Map.LowerBound(keyMapEntry, KeyMapEntryLess());
    Map.InsertAt(idx, keyMapEntry);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422f77d0

// @f4 0x1422f7910
// Scaleform::GFx::TextKeyMap::Find   gfx_textfielddef.cpp:237
namespace f4m_1422f7920 {
namespace Scaleform {
class KeyModifiers { public: uint8_t States; };
namespace GFx {
class TextKeyMap {
public:
    enum KeyState { State_Down, State_Up };
    struct KeyMapEntry {
        unsigned Action;            // 00
        unsigned KeyCode;           // 04
        unsigned SpecKeysPressed;   // 08
        KeyState State;             // 0c
    };
    const KeyMapEntry* FindFirstEntry(unsigned keyCode) const;
    const KeyMapEntry* Find(unsigned keyCode, const KeyModifiers& specKeysState, KeyState state) const;
    uint64_t unk00, unk08, unk10;
    KeyMapEntry* MapData;   // 18
    size_t MapSize;         // 20
};
}}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1422f7920
const TextKeyMap::KeyMapEntry* TextKeyMap::Find(unsigned keyCode, const KeyModifiers& specKeysState, KeyState state) const {
    const KeyMapEntry* pentry = FindFirstEntry(keyCode);
    while (pentry) {
        if (pentry->State == state && (specKeysState.States & pentry->SpecKeysPressed) == pentry->SpecKeysPressed)
            return pentry;
        size_t index = pentry - MapData;
        if (index + 1 < MapSize && MapData[index + 1].KeyCode == pentry->KeyCode)
            pentry = &MapData[index + 1];
        else
            break;
    }
    return 0;
}
}   // namespace f4m_1422f7920

// @f4 0x1422f7990
// Scaleform::GFx::TextKeyMap::FindFirstEntry   gfx_textfielddef.cpp:219
namespace f4m_1422f79a0 {
namespace Scaleform { namespace GFx {

namespace Alg {
template <class Array, class Value, class Less>
int64_t LowerBoundSliced(const Array& arr, int64_t start, int64_t end, const Value& val, Less less)
{
    int64_t first = start;
    int64_t len = end - start;
    int64_t half;
    int64_t middle;
    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val)) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return first;
}

template <class Array, class Value, class Less>
int64_t LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}

class TextKeyMap {
public:
    struct KeyMapEntry {
        int Action;
        unsigned int KeyCode;
        unsigned int SpecKeysPressed;
        int mState;
    };

    uint8_t unknown00[0x18];

    struct EntryArray {
        KeyMapEntry* Data;
        int64_t Size;
        uint64_t Capacity;
        int64_t GetSize() const { return Size; }
        const KeyMapEntry& operator[](int64_t index) const { return Data[index]; }
    };
    EntryArray Map;

    static bool LessByKeyCode(const KeyMapEntry& entry, unsigned int keyCode) { return (int)(entry.KeyCode - keyCode) < 0; }

    const KeyMapEntry* FindFirstEntry(unsigned int keyCode) const;
};

// src: PC_PDB_2019 0x1422f79a0
const TextKeyMap::KeyMapEntry* TextKeyMap::FindFirstEntry(unsigned int keyCode) const
{
    int64_t index = Alg::LowerBound(Map, keyCode, LessByKeyCode);
    if ((uint64_t)index < (uint64_t)Map.GetSize() && Map[index].KeyCode == keyCode)
        return &Map[index];
    return 0;
}

} }
}   // namespace f4m_1422f79a0

// @f4 0x1422f7e60
// Scaleform::GFx::TextFieldDef::InitEmptyTextDef   gfx_textfielddef.cpp:148
namespace f4m_1422f7e70 {
struct Color_1422f7e70
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
};

struct Target_1422f7e70
{
    uint8_t unk00[0x50];
    float unk50;
    Color_1422f7e70 color;
    uint8_t unk58[0x28];
    uint16_t flags;
};

void GFx_TextFieldDef_InitEmptyTextDef(Target_1422f7e70* target)
{
    uint16_t flag = 0x800;
    Color_1422f7e70 value;
    value.unk01 = 0;
    value.unk02 = 0;
    value.unk00 = 0;
    target->flags |= flag;
    value.unk03 = 0xff;
    (&target->color)[0] = value;
    target->unk50 = 240.0f;
    target->flags |= 0x528;
}
}   // namespace f4m_1422f7e70

// @f4 0x1422f99a0
// Scaleform::GFx::Clipboard::SetPlainText   gfx_textfielddef.cpp:352
namespace f4m_1422f99b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142e0f314[];
extern void Scaleform_WStringBuffer_SetString(uint64_t);

void GFx_Clipboard_SetPlainText(int64_t *argument1)
{
  uint8_t *value1;

  Scaleform_WStringBuffer_SetString((uint64_t)(argument1 + 3));
  value1 = (uint8_t *)DAT_142e0f314;
  if ((uint8_t *)argument1[3] != (uint8_t *)0x0) {
    value1 = (uint8_t *)argument1[3];
  }
                     ((Callback3V)(*(uint64_t *)(*argument1 + 0x38)))((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument1[4]));
  return;
}
}   // namespace f4m_1422f99b0

// @f4 0x1422f9b20
// Scaleform::GFx::Clipboard::SetText   gfx_textfielddef.cpp:358
namespace f4m_1422f9b30 {
struct Object_1422f9b30;
struct Arg_1422f9b30;

extern const char DAT_142e0f314[];

void Scaleform_RefCountNTSImpl_Release(void* ptr);
uint64_t Scaleform_String_GetLength(Arg_1422f9b30* arg);
bool Scaleform_WStringBuffer_Resize(void*,uint64_t);
void Scaleform_UTF8Util_DecodeString(void* dest, void* src, uint64_t count);

struct Object_1422f9b30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(const char* str, uint64_t length);  
    uint64_t field08;
    uint64_t field10;
    void* buffer;      
    uint64_t length;   
    uint64_t field28;
    uint64_t field30;
    void* ptr38;       
};

void GFx_Clipboard_SetText(Object_1422f9b30* object, Arg_1422f9b30* arg)
{
    if (object->ptr38)
    {
        Scaleform_RefCountNTSImpl_Release(object->ptr38);
        object->ptr38 = 0;
    }

    uint64_t count = Scaleform_String_GetLength(arg) + 1;
    Scaleform_WStringBuffer_Resize((void*)&object->buffer, count);

    void* src = (void*)(*(uint64_t*)arg & 0xfffffffffffffffc);
    uint64_t len = *(uint64_t*)src & 0x7fffffffffffffff;
    Scaleform_UTF8Util_DecodeString(object->buffer, (char*)src + 0xc, len);

    const char* str = object->buffer ? (const char*)object->buffer : DAT_142e0f314;
    object->unk38(str, object->length);
}
}   // namespace f4m_1422f9b30

// @f4 0x1422f9bc0
// Scaleform::GFx::Clipboard::SetText   gfx_textfielddef.cpp:367
namespace f4m_1422f9bd0 {
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void Release() const;
    unsigned __int64 RefCount;
};

class WStringBuffer
{
public:
    void SetString(const wchar_t* pstr, unsigned __int64 length);
    const wchar_t* ToWStr() const { return pText ? pText : L""; }
    wchar_t* pText;             // 0x00
    unsigned __int64 Length;    // 0x08
    unsigned __int64 Size;      // 0x10
    unsigned __int64 Reserved;  // 0x18
};

namespace Render { namespace Text {
class StyledText : public RefCountNTSImpl {};
}}

namespace GFx {

class State
{
public:
    virtual void vf0();
    char pad08[0x10];
};

class Clipboard : public State
{
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void OnTextStore(const wchar_t* ptext, unsigned __int64 len);

    void SetText(const wchar_t* ptext, unsigned __int64 len);

    WStringBuffer PlainText;                        // 0x18
    Render::Text::StyledText* pStyledText;          // 0x38
};

// src: PC_PDB_2019 0x1422f9bd0
void Clipboard::SetText(const wchar_t* ptext, unsigned __int64 len)
{
    if (pStyledText)
    {
        pStyledText->Release();
        pStyledText = 0;
    }
    PlainText.SetString(ptext, len);
    OnTextStore(PlainText.ToWStr(), PlainText.Length);
}

}}
}   // namespace f4m_1422f9bd0

// @f4 0x142b24450
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b24460 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24460
