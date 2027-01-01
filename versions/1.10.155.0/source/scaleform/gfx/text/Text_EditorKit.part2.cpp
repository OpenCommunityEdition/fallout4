#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423ec530
// Scaleform::GFx::Text::EditorKit::EditorKit   text_editorkit.cpp:27
namespace f4m_1423ec540 {
extern char DAT_142f0f800[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform {

class RefCountImplCore {
protected:
    volatile int RefCount;
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
    RefCountImpl() { *reinterpret_cast<void**>(this) = DAT_142f0f800; }
    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    void Release() { Scaleform_RefCountImpl_Release(this); }
};

template <class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    Ptr<C>& operator=(C* p) {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
};

template <class C>
class AutoPtr {
public:
    C* pObject;
    bool Owner;
    AutoPtr(C* p = 0, bool owner = true) : pObject(p), Owner(owner) {}
};

namespace Render {

template <class T>
class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};

template <class T>
class Point {
public:
    T x, y;
    Point() {}
};

template <class T>
class Rect {
public:
    T x1, y1, x2, y2;
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    void SetRect(T l, T t, const Size<T>& sz) { x1 = l; y1 = t; x2 = l + sz.Width; y2 = t + sz.Height; }
};

class Color {
public:
    unsigned int Raw;
    Color() {}
    Color(unsigned int c) : Raw(c) {}
    Color& operator=(unsigned int c) { Raw = c; return *this; }
};

namespace Text {

template <class T>
class __declspec(align(16)) CachedValue {
public:
    T Value;
    unsigned short FormatCounter;
    CachedValue() : FormatCounter(0) {}
};

class __declspec(novtable) EditorKitBase : public RefCountImpl {
};

class DocView : public RefCountImpl {
public:
    char pad[0xd8 - 0x10];
    Ptr<EditorKitBase> pEditorKit;
    void SetEditorKit(EditorKitBase* p) { pEditorKit = p; }
};

} // namespace Text
} // namespace Render

namespace GFx {
class Clipboard : public RefCountImpl {};
class TextKeyMap : public RefCountImpl {};
namespace Text {
class CompositionString : public RefCountImpl {};

class __declspec(novtable) EditorKit : public Scaleform::Render::Text::EditorKitBase {
public:
    struct RestrictParams;
    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
    Ptr<TextKeyMap> pKeyMap;
    Ptr<CompositionString> pComposStr;
    AutoPtr<RestrictParams> pRestrict;
    unsigned __int64 CursorPos;
    Render::Color CursorColor;
    int SelectPos;
    Render::Text::CachedValue<Render::Rect<float> > CursorRect;
    double CursorTimer;
    double LastAdvanceTime;
    float LastHorizCursorPos;
    Render::Point<float> LastMousePos;
    unsigned long LastClickTime;
    unsigned long ActiveSelectionBkColor;
    unsigned long ActiveSelectionTextColor;
    unsigned long InactiveSelectionBkColor;
    unsigned long InactiveSelectionTextColor;
    unsigned short Flags;

    EditorKit(Render::Text::DocView* pdocview);
};

// src: PC_PDB_2019 0x1423ec540
EditorKit::EditorKit(Render::Text::DocView* pdocview)
    : pDocView(pdocview)
{
    Flags = 0;
    CursorTimer = 0;
    CursorPos = 0;
    CursorColor = 0xFF000000;
    LastAdvanceTime = 0;
    LastHorizCursorPos = -1;
    LastClickTime = 0;
    CursorRect.Value.SetRect(0, 0, Render::Size<float>(0, 0));
    ActiveSelectionBkColor = 0xFF000000;
    ActiveSelectionTextColor = 0xFFFFFFFF;
    InactiveSelectionBkColor = 0xFF808080;
    InactiveSelectionTextColor = 0xFFFFFFFF;
    pdocview->SetEditorKit(this);
}
} // namespace Text
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423ec540

// @f4 0x1423efdf0
// Scaleform::GFx::Text::EditorKit::ParseRestrict   text_editorkit.cpp:1419
namespace f4m_1423efe00 {
// src: PC_PDB_2019 0x1423efe00 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, virtual slots, local pstr)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    class SysAllocPaged;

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
        virtual void* Realloc(void* memory, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (AllocAutoHeap)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* address, size_t size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(address, size, &info);
        }
    };

    // src: PDB 1.10.155 (type of the address argument of operator new)
    struct MemAddressStub
    {
    };

    // src: PDB 1.10.155 (operator new next to an address)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            return Memory::AllocAutoHeap(address, size, AllocInfo(Id, 0, 0));
        }
        static void operator delete(void* memory, MemAddressStub* address);
        static void operator delete(void* memory);
    };

