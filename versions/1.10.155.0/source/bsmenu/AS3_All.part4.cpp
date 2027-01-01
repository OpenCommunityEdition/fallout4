#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <math.h>
#include <string.h>
#include <new>

// @f4 0x142051750
// Scaleform::AsString<unsigned long>   sf_msgformat.h:1768
namespace f4m_142051760 {
extern uint8_t DAT_142eb4314;

void Scaleform_String_ctor(void* arg1, void* arg2);
void Scaleform_MsgFormat_ctor(void* context, void* source);
void Scaleform_MsgFormat_Parse(void* context, uint8_t* name);
void Scaleform_MsgFormat_FormatD1(void* context, void* arg2);
void Scaleform_MsgFormat_FinishFormatD(void* context);
void Scaleform_MsgFormat_dtor(void* context);

struct Source_142051760
{
    uint32_t field0;
    uint32_t unk04;
    void* ptr;
    uint64_t unk10;
    uint64_t unk18;
};

struct Context_142051760
{
    uint8_t unk00[0x400];
};

void* Scaleform_AsString(void* arg1, void* arg2)
{
    Scaleform_String_ctor(arg1, arg2);

    Source_142051760 source;
    source.field0 = 0;
    source.ptr = arg1;

    Context_142051760 context;
    Scaleform_MsgFormat_ctor(&context, &source);
    Scaleform_MsgFormat_Parse(&context, &DAT_142eb4314);
    Scaleform_MsgFormat_FormatD1(&context, arg2);
    Scaleform_MsgFormat_FinishFormatD(&context);
    Scaleform_MsgFormat_dtor(&context);

    return arg1;
}
}   // namespace f4m_142051760

// @f4 0x1420726b0
// Scaleform::operator<<   as3_aotc2.cpp:36
namespace f4m_1420726c0 {
namespace Scaleform {

struct StringBuffer {
    uint8_t data[0x20];
};

struct LongFormatter {
    uint8_t data[0x60];
};

struct FormatResult {
    const char* text;
    uint64_t length;
};

extern const char DAT_142eaf310[];

void Scaleform_LongFormatter_ctor(LongFormatter* fmt, uint32_t value);
void Scaleform_LongFormatter_Convert(LongFormatter* fmt);
void Scaleform_LongFormatter_GetResult(LongFormatter* fmt, FormatResult* result);
void Scaleform_StringBuffer_AppendString(StringBuffer* sb, const char* text, uint64_t length);
void Scaleform_Formatter_dtor(LongFormatter* fmt);

StringBuffer& operator<<(StringBuffer& sb, uint32_t v);

}

// src: PC_PDB_2019 0x1420726c0
Scaleform::StringBuffer& Scaleform::operator<<(Scaleform::StringBuffer& sb, uint32_t v)
{
    LongFormatter fmt;
    FormatResult r;

    Scaleform_LongFormatter_ctor(&fmt, v);
    Scaleform_LongFormatter_Convert(&fmt);
    Scaleform_LongFormatter_GetResult(&fmt, &r);
    Scaleform_StringBuffer_AppendString(&sb, r.text, r.length);
    *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(&fmt) + 0x18) = DAT_142eaf310;
    Scaleform_Formatter_dtor(&fmt);

    return sb;
}
}   // namespace f4m_1420726c0

// @f4 0x142072740
// Scaleform::operator<<   as3_aotc2.cpp:48
namespace f4m_142072750 {
struct Fmt
{
    char buf[0x18];
    void* vt;
    char buf2[0x40];
};

struct R
{
    void* p;
    void* e;
};

extern unsigned char DAT_142eaf310[];
void Scaleform_StringBuffer_AppendString(void*, void*, void*);
void Scaleform_LongFormatter_ctor_2(void*);
void Scaleform_Formatter_dtor(void*);
void Scaleform_LongFormatter_Convert(void*);
void Scaleform_LongFormatter_GetResult(void*, void*);

void* Scaleform_op_shift_left(void* sb)
{
    Fmt fmt;
    R r;
    Scaleform_LongFormatter_ctor_2(&fmt);
    Scaleform_LongFormatter_Convert(&fmt);
    Scaleform_LongFormatter_GetResult(&fmt, &r);
    Scaleform_StringBuffer_AppendString(sb, r.p, r.e);
    fmt.vt = DAT_142eaf310;
    Scaleform_Formatter_dtor(&fmt);
    return sb;
}
}   // namespace f4m_142072750

// @f4 0x1420727d0
// Scaleform::operator<<   as3_aotc2.cpp:59
namespace f4m_1420727e0 {
extern const void* DAT_142eaf310[];

extern "C" void Scaleform_LongFormatter_ctor_3(void* formatter, unsigned long value);
extern "C" void Scaleform_LongFormatter_Convert(void* formatter);
extern "C" void Scaleform_LongFormatter_GetResult(void* formatter, void* result);
extern "C" void Scaleform_StringBuffer_AppendString(void* sb, const char* text, long long length);
extern "C" void Scaleform_Formatter_dtor(void* formatter);

namespace Scaleform
{

class StringBuffer
{
};

struct StringResult
{
    const char* text;
    long long length;
};

struct LongFormatter
{
    unsigned char data[0x60];
};

// src: PC_PDB_2019 0x1420727e0
StringBuffer& operator<<(StringBuffer& sb, unsigned long v)
{
    StringResult r;
    LongFormatter fmt;
    Scaleform_LongFormatter_ctor_3(&fmt, v);
    Scaleform_LongFormatter_Convert(&fmt);
    Scaleform_LongFormatter_GetResult(&fmt, &r);
    Scaleform_StringBuffer_AppendString(&sb, r.text, r.length);
    *reinterpret_cast<const void**>(reinterpret_cast<uint8_t*>(&fmt) + 0x18) = DAT_142eaf310;
    Scaleform_Formatter_dtor(&fmt);
    return sb;
}

}
}   // namespace f4m_1420727e0

// @f4 0x142072880
// Scaleform::operator<<   as3_aotc2.cpp:72
namespace f4m_142072890 {
extern const void* DAT_142eaf310;
extern "C" void Scaleform_LongFormatter_ctor_4(void* formatter, __int64 value);
extern "C" void Scaleform_LongFormatter_Convert(void* formatter);
extern "C" void Scaleform_LongFormatter_GetResult(void* formatter, void* result);
extern "C" void Scaleform_StringBuffer_AppendString(void* sb, const char* data, __int64 length);
extern "C" void Scaleform_Formatter_dtor(void* formatter);

namespace Scaleform
{

class MemoryHeap;

class StringBuffer
{
 public:
    char* pData;
    unsigned __int64 Size;
    unsigned __int64 BufferSize;
    unsigned __int64 GrowSize;
    bool LengthIsSize;
    unsigned char pad29[7];
    MemoryHeap* pHeap;
};

class Formatter
{
 public:
    unsigned char data[0x28];
};

class LongFormatter : public Formatter
{
 public:
    unsigned char data2[0x38];
};

struct StringResult
{
    const char* data;
    __int64 length;
};

// src: PC_PDB_2019 0x142072890
StringBuffer& operator<<(StringBuffer& sb, __int64 v)
{
    LongFormatter r;
    Scaleform_LongFormatter_ctor_4(&r, v);
    Scaleform_LongFormatter_Convert(&r);
    StringResult fmt;
    Scaleform_LongFormatter_GetResult(&r, &fmt);
    Scaleform_StringBuffer_AppendString(&sb, fmt.data, fmt.length);
    *reinterpret_cast<const void**>(reinterpret_cast<uint8_t*>(&r) + 0x18) = &DAT_142eaf310;
    Scaleform_Formatter_dtor(&r);
    return sb;
}

}
}   // namespace f4m_142072890

