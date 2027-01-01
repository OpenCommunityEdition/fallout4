#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1423b4510
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getCharBoundaries   as3_obj_text_textfield.cpp:896
namespace f4m_1423b4520 {
// src: PC_PDB_2019 0x1423b4520 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (function name): rounds to the nearest whole number, halves away from zero
    namespace Alg
    {
        template <class Number>
        inline int IRound(const Number value)
        {
            return (value > 0.0) ? (int)(value + 0.5) : (int)(value - 0.5);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): 20 twips make a pixel; the float form multiplies
        template <class Amount>
        Amount TwipsToPixels(Amount x)
        {
            return Amount(x / Amount(20.));
        }

        template <>
        inline float TwipsToPixels(float x)
        {
            return x * 0.05f;
        }

        // src: PDB 1.10.155 (members, constructor)
        template <class Element>
        class Point
        {
        public:
            Point(Element px, Element py) : x(px), y(py) {}

            Element x;
            Element y;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <class Element>
        class Size
        {
        public:
            Size(Element width, Element height) : Width(width), Height(height) {}

            Element Width;
            Element Height;
        };

        template <class Element>
        class RectData;

        // src: PDB 1.10.155 (members). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, Clear, Width, Height)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            Rect() {}

            void SetRect(Element left, Element top, Element right, Element bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            void SetRect(Element x, Element y, const Size<Element>& size) { SetRect(x, y, x + size.Width, y + size.Height); }
            void SetRect(const Point<Element>& corner, const Size<Element>& size) { SetRect(corner.x, corner.y, size); }

            // an empty rectangle at the origin
            void Clear() { SetRect(Point<Element>(0, 0), Size<Element>(0, 0)); }

            Element Width() const { return this->x2 - this->x1; }
            Element Height() const { return this->y2 - this->y1; }
        };

        namespace Text
        {
            // src: PDB 1.10.155 (GetCharBoundaries and its parameters)
            class DocView
            {
            public:
                bool GetCharBoundaries(Rect<float>* pCharRect, unsigned __int64 indexOfChar);
            };
        }
    }

    // src: PDB 1.10.155 (member, GetPtr, the member access)
    template <class Element>
    class Ptr
    {
    public:
        Element* GetPtr() const { return pObject; }
        Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };
    namespace GFx
    {
        // src: PDB 1.10.155 (class)
        class DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (base, member, GetCharBoundaries and its parameters): only the document is used here
        class TextField : public InteractiveObject
        {
        public:
            bool GetCharBoundaries(Render::Rect<float>* pCharRect, unsigned __int64 indexOfChar)
            {
                return pDocument->GetCharBoundaries(pCharRect, indexOfChar);
            }

