#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <string.h>

// @f4 0x1422936c0
// Scaleform::GFx::TextField::GetFilters   gfx_textfield.cpp:2808
namespace f4m_1422936d0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp:2812, TextField::GetFilters

#define SF_MATH_PI (double(3.14159265358979323846)) // src: Kernel/SF_Math.h:43
#define SF_DEGTORAD(d) (double(d)*(SF_MATH_PI)/(double(180.0))) // src: Kernel/SF_Math.h:57

namespace Scaleform {

typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UPInt;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
};

class MemoryHeap
{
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
    virtual void* Alloc(UPInt size, const void* info = 0);
};

} // Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107
extern char DAT_142ee01e8; // src: Render::BlurFilter vftable, Render/Render_Filters.h:129

namespace Scaleform {

class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_Memory.h:165 (SF_MEMORY_REDEFINE_NEW_IMPL, operator new(UPInt) via SF_ALLOC)
// src: Kernel/SF_Memory.h:123 (Memory::Alloc -> pGlobalHeap->Alloc(size))
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
    void* operator new(UPInt sz) { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }
    void operator delete(void* p) { }
};

template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

} // Scaleform

namespace Scaleform { namespace Render {

class Color
{
public:
    struct Rgb32
    {
        UInt8 Blue;
        UInt8 Green;
        UInt8 Red;
        UInt8 Alpha;
    };
    union
    {
        Rgb32  Channels;
        UInt32 Raw;
    };
    Color() { }
    Color(UInt32 raw32) { SetColor(raw32); }
    const Color& operator = (const Color& c) { Raw = c.Raw; return *this; }
    void SetColor(UInt32 raw) { Raw = raw; }
    void SetRGBA(UInt8 r, UInt8 g, UInt8 b, UInt8 a)
    {
        Channels.Red   = r;
        Channels.Green = g;
        Channels.Blue  = b;
        Channels.Alpha = a;
    }
};

template<class T>
class Point
{
public:
    T x;
    T y;
    Point() { }
    Point(T x2, T y2) : x(x2), y(y2) { }
};
typedef Point<float> PointF;

// src: Render/Render_Twips.h:25
template<typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }

// src: Render/Render_FilterParams.h:38
enum FilterType
{
    Filter_Blur             = 0,
    Filter_Shadow           = 1,
    Filter_Glow             = 2,
    Filter_Bevel            = 3,
    Filter_GradientGlow     = 4,
    Filter_GradientBevel    = 5,
    Filter_Blur_End         = Filter_GradientBevel,
    Filter_ColorMatrix      = 8,
    Filter_Convolution      = 9,
    Filter_DisplacementMap  = 10,
    Filter_CacheAsBitmap,
};

struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_FilterMask = 0x07,
        Mode_Knockout   = 0x10,
        Mode_Inner      = 0x20,
        Mode_HideObject = 0x40,
        Mode_Highlight  = 0x80,
        Mode_FlagsMask  = 0xF0
    };
    unsigned Mode;
    unsigned Passes;
    float    BlurX, BlurY;
    PointF   Offset;
    float    Strength;
    Color    Colors[2];

    BlurFilterParams()
        : Mode(0), Passes(1), BlurX(100), BlurY(100), Offset(0, 0), Strength(1)
    {
        Colors[0].SetRGBA(0, 0, 0, 0xFF);
        Colors[1].SetRGBA(0, 0, 0, 0);
    }
};

// src: Render/Render_Filters.h:38
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
public:
    Filter(FilterType type)
        : Type(type), Frozen(false)
    { }
    virtual Filter* Clone(MemoryHeap* heap = 0) const = 0;
    virtual bool    IsContributing() const = 0;
    virtual bool    CanCacheAcrossTransform(bool deltaTrans, bool deltaRot, bool deltaScale) const = 0;
    bool    IsFrozen() const { return Frozen; }
protected:
    FilterType Type;
    bool       Frozen;
};

// src: Render/Render_Filters.h:71
class BlurFilterImpl : public Filter
{
public:
    BlurFilterImpl(FilterType type)
        : Filter(type), Distance(0.0f), Angle(0.0f)
    {
        Params.Mode &= ~BlurFilterParams::Mode_FilterMask;
        Params.Mode |= type;
    }
    const BlurFilterParams& GetParams() const { return Params; }
    BlurFilterParams&       GetParams()       { return Params; }
    float GetDistance() const { return Distance; }
    float GetAngle() const    { return Angle; }
    virtual bool CanCacheAcrossTransform(bool deltaTrans, bool deltaRot, bool deltaScale) const;
protected:
    BlurFilterParams Params;
    float            Distance, Angle;
};

// src: Render/Render_Filters.h:129
class BlurFilter : public BlurFilterImpl
{
public:
    BlurFilter(float blurx = 4.0f, float blury = 4.0f, unsigned passes = 1)
        : BlurFilterImpl(Filter_Blur)
    {
        Params.BlurX   = PixelsToTwips(blurx);
        Params.BlurY   = PixelsToTwips(blury);
        *reinterpret_cast<char**>(this) = &DAT_142ee01e8;
        Params.Passes  = passes;
    }
    virtual Filter* Clone(MemoryHeap* heap = 0) const;
    virtual bool    IsContributing() const;
};

// src: Render/Render_Filters.h:155
class ShadowFilter : public BlurFilterImpl
{
public:
    ShadowFilter(float angle = SF_DEGTORAD(45.0f), float dist = 4.0f,
                 float blurx = 4.0f, float blury = 4.0f,
                 unsigned passes = 1);
    virtual Filter* Clone(MemoryHeap* heap = 0) const;
    virtual bool    IsContributing() const;
    virtual bool    CanCacheAcrossTransform(bool deltaTrans, bool deltaRot, bool deltaScale) const;
};

// src: Render/Render_Filters.h:188
class GlowFilter : public BlurFilterImpl
{
public:
    GlowFilter(float blurx = 6.0f, float blury = 6.0f,
               unsigned passes = 1);
    virtual Filter* Clone(MemoryHeap* heap = 0) const;
    virtual bool    IsContributing() const;
};

// src: Render/Render_Filters.h:364
class FilterSet : public RefCountBase<FilterSet, Stat_Default_Mem>
{
public:
    char pad[0x38 - 0x10];
    FilterSet(Filter* filter = 0);
    void AddFilter(Filter* filter);
};

}} // Scaleform::Render

namespace Scaleform { namespace Render {

class TreeNode
{
public:
    virtual ~TreeNode();
};

class TreeText : public TreeNode
{
public:
    enum FilterType
    {
        Filter_Unknown    = 0,
        Filter_DropShadow = 1,
        Filter_Blur       = 2,
        Filter_Glow       = 3
    };
    enum FilterFlagsType
    {
        FilterFlag_KnockOut   = 0x20,
        FilterFlag_HideObject = 0x40,
        FilterFlag_FineBlur   = 0x80
    };
    struct Filter
    {
        unsigned Type;
        union
        {
            struct
            {
                float BlurX;
                float BlurY;
                float Strength;
            } Blur;
            struct
            {
                float BlurX;
                float BlurY;
                float Strength;
                UInt32 Color;
                UInt8 Flags;
            } Glow;
            struct
            {
                float BlurX;
                float BlurY;
                float Strength;
                UInt32 Color;
                UInt8 Flags;
                float Angle;
                float Distance;
            } DropShadow;
        };
        Filter() : Type(Filter_Unknown) { InitByDefaultValues(); }
        Filter(FilterType ft) : Type(ft) { InitByDefaultValues(); }
        void InitByDefaultValues();
    };
    UPInt GetFilters(Filter* filtersBuf, UPInt filtersCntInBuf);
};

}} // Scaleform::Render

namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    char pad[0xf0 - 8];
    virtual const Render::FilterSet* GetFilters() const;
    Render::TreeNode* GetRenderNode() const;
};

class TextField : public DisplayObjectBase
{
public:
    mutable Ptr<Render::FilterSet> pFilters;
    virtual const Render::FilterSet* GetFilters() const;
};

}} // Scaleform::GFx

namespace Scaleform { namespace GFx {

// src: GFx/GFx_TextField.cpp:2801
static unsigned TextFilterFlags2Mode(UInt8 flags)
{
    unsigned m = 0;
    if (flags & Render::TreeText::FilterFlag_KnockOut)
        m |= Render::BlurFilterParams::Mode_Knockout;
    if (flags & Render::TreeText::FilterFlag_HideObject)
        m |= Render::BlurFilterParams::Mode_HideObject;
    if (flags & Render::TreeText::FilterFlag_FineBlur)
        m |= Render::BlurFilterParams::Mode_Highlight;
    return m;
}

// src: GFx/GFx_TextField.cpp:2812
const Render::FilterSet* TextField::GetFilters() const
{
    if (GetRenderNode() && !pFilters)
    {
        Render::TreeText* textNode = static_cast<Render::TreeText*>(GetRenderNode());
        Render::TreeText::Filter filters[3];
        UPInt n = textNode->GetFilters(filters, sizeof(filters)/sizeof(filters[0]));
        if (n > 0)
        {
            pFilters = *new Render::FilterSet;
            for (UPInt i = 0; i < n; ++i)
            {
                const Render::TreeText::Filter& textFilter = filters[i];
                switch(textFilter.Type)
                {
                case Render::TreeText::Filter_Blur:
                    {
                        Ptr<Render::BlurFilter> f = *new Render::BlurFilter(
                            textFilter.Blur.BlurX, textFilter.Blur.BlurY);
                        f->GetParams().Strength = textFilter.Blur.Strength/100.f;
                        pFilters->AddFilter(f);
                    }
                    break;
                case Render::TreeText::Filter_DropShadow:
                    {
                        Ptr<Render::ShadowFilter> f = *new Render::ShadowFilter(
                            float(SF_DEGTORAD(textFilter.DropShadow.Angle)), textFilter.DropShadow.Distance,
                            textFilter.DropShadow.BlurX, textFilter.DropShadow.BlurY);
                        f->GetParams().Strength  = textFilter.DropShadow.Strength/100.f;
                        f->GetParams().Colors[0] = textFilter.DropShadow.Color;
                        f->GetParams().Mode = TextFilterFlags2Mode(textFilter.DropShadow.Flags);
                        pFilters->AddFilter(f);
                    }
                    break;
                case Render::TreeText::Filter_Glow:
                    {
                        Ptr<Render::GlowFilter> f = *new Render::GlowFilter(
                            textFilter.Glow.BlurX, textFilter.Glow.BlurY);
                        f->GetParams().Strength  = textFilter.Glow.Strength/100.f;
                        f->GetParams().Colors[0] = textFilter.Glow.Color;
                        f->GetParams().Mode = TextFilterFlags2Mode(textFilter.Glow.Flags);
                        pFilters->AddFilter(f);
                    }
                    break;
                default:;
                }
            }
        }
        else
            pFilters = NULL;
    }
    return pFilters;
}

}} // namespace Scaleform::GFx
}   // namespace f4m_1422936d0