// @f4 0x142072910
// Scaleform::operator<<   as3_aotc2.cpp:83
namespace f4m_142072920 {
namespace Scaleform {

class StringBuffer {
public:
    void AppendString(const char* text, long long length);
};

class Formatter {
public:
    virtual ~Formatter();
};

class LongFormatter : public Formatter {
public:
    LongFormatter(unsigned long long value);
    void Convert();
};

StringBuffer& operator<<(StringBuffer& sb, unsigned long long v);

}

extern "C" void Scaleform_LongFormatter_ctor_5(void* formatter, unsigned long long value);
extern "C" void Scaleform_LongFormatter_Convert(void* formatter);
extern "C" void Scaleform_LongFormatter_GetResult(void* formatter, void* result);
extern "C" void Scaleform_StringBuffer_AppendString(void* sb, const char* text, long long length);
extern "C" void Scaleform_Formatter_dtor(void* formatter);
extern const void* DAT_142eaf310;

// src: PC_PDB_2019 0x142072920
Scaleform::StringBuffer& Scaleform::operator<<(Scaleform::StringBuffer& sb, unsigned long long v)
{
    struct Result {
        const char* text;
        long long length;
    } r;
    char fmt[0x60];
    Scaleform_LongFormatter_ctor_5(fmt, v);
    Scaleform_LongFormatter_Convert(fmt);
    Scaleform_LongFormatter_GetResult(fmt, &r);
    Scaleform_StringBuffer_AppendString(&sb, r.text, r.length);
    *reinterpret_cast<const void**>(fmt + 0x18) = &DAT_142eaf310;
    Scaleform_Formatter_dtor(fmt);
    return sb;
}
}   // namespace f4m_142072920

// @f4 0x14207afb0
// Scaleform::GFx::AS3::AvmDisplayObjContainer::AddChild   as3_avmdisplayobjcontainer.cpp:225
namespace f4m_14207afc0 {
namespace Scaleform {

namespace Render {

class TreeNode;

// src: PC_PDB_2019 (Render::Rect<double>, the scroll rectangle; copied member by member)
template <class T>
class Rect
{
public:
    void SetRect(const Rect<T>& r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

}  // namespace Render

// src: PC_PDB_2019 (Ptr<C>: one pointer)
template <class C>
class Ptr
{
public:
    C* pObject;
};

// src: PC_PDB_2019 (RefCountBaseWeakSupport<C,Stat>: vtable, count, weak proxy; 0x18 bytes)
class RefCountWeakSupportImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    int RefCount;
    void* pWeakProxy;
};

template <class C, int Stat>
class RefCountBaseWeakSupport : public RefCountWeakSupportImpl
{
};

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;
class DisplayObject;
class AvmDisplayObjBase;

// src: PC_PDB_2019 (LogBase<C>: vtable only)
template <class C>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PC_PDB_2019 (GFx::ResourceId, 4 bytes)
class ResourceId
{
public:
    unsigned Id;
};

// src: PC_PDB_2019 (GFx::DisplayObjectBase, 0x70 bytes; mask names reasoned from this function)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    enum FlagMasks
    {
        Mask_Unloaded = 0x10,
        Mask_InteractiveObject = 0x80,
        Mask_ScriptableObject = 0x100,
        Mask_JustLoaded = 0x1000
    };

    static bool IsInteractiveObjectFlag(unsigned short flags) { return (flags & Mask_InteractiveObject) != 0; }
    bool IsScriptableObject() const { return (Flags & Mask_ScriptableObject) != 0; }
    DisplayObjectBase* GetParent() const { return pParentChar; }

    // The AVM half of the object lives AvmObjOffset * 4 bytes into it.
    AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<size_t>(this) + (static_cast<size_t>(AvmObjOffset) << 2));
    }

    inline DisplayObject* CharToScriptableObject();
    inline InteractiveObject* CharToInteractiveObject_Unsafe();

    ASMovieRootBase* pASRoot;                  // 0x20
    ResourceId Id;                             // 0x28
    int Depth;                                 // 0x2c
    unsigned CreateFrame;                      // 0x30
    union
    {
        InteractiveObject* pParent;            // 0x38
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX;                        // 0x40
    float LastHitTestY;                        // 0x44
    Ptr<Render::TreeNode> pRenNode;            // 0x48
    void* pGeomData;                           // 0x50
    void* pPerspectiveData;                    // 0x58
    void* pIndXFormData;                       // 0x60
    unsigned short ClipDepth;                  // 0x68
    unsigned short Flags;                      // 0x6a
    unsigned char BlendMode;                   // 0x6c
    unsigned char AvmObjOffset;                // 0x6d
};

// src: PC_PDB_2019 (GFx::DisplayObject; the scroll rectangle pointer at 0x80, name reasoned)
class DisplayObject : public DisplayObjectBase
{
public:
    const Render::Rect<double>* GetScrollRect() const { return pScrollRect; }
    void SetScrollRect(const Render::Rect<double>* prect);

    void* pUnknown70;                          // 0x70
    void* pUnknown78;                          // 0x78
    Render::Rect<double>* pScrollRect;         // 0x80
};

// src: PC_PDB_2019 (GFx::InteractiveObject)
class InteractiveObject : public DisplayObject
{
public:
    bool IsInPlayList() const;
};

inline DisplayObject* DisplayObjectBase::CharToScriptableObject()
{
    return IsScriptableObject() ? static_cast<DisplayObject*>(this) : 0;
}

inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
{
    return static_cast<InteractiveObject*>(this);
}

// src: PC_PDB_2019 (GFx::DisplayList: the entry count at +8, the change flags at +0x2a)
class DisplayList
{
public:
    unsigned long long GetCount() const { return Count; }
    void SetFlags(unsigned char flags) { Flags |= flags; }
    void AddEntryAtIndex(DisplayObjectBase* powner, unsigned long long index, DisplayObjectBase* ch);

    void* pEntries;                            // 0x00
    unsigned long long Count;                  // 0x08
    char Unknown10[0x2a - 0x10];
    unsigned char Flags;                       // 0x2a
};

// src: PC_PDB_2019 (GFx::DisplayObjContainer: the display list at 0xd8)
class DisplayObjContainer : public InteractiveObject
{
public:
    DisplayList& GetDisplayList() { return mDisplayList; }

    char Unknown88[0xd8 - 0x88];
    DisplayList mDisplayList;                  // 0xd8
};

class AvmInteractiveObjBase;
class AvmDisplayObjContainerBase;

// src: PC_PDB_2019 (GFx::AvmDisplayObjBase vtable: slot 1 ToAvmInteractiveObjBase, slot 5 ToAvmDispContainerBase,
// slot 19 takes a bool, name reasoned)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual void* ToAvmSpriteBase();
    virtual void* ToAvmButtonBase();
    virtual void* ToAvmTextFieldBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void OnAdded(bool byTimeline);
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

// The application domain copy is gated by this global flag (meaning unknown).
extern bool AS3_VMAppDomain_Enabled;

namespace AS3 {

// src: PC_PDB_2019 (AS3::AvmDisplayObj, 0x38 bytes: the display object at 0x18, a pointer at 0x28 shared with children)
class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<DisplayObjContainer*>(pDispObj); }

    void* pUnknown08;                          // 0x08
    void* pUnknown10;                          // 0x10
    DisplayObject* pDispObj;                   // 0x18
    void* pUnknown20;                          // 0x20
    void* pAppDomain;                          // 0x28 name reasoned
    void* pUnknown30;                          // 0x30
};