        private:
            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
        };
        namespace AS3
        {
            class WeakProxy;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator=, Set, the conversion to a pointer,
            // AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* pointer = 0) : pObject(pointer) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& source) { return Set(source); }

                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }

                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class Object;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructors, destructor, SetNumber, SetKind,
            // Release and the helpers it calls): an ActionScript value; of its value union only the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            class Class;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, members, ConstructInstance, _constructInstance and their parameters): only the
            // rectangle class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x398];
                SPtr<Class> RectangleClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base)
                    class Rectangle : public fl::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base; size)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member): the loader information is not touched here
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    protected:
                        uint8_t unknown058[0x8];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // src: PDB 1.10.155 (base)
                    class InteractiveObject : public DisplayObject
                    {
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, GetTextField, getCharBoundaries)
                    class TextField : public fl_display::InteractiveObject
                    {
                    public:
                        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }

                        void getCharBoundaries(SPtr<fl_geom::Rectangle>& result, long charIndex);
                    };

                    // ActionScript's TextField.getCharBoundaries(): the box of the character at charIndex, in whole
                    // pixels, as a new Rectangle; nothing when the text field has no such character.
                    void TextField::getCharBoundaries(SPtr<fl_geom::Rectangle>& result, long charIndex)
                    {
                        Render::Rect<float> charBounds;
                        charBounds.Clear();

                        if (GetTextField()->GetCharBoundaries(&charBounds, charIndex))
                        {
                            Value argv[4];
                            argv[0].SetNumber(Alg::IRound(Render::TwipsToPixels(charBounds.x1)));
                            argv[1].SetNumber(Alg::IRound(Render::TwipsToPixels(charBounds.y1)));
                            argv[2].SetNumber(Alg::IRound(Render::TwipsToPixels(charBounds.Width())));
                            argv[3].SetNumber(Alg::IRound(Render::TwipsToPixels(charBounds.Height())));

                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            machine.ConstructInstance(result, machine.RectangleClass, 4, argv);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423b4520

// @f4 0x1423b4920
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineMetrics   as3_obj_text_textfield.cpp:984
namespace f4m_1423b4930 {
extern bool Text_DocView_GetLineMetrics(void *, unsigned, void *);
extern void *AS3_VM_GetClass(void *, const void *, void *);
extern bool AS3_ASVM_constructInstance(void *, void *, void *, unsigned, const void *);
extern void AS3_RefCountBaseGC_ReleaseInternal(void *);
extern void AS3_Value_ReleaseWeakRef(void *);
extern void AS3_Value_ReleaseInternal(void *);
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct NameRef {
  const char *data;
  size_t length;
  NameRef(const char *p, size_t n) : data(p), length(n) {}
};
struct VM {
  char systemState[416];
  void *CurrentDomain;
};
struct Traits {
  char traitState[128];
  VM *pVM;
};
struct GCObject {
  char objectState[32];
  unsigned RefCount;
  void retain() { RefCount = (RefCount + 1) & 0x8fbfffff; }
  void release() {
    if (!(uintptr_t(this) & 1) && (RefCount & 0x3fffff)) {
      --RefCount;
      AS3_RefCountBaseGC_ReleaseInternal(this);
    }
  }
};
template <class T> class SPtr {
public:
  T *pObject;
  SPtr(T *p) : pObject(p) {
    if (pObject)
      pObject->retain();
  }
  ~SPtr() {
    if (pObject) {
      if (uintptr_t(pObject) & 1)
        pObject = reinterpret_cast<T *>(uintptr_t(pObject) - 1);
      else
        pObject->release();
    }
  }
};
class Value {
public:
  unsigned Flags;
  void *Bonus;
  union Payload {
    double number;
    struct {
      void *object;
      void *extra;
    } pointers;
  } value;
  Value() : Flags(0), Bonus(0) {}
  void setNumber(double number) {
    Flags = 4;
    Payload data;
    data.number = number;
    value = data;
  }
  ~Value() {
    if (int(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        AS3_Value_ReleaseWeakRef(this);
      else
        AS3_Value_ReleaseInternal(this);
    }
  }
};
namespace Instances {
namespace fl_text {
class TextLineMetrics;
struct LineMetrics {
  unsigned Width, Height, Ascent, Descent;
  int FirstCharXOff, Leading;
};
struct DocView {
  bool GetLineMetrics(unsigned index, LineMetrics *m) {
    return Text_DocView_GetLineMetrics(this, index, m);
  }
};
struct NativeTextField {
  char displayState[224];
  DocView *document;
};
class TextField {
public:
  char objectState[40];
  Traits *pTraits;
  char fieldState[48];
  NativeTextField *pDispObj;
  void getLineMetrics(SPtr<TextLineMetrics> &, long);
};
inline int pixelRound(double n) {
  if (n > 0)
    return int(n + 0.5);
  return int(n - 0.5);
}
// src: PC_PDB_2019 0x1423b4930
void TextField::getLineMetrics(SPtr<TextLineMetrics> &result, long lineIndex) {
  LineMetrics metrics;
  if (!pDispObj->document->GetLineMetrics(lineIndex, &metrics))
    return;
  Value argv[6];
  argv[0].setNumber(pixelRound(metrics.Ascent / 20));
  argv[1].setNumber(pixelRound(metrics.Descent / 20));
  argv[2].setNumber(pixelRound(metrics.Height / 20));
  argv[3].setNumber(pixelRound(metrics.Leading / 20));
  argv[4].setNumber(pixelRound(metrics.Width / 20));
  argv[5].setNumber(pixelRound(metrics.FirstCharXOff / 20));
  VM *vm = pTraits->pVM;
  GCObject *cls;
  {
    NameRef name("flash.text.TextLineMetrics", 26);
    cls = static_cast<GCObject *>(AS3_VM_GetClass(vm, &name, vm->CurrentDomain));
  }
  SPtr<GCObject> held(cls);
  AS3_ASVM_constructInstance(vm, &result, held.pObject, 6, argv);
}
}
}
}
}
}
}   // namespace f4m_1423b4930