// @f4 0x142295ee0
// Scaleform::GFx::TextField::OnFocus   gfx_textfield.cpp:1261
namespace f4m_142295ef0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::OnFocus
// src: PC_PDB_2019 0x142295ef0

namespace Scaleform {

typedef unsigned char      UInt8;
typedef unsigned int       UInt32;
typedef unsigned long long UPInt;
typedef long long          SPInt;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(const T& r) : pObject(const_cast<T*>(&r)) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator T*() const { return pObject; }
};

namespace Render {

class TreeNode {};
class TreeText : public TreeNode { public: void NotifyLayoutChanged(); };

template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<> class __declspec(align(16)) RectData<float> {
public:
    float x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    void SetRect(T a, T b, T c, T d) { x1 = a; y1 = b; x2 = c; y2 = d; }
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(T a, T b, T c, T d) { SetRect(a, b, c, d); }
    Rect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    Rect<T>& operator=(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
};
typedef Rect<float> RectF;

template<class T> class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};
template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};
typedef Matrix2x4<float> Matrix2F;

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline RectF TwipsToPixels(const RectF& x)
{
    return RectF(TwipsToPixels(x.x1), TwipsToPixels(x.y1), TwipsToPixels(x.x2), TwipsToPixels(x.y2));
}

namespace Text {

class StyledText
{
public:
    UPInt GetLength() const;
};

class DocView;
class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void AddDrawCursorInfo();
    virtual bool IsReadOnly() const;
    char     pad[0x8];
    DocView* pDocView;
    char     pad2[0xa0 - 0x18];
    unsigned short Flags;
    bool IsSelectable() const { return (Flags & 0x2) != 0; }
    bool HasCursor() const { return !IsReadOnly(); }
};

class DocView
{
public:
    void SetSelection(UPInt startPos, UPInt endPos, bool highlight = true);
    char           pad0[0x10];
    StyledText*    pStyledText;
    char           pad1[0xd8 - 0x18];
    EditorKitBase* pEditorKit;
    char           pad2[0x148 - 0xe0];
    UInt8          Flags;
    bool HasEditorKit() const { return pEditorKit != 0; }
    EditorKitBase* GetEditorKit() const { return pEditorKit; }
    bool IsMultiline() const { return (Flags & 0x4) != 0; }
    UPInt GetLength() const { return pStyledText->GetLength(); }
};

}
}

namespace GFx {

namespace Text {
class EditorKit : public Render::Text::EditorKitBase
{
public:
    void OnSetFocus();
    void OnKillFocus();
    void ClearSelection();
};
inline void EditorKit::ClearSelection() { pDocView->SetSelection(0, 0); }
}

class InteractiveObject;

enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};

class State : public RefCountVImpl
{
};

class VirtualKeyboardInterface : public State
{
public:
    virtual void OnInputTextfieldFocusIn(bool multiline, const Render::RectF& textBox);
    virtual void OnInputTextfieldFocusOut();
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, State* pstate);
    virtual State* GetStateAddRef(int state) const;
    Ptr<VirtualKeyboardInterface> GetVirtualKeyboardInterface() const
    {
        return *(VirtualKeyboardInterface*) GetStateAddRef(9);
    }
};

class MovieBase
{
public:
    virtual void vm0();
    char pad[8];
};

class MovieImpl : public MovieBase, public StateBag
{
public:
};

class ASRootStandIn
{
public:
    virtual ~ASRootStandIn();
    char       pad[0x8];
    MovieImpl* pMovieImpl;
};

class TextFieldDef
{
public:
    char           pad[0x80];
    unsigned short Flags;
    bool WasStatic() const   { return (Flags & 0x1000) != 0; }
    bool IsReadOnly() const  { return (Flags & 0x8) != 0; }
    bool IsSelectable() const { return (Flags & 0x20) != 0; }
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual Render::RectF GetBounds(const Render::Matrix2F& t) const;
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88();
    void GetWorldMatrix(Render::Matrix2F* pmat) const;
    Render::Matrix2F GetWorldMatrix() const { Render::Matrix2F m; GetWorldMatrix(&m); return m; }
    Render::TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }

    char           pad0[0x18];
    ASRootStandIn* pASRoot;
    char           pad1[0xd8 - 0x28];
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum FocusEventType { KillFocus = 0, SetFocus = 1 };
    virtual bool IsFocusEnabled(FocusMovedType fmt = GFx_FocusMovedByKeyboard) const;
    virtual void OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    bool IsInPlayList() const;
    void GFx_InteractiveObject_AddToPlayList();
    void AddToPlayList() { GFx_InteractiveObject_AddToPlayList(); }
    template <class T> void ModifyOptimizedPlayListLocal();
};

class TextField : public InteractiveObject
{
public:
    enum
    {
        Flags_AlwaysShowSelection = 0x200,
        Flags_NoAutoSelection     = 0x400,
        Flags_ForceOneTimeAdvance = 0x4000
    };

    virtual void OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    void SetSelection(SPInt startIndex, SPInt endIndex);
    void ResetBlink(bool state, bool resetTimer);

    TextFieldDef*          GetTextFieldDef() const { return pDef; }
    GFx::Text::EditorKit*  GetEditorKit() const { return static_cast<GFx::Text::EditorKit*>(pDocument->GetEditorKit()); }
    bool IsSelectable() const
    {
        return (GetEditorKit()) ? GetEditorKit()->IsSelectable() : GetTextFieldDef()->IsSelectable();
    }
    bool IsReadOnly() const
    {
        return (GetEditorKit()) ? GetEditorKit()->IsReadOnly() : GetTextFieldDef()->IsReadOnly();
    }
    bool IsNoAutoSelection() const { return (Flags2 & Flags_NoAutoSelection) != 0; }
    bool DoesAlwaysShowSelection() const { return (Flags2 & Flags_AlwaysShowSelection) != 0; }
    bool IsMultiline() const { return pDocument->IsMultiline(); }
    void SetForceOneTimeAdvance(bool v = true) { (v) ? Flags2 |= Flags_ForceOneTimeAdvance : Flags2 &= (~Flags_ForceOneTimeAdvance); }
    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    TextFieldDef*          pDef;
    Render::Text::DocView* pDocument;
    char                   pad6[0xfc - 0xe8];
    UInt32                 Flags2;
    char                   pad7[0x128 - 0x100];
    unsigned               FocusedControllerIdx;
};

void TextField::OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh,
                        unsigned controllerIdx, FocusMovedType fmt)
{
    if (pDef->WasStatic())
        return;

    if (IsSelectable())
    {
        if (event == InteractiveObject::SetFocus)
        {
            if (!IsNoAutoSelection() && fmt == GFx_FocusMovedByKeyboard)
            {
                UPInt len = pDocument->GetLength();
                SetSelection(0, (SPInt)len);
            }
            FocusedControllerIdx = controllerIdx;
            if (pDocument->HasEditorKit())
            {
                GetEditorKit()->OnSetFocus();
                SetDirtyFlag();

                VirtualKeyboardInterface* vki = GetMovieImpl()->GetVirtualKeyboardInterface();
                if (vki)
                {
                    Render::RectF worldRect = Render::TwipsToPixels(GetBounds(GetWorldMatrix()));
                    vki->OnInputTextfieldFocusIn(IsMultiline(), worldRect);
                }
            }
        }
        else if (event == InteractiveObject::KillFocus)
        {
            FocusedControllerIdx = ~0u;
            if (pDocument->HasEditorKit())
            {
                if (!DoesAlwaysShowSelection())
                    GetEditorKit()->ClearSelection();

                GetEditorKit()->OnKillFocus();
                SetDirtyFlag();

                VirtualKeyboardInterface* vki = GetMovieImpl()->GetVirtualKeyboardInterface();
                if (vki)
                    vki->OnInputTextfieldFocusOut();
            }
        }
    }

    if (!IsReadOnly() || IsSelectable())
    {
        if (event == InteractiveObject::SetFocus)
        {
            ResetBlink(1, 1);
        }
        else
        {
            ResetBlink(0, 0);
        }

        InteractiveObject::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);

        if (pDocument->HasEditorKit() && GetEditorKit()->HasCursor())
        {
            SetForceOneTimeAdvance();
            if (!IsInPlayList())
                AddToPlayList();
            ModifyOptimizedPlayListLocal<TextField>();
        }
    }
    else
    {
        if (event == InteractiveObject::KillFocus || IsFocusEnabled(fmt))
            InteractiveObject::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
    }
}

}
}
}   // namespace f4m_142295ef0

// @f4 0x142296630
// Scaleform::GFx::TextField::ProcessImageTags   gfx_textfield.cpp:1668
namespace f4m_142296640 {
// src: PC_PDB_2019 0x142296640 (function name, parameter name, the locals resBindData, dimr, pimgRes and cinfo)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Memory
{
public:
    static MemoryHeap* GetHeapByAddress(const void* ptr) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(ptr); }
};

template <int Tag>
class NewOverrideBase
{
};

class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();

    void AddRef();
    void Release();
};

class RefCountVImpl : public RefCountImplCore
{
public:
    virtual ~RefCountVImpl();
    virtual void AddRef();
    virtual void Release();
};

class WeakPtrProxy;

class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    WeakPtrProxy* pWeakProxy;
};

template <class ParentT, int Tag>
class RefCountBaseStatImpl : public ParentT
{
public:
    virtual ~RefCountBaseStatImpl();
};

template <class OwnerT, int Tag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
{
public:
    virtual ~RefCountBaseWeakSupport();
};

template <class OwnerT, int Tag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
{
public:
    virtual ~RefCountBase();
};

template <class OwnerT, int Tag>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Tag>
{
public:
    virtual ~RefCountBaseNTS();
};

template <class OwnerT, int Tag>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Tag>
{
public:
    virtual ~RefCountBaseV();
};

template <class Obj>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(Obj& robj) : pObject(&robj) {}
    Ptr(Obj* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<Obj>& src)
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

    Obj* operator->() const { return pObject; }
    Obj& operator*() const { return *pObject; }
    operator Obj*() const { return pObject; }
    Obj* GetPtr() const { return pObject; }

    const Ptr<Obj>& operator=(Obj* psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<Obj>& operator=(Obj& src)
    {
        if (pObject)
            pObject->Release();
        pObject = &src;
        return *this;
    }
    const Ptr<Obj>& operator=(const Ptr<Obj>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    Obj* pObject;
};

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    typedef union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~static_cast<unsigned __int64>(3));
        return u.pData;
    }
    const char* ToCStr() const { return GetData()->Data; }
    operator const char*() const { return ToCStr(); }

};