// src: PC_PDB_2019 (AS3::AvmInteractiveObj, 0x48 bytes: AvmInteractiveObjBase at 0x38)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    void MoveBranchInPlayList();

    void* pUnknown40;                          // 0x40
};

// src: PC_PDB_2019 (AS3::AvmDisplayObjContainer, 0x50 bytes: AvmDisplayObjContainerBase at 0x48)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    void AddChild(DisplayObjectBase* ch);
    DisplayObjectBase* RemoveChild(DisplayObjectBase* ch);
    bool SetChildIndex(DisplayObjectBase* ch, unsigned index);
};

inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjectBase* po)
{
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}

inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}

inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
{
    return po ? static_cast<AvmDisplayObj*>(po->GetAvmObjImpl()) : 0;
}

// src: PC_PDB_2019 0x14207afc0
void AvmDisplayObjContainer::AddChild(DisplayObjectBase* ch)
{
    DisplayList& dl = GetDisplayObjContainer()->GetDisplayList();
    unsigned long long index = dl.GetCount();
    if (ch->GetParent())
    {
        if (ch->GetParent() == GetDisplayObjContainer())
        {
            SetChildIndex(ch, static_cast<unsigned>(index - 1));
            return;
        }
        ToAvmDisplayObjContainer(ch->GetParent())->RemoveChild(ch);
    }

    // Q14: the 64-bit count is passed truncated to 32 bits (the game loads it whole and passes r8d).
    dl.AddEntryAtIndex(GetDisplayObjContainer(), static_cast<unsigned>(index), ch);
    dl.SetFlags(3);
    ch->pParentChar = GetDisplayObjContainer();

    // Q14: the flags go through a local (read before the depth store, stored, then tested from the local);
    // written on the member the clear becomes a read-modify-write and the test re-reads it.
    unsigned flags = ch->Flags;
    ch->Depth = -1;
    // Q14: the mask is narrowed to 16 bits (and eax, 0xefef rather than 0xffffefef).
    flags &= static_cast<unsigned short>(~(DisplayObjectBase::Mask_Unloaded | DisplayObjectBase::Mask_JustLoaded));
    ch->Flags = static_cast<unsigned short>(flags);
    if (DisplayObjectBase::IsInteractiveObjectFlag(flags))
    {
        InteractiveObject* pio = ch->CharToInteractiveObject_Unsafe();
        if (pio->IsInPlayList())
            ToAvmInteractiveObj(pio)->MoveBranchInPlayList();
    }

    DisplayObject* pdispObj = ch->CharToScriptableObject();
    AvmDisplayObj* pavmObj = ToAvmDisplayObj(pdispObj);
    if (AS3_VMAppDomain_Enabled)
        pavmObj->pAppDomain = pAppDomain;
    pavmObj->OnAdded(false);

    const Render::Rect<double>* pscrollRect = pdispObj->GetScrollRect();
    if (pscrollRect)
    {
        Render::Rect<double> r;
        r.SetRect(*pscrollRect);
        pdispObj->SetScrollRect(&r);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14207afc0

// @f4 0x1420a2230
// Scaleform::GFx::AS3::AvmBitmap::GetBounds   as3_avmbitmap.cpp:185
namespace f4m_1420a2240 {
// src: PC_PDB_2019 0x1420a2240 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (PixelsToTwips)
        template <class T>
        inline T PixelsToTwips(T x)
        {
            return T(x * T(20.));
        }

        // src: PDB 1.10.155 (members, constructor)
        template <class T>
        class Point
        {
        public:
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (members, constructors)
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& other) : Width(other.Width), Height(other.Height) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, SetRect, Clear, Width, Height, GetSize)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(NoInitType) {}
            Rect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            Rect(T left, T top, const Size<T>& size) { SetRect(left, top, size); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other.x1, other.y1, other.x2, other.y2);
                return *this;
            }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(T left, T top, const Size<T>& size) { SetRect(left, top, left + size.Width, top + size.Height); }
            void SetRect(const Point<T>& topLeft, const Size<T>& size) { SetRect(topLeft.x, topLeft.y, size); }

            void Clear() { SetRect(Point<T>(0, 0), Size<T>(0, 0)); }

            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            Size<T> GetSize() const { return Size<T>(Width(), Height()); }
        };

        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, EncloseTransform)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;

            Rect<float> EncloseTransform(const Rect<float>& r) const
            {
                Rect<float> bounds(Rect<float>::NoInit);
                EncloseTransform(&bounds, r);
                return bounds;
            }
        };

        class Image;

        // src: PDB 1.10.155 (slots)
        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual Rect<unsigned long> GetRect() const;
            virtual void unknown038();
            virtual void unknown040();
            virtual Image* GetAsImage() = 0;
        };

        // src: PDB 1.10.155 (base, slots)
        class Image : public ImageBase
        {
        public:
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void GetMatrix(Matrix2x4<float>* m) const;
        };
    }

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (member, GetImage)
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

            uint8_t unknown000[0x18];
            Render::ImageBase* pImage;
        };

        // src: PDB 1.10.155 (slot 0, layout)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();

            uint8_t unknown008[0x88];
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slot 0, layout)
            class AvmDisplayObj
            {
            public:
                virtual ~AvmDisplayObj();

                uint8_t unknown008[0x30];
            };

            // src: PDB 1.10.155 (bases, members, GetBounds)
            class AvmBitmap : public DisplayObject, public AvmDisplayObj
            {
            public:
                virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

                Ptr<MovieDefImpl> pDefImpl;
                Ptr<ImageResource> pImage;
            };

            Render::Rect<float> AvmBitmap::GetBounds(const Render::Matrix2x4<float>& transform) const
            {
                Render::Rect<float> r;
                r.Clear();
                if (pImage)
                {
                    // the image's rectangle is in pixels, the bounds in twips
                    Render::Rect<unsigned long> imgR = pImage->GetImage()->GetRect();
                    Render::Matrix2x4<float> m;
                    Render::Image* image = pImage->GetImage()->GetAsImage();
                    if (image)
                    {
                        image->GetMatrix(&m);
                        m.EncloseTransform(&r, Render::Rect<float>(float(Render::PixelsToTwips(imgR.x1)), float(Render::PixelsToTwips(imgR.y1)),
                                                                   float(Render::PixelsToTwips(imgR.x2)), float(Render::PixelsToTwips(imgR.y2))));
                    }
                    else
                    {
                        r = Render::Rect<float>(float(Render::PixelsToTwips(imgR.x1)), float(Render::PixelsToTwips(imgR.y1)),
                                                float(Render::PixelsToTwips(imgR.x2)), float(Render::PixelsToTwips(imgR.y2)));
                    }
                }
                // only the size counts: the rectangle is moved to the origin first
                return transform.EncloseTransform(Render::Rect<float>(0, 0, Render::Size<float>(r.GetSize())));
            }
        }
    }
}
}   // namespace f4m_1420a2240

// @f4 0x1420a2450
// Scaleform::GFx::AS3::ShapeObject::GetBounds   as3_avmdisplayobj.cpp:868
namespace f4m_1420a2460 {
// Scaleform GFx shape object: only the members this function uses, at their real offsets.
namespace Scaleform {

template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

// 16-byte aligned: the game's EncloseTransform reads its source rect with aligned SSE loads.
template <class T>
class __declspec(align(16)) RectData
{
public:
    T x1;   // 00
    T y1;   // 04
    T x2;   // 08
    T y2;   // 0C
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}
    Rect(T left, T top, T right, T bottom) { this->x1 = left; this->y1 = top; this->x2 = right; this->y2 = bottom; }