// @f4 0x1423b6580
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::getTextRunInfo   as3_obj_text_textsnapshot.cpp:216
namespace f4m_1423b6590 {
extern __m128 DAT_142c68f30;
extern __m128 DAT_142c4c7e0;
extern void* DAT_142f05710;
extern void* DAT_142f042e0;

namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {

class StaticTextSnapshotData {
public:
    class GlyphVisitor {
    public:
        void* pVtable;
        uint64_t unk08;
        __m128 kRow0;
        __m128 kRow1;
        __m128 kZero;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;

    void Visit(GlyphVisitor* pvisitor, size_t startPos, size_t endPos) const;
};

namespace AS3 {

template <int STAT>
class RefCountBaseGC {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8fbfffffu;
    }

    void Release() const {
        if ((RefCount & 0x3fffffu) != 0) {
            const_cast<RefCountBaseGC*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(Pickable<T> v) : pObject(v.pV) {}

    ~SPtr() {
        if (pObject) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1) == 0) {
                pObject->Release();
            }
        }
    }

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            T* pOther = other.pObject;
            if (pOther) {
                pOther->AddRef();
            }
            T* pOld = pObject;
            if (pOld) {
                if ((reinterpret_cast<uintptr_t>(pOld) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pOld) - 1);
                } else {
                    pOld->Release();
                }
            }
            pObject = pOther;
        }
        return *this;
    }
};

class VM;

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
public:
    struct TraitsHolder {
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
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        VM* pVM;
    };

    TraitsHolder* pTraits;
    uint64_t unk30;
    uint64_t unk38;
};

class Array : public Object {};

} // namespace fl

namespace fl_text {

class TextSnapshot : public fl::Object {
public:
    StaticTextSnapshotData SnapshotData;

    void getTextRunInfo(SPtr<fl::Array>& result, long beginIndex, long endIndex);
};

} // namespace fl_text
} // namespace Instances

class VM {
public:
    Pickable<Instances::fl::Array> MakeArray() const;
};

class TextSnapshotGlyphVisitor : public StaticTextSnapshotData::GlyphVisitor {
public:
    uint64_t unk60;
    VM* pVM;
    Instances::fl::Array* pArr;

    TextSnapshotGlyphVisitor(VM& vm, Instances::fl::Array* arr) {
        pVtable = &DAT_142f05710;
        kRow0 = DAT_142c68f30;
        kRow1 = DAT_142c4c7e0;
        kZero = _mm_setzero_ps();
        pVM = &vm;
        pArr = arr;
    }

    ~TextSnapshotGlyphVisitor() {
        pVtable = &DAT_142f042e0;
    }
};

namespace Instances {
namespace fl_text {

// src: PC_PDB_2019 0x1423b6590
void TextSnapshot::getTextRunInfo(SPtr<fl::Array>& result, long beginIndex, long endIndex) {
    VM& vm = *pTraits->pVM;
    SPtr<fl::Array> parr(vm.MakeArray());
    TextSnapshotGlyphVisitor visitor(vm, parr.pObject);
    SnapshotData.Visit(&visitor, static_cast<size_t>(beginIndex), static_cast<size_t>(endIndex));
    result = parr;
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b6590

// @f4 0x1423b7740
// Scaleform::GFx::AS3::Instances::fl_text::TextField::replaceText   as3_obj_text_textfield.cpp:1103
namespace f4m_1423b7750 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
class MemoryHeap
{
public:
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
    virtual void* Alloc(size_t size, void* info) = 0;
    virtual void unk58() = 0;
    virtual void Free(void* ptr) = 0;
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<T>& src)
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

    Ptr<T>& operator=(const Ptr<T>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

namespace UTF8Util
{
size_t DecodeString(wchar_t* pbuffer, const char* putf8str, __int64 bytesLen = -1);
} // namespace UTF8Util

namespace Render
{
namespace Text
{
class TextFormat
{
public:
    uint8_t pad00[0x08];
    mutable uint32_t RefCount;

    ~TextFormat();

    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
        {
            const_cast<TextFormat*>(this)->~TextFormat();
            reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(const_cast<TextFormat*>(this));
        }
    }
};

class ParagraphFormat
{
public:
    uint8_t pad00[0x08];
    mutable uint32_t RefCount;

    ~ParagraphFormat();

    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
        {
            const_cast<ParagraphFormat*>(this)->~ParagraphFormat();
            reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(const_cast<ParagraphFormat*>(this));
        }
    }
};

class StyledText
{
public:
    uint8_t pad00[0x30];
    const ParagraphFormat* pDefaultParagraphFormat;
    const TextFormat* pDefaultTextFormat;

    size_t GetLength() const;
    bool GetTextAndParagraphFormat(const TextFormat** ppTextFmt, const ParagraphFormat** ppParaFmt, size_t startPos);
    const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }
    const ParagraphFormat* GetDefaultParagraphFormat() const { return pDefaultParagraphFormat; }
};

class DocView
{
public:
    uint8_t pad00[0x10];
    StyledText* pDocument;
    uint8_t pad18[0xC0];
    void* pEditorKit;

    void SetParagraphFormat(const ParagraphFormat& fmt, size_t startPos = 0, size_t endPos = static_cast<size_t>(-1));
    void SetTextFormat(const TextFormat& fmt, size_t startPos = 0, size_t endPos = static_cast<size_t>(-1));
    StyledText* GetStyledText() const { return pDocument; }
    void* GetEditorKit() const { return pEditorKit; }
};
} // namespace Text
} // namespace Render

namespace GFx
{
namespace Text
{
class EditorKit
{
public:
    size_t GetCursorPos() const;
    void SetCursorPos(size_t pos, bool selectionAllowed = true);
};
} // namespace Text

class ASConstString
{
public:
    struct Node
    {
        const char* pData;
    };
    Node* pNode;