class StringDH : public String
{
public:
    MemoryHeap* pHeap;
};

enum LogMessageType
{
    Log_Warning = 0x21000
};

class LogMessageId
{
public:
    LogMessageId(const LogMessageId& src) : Id(src.Id) {}
    LogMessageId(int id) : Id(id) {}

    int Id;
};

class Log : public RefCountBase<Log, 2>
{
public:
    virtual void unknown008();

    void LogWarning(const char* fmt, ...);
};

void LogDebugMessage(LogMessageId id, const char* fmt, ...);

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class Elem>
struct ArrayDataBase
{
    typedef Elem value_type;

    Elem* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;
};

template <class Elem>
struct ArrayDataDH : public ArrayDataBase<Elem>
{
    const MemoryHeap* pHeap;
};

template <class Store>
class ArrayBase
{
public:
    typename Store::value_type& operator[](unsigned __int64 index) { return Data.Data[index]; }
    unsigned __int64 GetSize() const { return Data.Size; }

    Store Data;
};

template <class Elem, int Tag, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<Elem> >
{
};

namespace Render
{
template <class Num>
struct RectData
{
    Num Left;
    Num Top;
    Num Right;
    Num Bottom;
};

template <class Num>
struct Rect : public RectData<Num>
{
    Num Width() const { return this->Right - this->Left; }
    Num Height() const { return this->Bottom - this->Top; }
};

template <class Num>
Num TwipsToPixels(Num x) { return Num((x) / Num(20.)); }
template <class Num>
Num PixelsToTwips(Num x) { return Num((x) * Num(20.)); }
template <>
inline float TwipsToPixels(float x) { return x * 0.05f; }

template <class Num>
struct Matrix2x4Data
{
    Num M[2][4];
};

template <class Num>
struct Matrix2x4 : public Matrix2x4Data<Num>
{
    inline Matrix2x4<Num>& AppendScaling(Num sx, Num sy);
    inline Matrix2x4<Num>& AppendTranslation(Num dx, Num dy);
};

template <class Num>
inline Matrix2x4<Num>& Matrix2x4<Num>::AppendScaling(Num sx, Num sy)
{
    this->M[0][0] *= sx;
    this->M[0][1] *= sx;
    this->M[0][2] *= sx;
    this->M[0][3] *= sx;
    this->M[1][0] *= sy;
    this->M[1][1] *= sy;
    this->M[1][2] *= sy;
    this->M[1][3] *= sy;
    return *this;
}

template <class Num>
inline Matrix2x4<Num>& Matrix2x4<Num>::AppendTranslation(Num dx, Num dy)
{
    this->M[0][3] += dx;
    this->M[1][3] += dy;
    return *this;
}

enum ImageUse
{
    ImageUse_Wrap = 1
};

class ImageBase : public RefCountBaseV<ImageBase, 3>
{
public:
    enum ImageType
    {
        Type_ImageBase = 0
    };

    virtual ImageType GetImageType() const;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual Rect<unsigned long> GetRect() const;
};

class Image : public ImageBase
{
public:
    unsigned char gap0010[0x18];
};

class ImageSource : public ImageBase
{
public:
};

class TreeNode
{
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

namespace Text
{
struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
{
    Ptr<Image> pImage;
    float BaseLineX;
    float BaseLineY;
    float ScreenWidth;
    float ScreenHeight;
    unsigned char gap0028[8];
    Matrix2x4<float> Matrix;
};

class DocView : public RefCountBase<DocView, 74>
{
public:
    enum
    {
        RTFlags_CompleteReformatReq = 2
    };

    void SetCompleteReformatReq() { RTFlags |= RTFlags_CompleteReformatReq; }

    unsigned char gap0010[0x13b];
    unsigned char RTFlags;
};

class StyledText
{
public:
    struct HTMLImageTagInfo : public NewOverrideBase<74>
    {
        Ptr<ImageDesc> pTextImageDesc;
        StringDH Url;
        StringDH Id;
        unsigned int Width;
        unsigned int Height;
        int VSpace;
        int HSpace;
        unsigned int ParaId;
        unsigned char Alignment;
    };

    typedef HTMLImageTagInfo value_type;
};
}
}

namespace GFx
{
class MovieImpl;
class MovieDefImpl;
class ResourceBinding;
class FileOpener;
class ImageFileHandlerRegistry;

class ResourceWeakLib
{
public:
    MemoryHeap* GetImageHeap() { return pImageHeap; }

    unsigned char gap0000[0x48];
    Ptr<MemoryHeap> pImageHeap;
};

class LoaderImpl : public RefCountBase<LoaderImpl, 2>
{
public:
    static bool IsProtocolImage(const String& url, bool* bilinear = 0, bool* sync = 0);

    ResourceWeakLib* GetWeakLib() { return pWeakResourceLib; }

    unsigned char gap0010[0x18];
    Ptr<ResourceWeakLib> pWeakResourceLib;
};

class Resource : public NewOverrideBase<2>
{
public:
    enum ResourceType
    {
        RT_None = 0,
        RT_Image,
        RT_SpriteDef = 0x84
    };

    enum ResourceUse
    {
        Use_None = 0,
        Use_Bitmap = 1
    };

    virtual ~Resource();
    virtual void unknown008();
    virtual unsigned int GetResourceTypeCode() const;
    virtual void unknown018();

    void AddRef();
    void Release();

    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xFF00) >> 8); }

    long RefCount;
    void* pLib;
};

struct ResourceBindData
{
    ResourceBindData() : pResource(0), pBinding(0) {}

    Ptr<Resource> pResource;
    ResourceBinding* pBinding;
};

class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_FileOpener = 12,
        State_ImageCreator = 14,
        State_ImageFileHandlerRegistry = 15
    };

    StateType SType;
};

class FileOpenerBase : public State
{
};

class FileOpener : public FileOpenerBase
{
};

class ImageFileHandlerRegistry : public State
{
};

class Movie
{
public:
    virtual ~Movie();
};

class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage
    };

    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = Render::ImageUse_Wrap,
        Resource::ResourceUse resourceUse = Resource::Use_Bitmap)
        : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }

    void SetStates(Log* log, FileOpener* opener, ImageFileHandlerRegistry* registry)
    {
        pFileOpener = opener;
        pLog = log;
        pIFHRegistry = registry;
    }

    CreateType Type;
    MemoryHeap* pHeap;
    unsigned int Use;
    Resource::ResourceUse RUse;
    Log* pLog;
    FileOpener* pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie* pMovie;
};

class ImageCreator : public State
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual void unknown018();
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
    virtual void unknown028();

    void* pTextureManager;
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual void unknown008();
    virtual void unknown010();
    virtual State* GetStateAddRef(State::StateType type) const;
    virtual void unknown020();

    inline Ptr<ImageCreator> GetImageCreator() const;
    Ptr<FileOpenerBase> GetFileOpener() const { return *(FileOpenerBase*)GetStateAddRef(State::State_FileOpener); }
    inline Ptr<ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const;
    Ptr<Log> GetLog() const;
};

inline Ptr<ImageCreator> StateBag::GetImageCreator() const
{
    return *(ImageCreator*)GetStateAddRef(State::State_ImageCreator);
}

inline Ptr<ImageFileHandlerRegistry> StateBag::GetImageFileHandlerRegistry() const
{
    return *(ImageFileHandlerRegistry*)GetStateAddRef(State::State_ImageFileHandlerRegistry);
}

class MovieDef : public Resource, public StateBag
{
};

class MovieDefImpl : public MovieDef
{
public:
    ResourceWeakLib* GetWeakLib() const { return pLoaderImpl->GetWeakLib(); }

    void* pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    void* pBindStates;
    void* pBindData;
};

class ImageResource : public Resource
{
public:
    Render::ImageBase* GetImage() { return pImage; }

    Render::ImageBase* pImage;
    unsigned char gap0020[0x48];
};

class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    MovieImpl* pMovieImpl;
};

class MovieImpl : public Movie
{
public:
    bool FindExportedResource(MovieDefImpl* md, ResourceBindData* data, const String& name);
    Ptr<ImageResource> GetImageResourceByLinkageId(MovieDefImpl* md, const char* linkageId);
};

template <class OwnerT>
class LogBase
{
public:
    virtual ~LogBase();
};

class ResourceId
{
public:
    unsigned int Id;
};

class InteractiveObject;
class DisplayObject;

class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;

    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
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
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual Log* GetLog() const;
    virtual void unknown268();

    Render::TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX;
    float LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth;
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase
{
public:
    virtual ~DisplayObject();

    unsigned char gap0070[0x20];
};

class InteractiveObject : public DisplayObject
{
public:
    virtual ~InteractiveObject();

    unsigned char gap0090[0x48];
};

class TextField : public InteractiveObject
{
public:
    virtual ~TextField();

    void ProcessImageTags(ArrayDH<Render::Text::StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>& imageInfoArray);
    void SetDirtyFlag();

    void* pDef;
    Ptr<Render::Text::DocView> pDocument;
    unsigned char gap00e8[0x60];
};
}
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1422982b0 (function name)
// @f4-second-body 0x1422982b0
void TextField::SetDirtyFlag()
{
    static_cast<TreeText*>(GetRenderNode())->NotifyLayoutChanged();
}