    void SetRect(const Rect& src) { this->x1 = src.x1; this->y1 = src.y1; this->x2 = src.x2; this->y2 = src.y2; }
    void SetRect(T left, T top, T right, T bottom) { this->x1 = left; this->y1 = top; this->x2 = right; this->y2 = bottom; }

    bool IsEmpty() const { return this->x1 >= this->x2 || this->y1 >= this->y2; }
};

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void EncloseTransform(Rect<T>* pDest, const Rect<T>& src) const;
    Rect<T> EncloseTransform(const Rect<T>& src) const
    {
        Rect<T> result;
        EncloseTransform(&result, src);
        return result;
    }
};

}   // namespace Render

namespace GFx {

class DrawingContext
{
public:
    void ComputeBound(Render::Rect<float>* pRect) const;
};

class ShapeBaseCharacterDef
{
public:
    // Slots 0x00-0x30 are not used here.
    virtual ~ShapeBaseCharacterDef();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual Render::Rect<float> GetBoundsLocal(float morphRatio) const;    // 38
};

class DisplayObject
{
public:
    // Slots 0x00-0x80 are not used here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual float GetRatio() const;                                         // 88

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
};

namespace AS3 {

class AvmDisplayObj
{
public:
    virtual ~AvmDisplayObj();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class ShapeObject : public DisplayObject, public AvmDisplayObj
{
public:
    virtual float GetRatio() const;
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

    Ptr<ShapeBaseCharacterDef> pDef;    // C8
    Ptr<DrawingContext> pDrawing;       // D0
};

// src: PC_PDB_2019 0x1420a2460
Render::Rect<float> ShapeObject::GetBounds(const Render::Matrix2x4<float>& transform) const
{
    DrawingContext* pDrawingContext = pDrawing.GetPtr();
    Render::Rect<float> bounds(0, 0, 0, 0);
    if (pDrawingContext)
    {
        Render::Rect<float> tempRect(0, 0, 0, 0);
        pDrawingContext->ComputeBound(&tempRect);
        if (!tempRect.IsEmpty())
        {
            Render::Rect<float> shapeBounds = transform.EncloseTransform(tempRect);
            if (bounds.IsEmpty())
            {
                bounds.SetRect(shapeBounds);
            }
            else
            {
                float left = bounds.x1 > shapeBounds.x1 ? shapeBounds.x1 : bounds.x1;
                float right = bounds.x2 > shapeBounds.x2 ? bounds.x2 : shapeBounds.x2;
                float top = bounds.y1 > shapeBounds.y1 ? shapeBounds.y1 : bounds.y1;
                float bottom = bounds.y2 > shapeBounds.y2 ? bounds.y2 : shapeBounds.y2;
                bounds.SetRect(left, top, right, bottom);
            }
        }
    }
    else
    {
        bounds.SetRect(transform.EncloseTransform(pDef->GetBoundsLocal(GetRatio())));
    }
    return bounds;
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1420a2460

// @f4 0x1420adc40
// Scaleform::GFx::AS3::AvmBitmap::GetTopMostMouseEntity   as3_avmbitmap.cpp:135
namespace f4m_1420adc50 {
// src: PC_PDB_2019 0x1420adc50 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class Point;
        template <class T> class Size;
        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (helper PixelsToTwips)
        template <class T> T PixelsToTwips(T value);

        template <>
        inline float PixelsToTwips<float>(float value)
        {
            return value * 20;
        }

        // src: PDB 1.10.155 (members, default constructor)
        template <>
        class Point<float>
        {
        public:
            Point() {}

            float x;
            float y;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <>
        class Size<float>
        {
        public:
            Size(float width, float height) : Width(width), Height(height) {}

            float Width;
            float Height;
        };

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, Contains)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            Rect(float left, float top, const Size<float>& size) { SetRect(left, top, size); }
            Rect(const Rect& rect) { SetRect(rect); }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }
            void SetRect(float left, float top, const Size<float>& size)
            {
                SetRect(left, top, left + size.Width, top + size.Height);
            }

            bool Contains(const Point<float>& pt) const
            {
                return pt.x <= x2 && pt.x >= x1 && pt.y <= y2 && pt.y >= y1;
            }
        };

        // src: PDB 1.10.155 (members)
        template <>
        class RectData<unsigned long>
        {
        public:
            unsigned long x1;
            unsigned long y1;
            unsigned long x2;
            unsigned long y2;
        };

        // src: PDB 1.10.155 (base, Width, Height)
        template <>
        class Rect<unsigned long> : public RectData<unsigned long>
        {
        public:
            unsigned long Width() const { return x2 - x1; }
            unsigned long Height() const { return y2 - y1; }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, EncloseTransform)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;
        };

        class Image;

        // src: PDB 1.10.155 (slots)
        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual Rect<unsigned long> GetRect() const;
            virtual void unknown038();
            virtual void unknown040();
            virtual Image* GetAsImage() = 0;
        };

        // src: PDB 1.10.155 (base, slots)
        class Image : public ImageBase
        {
        public:
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void GetMatrix(Matrix2x4<float>* mat) const;
        };
    }

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (member, GetImage)
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

            uint8_t unknown000[0x18];
            Render::ImageBase* pImage;
        };
    }

    template <class T> class Ptr;

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <>
    class Ptr<GFx::ImageResource>
    {
    public:
        GFx::ImageResource* operator->() const { return pObject; }
        operator GFx::ImageResource*() const { return pObject; }

        GFx::ImageResource* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, member, TopMostResult, TopMostDescr, GetParent, TransformPointToLocal)
        class DisplayObjectBase
        {
        public:
            enum TopMostResult
            {
                TopMost_Found = 1,
                TopMost_FoundNothing = 2,
                TopMost_Continue = 3
            };

            struct TopMostDescr
            {
                InteractiveObject* pResult;
                uint8_t unknown008[0x20];
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual bool GetVisible() const;
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

            InteractiveObject* GetParent() const { return pParent; }

            void TransformPointToLocal(Render::Point<float>* p, const Render::Point<float>& pt, bool applyPersp = true,
                                       const Render::Matrix2x4<float>* mat = 0) const;

            uint8_t unknown008[0x30];
            InteractiveObject* pParent;
            uint8_t unknown040[0x50];
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slot 0)
            class AvmDisplayObj
            {
            public:
                virtual ~AvmDisplayObj();

                uint8_t unknown008[0x38];
            };

            // src: PDB 1.10.155 (bases, member)
            class AvmBitmap : public DisplayObject, public AvmDisplayObj
            {
            public:
                virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);

                Ptr<ImageResource> pImage;
            };

            DisplayObjectBase::TopMostResult AvmBitmap::GetTopMostMouseEntity(const Render::Point<float>& pt,
                                                                            TopMostDescr* pdescr)
            {
                if (!GetVisible())
                {
                    return TopMost_FoundNothing;
                }

                if (pImage)
                {
                    Render::Point<float> p;
                    TransformPointToLocal(&p, pt);

                    Render::Rect<unsigned long> rect = pImage->GetImage()->GetRect();
                    Render::Rect<float> r(0, 0, Render::Size<float>(Render::PixelsToTwips(float(rect.Width())),
                                                                    Render::PixelsToTwips(float(rect.Height()))));
                    Render::Image* img = pImage->GetImage()->GetAsImage();
                    if (img)
                    {
                        Render::Matrix2x4<float> m;
                        img->GetMatrix(&m);
                        m.EncloseTransform(&r, Render::Rect<float>(r));
                    }
                    if (r.Contains(p))
                    {
                        pdescr->pResult = GetParent();
                        return TopMost_Found;
                    }
                }

                return TopMost_FoundNothing;
            }
        }
    }
}
}   // namespace f4m_1420adc50