    // src: PDB 1.10.155 (member, constructor)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, constructor, GetSize)
    template <class T, int Id = 2, class Sizing = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        unsigned __int64 GetSize() const { return Size; }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (members, SetRange)
    class Range
    {
    public:
        Range(__int64 index, unsigned __int64 length) { SetRange(index, length); }

        void SetRange(__int64 index, unsigned __int64 length)
        {
            Index = index;
            Length = length;
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, constructor)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData(__int64 index, unsigned __int64 length, const T& data) : Range(index, length), Data(data) {}

        T Data;
    };

    // src: PDB 1.10.155 (member, Count, SetRange, ClearRange)
    template <class T, class ArrayType>
    class RangeDataArray
    {
    public:
        unsigned __int64 Count() const { return Ranges.GetSize(); }

        void SetRange(__int64 index, unsigned __int64 length, const T& data)
        {
            SetRange(RangeData<T>(index, length, data));
        }
        void SetRange(const RangeData<T>& range);
        void ClearRange(__int64 index, unsigned __int64 length);

        ArrayType Ranges;
    };

    // src: PDB 1.10.155 (constructor, size)
    class StringLH
    {
    public:
        StringLH();
        ~StringLH();

        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (members, assignment from a pointer, operator bool)
    template <class Elem>
    class AutoPtr
    {
    public:
        AutoPtr& operator=(Elem* p);
        Elem* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        Elem* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (DecodeNextChar_Advance0, DecodeNextChar)
    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** cursor);

        inline unsigned long DecodeNextChar(const char** cursor)
        {
            unsigned long decoded = DecodeNextChar_Advance0(cursor);
            if (decoded == 0)
            {
                (*cursor)--;
            }
            return decoded;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, RestrictParams layout, ParseRestrict)
            class EditorKit
            {
            public:
                struct RestrictParams : public NewOverrideBase<325>
                {
                    RangeDataArray<void*, ArrayLH<RangeData<void*> > > RestrictRanges;
                    StringLH RestrictString;
                };

                bool ParseRestrict(const char* restrStr, unsigned __int64 restrStrLen);

                uint8_t unknown000[0x30];
                AutoPtr<RestrictParams> pRestrict;
            };

            bool EditorKit::ParseRestrict(const char* restrStr, unsigned __int64 restrStrLen)
            {
                if (!(pRestrict = new (reinterpret_cast<MemAddressStub*>(this)) RestrictParams()))
                {
                    return false;
                }
                void* noData = 0;

                const char* pstr = restrStr;
                bool excluding = false;
                const char* end = pstr + restrStrLen;
                unsigned long rangeStart = 0;
                unsigned long lastChar = 0;
                while (pstr < end)
                {
                    unsigned long c = UTF8Util::DecodeNextChar(&pstr);
                    if (c == '^')
                    {
                        excluding = !excluding;
                        continue;
                    }
                    else if (c == '\\')
                    {
                        if (pstr >= end)
                        {
                            break;
                        }
                        c = UTF8Util::DecodeNextChar(&pstr);
                    }
                    else if (c == '-')
                    {
                        rangeStart = lastChar;
                        continue;
                    }

                    if (!rangeStart)
                    {
                        rangeStart = c;
                    }
                    if (c < rangeStart)
                    {
                        c = rangeStart;
                    }

                    if (!excluding)
                    {
                        pRestrict->RestrictRanges.SetRange(static_cast<__int64>(rangeStart), c - rangeStart + 1, noData);
                    }
                    else
                    {
                        if (pRestrict->RestrictRanges.Count() == 0)
                        {
                            pRestrict->RestrictRanges.SetRange(0, 0x10000, noData);
                        }
                        pRestrict->RestrictRanges.ClearRange(static_cast<__int64>(rangeStart), c - rangeStart + 1);
                    }

                    lastChar = c;
                    rangeStart = 0;
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_1423efe00