void TextField::ProcessImageTags(ArrayDH<Text::StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>& imageInfoArray)
{
    unsigned __int64 n = imageInfoArray.GetSize();

    if (n > 0)
        SetDirtyFlag();

    for (unsigned __int64 i = 0; i < n; ++i)
    {
        Text::StyledText::HTMLImageTagInfo& imgTagInfo = imageInfoArray[i];

        ResourceBindData resBindData;
        Ptr<MovieDefImpl> md = GetResourceMovieDef();
        if (md)
        {
            bool userImageProtocol = LoaderImpl::IsProtocolImage(imgTagInfo.Url);
            if (!userImageProtocol)
            {
                if (!GetMovieImpl()->FindExportedResource(md, &resBindData, imgTagInfo.Url))
                {
                    if (GetLog())
                        GetLog()->LogWarning("ProcessImageTags: can't find a resource for export name '%s'\n", imgTagInfo.Url.ToCStr());
                    continue;
                }
            }
            if (userImageProtocol || resBindData.pResource->GetResourceType() == Resource::RT_Image)
            {
                Ptr<Image> img;
                if (!userImageProtocol)
                {
                    Ptr<ImageResource> pimgRes = GetMovieImpl()->GetImageResourceByLinkageId(GetResourceMovieDef(), imgTagInfo.Url);
                    if (!pimgRes)
                    {
                        if (GetLog())
                            GetLog()->LogWarning("ProcessImageTags: can't load the image '%s'\n", imgTagInfo.Url.ToCStr());
                        continue;
                    }
                    if (pimgRes->GetImage()->GetImageType() != ImageBase::Type_ImageBase)
                        img = static_cast<Image*>(pimgRes->GetImage());
                    else
                    {
                        if (!md->GetImageCreator())
                            LogDebugMessage(Log_Warning, "ImageCreator is null in ProcessImageTags");
                        else
                        {
                            ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, Memory::GetHeapByAddress(this));
                            img = *md->GetImageCreator()->CreateImage(cinfo, static_cast<ImageSource*>(pimgRes->GetImage()));
                        }
                    }
                }
                else
                {
                    MemoryHeap* pimageHeap = md->GetWeakLib()->GetImageHeap();
                    ImageCreateInfo cinfo(ImageCreateInfo::Create_FileImage, pimageHeap, 0);
                    cinfo.SetStates(md->GetLog(), static_cast<FileOpener*>(md->GetFileOpener().GetPtr()), md->GetImageFileHandlerRegistry());
                    cinfo.pMovie = GetMovieImpl();

                    ImageCreator* pcreator = md->GetImageCreator();
                    if (pcreator)
                        img = *pcreator->LoadProtocolImage(cinfo, imgTagInfo.Url);
                    else
                        LogDebugMessage(Log_Warning, "Image resource creation failed - ImageCreator not installed");
                }
                if (!img)
                {
                    LogDebugMessage(Log_Warning, "Image '%s' wasn't created in ProcessImageTags", imgTagInfo.Url.ToCStr());
                    continue;
                }
                Rect<unsigned long> dimr = img->GetRect();
                imgTagInfo.pTextImageDesc->pImage = img;
                float origWidth = (float)dimr.Width(), origHeight = (float)dimr.Height();
                float screenWidth = 0, screenHeight = 0;
                if (imgTagInfo.Width)
                    screenWidth = float(imgTagInfo.Width);
                else
                    screenWidth = (float)PixelsToTwips(dimr.Width());

                if (imgTagInfo.Height)
                    screenHeight = float(imgTagInfo.Height);
                else
                    screenHeight = (float)PixelsToTwips(dimr.Height());

                float baseLineY = PixelsToTwips(origHeight);
                baseLineY += imgTagInfo.VSpace;
                imgTagInfo.pTextImageDesc->ScreenWidth = screenWidth;
                imgTagInfo.pTextImageDesc->ScreenHeight = screenHeight;
                imgTagInfo.pTextImageDesc->BaseLineY = TwipsToPixels(baseLineY);
                imgTagInfo.pTextImageDesc->Matrix.AppendTranslation(0, -imgTagInfo.pTextImageDesc->BaseLineY);
                imgTagInfo.pTextImageDesc->Matrix.AppendScaling(screenWidth / origWidth, screenHeight / origHeight);

                pDocument->SetCompleteReformatReq();
            }
            else if (resBindData.pResource->GetResourceType() == Resource::RT_SpriteDef)
            {
            }
        }
    }
}
}   // namespace f4m_142296640

// @f4 0x142296cb0
// Scaleform::GFx::TextField::PropagateMouseEvent   gfx_textfield.cpp:1065
namespace f4m_142296cc0 {
// permuter: matched under flags: /O2 /GS /MD /GR
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::PropagateMouseEvent (GFX_ENABLE_CSS branches)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h (Ptr, WeakPtr, WeakPtrProxy), SF_Range.h (Range)
// src: PC_PDB_2019 0x142296cc0

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned char  UInt8;
typedef signed char    SInt8;
typedef unsigned short UInt16;
typedef unsigned long  UInt32;
typedef size_t         UPInt;
typedef long long      SPInt;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { ++RefCount; }
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) { if (p.pObject) p.pObject->AddRef(); pObject = p.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    C& operator*() const { return *pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    void Clear() { if (pObject) pObject->Release(); pObject = 0; }
};

class WeakPtrProxy
{
public:
    void AddRef() { RefCount++; }
    void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
    bool IsAlive() const { return (pObject != 0); }
    RefCountNTSImpl* GetObject() const { return pObject; }
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    int              RefCount;
    RefCountNTSImpl* pObject;
};

template<class C>
class WeakPtr
{
public:
    operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    C* GetObjectThroughProxy() const
    {
        C* pobject = 0;

        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->GetRefCount() == 0)
                    pobject = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return pobject;
    }
    mutable Ptr<WeakPtrProxy> pProxy;
};

class Range
{
public:
    SPInt Index;
    UPInt Length;
    Range() : Index(0), Length(0) {}
    SPInt LastIndex() const { return Index + Length - 1; }
    SPInt FirstIndex() const { return Index; }
    bool Intersects(const Range& r) const { return (r.LastIndex() >= FirstIndex()) && (LastIndex() >= r.FirstIndex()); }
};

template<class T>
class RangeData : public Range
{
public:
    T Data;
};

template<class T>
class ArrayStub
{
public:
    T* pData;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
};

template<class T>
class RangeDataArray
{
public:
    ArrayStub<RangeData<T> > Ranges;
    UPInt Count() const { return Ranges.GetSize(); }
    RangeData<T>& operator[](UPInt position) { return Ranges.pData[position]; }
    const RangeData<T>& operator[](UPInt position) const { return Ranges.pData[position]; }
};

namespace Render {

template<class T>
class Point {
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
    Point(const Point<T>& p) : x(p.x), y(p.y) { }
};
typedef Point<float> PointF;

template <class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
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
    void TransformByInverse(Point<T>* result, const Point<T>& p) const;
};
typedef Matrix2x4<float> Matrix2F;

}

namespace GFx {

class InteractiveObject;
class TextField;
class MovieImpl;

template <unsigned bit>
bool G_IsBitSet(unsigned long value)
{
    return ((value >> bit) & 1) != 0;
}

class EventId
{
public:
    enum IdCode
    {
        Event_Invalid,
        Event_MouseMove         = 0x000008,
        Event_MouseDown         = 0x000010,
        Event_MouseUp           = 0x000020,
        Event_ReleaseOutside    = 0x001000,
        Event_RollOut           = 0x004000
    };

    UInt32              Id;
    UInt32              WcharCode;
    UInt32              KeyCode;
    union
    {
        UByte           AsciiCode;
        UInt8           ButtonId;
        unsigned        TouchID;
    };
    UInt8               RollOverCnt;
    union
    {
        SInt8           ControllerIndex;
        SInt8           MouseIndex;
        SInt8           KeyboardIndex;
    };
    UInt8               KeysState;
    SInt8               MouseWheelDelta;
};

namespace Text {

class StyledText
{
public:
    char  pad[0x40];
    UInt8 Flags;
    bool  MayHaveUrl() const { return (Flags & 1) != 0; }
};

class EditorKit
{
public:
    void OnMouseDown(float x, float y, int buttonsState);
    void OnMouseUp(float x, float y, int buttonsState);
    void OnMouseMove(float x, float y);
    char           pad[0xa0];
    unsigned short Flags;
    bool IsMouseCaptured() const { return G_IsBitSet<5>(Flags); }
};

class DocView
{
public:
    char        pad0[0x10];
    StyledText* pDocument;
    char        pad1[0xd8 - 0x18];
    EditorKit*  pEditorKit;
    bool        HasEditorKit() const    { return 0 != pEditorKit; }
    EditorKit*  GetEditorKit() const    { return pEditorKit; }
};

}

class MouseState
{
public:
    WeakPtr<InteractiveObject> TopmostEntity;
    char        pad0[0x30 - 8];
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    Render::PointF LastPosition;
    char        pad1[0x50 - 0x40];
    enum MouseButtonMask { MouseButton_Left = 1 };
    unsigned GetButtonsState() const { return CurButtonsState; }
    Render::PointF GetLastPosition() const { return LastPosition; }
    Ptr<InteractiveObject> GetTopmostEntity() const
    {
        return *const_cast<WeakPtr<InteractiveObject>* >(&TopmostEntity);
    }
};

class MovieImpl
{
public:
    char       pad0[0x21d0];
    MouseState mMouseState[1];

    const MouseState* GetMouseState(unsigned mouseIndex) const
    {
        return mouseIndex >= 1 ? 0 : &mMouseState[mouseIndex];
    }
    MouseState* GetMouseState(unsigned mouseIndex)
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }
    void ChangeMouseCursorType(unsigned mouseIndex, unsigned cursorType);
};

class ASRootStandIn
{
public:
    char       pad[0x10];
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

class AvmTextFieldBase;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

class AvmTextFieldBase : public AvmDisplayObjBase
{
public:
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22();

    virtual bool HasStyleSheet() const;
};

class TextFieldDef
{
public:
    char           pad[0x80];
    unsigned short Flags;
    bool WasStatic() const { return G_IsBitSet<12>(Flags); }
};

class DisplayObjectBase : public RefCountNTSImpl
{
public:
    virtual ~DisplayObjectBase();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual bool GetVisible() const;
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void PropagateMouseEventBase(const EventId& id);
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    void GetWorldMatrix(Render::Matrix2F* pmat) const;
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    char           pad0[0x10];
    ASRootStandIn* pASRoot;
    char           pad1[0x6d - 0x28];
    UInt8          AvmObjOffset;
    char           pad2[0xd8 - 0x6e];
};

class InteractiveObject : public DisplayObjectBase
{
public:
    void DoMouseDrag(unsigned mouseIndex);
    bool IsInPlayList() const;
    void GFx_InteractiveObject_AddToPlayList();
    void AddToPlayList() { GFx_InteractiveObject_AddToPlayList(); }
    template <class T>
    void ModifyOptimizedPlayListLocal();
};

class TextField : public InteractiveObject
{
public:
    enum LinkEvent { Link_press, Link_release, Link_rollover, Link_rollout };

    enum
    {
        Flags_Html          = 0x2,
        Flags_HandCursor    = 0x20
    };

    struct UrlZone
    {
        void* SavedFmt;
        unsigned HitCount;
        unsigned OverCount;
    };
    struct CSSHolderBase
    {
        virtual ~CSSHolderBase() {}
        virtual char HasASStyleSheet() const;
        RangeDataArray<UrlZone> UrlZones;
        struct MouseStateType
        {
            unsigned UrlZoneIndex;
            bool OverBit;
            bool HitBit;
        } MouseState[1];
    };

    virtual unsigned GetCursorType() const;
    virtual void PropagateMouseEvent(const EventId& id);