// @f4 0x1420af340
// Scaleform::GFx::Value::ObjectInterface::GetWorldMatrix   as3_gfxvalueimpl.cpp:898
namespace f4m_1420af350 {
namespace Scaleform {
class MemoryHeap;
class ArrayDefaultPolicy { size_t capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* data;
    size_t size;
    Policy policy;
};

namespace Render {
template<class T> class Matrix2x4Data {
public:
    T M[2][4];
};

template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4()
    {
        _mm_store_ps(this->M[0], _mm_setr_ps(1, 0, 0, 0));
        _mm_store_ps(this->M[1], _mm_setr_ps(0, 1, 0, 0));
    }

    Matrix2x4& operator=(const Matrix2x4& m)
    {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
        return *this;
    }
};
}

namespace GFx {
class DisplayObjectBase {
public:
    void GetWorldMatrix(Render::Matrix2x4<float>* matrix) const;
};

namespace AS3 {
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    virtual ~RefCountBaseGC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class AbsoluteIndex { intptr_t index; };
class Slots {
    struct Pair;
    struct NameIndexTable;
    size_t inheritedSlotCount;
    const Slots* parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> entries;
    NameIndexTable* nameIndex;
};

enum BuiltinTraitsType { traitsDisplayObject = 17, traitsDisplayObjectEnd = 29 };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex firstOwnSlot;
    AbsoluteIndex nextValueSlot;
    unsigned memSize;
    uintptr_t flags;
    BuiltinTraitsType builtinType;
public:
    bool IsDisplayObject() const
    {
        return unsigned(builtinType - traitsDisplayObject) < traitsDisplayObjectEnd - traitsDisplayObject &&
               (static_cast<unsigned char>(~(static_cast<unsigned char>(flags) >> 5)) & 1);
    }
};
class Object : public GASRefCountBase {
    Traits* traits;
public:
    const Traits& GetTraits() const { return *traits; }
};
namespace Instances { namespace fl_display {
class DisplayObject : public Object {
public:
    GFx::DisplayObjectBase* GetDisplayObject() const
    {
        return *reinterpret_cast<GFx::DisplayObjectBase* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
}}
}

class Value {
public:
    class ObjectInterface {
    public:
        bool GetWorldMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const;
    };
};

// src: PC_PDB_2019 0x1420af350
bool Value::ObjectInterface::GetWorldMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const
{
    AS3::Instances::fl_display::DisplayObject* object = static_cast<AS3::Instances::fl_display::DisplayObject*>(pdata);
    if (!object->GetTraits().IsDisplayObject())
        return false;

    __declspec(align(16)) Render::Matrix2x4<float> m;
    object->GetDisplayObject()->GetWorldMatrix(&m);
    m.M[0][3] *= 0.05f;
    m.M[1][3] *= 0.05f;
    *pmat = m;
    return true;
}
}
}
}   // namespace f4m_1420af350

// @f4 0x1420be420
// Scaleform::GFx::AS3::AvmBitmap::PointTestLocal   as3_avmbitmap.cpp:166
namespace f4m_1420be430 {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
    T x;
    T y;
};

template <class T>
class Rect
{
public:
    T x1;
    T y1;
    T x2;
    T y2;

    void SetRect(T left, T top, T width, T height)
    {
        x1 = left;
        y1 = top;
        x2 = left + width;
        y2 = top + height;
    }

    unsigned Width() const { return x2 - x1; }
    unsigned Height() const { return y2 - y1; }

    bool Contains(const Point<T>& pt) const
    {
        return pt.x <= x2 && pt.x >= x1 && pt.y <= y2 && pt.y >= y1;
    }
};

typedef Rect<float> RectF;
typedef Rect<int> ImageRect;

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void GetRect(ImageRect* prect) const;
};

}

namespace GFx {

class ImageResource
{
public:
    void* pVTable;
    int RefCount;
    void* pLib;
    Render::ImageBase* pImage;
};

class DisplayObjectBase
{
public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
};

namespace AS3 {

class AvmBitmap : public DisplayObjectBase
{
public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;

    uint8_t ucDisplayObjectData[0xC0];
    void* pDefImpl;
    ImageResource* pImage;
};

}
}
}

using namespace Scaleform;

inline float PixelsToTwips(float pixels) { return pixels * 20.0f; }

// src: PC_PDB_2019 0x1420be430
bool Scaleform::GFx::AS3::AvmBitmap::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (pImage)
    {
        Render::ImageRect rect;
        pImage->pImage->GetRect(&rect);
        Render::RectF bounds;
        bounds.SetRect(0.0f, 0.0f, PixelsToTwips((float)rect.Width()), PixelsToTwips((float)rect.Height()));
        if (bounds.Contains(pt))
            return true;
    }
    return false;
}
}   // namespace f4m_1420be430

// @f4 0x1420c0260
// Scaleform::GFx::AS3::MovieRoot::ProcessLoadBinaryMT   as3_movieroot.cpp:4043
namespace f4m_1420c0270 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };

template <class T, int N, class P>
class ArrayPOD;

size_t SFsprintf(char* dest, size_t destSize, const char* format, ...);

namespace GFx {

struct ASStringNode
{
    const char* pData;      // 0x00
};

class ASString
{
public:
    ASStringNode* pNode;
};

class LoadQueueEntry
{
public:
    virtual ~LoadQueueEntry();
    char pad08[0x28 - 8];
};

class LoadStates;

namespace AS3 {

namespace Instances { namespace fl_net {

class URLRequest
{
public:
    const ASString& GetUrl() const;
};

class URLLoader
{
public:
    void SetBinaryData(const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data);
    void ExecuteOpenEvent();
    void ExecuteProgressEvent(unsigned long loaded, unsigned long total);
    void ExecuteCompleteEvent();
    void ExecuteErrorEvent(const char* msg);
};

}}

class LoadQueueEntryMT : public LoadQueueEntry
{
public:
    char pad28[8];
    Instances::fl_net::URLLoader* pLoader;      // 0x30
    Instances::fl_net::URLRequest* pRequest;    // 0x38
};

class MovieRoot
{
public:
    virtual void ProcessLoadBinaryMT(LoadQueueEntry* pentry, LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data, unsigned __int64 fileLen, bool succeeded);
};

// src: PC_PDB_2019 0x1420c0270
void MovieRoot::ProcessLoadBinaryMT(LoadQueueEntry* pentry, LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>& data, unsigned __int64 fileLen, bool succeeded)
{
    LoadQueueEntryMT* entry = (LoadQueueEntryMT*)pentry;
    if (!succeeded)
    {
        char buf[1024];
        SFsprintf(buf, sizeof(buf), "Can't open %s", entry->pRequest->GetUrl().pNode->pData);
        entry->pLoader->ExecuteErrorEvent(buf);
    }
    else
    {
        entry->pLoader->SetBinaryData(data);
        entry->pLoader->ExecuteOpenEvent();
        entry->pLoader->ExecuteProgressEvent((unsigned long)fileLen, (unsigned long)fileLen);
        entry->pLoader->ExecuteCompleteEvent();
    }
}

}}}
}   // namespace f4m_1420c0270

// @f4 0x1420c0f70
// Scaleform::GFx::AS3::MovieRoot::ProcessLoadVarsMT   as3_movieroot.cpp:4010
namespace f4m_1420c0f80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    void* m38;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    unsigned __int64 m0;
    uint8_t pad8[0x4];
    unsigned char mc;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object7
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
    virtual void vf12(Object6*);
};