    unsigned GetLength() const;
    const char* ToCStr() const { return pNode->pData; }
};

class ASString : public ASConstString
{
};

class TextField
{
public:
    uint8_t pad00[0xE0];
    Render::Text::DocView* pDocument;

    bool HasStyleSheet() const;
    void ReplaceTextA(const wchar_t* ptext, size_t beginPos, size_t endPos, size_t textLen = static_cast<size_t>(-1));
    void SetDirtyFlag();
    Render::Text::DocView* GetDocView() const { return pDocument; }
};

namespace AS3
{
class Value
{
};

namespace Instances
{
namespace fl_text
{
class TextField
{
public:
    uint8_t pad00[0x60];
    GFx::TextField* pDispObj;

    // src: PC_PDB_2019 0x1423b7750
    GFx::TextField* GetTextField() const { return pDispObj; }
    void replaceText(const Value& result, long beginIndex, long endIndex, const ASString& newText);
};
} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_text::TextField::replaceText(const Value& result, long beginIndex, long endIndex, const ASString& newText)
{
        (void)result;
        GFx::TextField* ptf = GetTextField();
        if (ptf->HasStyleSheet())
            return;

        unsigned newTextLen = newText.GetLength();
        if (beginIndex < 0 || endIndex < 0 || static_cast<unsigned>(beginIndex) > static_cast<unsigned>(endIndex))
            return;

        unsigned uBegin = static_cast<unsigned>(beginIndex);
        unsigned uEnd = static_cast<unsigned>(endIndex);
        size_t len = ptf->GetDocView()->GetStyledText()->GetLength();
        size_t newLen = static_cast<size_t>(newTextLen) - (uEnd - uBegin) + len;

        Ptr<const Render::Text::TextFormat> ptfmt;
        Ptr<const Render::Text::ParagraphFormat> ppfmt;
        if (uBegin >= len)
        {
            ptfmt = ptf->GetDocView()->GetStyledText()->GetDefaultTextFormat();
            ppfmt = ptf->GetDocView()->GetStyledText()->GetDefaultParagraphFormat();
        }
        else
        {
            const Render::Text::TextFormat* _ptextFmt;
            const Render::Text::ParagraphFormat* _pparaFmt;
            ptf->GetDocView()->GetStyledText()->GetTextAndParagraphFormat(&_ptextFmt, &_pparaFmt, uBegin);
            ptfmt = _ptextFmt;
            ppfmt = _pparaFmt;
        }

        if (newTextLen < 1024)
        {
            wchar_t buf[1024];
            UTF8Util::DecodeString(buf, newText.ToCStr(), -1);
            ptf->ReplaceTextA(buf, uBegin, uEnd, static_cast<size_t>(-1));
        }
        else
        {
            wchar_t* pbuf = static_cast<wchar_t*>(reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Alloc((newTextLen + 1) * sizeof(wchar_t), 0));
            UTF8Util::DecodeString(pbuf, newText.ToCStr(), -1);
            ptf->ReplaceTextA(pbuf, uBegin, uEnd, static_cast<size_t>(-1));
            reinterpret_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap)->Free(pbuf);
        }

        if (ptf->GetDocView()->GetEditorKit() &&
            reinterpret_cast<GFx::Text::EditorKit*>(ptf->GetDocView()->GetEditorKit())->GetCursorPos() > newLen)
        {
            reinterpret_cast<GFx::Text::EditorKit*>(ptf->GetDocView()->GetEditorKit())->SetCursorPos(newLen, false);
        }

        if (ppfmt)
            ptf->GetDocView()->SetParagraphFormat(*ppfmt, uBegin, uBegin + newTextLen);
        if (ptfmt)
            ptf->GetDocView()->SetTextFormat(*ptfmt, uBegin, uBegin + newTextLen);

        ptf->SetDirtyFlag();
    }
}   // namespace f4m_1423b7750