    bool IsHtml() const         { return G_IsBitSet<1>(Flags); }
    void SetHandCursor(bool v = true) { (v) ? Flags |= Flags_HandCursor : Flags &= (~Flags_HandCursor); }
    void ClearHandCursor()            { SetHandCursor(false); }
    bool IsHandCursor() const         { return G_IsBitSet<5>(Flags); }
    AvmTextFieldBase* GetAvmTextField()
    {
        return GetAvmObjImpl()->ToAvmTextFieldBase();
    }
    const AvmTextFieldBase* GetAvmTextField() const
    {
        return const_cast<TextField*>(this)->GetAvmObjImpl()->ToAvmTextFieldBase();
    }
    Text::EditorKit* GetEditorKit() const { return pDocument->GetEditorKit(); }
    bool ChangeUrlFormat(LinkEvent event, unsigned mouseIndex, const Range* purlRange = 0);
    bool HasStyleSheet() const
    {
        if (HasAvmObject())
            return GetAvmTextField()->HasStyleSheet();
        return false;
    }
    bool IsUrlUnderMouseCursor(unsigned mouseIndex, Render::PointF* pPnt = 0, Range* purlRangePos = 0);
    bool IsUrlTheSame(unsigned mouseIndex, const Range& urlRange)
{
        bool rv = true;
        if (pCSSData != nullptr)
        {
            for (unsigned i = 0, zonesNum = (unsigned)pCSSData->UrlZones.Count(); zonesNum > i; ++i)
            {
                if (pCSSData->UrlZones[i].Intersects(urlRange))
                {
                    if (pCSSData->MouseState[mouseIndex].UrlZoneIndex != i + 1)
                    {
                        rv = false;
                        break;
                    }
                }
            }
        }
        return rv;
    }

    void NotifyChanged();

    Ptr<TextFieldDef> pDef;
    Ptr<Text::DocView> pDocument;
    char            pad5[0xfc - 0xe8];
    UInt32          Flags;
    char            pad6[0x108 - 0x100];
    CSSHolderBase*  pCSSData;
};

void TextField::PropagateMouseEvent(const EventId& id)
{
    MovieImpl* proot = GetMovieImpl();
    if (!proot || pDef->WasStatic())
        return;

    if (id.Id == EventId::Event_MouseMove)
    {
        InteractiveObject::DoMouseDrag(id.MouseIndex);
    }

    Ptr<InteractiveObject> ptopMostChar = proot->GetMouseState(id.MouseIndex)->GetTopmostEntity();
    bool notifyChanged = false;

    if ((ptopMostChar != this || id.Id == EventId::Event_RollOut) &&
        HasStyleSheet() && IsHtml() && pDocument->pDocument->MayHaveUrl())
    {
        notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex) || notifyChanged;
        notifyChanged = ChangeUrlFormat(Link_rollout, id.MouseIndex) || notifyChanged;
    }

    if (ptopMostChar == this ||
        (pDocument->HasEditorKit() && GetEditorKit()->IsMouseCaptured()))
    {
        if (!GetVisible())
            return;
        switch(id.Id)
        {
        case EventId::Event_MouseDown:
            {
                if (HasStyleSheet() && IsHtml() && pDocument->pDocument->MayHaveUrl())
                {
                    const MouseState* pms = proot->GetMouseState(id.MouseIndex);

                    Range urlRange;
                    if (IsUrlUnderMouseCursor(id.MouseIndex, 0, &urlRange) &&
                        pCSSData && pCSSData->HasASStyleSheet() && (pms->GetButtonsState() & MouseState::MouseButton_Left))
                    {
                        notifyChanged = ChangeUrlFormat(Link_press, id.MouseIndex, &urlRange) || notifyChanged;
                    }
                }
                if (pDocument->HasEditorKit())
                {
                    const MouseState* __restrict pms = proot->GetMouseState(id.MouseIndex);

                    Render::PointF b;
                    Render::Matrix2F  m;
                    GetWorldMatrix(&m);

                    Render::PointF lp = pms->GetLastPosition();
                    m.TransformByInverse(&b, lp);
                    GetEditorKit()->OnMouseDown(b.x, b.y, pms->GetButtonsState());

                    if (!IsInPlayList())
                        AddToPlayList();
                    ModifyOptimizedPlayListLocal<TextField>();
                }
            }
            break;
        case EventId::Event_MouseUp:
        case EventId::Event_ReleaseOutside:
            {
                if (HasStyleSheet() && IsHtml() && pDocument->pDocument->MayHaveUrl())
                {
                    const MouseState* __restrict pms = proot->GetMouseState(id.MouseIndex);

                    Range urlRange;
                    if (IsUrlUnderMouseCursor(id.MouseIndex, 0, &urlRange) &&
                        pCSSData && pCSSData->HasASStyleSheet() && !(pms->GetButtonsState() & MouseState::MouseButton_Left))
                    {
                        notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex, &urlRange) || notifyChanged;
                    }
                    notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex) || notifyChanged;
                }
                if (pDocument->HasEditorKit())
                {
                    const MouseState* __restrict pms = proot->GetMouseState(id.MouseIndex);

                    Render::PointF b;
                    Render::Matrix2F  m;
                    GetWorldMatrix(&m);

                    Render::PointF lp = pms->GetLastPosition();
                    m.TransformByInverse(&b, lp);
                    GetEditorKit()->OnMouseUp(b.x, b.y, pms->GetButtonsState());

                    if (!IsInPlayList())
                        AddToPlayList();
                    ModifyOptimizedPlayListLocal<TextField>();
                }
            }
            break;
        case EventId::Event_MouseMove:
            {
                const MouseState* pms = proot->GetMouseState(id.MouseIndex);
                if (pDocument->HasEditorKit())
                {
                    Render::PointF b;
                    Render::Matrix2F  m;
                    GetWorldMatrix(&m);

                    Render::PointF lp = pms->GetLastPosition();
                    m.TransformByInverse(&b, lp);
                    GetEditorKit()->OnMouseMove(b.x, b.y);
                }
                if (HasStyleSheet() && IsHtml() && pDocument->pDocument->MayHaveUrl())
                {
                    Range urlRange;
                    bool urlIsUnderCursor = IsUrlUnderMouseCursor(id.MouseIndex, 0, &urlRange);

                    if (urlIsUnderCursor)
                    {
                        if (!IsUrlTheSame(id.MouseIndex, urlRange))
                        {
                            notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex) || notifyChanged;
                            notifyChanged = ChangeUrlFormat(Link_rollout, id.MouseIndex) || notifyChanged;
                        }
                        notifyChanged = ChangeUrlFormat(
                            (pms->GetButtonsState() & MouseState::MouseButton_Left) ? Link_press : Link_rollover,
                            id.MouseIndex, &urlRange) || notifyChanged;
                        SetHandCursor(true);
                    }
                    else
                    {
                        notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex) || notifyChanged;
                        notifyChanged = ChangeUrlFormat(Link_rollout, id.MouseIndex) || notifyChanged;
                        ClearHandCursor();
                    }
                    proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                }
                else
                {
                    if (IsHtml() && pDocument->pDocument->MayHaveUrl())
                    {
                        SetHandCursor(IsUrlUnderMouseCursor(id.MouseIndex));
                        proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                    }
                    else if (IsHandCursor())
                    {
                        notifyChanged = ChangeUrlFormat(Link_rollout, id.MouseIndex) || notifyChanged;
                        ClearHandCursor();
                        proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                    }
                }
            }
            break;
        default: break;
        }
    }
    if (notifyChanged)
        NotifyChanged();
    PropagateMouseEventBase(id);
}

}}
}   // namespace f4m_142296cc0

// @f4 0x142298360
// Scaleform::GFx::TextField::SetFilters   gfx_textfield.cpp:152
namespace f4m_142298370 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::SetFilters (with TextField::SetTextFilters and DocView::SetFilters inlined)
// src: PC_PDB_2019 0x142298370

extern void* DAT_142ee00a8;

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;
typedef size_t UPInt;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void AddRef();
    void Release();
};

class RefCountNTSImplCore;
void Scaleform_RefCountNTSImplCore_dtor(RefCountNTSImplCore* self);

class RefCountNTSImplCore
{
public:
    ~RefCountNTSImplCore() { Scaleform_RefCountNTSImplCore_dtor(this); }
    void* vtable;
    unsigned RefCount;
};

class RefCountBaseNTS : public RefCountNTSImplCore
{
public:
    RefCountBaseNTS() { RefCount = 1; vtable = &DAT_142ee00a8; }
    RefCountBaseNTS& operator = (const RefCountBaseNTS&) { return *this; }
};

template<class C> class Ptr
{
public:
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    operator C* () const { return pObject; }
    C* operator -> () const { return pObject; }
private:
    C* pObject;
};

namespace Render {

class Filter;
class FilterSet;
unsigned Render_FilterSet_GetFilterCount(const FilterSet* fs);

class FilterSet : public RefCountVImpl
{
public:
    unsigned GetFilterCount() const { return Render_FilterSet_GetFilterCount(this); }
    const Filter* GetFilter(UPInt index) const;
};

struct PointF
{
    float x, y;
    PointF(float ax, float ay) : x(ax), y(ay) {}
    PointF& operator = (const PointF& o) { x = o.x; y = o.y; return *this; }
    bool operator == (const PointF& o) const { return x == o.x && y == o.y; }
};

struct Color
{
    union
    {
        UInt32 Raw;
        struct { UByte Blue, Green, Red, Alpha; } Channels;
    };
    void SetRGBA(unsigned r, unsigned g, unsigned b, unsigned a)
    {
        Channels.Red = (UByte)r;
        Channels.Green = (UByte)g;
        Channels.Blue = (UByte)b;
        Channels.Alpha = (UByte)a;
    }
    bool operator == (const Color& c) const { return Raw == c.Raw; }
};

struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];

    BlurFilterParams()
        : Mode(0), Passes(1), BlurX(100), BlurY(100), Offset(0,0), Strength(1)
    {
        Colors[0].SetRGBA(0,0,0,0xFF);
        Colors[1].SetRGBA(0,0,0,0);
    }

    bool operator==(const BlurFilterParams& b) const
    {
        return (Mode == b.Mode && BlurX == b.BlurX && BlurY == b.BlurY && Passes == b.Passes);
    }

    BlurFilterParams& operator = (const BlurFilterParams& b)
    {
        Mode = b.Mode;
        Passes = b.Passes;
        BlurX = b.BlurX;
        BlurY = b.BlurY;
        float sx = b.Offset.x, sy = b.Offset.y;
        Offset.x = sx;
        Offset.y = sy;
        Strength = b.Strength;
        Colors[0] = b.Colors[0];
        Colors[1] = b.Colors[1];
        return *this;
    }

    bool EqualsAll(const BlurFilterParams& b) const;
};

namespace Text {

struct TextFilter : public RefCountBaseNTS
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    UByte            ShadowAlpha;

    TextFilter()
    {
        SetDefaultShadow();
    }

    void SetDefaultShadow();
    void LoadFilterDesc(const Filter* filter);