extern Object7* Scaleform_Memory_pGlobalHeap;
extern char DAT_142eb3ee0[];
void Scaleform_SFsprintf(void*, int, const char*, void*);
void Scaleform_String_ctor(void*);
void GFx_ASUtils_Unescape(void*, unsigned __int64, void*);
void fl_net_URLLoader_ExecuteCompleteEvent(void*);
void fl_net_URLLoader_ExecuteErrorEvent(void*, void*);
void fl_net_URLLoader_ExecuteOpenEvent(void*);
void fl_net_URLLoader_ExecuteProgressEvent(void*, unsigned int, unsigned int);
Object2* fl_net_URLRequest_GetUrl(void*);
void fl_net_URLLoader_IsLoadingBinary(void*);
unsigned char fl_net_URLLoader_IsLoadingText(void*);
unsigned char fl_net_URLLoader_IsLoadingVariables(void*);
void fl_net_URLLoader_SetTextString(void*, unsigned __int64);
void fl_net_URLLoader_SetVariablesDataString(void*, unsigned __int64);

void AS3_MovieRoot_ProcessLoadVarsMT(void* apArg1, Object* apArg2, void* apArg3, Object4* apArg4, unsigned __int64 apArg5, unsigned char apArg6)
{

    void* tmp2;
    unsigned char tmp[1024];
    if (apArg6 == 0)
    {
        Object2* value2 = fl_net_URLRequest_GetUrl(apArg2->m38);
        Scaleform_SFsprintf(tmp, 0x400, DAT_142eb3ee0, value2->m0->m0);
        fl_net_URLLoader_ExecuteErrorEvent(apArg2->m30, tmp);
        goto end;
    }
    if ((fl_net_URLLoader_IsLoadingVariables(apArg2->m30)) != 0)
    {
        Scaleform_String_ctor(&tmp2);
        Object5* sub = (Object5*)(((unsigned __int64)apArg4->m0) & 0xfffffffffffffffc);
        GFx_ASUtils_Unescape(&sub->mc, sub->m0 & 0x7fffffffffffffff, &tmp2);
        fl_net_URLLoader_SetVariablesDataString(apArg2->m30, (((unsigned __int64)tmp2) & 0xfffffffffffffffc) + 0xc);
        Object6* sub2 = (Object6*)(((unsigned __int64)tmp2) & 0xfffffffffffffffc);
        if (_InterlockedDecrement((long*)&sub2->m8) != 0)
        {
            goto L_a8;
        }
        Scaleform_Memory_pGlobalHeap->vf12(sub2);
        L_a8: ;
    }
    else
    {
        if (fl_net_URLLoader_IsLoadingText(apArg2->m30) != 0)
        {
            fl_net_URLLoader_SetTextString(apArg2->m30, (((unsigned __int64)apArg4->m0) & 0xfffffffffffffffc) + 0xc);
        }
        else
        {
            fl_net_URLLoader_IsLoadingBinary(apArg2->m30);
        }
    }
    fl_net_URLLoader_ExecuteOpenEvent(apArg2->m30);
    unsigned int value15 = (unsigned int)apArg5;
    fl_net_URLLoader_ExecuteProgressEvent(apArg2->m30, value15, value15);
    fl_net_URLLoader_ExecuteCompleteEvent(apArg2->m30);
    end: ;
}
}   // namespace f4m_1420c0f80

// @f4 0x1420cf900
// Scaleform::GFx::Value::ObjectInterface::SetDisplayMatrix   as3_gfxvalueimpl.cpp:930
namespace f4m_1420cf910 {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() {
        this->M[0][0] = static_cast<T>(1);
        this->M[0][1] = static_cast<T>(0);
        this->M[0][2] = static_cast<T>(0);
        this->M[0][3] = static_cast<T>(0);
        this->M[1][0] = static_cast<T>(0);
        this->M[1][1] = static_cast<T>(1);
        this->M[1][2] = static_cast<T>(0);
        this->M[1][3] = static_cast<T>(0);
    }

    Matrix2x4(const Matrix2x4<T>& m) {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
    }

    bool IsValid() const;
};

}

namespace GFx {

class MovieImpl;

class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;

        GeomDataType() {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            XRotation = YRotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
        }
    };

    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void SetMatrix(const Render::Matrix2x4<float>& m);

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
    void SetGeomData(const GeomDataType& geomData);
};

namespace AS3 {

struct Traits {
    uint8_t pad00[0x70];
    uint8_t Flags;
    uint8_t pad71[7];
    uint32_t TraitsType;

    bool IsInstanceTraits() const {
        return (Flags & 0x20) == 0;
    }
};

struct Object {
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    DisplayObjectBase* pDispObj;
};

}

class Value {
public:
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        MovieImpl* pMovieRoot;

        bool SetDisplayMatrix(void* pdata, const Render::Matrix2x4<float>& mat);
    };
};

// src: PC_PDB_2019 0x1420cf910
bool Value::ObjectInterface::SetDisplayMatrix(void* pdata, const Render::Matrix2x4<float>& mat) {
    AS3::Object* obj = static_cast<AS3::Object*>(pdata);
    AS3::Traits* tr = obj->pTraits;
    if (tr->TraitsType - 0x11 >= 0xC || !tr->IsInstanceTraits()) {
        return false;
    }
    DisplayObjectBase* pdispObj = obj->pDispObj;
    if (!mat.IsValid()) {
        return false;
    }

    Render::Matrix2x4<float> m(mat);
    m.M[0][3] *= 20.0f;
    m.M[1][3] *= 20.0f;
    pdispObj->SetMatrix(m);

    DisplayObjectBase::GeomDataType geomData;
    pdispObj->GetGeomData(geomData);
    geomData.X = static_cast<int>(mat.M[0][3]);
    geomData.Y = static_cast<int>(mat.M[1][3]);
    geomData.XScale = sqrt(static_cast<double>(mat.M[0][0]) * static_cast<double>(mat.M[0][0]) +
                           static_cast<double>(mat.M[1][0]) * static_cast<double>(mat.M[1][0])) * 100.0;
    geomData.YScale = sqrt(static_cast<double>(mat.M[0][1]) * static_cast<double>(mat.M[0][1]) +
                           static_cast<double>(mat.M[1][1]) * static_cast<double>(mat.M[1][1])) * 100.0;
    geomData.Rotation = atan2(static_cast<double>(mat.M[1][0]), static_cast<double>(mat.M[0][0])) * 180.0 / 3.14159265358979323846;
    pdispObj->SetGeomData(geomData);
    return true;
}

}
}
}   // namespace f4m_1420cf910

// @f4 0x1420d0370
// Scaleform::GFx::Value::ObjectInterface::SetMatrix3D   as3_gfxvalueimpl.cpp:980
namespace f4m_1420d0380 {
// src: PC_PDB_2019 0x1420d0380 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member, the conversion to a pointer)
    template <class Element>
    class Ptr
    {
    public:
        operator Element*() const { return pObject; }

    private:
        Element* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): a pixel is 20 twips
        template <class Amount>
        Amount PixelsToTwips(Amount x)
        {
            return Amount(x * Amount(20.));
        }

        template <class Element>
        class Matrix2x4Data;