    bool operator==(const TextFilter& f)
    {
        return  BlurX         ==  f.BlurX &&
                BlurY         ==  f.BlurY &&
                BlurStrength  ==  f.BlurStrength &&
                ShadowParams.EqualsAll(f.ShadowParams) &&
                ShadowFlags   ==  f.ShadowFlags &&
                ShadowAlpha   ==  f.ShadowAlpha &&
                ShadowAngle   ==  f.ShadowAngle &&
                ShadowDistance==  f.ShadowDistance &&
                ShadowAngle   ==  f.ShadowAngle;
    }
};

class DocView
{
public:
    bool SetFilters(const TextFilter& f) { if ( Filter == f ) { return false; } Filter = f; return true; }
private:
    char       pad[0xe0];
    TextFilter Filter;
};

}

class TreeNode
{
public:
    virtual ~TreeNode() {}
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase() {}
    Render::TreeNode* GetRenderNode() const;
private:
    char pad[0xd0];
};

class TextField : public DisplayObjectBase
{
public:
    virtual void SetFilters(const Render::FilterSet* filters);

private:
    void SetTextFilters(const Render::Text::TextFilter& f)
    {
        if (pDocument)
        {
            if (pDocument->SetFilters(f))
                SetDirtyFlag();
        }
    }

    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    void*                                    pDef;
    Ptr<Render::Text::DocView>               pDocument;
    void*                                    pBinding;
    Ptr<Render::FilterSet>                   pFilters;
};

}

}

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x142298370
void TextField::SetFilters(const Render::FilterSet* filters)
{
    using namespace Render;
    using namespace Render::Text;
    if (!filters)
        return;

    pFilters = const_cast<FilterSet*>(filters);
    TextFilter tf;
    for (unsigned i = 0; i< filters->GetFilterCount(); i++)
    {
        const Filter* filter = filters->GetFilter(i);
        if ( filter )
            tf.LoadFilterDesc(filter);
    }

    SetTextFilters(tf);
}

}}
}   // namespace f4m_142298370

// @f4 0x142299380
// Scaleform::GFx::TextField::SetShadowStyle   gfx_textfield.cpp:2492
namespace f4m_142299390 {
namespace Scaleform {

struct AllocInfo {
    unsigned StatId;
};

class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* alloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* address, size_t size);
    virtual void Free(void* address);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment, const AllocInfo* info);
};

}  // namespace Scaleform

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

double SFstrtod(const char* string, char** end);

template <class T, int Stat>
struct AllocatorLH;

struct ArrayDefaultPolicy;

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t Capacity;

    ArrayDataBase() : Data(NULL), Size(0), Capacity(0) {}

    void Reserve(const void* owner, size_t capacity);

    void Clear()
    {
        if (Size > 0 && Capacity / 2 > 0) {
            if (Data) {
                Scaleform_Memory_pGlobalHeap->Free(Data);
                Data = NULL;
            }
            Capacity = 0;
        }
        Size = 0;
    }
};

namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point(T x, T y) : x(x), y(y) {}
};

struct Color {
    struct Components {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    };
    union {
        Components Channels;
        uint32_t Raw;
    };
};

class TreeNode {};

class TreeText : public TreeNode {
public:
    void NotifyLayoutChanged();
};

namespace Text {

struct TextFilter {
    enum { ShadowEnabled = 1 };

    uint8_t leadingFilterFields[0x38];
    Color ShadowColor;
    uint8_t interveningShadowFilterFields[4];
    uint32_t ShadowFlags;
};

class DocView {
public:
    uint8_t leadingDocumentFields[0xe0];
    TextFilter Filter;
};

}  // namespace Text
}  // namespace Render

namespace GFx {

struct ASStringNode {
    const char* Data;
    uint8_t nodeLinks[0x10];
    int32_t RefCount;

    void ReleaseNode();

    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : Node(node) { Node->AddRef(); }

    ~ASString() { Node->Release(); }

    ASString& operator=(const ASString& rhs)
    {
        rhs.Node->AddRef();
        Node->Release();
        Node = rhs.Node;
        return *this;
    }

    const char* ToCStr() const { return Node->Data; }

private:
    ASStringNode* Node;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* string);

    uint8_t leadingManagerFields[0x40];
    ASStringNode EmptyStringNode;
};

class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
};

class InteractiveObject : public DisplayObjectBase {
public:
    ASStringManager* GetStringManager() const;

protected:
    uint8_t leadingDisplayFields[0xe0];
};

class TextField : public InteractiveObject {
public:
    bool SetShadowStyle(const char* style);

private:
    typedef Render::Point<float> ShadowPoint;
    typedef ArrayDataBase<ShadowPoint, AllocatorLH<ShadowPoint, 2>, ArrayDefaultPolicy> ShadowPoints;

    struct ShadowParams {
        Render::Color ShadowColor;
        ASString Style;
        ShadowPoints Shadow;
        ShadowPoints Text;

        explicit ShadowParams(ASStringManager* manager) : Style(&manager->EmptyStringNode)
        {
            Render::Color black;
            black.Channels.Red = 0;
            black.Channels.Green = 0;
            black.Channels.Blue = 0;
            black.Channels.Alpha = 255;
            ShadowColor.Raw = black.Raw;
        }
    };

    Render::Text::DocView* pDocument;
    uint8_t shadowPrecedingFields[0x30];
    ShadowParams* pShadowParams;
};

// src: PC_PDB_2019 0x142299390
bool TextField::SetShadowStyle(const char* style)
{
    if (!pShadowParams) {
        const AllocInfo info = { 323 };
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(ShadowParams), &info);
        pShadowParams = memory ? new (memory) ShadowParams(GetStringManager()) : NULL;
        if (!pShadowParams)
            return false;
    }

    uint32_t rgb = pDocument->Filter.ShadowColor.Raw & 0xffffff;
    pShadowParams->ShadowColor.Channels.Blue = static_cast<uint8_t>(rgb);
    pShadowParams->ShadowColor.Channels.Green = static_cast<uint8_t>(rgb >> 8);
    pShadowParams->ShadowColor.Channels.Red = static_cast<uint8_t>(rgb >> 16);
    pDocument->Filter.ShadowFlags |= Render::Text::TextFilter::ShadowEnabled;

    char coordinate[24];
    for (;;) {
        pShadowParams->Shadow.Clear();
        pShadowParams->Text.Clear();

        const char* cursor = style;
        ShadowPoints* points = NULL;
        for (;;) {
            const char token = *cursor;
            if (!token)
                goto parsed;

            if (token == 'S' || token == 's') {
                points = &pShadowParams->Shadow;
                ++cursor;
            } else if (token == 'T' || token == 't') {
                points = &pShadowParams->Text;
                ++cursor;
            } else if (token == '{' && points) {
                ++cursor;
                const char* end = cursor;
                while (*end && *end != ',')
                    ++end;
                if (!*end)
                    break;

                ptrdiff_t length = end - cursor;
                if (length > 23)
                    break;
                memcpy(coordinate, cursor, length);
                coordinate[length] = '\0';
                const float x = static_cast<float>(SFstrtod(coordinate, NULL) * 20.0);

                const char* yStart = ++end;
                while (*end && *end != '}')
                    ++end;
                if (!*end)
                    break;

                length = end - yStart;
                if (length > 23)
                    break;
                memcpy(coordinate, yStart, length);
                coordinate[length] = '\0';
                cursor = end + 1;
                const float y = static_cast<float>(SFstrtod(coordinate, NULL) * 20.0);

                const size_t newSize = points->Size + 1;
                if (newSize < points->Size) {
                    if (newSize < points->Capacity / 2)
                        points->Reserve(points, newSize);
                } else if (newSize > points->Capacity) {
                    points->Reserve(points, newSize + newSize / 4);
                }
                points->Size = newSize;
                new (points->Data + (newSize - 1)) ShadowPoint(x, y);
            } else {
                break;
            }
        }
        style = pShadowParams->Style.ToCStr();
    }

parsed:
    if (*style)
        pShadowParams->Style = ASString(GetStringManager()->CreateStringNode(style));

    static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    return true;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142299390

// @f4 0x142299a40
// Scaleform::GFx::TextField::SetTextValue   gfx_textfield.cpp:591
namespace f4m_142299a50 {
// src: PC_PDB_2019 0x142299a50 (function name, parameter names, the locals translateInfo, txtFmt, paraFmt, imageInfoArray, ptextFmt and pparaFmt)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void Free(void* p);
    virtual void unknown068();
    virtual void unknown070();
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
};

// The library's global heap pointer has no name in the shared map.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Memory
{
public:
    static MemoryHeap* GetHeapByAddress(const void* ptr) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(ptr); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <int Tag>
class NewOverrideBase
{
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();

    void Release();
};

class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

template <class ParentT, int Tag>
class RefCountBaseStatImpl : public ParentT
{
public:
    virtual ~RefCountBaseStatImpl();
};

template <class OwnerT, int Tag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
{
public:
    virtual ~RefCountBase();
};

template <class OwnerT, int Tag>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Tag>
{
public:
    virtual ~RefCountBaseNTS();
};

template <class Obj>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(Obj& robj) : pObject(&robj) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    operator Obj*() const { return pObject; }
    Obj* operator->() const { return pObject; }
    Obj& operator*() const { return *pObject; }
    Obj* GetPtr() const { return pObject; }

    Obj* pObject;
};

template <class Obj>
class AutoPtr
{
public:
    Obj* operator->() const { return pObject; }
    operator Obj*() const { return pObject; }

    Obj* pObject;
};

class String
{
public:
    struct DataDesc
    {
        UPInt Size;
        volatile long RefCount;
        char Data[1];
    };

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };

    // the data pointer's low bits hold the heap type
    enum HeapType
    {
        HT_Global = 0,
        HT_Local = 1,
        HT_Dynamic = 2,
        HT_Mask = 3
    };

    typedef union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~static_cast<UPInt>(HT_Mask));
        return u.pData;
    }
    const char* ToCStr() const { return GetData()->Data; }
    operator const char*() const { return ToCStr(); }

    void operator=(const char* str);
    bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }
};

class StringLH : public String
{
public:
    void operator=(const char* str) { String::operator=(str); }
};

class StringDH : public String
{
public:
    MemoryHeap* pHeap;
};

class WStringBuffer
{
public:
    struct ReserveHeader
    {
        wchar_t* pBuffer;
        UPInt Size;

        ReserveHeader() : pBuffer(0), Size(0) {}
        ReserveHeader(wchar_t* pbuffer, UPInt size) : pBuffer(pbuffer), Size(size) {}
        ReserveHeader(const ReserveHeader& other) : pBuffer(other.pBuffer), Size(other.Size) {}
    };

    template <unsigned int Count>
    struct Reserve : public ReserveHeader
    {
        wchar_t Buffer[Count];
        Reserve() : ReserveHeader(Buffer, Count) {}
    };

    WStringBuffer(const ReserveHeader& reserve) : pText(reserve.pBuffer), Length(0), Reserved(reserve) {}
    ~WStringBuffer();

    bool Resize(UPInt size);
    const wchar_t* ToWStr() const { return (pText != 0) ? pText : L""; }
    wchar_t* GetBuffer() const { return pText; }
    void StripTrailingNewLines();

    wchar_t* pText;
    UPInt Length;
    ReserveHeader Reserved;
};

namespace UTF8Util
{
SPInt GetLength(const char* putf8str, SPInt size = -1);
UPInt DecodeString(wchar_t* pbuff, const char* putf8str, SPInt bytesLen = -1);
}

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) T; }
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i)
            Construct(pdata + i);
    }
    static void DestructArray(T* pdata, UPInt count);
};

template <int Tag>
struct AllocatorBaseGH
{
};

template <int Tag>
struct AllocatorBaseDH
{
    static void Free(void* p) { Memory::Free(p); }
};

template <class T, int Tag>
struct AllocatorGH : public AllocatorBaseGH<Tag>, public ConstructorMov<T>
{
};

template <class T, int Tag>
struct AllocatorDH : public AllocatorBaseDH<Tag>, public ConstructorMov<T>
{
};

template <class T, class Alloc, class Policy>
class ArrayDataBase
{
public:
    ~ArrayDataBase()
    {
        Alloc::DestructArray(Data, Size);
        Alloc::Free(Data);
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    Policy Pol;
};

template <class T, class Alloc, class Policy>
class ArrayData : public ArrayDataBase<T, Alloc, Policy>
{
public:
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Alloc::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

template <class T, int Tag, class Policy>
class ArrayDataDH : public ArrayDataBase<T, AllocatorDH<T, Tag>, Policy>
{
public:
    ArrayDataDH(MemoryHeap* pheap)
    {
        this->Data = 0;
        this->Size = 0;
        this->Pol.Capacity = 0;
        pHeap = pheap;
    }

    const MemoryHeap* pHeap;
};

template <class Store>
class ArrayBase
{
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}
    ArrayBase() {}
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }

    Store Data;
};

template <class T, int Tag, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, Tag, Policy> >
{
public:
    ArrayDH(MemoryHeap* pheap) : ArrayBase<ArrayDataDH<T, Tag, Policy> >(pheap) {}
};

template <class T, int Tag, class Policy>
class ArrayGH : public ArrayBase<ArrayData<T, AllocatorGH<T, Tag>, Policy> >
{
};

class Range
{
public:
    Range() : Index(0), Length(0) {}

    SPInt Index;
    UPInt Length;
};

template <class T>
class RangeData : public Range
{
public:
    RangeData() : Range() {}

    T Data;
};

template <class T>
class RangeDataArray
{
public:
    void RemoveAll() { Ranges.Resize(0); }

    ArrayGH<RangeData<T>, 2, ArrayDefaultPolicy> Ranges;
};

namespace Render
{
class Image;
class FilterSet;
class TreeNode
{
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

namespace Text
{
class StyleManagerBase
{
};

class Allocator;
class HTMLImageTagDesc;
class FontHandle;

struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
{
public:
    unsigned char gap0010[0x40];
};

class TextFormat : public NewOverrideBase<74>
{
public:
    TextFormat(MemoryHeap* pheap);
    ~TextFormat();

    TextFormat Merge(const TextFormat& fmt) const;
    TextFormat& operator=(const TextFormat& fmt);

    Allocator* pAllocator;
    unsigned int RefCount;
    StringDH FontList;
    StringDH Url;
    Ptr<HTMLImageTagDesc> pImageDesc;
    Ptr<FontHandle> pFontHandle;
    unsigned long ColorV;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
};

class ParagraphFormat : public NewOverrideBase<74>
{
public:
    ParagraphFormat()
        : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0), RightMargin(0),
          PresentMask(0)
    {
    }
    ~ParagraphFormat();

    ParagraphFormat Merge(const ParagraphFormat& fmt) const;
    ParagraphFormat& operator=(const ParagraphFormat& fmt);

    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;
};

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    struct HTMLImageTagInfo : public NewOverrideBase<74>
    {
        Ptr<ImageDesc> pTextImageDesc;
        StringDH Url;
        StringDH Id;
        unsigned int Width;
        unsigned int Height;
        int VSpace;
        int HSpace;
        unsigned int ParaId;
        unsigned char Alignment;
    };

    typedef ArrayDH<HTMLImageTagInfo, 2, ArrayDefaultPolicy> HTMLImageTagInfoArray;

    void GetText(WStringBuffer* pbuff) const;
    UPInt GetLength() const;
    bool GetTextAndParagraphFormat(const TextFormat** pptextFmt, const ParagraphFormat** ppparaFmt, UPInt pos);
    void SetDefaultTextFormat(const TextFormat* ptextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat* pparaFmt);
    bool MayHaveUrl() const { return (RTFlags & 1) != 0; }
    const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }
    const ParagraphFormat* GetDefaultParagraphFormat() const { return pDefaultParagraphFormat; }

    unsigned char gap0010[0x20];
    Ptr<ParagraphFormat> pDefaultParagraphFormat;
    Ptr<TextFormat> pDefaultTextFormat;
    unsigned char RTFlags;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void unknown008();
    virtual bool IsReadOnly() const;
};

class DocView : public RefCountBase<DocView, 74>
{
public:
    void ParseHtml(const char* phtml, UPInt htmlLen, bool condenseWhite, StyledText::HTMLImageTagInfoArray* pimageInfoArray,
                   const StyleManagerBase* pstyleMgr, const TextFormat* ptxtFmt, const ParagraphFormat* pparaFmt);
    void ParseHtml(const wchar_t* phtml, UPInt htmlLen, bool condenseWhite, StyledText::HTMLImageTagInfoArray* pimageInfoArray,
                   const StyleManagerBase* pstyleMgr, const TextFormat* ptxtFmt, const ParagraphFormat* pparaFmt);

    StyledText* GetStyledText() const { return pDocument; }
    bool HasEditorKit() const { return pEditorKit.GetPtr() != 0; }
    bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
    UPInt GetLength() const { return pDocument->GetLength(); }

    Ptr<StyledText> pDocument;
    unsigned char gap0018[0xc0];
    Ptr<EditorKitBase> pEditorKit;
};
}
}

namespace GFx
{
class ResourceBinding;

class TextFieldDef
{
public:
    enum
    {
        Flags_ReadOnly = 0x8
    };

    bool IsReadOnly() const { return (Flags & Flags_ReadOnly) != 0; }

    unsigned char gap0000[0x80];
    unsigned short Flags;
};

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    unsigned char gap0008[0x10];
    unsigned int RefCount;
};

class ASConstString
{
public:
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString() { pNode->Release(); }
};

namespace Text
{
class StyleManager : public Render::Text::StyleManagerBase
{
};

class EditorKit : public Render::Text::EditorKitBase
{
public:
    UPInt GetCursorPos() const;
    void SetCursorPos(UPInt pos, bool selectionEnd);
};
}

class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_Translator = 1
    };

    StateType SType;
};

class Translator : public State
{
public:
    enum TranslateCaps
    {
        Cap_ReceiveHtml = 0x1,
        Cap_StripTrailingNewLines = 0x2
    };

    virtual unsigned GetCaps() const;

    class TranslateInfo
    {
    public:
        TranslateInfo() : pKey(0), pResult(0), pInstanceName(0), Flags(0) {}

        const wchar_t* pKey;
        WStringBuffer* pResult;
        const char* pInstanceName;
        enum
        {
            Flag_Translated = 0x01,
            Flag_ResultHtml = 0x02,
            Flag_SourceHtml = 0x04
        };
        unsigned char Flags;
    };

    virtual void Translate(TranslateInfo* ptranslateInfo);
    virtual bool OnWordWrapping(void* pdesc);
    virtual bool OnBidirectionalText(const wchar_t* ptext, UPInt len, wchar_t* pbuf, unsigned* pmask, bool* pflag);

    bool CanReceiveHtml() const { return (GetCaps() & Cap_ReceiveHtml) != 0; }
    bool NeedStripNewLines() const { return (GetCaps() & Cap_StripTrailingNewLines) != 0; }

    unsigned int WWMode;
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual void unknown008();
    virtual void unknown010();
    virtual State* GetStateAddRef(State::StateType type) const;

    Ptr<Translator> GetTranslator() const { return *(Translator*)GetStateAddRef(State::State_Translator); }
};

class ASMovieRootBase;

class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    virtual ~Movie();

    Ptr<ASMovieRootBase> pASMovieRoot;
};

class MovieImpl : public Movie
{
};

class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    MovieImpl* pMovieImpl;
};

class AvmTextFieldBase;

class AvmDisplayObjBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
};

class AvmTextFieldBase : public AvmDisplayObjBase
{
public:
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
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
    virtual const Text::StyleManager* GetStyleSheet() const = 0;
    virtual bool HasStyleSheet() const = 0;
    virtual void NotifyChanged() = 0;
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void UpdateVariable() = 0;
};

class WeakPtrProxy;

class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    WeakPtrProxy* pWeakProxy;
};

template <class OwnerT, int Tag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
{
public:
    virtual ~RefCountBaseWeakSupport();
};

template <class OwnerT>
class LogBase
{
public:
    virtual ~LogBase();
};

class ResourceId
{
public:
    unsigned int Id;
};

class InteractiveObject;

class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;

    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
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
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();

    Render::TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AvmDisplayObjBase*>(const_cast<unsigned*>(reinterpret_cast<const unsigned*>(this)) + AvmObjOffset);
    }

    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX;
    float LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth;
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase
{
public:
    virtual ~DisplayObject();

    enum
    {
        Mask_TimelineObject = 0x01,
        Mask_InstanceBasedName = 0x02
    };

    ASString GetName() const;
    bool HasInstanceBasedName() const { return (Flags & Mask_InstanceBasedName) != 0; }
    bool IsTimelineObjectFlagSet() const { return (Flags & Mask_TimelineObject) != 0; }

    unsigned char gap0070[0x18];
    unsigned short Flags;
    unsigned char gap008a[6];
};

class InteractiveObject : public DisplayObject
{
public:
    unsigned char gap0090[0x48];
};

class TextField : public InteractiveObject
{
public:
    enum
    {
        Flags_Html = 0x2,
        Flags_NoTranslate = 0x8,
        Flags_CondenseWhite = 0x10,
        Flags_OriginalIsHtml = 0x1000,
        Flags_NeedUpdateGeomData = 0x2000,
        Flags_NeedUpdateLayout = 0x10000
    };

    struct CSSHolderBase : public NewOverrideBase<323>
    {
        virtual ~CSSHolderBase();