        // src: PDB 1.10.155 (member). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity): a 2D transform, two rows
        template <class Element>
        class Matrix2x4 : public Matrix2x4Data<Element>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }
        };

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member), aligned as the library declares it
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, copy constructor, assignment, Set overloads, Tx / Ty / Tz, IsValid, GetZScale,
        // GetRotation, GetEulerAngles): a 3D transform, three rows; the translation is the last column
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            Matrix3x4(const Matrix3x4& other) { *this = other; }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }

            void Set(const Element* values, int count) { memcpy(this->M, values, count * sizeof(Element)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            bool IsValid() const;

            // the length of the third column
            Element GetZScale() const
            {
                return sqrtf(this->M[0][2] * this->M[0][2] + this->M[1][2] * this->M[1][2] +
                             this->M[2][2] * this->M[2][2]);
            }

            // the rotation about each axis, in radians
            void GetRotation(Element* eX, Element* eY, Element* eZ) const { GetEulerAngles(eX, eY, eZ); }

        private:
            void GetEulerAngles(Element* eX, Element* eY, Element* eZ) const;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 and 5 with their names, GeomDataType with its members and constructor,
        // GetGeomData, SetGeomData and their parameters); the slots this function does not call are named by their
        // vtable offsets
        class DisplayObjectBase
        {
        public:
            // the display object's position (in twips), scales (in percent) and rotations (in degrees)
            struct GeomDataType : public NewOverrideBase<322>
            {
                GeomDataType()
                {
                    X = Y = 0;
                    Rotation = 0;
                    XScale = YScale = 100;
                    Z = XRotation = YRotation = 0;
                    ZScale = 100;
                }

                int X;
                int Y;
                double XScale;
                double YScale;
                double Rotation;
                Render::Matrix2x4<float> OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& m);

            GeomDataType& GetGeomData(GeomDataType& geomData) const;
            void SetGeomData(const GeomDataType& gd);
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (enumeration, the enumerators used here)
            enum BuiltinTraitsType
            {
                Traits_DisplayObject_Begin = 0x11,
                Traits_DisplayObject_End = 0x1d
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, members, GetTraitsType, IsInstanceTraits)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

                // traits of instances, not of a class object
                bool IsInstanceTraits() const { return (Flags & classTraitsFlag) == 0; }

            private:
                enum
                {
                    classTraitsFlag = 0x20
                };

                uint8_t unknown028[0x48];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetTraitsType)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (function name and parameter): an instance of a display object class
            inline bool AreDisplayObjectTraits(Object* obj)
            {
                const BuiltinTraitsType kind = obj->GetTraitsType();
                return ((unsigned)(kind - Traits_DisplayObject_Begin) <
                            (unsigned)(Traits_DisplayObject_End - Traits_DisplayObject_Begin) &&
                        obj->GetTraits().IsInstanceTraits());
            }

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
                    // src: PDB 1.10.155 (base, member)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    private:
                        uint8_t unknown058[0x8];

                    public:
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }
            }
        }

        // src: PDB 1.10.155 (ObjectInterface, SetMatrix3D and its parameters)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMatrix3D(void* pdata, const Render::Matrix3x4<float>& mat);
            };
        };

        // Gives the display object behind an ActionScript object the 3D matrix mat (its translation turned into
        // twips) and updates its depth, depth scale (in percent) and x / y rotations (in degrees) to match. False
        // for an object that is not a display object or a matrix with a value that is not finite.
        bool Value::ObjectInterface::SetMatrix3D(void* pdata, const Render::Matrix3x4<float>& mat)
        {
            AS3::Object* object = static_cast<AS3::Object*>(pdata);
            if (!AS3::AreDisplayObjectTraits(object))
            {
                return false;
            }
            DisplayObject* displayObject = static_cast<AS3::Instances::fl_display::DisplayObject*>(object)->pDispObj;

            if (!mat.IsValid())
            {
                return false;
            }

            Render::Matrix3x4<float> m = mat;
            m.Tx() = Render::PixelsToTwips(m.Tx());
            m.Ty() = Render::PixelsToTwips(m.Ty());
            m.Tz() = Render::PixelsToTwips(m.Tz());
            displayObject->SetMatrix3D(m);

            DisplayObjectBase::GeomDataType geomData;
            displayObject->GetGeomData(geomData);
            geomData.Z = mat.Tz();
            geomData.ZScale = mat.GetZScale() * (double)100.;

            float xr, yr;
            mat.GetRotation(&xr, &yr, 0);
            geomData.XRotation = double(xr) * 180.0 / 3.14159265358979323846;
            geomData.YRotation = double(yr) * 180.0 / 3.14159265358979323846;

            displayObject->SetGeomData(geomData);
            return true;
        }
    }
}
}   // namespace f4m_1420d0380

// @f4 0x1420dcde0
// Scaleform::GFx::AS3::TR::State::exec_applytype   as3_tracer.cpp:402
namespace f4m_1420dcdf0 {
extern "C" {
void AS3_Tracer_PushNewOpCode(void* tracer, unsigned int opcode, unsigned int argCount);
void TR_ReadArgs_ctor(void* args, void* vm, void* state, unsigned int argCount);
void Scaleform_ArrayBase_Pop(void* opStack, void* out);
void* AS3_VM_GetClassVector(void* vm);
void* fl_vec_Vector_Resolve2Vector(void* vectorClass, const void* pObject);
void Scaleform_ArrayDataBase_ResizeNoConstruct(void* data, void* pHeap, unsigned __int64 newSize);
void AS3_Value_ReleaseInternal(void* value);
void TR_ReadArgs_dtor(void* args);
}
extern void* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char gap0[0x28];
    void* pData;
};

namespace AS3 {

class VM;
class Object;

class WeakProxy {
public:
    int RefCount;
};

class MemoryHeap;
struct MemoryHeapVtbl {
    void* Unknown[12];
    void(__fastcall* Free)(MemoryHeap* pthis, void* p);
};
class MemoryHeap {
public:
    MemoryHeapVtbl* pVtbl;
};

namespace ClassTraits {
class Traits;
}

class ArrayDefaultPolicy {
public:
    unsigned __int64 Capacity;
};

union ValueExtra {
    WeakProxy* pWeakProxy;
};

union ValueV1 {
    bool VBool;
    int VInt;
    unsigned int VUInt;
    Scaleform::GFx::ASStringNode* VStr;
    Object* VObj;
    ClassTraits::Traits* CTr;
};

union ValueV2 {
    Object* VObj;
    const ClassTraits::Traits* pTraits;
};

struct ValueVStruct {
    ValueV1 _1;
    ValueV2 _2;
};

union ValueVU {
    long double VNumber;
    ValueVStruct VS;
};

struct Value {
    int Flags;              // type in the low 5 bits, ref-counted bit 9  (src: PDB 1.10.155)
    ValueExtra Bonus;
    ValueVU value;

    Value() {}
    Value(const ClassTraits::Traits* ptraits) {
        Flags = 9;          // V_Object
        Bonus.pWeakProxy = nullptr;
        value.VS._1.CTr = (ClassTraits::Traits*)ptraits;
    }
    // Field-by-field copy, the way the value is pushed onto an array.
    void CopyFrom(const Value& v) {
        value.VS._1.CTr = v.value.VS._1.CTr;
        Flags = v.Flags;
        value.VS._2.pTraits = v.value.VS._2.pTraits;
        Bonus.pWeakProxy = v.Bonus.pWeakProxy;
    }
};

template <class T>
struct ArrayDataDH {
    T* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;
    void* pHeap;
};

template <class T>
struct ArrayDH {
    ArrayDataDH<T> Data;
    void PushBack(const T& v) {
        Scaleform_ArrayDataBase_ResizeNoConstruct(&Data, Data.pHeap, Data.Size + 1);
        T* p = &Data.Data[Data.Size - 1];
        if (p != nullptr)
            p->CopyFrom(v);
    }
};

struct AbcFile {
    unsigned char gap0[0x28];
    VM* VMRef;
};

struct CallFrame {
    unsigned char gap0[0x28];
    AbcFile* pFile;
};

namespace TR {

class State;

class Tracer {
public:
    unsigned char gap0[0x20];
    CallFrame* CF;
};

struct StackReader {
    VM* VMRef;
    State* StateRef;
    int Num;
};

struct ReadArgs : StackReader {
    unsigned int ArgNum;
    ArrayDH<Value> CallArgs;
    Value FixedArr[8];
};

struct ReadArgsObject : ReadArgs {
    Value ArgObject;
};

class State {
public:
    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDH<Value> Registers;
    ArrayDH<Value> OpStack;
    ArrayDH<Value> ScopeStack;
    unsigned char RegistersAlive[0x10];

    void exec_applytype(unsigned long arg_count);
};

} // namespace TR

class VM {
public:
    unsigned char gap0[0x1d8];
    const ClassTraits::Traits* TraitsObject;
    unsigned char gap1[0x1f8 - 0x1e0];
    const ClassTraits::Traits* TraitsNumber;
    const ClassTraits::Traits* TraitsInt;
    const ClassTraits::Traits* TraitsUint;
    const ClassTraits::Traits* TraitsString;
    unsigned char gap2[0x238 - 0x218];
    const ClassTraits::Traits* TraitsVector_int;
    const ClassTraits::Traits* TraitsVector_uint;
    const ClassTraits::Traits* TraitsVector_Number;
    const ClassTraits::Traits* TraitsVector_String;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420dcdf0
void Scaleform::GFx::AS3::TR::State::exec_applytype(unsigned long arg_count)
{
    AS3_Tracer_PushNewOpCode(pTracer, 0x53, arg_count);

    VM* vm = pTracer->CF->pFile->VMRef;

    ReadArgsObject args;
    TR_ReadArgs_ctor(&args, vm, this, arg_count);

    Scaleform_ArrayBase_Pop(&OpStack.Data, &args.ArgObject);
    ++args.Num;

    Value* pFixedArr = args.FixedArr;
    if (args.ArgNum <= args.CallArgs.Data.Size)
        pFixedArr = args.CallArgs.Data.Data;

    const ClassTraits::Traits* pObject = nullptr;
    switch (pFixedArr->Flags & 0x1F) {
    case 0:
        pObject = vm->TraitsObject;
        break;
    case 9:
        pObject = pFixedArr->value.VS._1.CTr;
        break;
    case 12:
        if (pFixedArr->value.VS._1.VStr == nullptr)
            pObject = vm->TraitsObject;
        break;
    case 13:
        pObject = (const ClassTraits::Traits*)pFixedArr->value.VS._1.VStr->pData;
        break;
    }

    const ClassTraits::Traits* pVectorTraits = vm->TraitsObject;
    if (pObject != nullptr) {
        if (pObject == vm->TraitsInt)
            pVectorTraits = vm->TraitsVector_int;
        else if (pObject == vm->TraitsUint)
            pVectorTraits = vm->TraitsVector_uint;
        else if (pObject == vm->TraitsNumber)
            pVectorTraits = vm->TraitsVector_Number;
        else if (pObject == vm->TraitsString)
            pVectorTraits = vm->TraitsVector_String;
        else {
            void* vectorClass = AS3_VM_GetClassVector(vm);
            pVectorTraits = (const ClassTraits::Traits*)fl_vec_Vector_Resolve2Vector(vectorClass, pObject);
        }
    }

    OpStack.PushBack(Value(pVectorTraits));

    unsigned int flags = args.ArgObject.Flags;
    if ((int)(flags & 0x1F) > 9) {
        unsigned char refCounted = (unsigned char)(flags >> 9);
        if (refCounted & 1) {
            WeakProxy* pProxy = args.ArgObject.Bonus.pWeakProxy;
            if (--pProxy->RefCount == 0) {
                MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
                heap->pVtbl->Free(heap, pProxy);
            }
            args.ArgObject.Bonus.pWeakProxy = nullptr;
            args.ArgObject.Flags = flags & 0xFFFFFDE0;
            args.ArgObject.value.VS._1.VObj = nullptr;
            args.ArgObject.value.VS._2.pTraits = nullptr;
        } else {
            AS3_Value_ReleaseInternal(&args.ArgObject);
        }
    }
    TR_ReadArgs_dtor(&args);
}
}   // namespace f4m_1420dcdf0

// @f4 0x1420e9b90
// Scaleform::GFx::AS3::TR::State::exec_newobject   as3_tracer.cpp:476
namespace f4m_1420e9ba0 {
namespace Scaleform {

class MemoryHeap;

// src: Scaleform SDK (ArrayDefaultPolicy: the capacity)
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
};

// src: Scaleform SDK (ArrayDataBase: Data, Size, Policy)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();

    T* Data;                // 00
    unsigned __int64 Size;  // 08
    SizePolicy Policy;      // 10
};

// src: Scaleform SDK (ArrayDataDH: ArrayDataBase + pHeap)
template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy>
{
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        new (this->Data + this->Size - 1) T(val);
    }

    const void* pHeap;      // 18
};

namespace GFx { namespace AS3 {

class Traits;

namespace Abc { namespace Code {
    enum OpCode { op_newobject = 0x55 };
} }

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, bonus, two value slots)
class Value
{
public:
    enum KindType { kInstanceTraits = 8 };

    explicit Value(Traits& tr) : Flags(kInstanceTraits), pWeakProxy(0) { value.VTraits = &tr; }
    Value(const Value& other) : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value) {}

    // src: Scaleform SDK (Value::V: the first slot holds the payload, the second its companion)
    struct V
    {
        Traits* VTraits;    // 00
        void* Extra;        // 08
    };

    unsigned Flags;         // 00
    void* pWeakProxy;       // 08
    V value;                // 10
};

// src: Scaleform SDK (ClassTraits::Traits: the instance traits pointer)
class ClassTraits
{
public:
    Traits& GetInstanceTraits() const { return *ITraits; }

    char Pad[0xC8];
    Traits* ITraits;        // C8
};

class VM
{
public:
    Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }

    char Pad[0x1D8];
    ClassTraits* TraitsObject;  // 1D8
};

class VMAbcFile
{
public:
    VM& GetVM() const { return *pVM; }

    char Pad[0x28];
    VM* pVM;                // 28
};

class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }

    char Pad[0x28];
    VMAbcFile* pFile;       // 28
};

namespace TR { class State; }

class Tracer
{
    friend class TR::State;
public:
    VM& GetVM() const { return CF->GetFile().GetVM(); }

private:
    void PushNewOpCode(Abc::Code::OpCode op, unsigned __int64 arg1) throw();

    char Pad[0x20];
    const CallFrame* CF;    // 20
};

namespace TR {

class ReadArgs
{
public:
    ReadArgs(VM& vm, State& s, unsigned long arg_count) throw();
    ~ReadArgs() throw();

    char Storage[0x140];
};

class State
{
public:
    void exec_newobject(unsigned long arg_count);

    Tracer& GetTracer() const { return *pTracer; }
    VM& GetVM() const { return pTracer->GetVM(); }
    void PushOp(const Value& v) { OpStack.PushBack(v); }

    Tracer* pTracer;                                    // 00
    unsigned __int64 BCP;                               // 08
    unsigned __int64 OpcodeCP;                          // 10
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;    // 18
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;      // 38
};

// src: PC_PDB_2019 0x1420e9ba0
void State::exec_newobject(unsigned long arg_count)
{
    GetTracer().PushNewOpCode(Abc::Code::op_newobject, arg_count);
    ReadArgs args(GetVM(), *this, arg_count * 2);
    PushOp(Value(GetVM().GetITraitsObject()));
}

}
}}
}
}   // namespace f4m_1420e9ba0