        struct UrlZone
        {
            UrlZone() : HitCount(0), OverCount(0) {}

            Ptr<Render::Text::StyledText> SavedFmt;
            unsigned HitCount;
            unsigned OverCount;
        };
        RangeDataArray<UrlZone> UrlZones;
        struct MouseStateType
        {
            unsigned UrlZoneIndex;
            bool OverBit;
            bool HitBit;
        } MouseState[1];
    };

    virtual ~TextField();

    bool SetTextValue(const char* pnewText, bool html, bool notifyVariable = true);

    const Text::StyleManager* GetStyleSheet() const;
    bool HasStyleSheet() const;
    bool IsReadOnly() const;
    void NotifyChanged();
    void SetDirtyFlag();
    void ClearUrlZones();
    void CollectUrlZones();
    void ProcessImageTags(Render::Text::StyledText::HTMLImageTagInfoArray& imageInfoArray);
    void GetInitialFormats(Render::Text::TextFormat* ptxtFmt, Render::Text::ParagraphFormat* pparaFmt);

    bool IsNoTranslate() const { return (Flags & Flags_NoTranslate) != 0; }
    bool IsCondenseWhite() const { return (Flags & Flags_CondenseWhite) != 0; }
    bool IsNeedUpdateLayoutFlag() const { return (Flags & Flags_NeedUpdateLayout) != 0; }
    void ClearNeedUpdateLayoutFlag() { Flags &= ~Flags_NeedUpdateLayout; }
    void SetHtml(bool v) { (v) ? Flags |= Flags_Html : Flags &= (~Flags_Html); }
    void SetOriginalHtml(bool v) { (v) ? Flags |= Flags_OriginalIsHtml : Flags &= (~Flags_OriginalIsHtml); }
    bool IsOriginalHtml() const { return (Flags & Flags_OriginalIsHtml) != 0; }
    AvmTextFieldBase* GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
    Text::EditorKit* GetEditorKit() const { return static_cast<Text::EditorKit*>(pDocument->pEditorKit.GetPtr()); }
    TextFieldDef* GetTextFieldDef() const { return pDef; }
    void SetNeedUpdateGeomData()
    {
        Flags |= Flags_NeedUpdateGeomData;
        SetDirtyFlag();
    }
    const Render::Text::TextFormat* GetDefaultTextFormat() const { return pDocument->GetStyledText()->GetDefaultTextFormat(); }
    const Render::Text::ParagraphFormat* GetDefaultParagraphFormat() const
    {
        return pDocument->GetStyledText()->GetDefaultParagraphFormat();
    }

    Ptr<TextFieldDef> pDef;
    Ptr<Render::Text::DocView> pDocument;
    ResourceBinding* pBinding;
    Ptr<Render::FilterSet> pFilters;
    unsigned int Alignment;
    unsigned long Flags;
    StringLH OriginalTextValue;
    AutoPtr<CSSHolderBase> pCSSData;
    unsigned char gap0110[0x38];
};
}
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// The two DocView::SetText overloads the game keeps as separate functions have no map name.
void Text_DocView_SetText(Render::Text::DocView* pview, const wchar_t* ptext, UPInt len);
void Text_DocView_SetText_2(Render::Text::DocView* pview, const char* ptext, UPInt len);

// src: PC_PDB_2019 0x142295270 (function name)
// @f4-second-body 0x142295270
bool TextField::HasStyleSheet() const
{
    if (HasAvmObject())
        return GetAvmTextField()->HasStyleSheet();
    return false;
}

// src: PC_PDB_2019 0x142294720 (function name)
// @f4-second-body 0x142294720
const GFx::Text::StyleManager* TextField::GetStyleSheet() const
{
    if (HasAvmObject())
        return GetAvmTextField()->GetStyleSheet();
    return NULL;
}

// src: PC_PDB_2019 0x142295830 (function name)
// @f4-second-body 0x142295830
bool TextField::IsReadOnly() const
{
    return (GetEditorKit()) ? GetEditorKit()->IsReadOnly() : GetTextFieldDef()->IsReadOnly();
}

// src: PC_PDB_2019 0x1422982b0 (function name)
// @f4-second-body 0x1422982b0
void TextField::SetDirtyFlag()
{
    static_cast<TreeText*>(GetRenderNode())->NotifyLayoutChanged();
}

// src: PC_PDB_2019 0x142295c80 (function name)
// @f4-second-body 0x142295c80
void TextField::NotifyChanged()
{
    if (HasAvmObject())
        GetAvmTextField()->NotifyChanged();
    SetDirtyFlag();
}

// ClearUrlZones has no map name: the game keeps no out-of-line copy (inlined here).
void TextField::ClearUrlZones()
{
    if (pCSSData)
    {
        memset(pCSSData->MouseState, 0, sizeof(pCSSData->MouseState));
        pCSSData->UrlZones.RemoveAll();
    }
}

bool TextField::SetTextValue(const char* pnewText, bool html, bool notifyVariable)
{
    if (OriginalTextValue == pnewText && !IsNeedUpdateLayoutFlag())
        return false;
    else
        ClearNeedUpdateLayoutFlag();

    if (HasStyleSheet())
    {
        html = true;
        SetHtml(true);
    }

    OriginalTextValue = pnewText;
    SetOriginalHtml(html);
    pnewText = OriginalTextValue.ToCStr();

    bool doNotifyChanged = false;
    bool translated = false;
    if (!IsNoTranslate())
    {
        Ptr<Translator> ptrans = GetMovieImpl()->GetTranslator();
        if (ptrans)
        {
            class TranslateInfo : public Translator::TranslateInfo
            {
            public:
                WStringBuffer::Reserve<512> Res1, Res2;
                WStringBuffer ResultBuf;
                WStringBuffer KeyBuf;

                TranslateInfo(const char* instanceName) : ResultBuf(Res1), KeyBuf(Res2)
                {
                    pResult = &ResultBuf;
                    pInstanceName = instanceName;
                }

                void SetKey(const char* pkey)
                {
                    int nchars = (int)UTF8Util::GetLength(pkey);
                    KeyBuf.Resize(nchars + 1);
                    UTF8Util::DecodeString(KeyBuf.GetBuffer(), pkey);
                    pKey = KeyBuf.GetBuffer();
                }
                void SetKey() { pKey = KeyBuf.GetBuffer(); }

                bool IsResultHtml() const { return (Flags & Flag_ResultHtml) != 0; }
                bool IsTranslated() const { return (Flags & Flag_Translated) != 0; }

                void SetKeyHtml() { Flags |= Flag_SourceHtml; }
            } translateInfo((!HasInstanceBasedName()) ? GetName().ToCStr() : "");

            if (!html || ptrans->CanReceiveHtml())
            {
                translateInfo.SetKey(pnewText);
                if (html)
                    translateInfo.SetKeyHtml();
                ptrans->Translate(&translateInfo);
            }
            else
            {
                pDocument->ParseHtml(pnewText, ~(UPInt)0, IsCondenseWhite(), NULL, GetStyleSheet(), NULL, NULL);
                pDocument->GetStyledText()->GetText(&translateInfo.KeyBuf);
                if (ptrans->NeedStripNewLines())
                    translateInfo.KeyBuf.StripTrailingNewLines();
                translateInfo.SetKey();
                ptrans->Translate(&translateInfo);
            }
            translated = translateInfo.IsTranslated();
            if (translated)
            {
                if (translateInfo.IsResultHtml())
                {
                    Render::Text::TextFormat txtFmt(Memory::GetHeapByAddress(this));
                    Render::Text::ParagraphFormat paraFmt;
                    GetInitialFormats(&txtFmt, &paraFmt);

                    if (!IsTimelineObjectFlagSet())
                    {
                        txtFmt = txtFmt.Merge(*GetDefaultTextFormat());
                        paraFmt = paraFmt.Merge(*GetDefaultParagraphFormat());
                    }

                    Render::Text::StyledText::HTMLImageTagInfoArray imageInfoArray(Memory::GetHeapByAddress(this));
                    pDocument->ParseHtml(translateInfo.ResultBuf.ToWStr(), ~(UPInt)0, IsCondenseWhite(), &imageInfoArray,
                                         GetStyleSheet(), &txtFmt, &paraFmt);
                    if (imageInfoArray.GetSize() > 0)
                    {
                        ProcessImageTags(imageInfoArray);
                    }
                }
                else
                {
                    const Render::Text::TextFormat* ptextFmt;
                    const Render::Text::ParagraphFormat* pparaFmt;
                    pDocument->GetStyledText()->GetTextAndParagraphFormat(&ptextFmt, &pparaFmt, 0);
                    pDocument->GetStyledText()->SetDefaultTextFormat(ptextFmt);
                    pDocument->GetStyledText()->SetDefaultParagraphFormat(pparaFmt);

                    // DocView::SetText(const wchar_t*, size_t): no map name
                    Text_DocView_SetText(pDocument.GetPtr(), translateInfo.ResultBuf.ToWStr(), ~(UPInt)0);
                }
                doNotifyChanged = true;
            }
        }
    }

    if (!translated)
    {
        if (html)
        {
            Render::Text::TextFormat txtFmt(Memory::GetHeapByAddress(this));
            Render::Text::ParagraphFormat paraFmt;
            GetInitialFormats(&txtFmt, &paraFmt);

            if (!IsTimelineObjectFlagSet())
            {
                txtFmt = txtFmt.Merge(*GetDefaultTextFormat());
                paraFmt = paraFmt.Merge(*GetDefaultParagraphFormat());
            }

            Render::Text::StyledText::HTMLImageTagInfoArray imageInfoArray(Memory::GetHeapByAddress(this));
            pDocument->ParseHtml(pnewText, ~(UPInt)0, IsCondenseWhite(), &imageInfoArray, GetStyleSheet(), &txtFmt, &paraFmt);
            if (imageInfoArray.GetSize() > 0)
            {
                ProcessImageTags(imageInfoArray);
            }
        }
        else
        {
            // DocView::SetText(const char*, size_t): no map name
            Text_DocView_SetText_2(pDocument.GetPtr(), pnewText, ~(UPInt)0);
        }
    }

    if (pDocument->HasEditorKit())
    {
        if (!IsReadOnly())
        {
            UPInt docLen = pDocument->GetLength();
            if (GetEditorKit()->GetCursorPos() > docLen)
                GetEditorKit()->SetCursorPos(docLen, false);
        }
    }

    if (HasStyleSheet() && pDocument->MayHaveUrl())
    {
        CollectUrlZones();
    }
    else
    {
        ClearUrlZones();
    }

    if (notifyVariable && HasAvmObject())
        GetAvmTextField()->UpdateVariable();

    if (doNotifyChanged)
        NotifyChanged();

    SetNeedUpdateGeomData();
    return true;
}
}   // namespace f4m_142299a50
