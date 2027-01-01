#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x142293190
// Scaleform::GFx::TextField::GetBounds   gfx_textfield.cpp:1347
namespace f4m_1422931a0 {
namespace Scaleform {
namespace Render {

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Matrix2x4
{
public:
    T M[2][4];
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    Rect<T> EncloseTransform(const Rect<T>& r) const
    {
        Rect<T> out;
        EncloseTransform(&out, r);
        return out;
    }
};

namespace Text {
class DocView
{
public:
    const Rect<float>& GetViewRect();
};
}
}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual void vf0();
};

class InteractiveObject : public DisplayObjectBase
{
public:
    char pad[0xe0 - 8];
};

class TextField : public InteractiveObject
{
public:
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& t) const;
    Render::Text::DocView* pDocument;
};

// src: PC_PDB_2019 0x1422931a0
Render::Rect<float> TextField::GetBounds(const Render::Matrix2x4<float>& t) const
{
    return t.EncloseTransform(pDocument->GetViewRect());
}

}
}
}   // namespace f4m_1422931a0

// @f4 0x142293460
// Scaleform::GFx::TextField::GetCursorBounds   gfx_textfield.cpp:1805
namespace f4m_142293470 {
namespace Scaleform {
namespace Render {

template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect& rc) { SetRect(rc); }

    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};

typedef Rect<float> RectF;

namespace Text {

class EditorKit;

class DocView
{
public:
    bool HasEditorKit() const { return pEditorKit != 0; }
    EditorKit* GetEditorKit() const { return pEditorKit; }
    int GetHScrollOffset();
    int GetVScrollOffset();

    unsigned char reserved[0xd8];
    EditorKit* pEditorKit;
};

} // namespace Text
} // namespace Render

bool Text_EditorKit_CalcCursorRectOnScreen(void* editorKit, unsigned __int64 charIndex,
                   Scaleform::Render::RectF* pcursorRect,
                   unsigned int* plineIndex, unsigned int* pglyphIndex,
                   bool avoidComposStr, void* plineAlignment);
unsigned int Text_DocView_GetHScrollOffset(void* docView);
unsigned int Text_DocView_GetVScrollOffset(void* docView);

namespace GFx {

class TextField
{
public:
    Scaleform::Render::RectF GetCursorBounds(unsigned __int64 cursorPos,
                                             float* phscroll, float* pvscroll);

    unsigned char reserved[0xe0];
    Scaleform::Render::Text::DocView* pDocument;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142293470
Scaleform::Render::RectF Scaleform::GFx::TextField::GetCursorBounds(
    unsigned __int64 cursorPos, float* phscroll, float* pvscroll)
{
    if (pDocument->HasEditorKit())
    {
        Scaleform::Render::Text::EditorKit* peditor = pDocument->GetEditorKit();
        Scaleform::Render::RectF newCursorRect;
        if (Text_EditorKit_CalcCursorRectOnScreen(peditor, cursorPos, &newCursorRect, 0, 0, false, 0))
        {
            if (phscroll)
                *phscroll = float(Text_DocView_GetHScrollOffset(pDocument));
            if (pvscroll)
                *pvscroll = float(Text_DocView_GetVScrollOffset(pDocument));
            return newCursorRect;
        }
    }
    if (phscroll)
        *phscroll = 0;
    if (pvscroll)
        *pvscroll = 0;
    return Scaleform::Render::RectF();
}
}   // namespace f4m_142293470

// @f4 0x142294370
// Scaleform::GFx::TextField::GetPosition   gfx_textfield.cpp:804
namespace f4m_142294380 {
namespace Scaleform {
template <class T> class Ptr;

namespace Render {
template <class T> class Matrix2x4 {
public:
    Matrix2x4()
    {
        _mm_store_ps(M[0], _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f));
        _mm_store_ps(M[1], _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
    }

    __declspec(align(16)) T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;
template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
template <class T> class Rect;
class FilterSet;
class TreeNode;
namespace ContextImpl { class Context; }
enum BlendMode : int;

class Cxform {
public:
    float M[2][4];
};
}

namespace GFx {
class Value {
public:
    class DisplayInfo {
    public:
        void SetVisible(bool visible)
        {
            Visible = visible;
            Flags |= V_visible;
        }

        void SetPosition(double x, double y, double rotation, double xScale,
                         double yScale, double alpha, double z, double xRotation,
                         double yRotation, double zScale)
        {
            Flags |= V_transform;
            Z = z;
            XRotation = xRotation;
            YRotation = yRotation;
            ZScale = zScale;
            X = x;
            Y = y;
            Rotation = rotation;
            XScale = xScale;
            YScale = yScale;
            Alpha = alpha;
        }

    private:
        enum { V_visible = 0x40, V_transform = 0x7ff & ~V_visible };
        double X, Y, Rotation, XScale, YScale, Alpha;
        double Z, XRotation, YRotation, ZScale;
        unsigned char cameraProperties[0x84];
        unsigned short Flags;
        bool Visible;
    };
};

class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const;
    virtual const Render::Matrix2F& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2F&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const Render::Rect<float>&);
    virtual void OnScale9GridChanged();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(Render::Point<float>);
    virtual Render::Point<float> GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;

    const Render::Cxform& GetCxform() const;

    struct GeomDataType {
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
            XRotation = YRotation = 0.0;
        }

        int X, Y;
        double XScale, YScale, Rotation;
        Render::Matrix2F OrigMatrix;
        double Z, ZScale, XRotation, YRotation;
    };
};

class TextField : public DisplayObjectBase {
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType*, bool);
    void GetPosition(Value::DisplayInfo* info);
};

// src: PC_PDB_2019 0x142294380
void TextField::GetPosition(Value::DisplayInfo* info)
{
    GeomDataType geom;
    UpdateAndGetGeomData(&geom, false);
    const double x = geom.X * 0.05;
    const double y = geom.Y * 0.05;
    const double rotation = geom.Rotation;
    const double xScale = geom.XScale;
    const double yScale = geom.YScale;
    const double alpha = GetCxform().M[0][3] * 100.0f;
    info->SetVisible(GetVisible());
    info->SetPosition(x, y, rotation, xScale, yScale, alpha, geom.Z,
                      geom.XRotation, geom.YRotation, geom.ZScale);
}
}
}
}   // namespace f4m_142294380

// @f4 0x1422950a0
// Scaleform::GFx::TextField::GetX   gfx_textfield.cpp:2347
namespace f4m_1422950b0 {
// src: PC_PDB_2019 0x1422950b0
extern __m128 DAT_142c68f30; // identity row 0
extern __m128 DAT_142c4c7e0; // identity row 1

namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    __m128 M0;
    __m128 M1;
    Matrix2x4() : M0(DAT_142c68f30), M1(DAT_142c4c7e0) {}
};
}
namespace GFx {

inline double TwipsToPixels(double x) { return x * 0.05; }

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;
        double XScale, YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };
};

class TextField : public DisplayObjectBase
{
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType* pgeomData, bool force = false);
    virtual double GetX() const;
};

double TextField::GetX() const
{
    GeomDataType geomData;
    const_cast<TextField*>(this)->UpdateAndGetGeomData(&geomData);
    return TwipsToPixels(double(geomData.X));
}

}
}
}   // namespace f4m_1422950b0

// @f4 0x142295140
// Scaleform::GFx::TextField::GetY   gfx_textfield.cpp:2354
namespace f4m_142295150 {
// src: PC_PDB_2019 0x142295150
extern __m128 DAT_142c68f30; // identity row 0
extern __m128 DAT_142c4c7e0; // identity row 1

namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    __m128 M0;
    __m128 M1;
    Matrix2x4() : M0(DAT_142c68f30), M1(DAT_142c4c7e0) {}
};
}
namespace GFx {

inline double TwipsToPixels(double x) { return x * 0.05; }

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;
        double XScale, YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };
};

class TextField : public DisplayObjectBase
{
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType* pgeomData, bool force = false);
    virtual double GetY() const;
};

double TextField::GetY() const
{
    GeomDataType geomData;
    const_cast<TextField*>(this)->UpdateAndGetGeomData(&geomData);
    return TwipsToPixels(double(geomData.Y));
}

}
}
}   // namespace f4m_142295150

// @f4 0x142295d80
// Scaleform::GFx::TextField::OnEventLoad   gfx_textfield.cpp:1435
namespace f4m_142295d90 {
// Matrix2x4<float> identity rows (unbound constants)
extern const __m128 DAT_142c68f30;
extern const __m128 DAT_142c4c7e0;

namespace Scaleform
{
    typedef double Double;
    typedef size_t UPInt;

    // src: Scaleform SDK (Scaleform::String: data pointer with the heap type in the low 2 bits)
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;               // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0c
        };

        UPInt GetLength() const;
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }

        UPInt HeapTypeBits;
    };

    namespace Render
    {
        // src: Scaleform SDK (Matrix2x4<T>)
        template <typename T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            void SetIdentity()
            {
                _mm_store_ps(M[0], DAT_142c68f30);
                _mm_store_ps(M[1], DAT_142c4c7e0);
            }

            T M[2][4];
        };
        typedef Matrix2x4<float> Matrix2F;

        namespace Text
        {
            // src: PC_PDB_2019 (Scaleform::Render::Text::DocView)
            class DocView
            {
            public:
                void Format();
            };
        }
    }

    namespace GFx
    {
        // src: PC_PDB_2019 (Scaleform::GFx::TextFieldDef, reduced)
        class TextFieldDef
        {
        public:
            char TextFieldDefData[0x70];
            String DefaultText;   // 70
        };

        // src: PC_PDB_2019 (Scaleform::GFx::DisplayObjectBase, reduced)
        class DisplayObjectBase
        {
        public:
            // src: Scaleform SDK (DisplayObjectBase::GeomDataType)
            struct GeomDataType
            {
                int X, Y;
                Double XScale, YScale;
                Double Rotation;
                Render::Matrix2F OrigMatrix;
                Double Z;
                Double ZScale;
                Double XRotation;
                Double YRotation;

                GeomDataType()
                {
                    X = Y = 0;
                    XScale = YScale = 100;
                    Rotation = 0;
                    Z = 0;
                    ZScale = 100;
                    XRotation = YRotation = 0;
                }
            };

            virtual ~DisplayObjectBase();

            char DisplayObjectBaseData[0x48];
            GeomDataType* pGeomData;   // 50
        };

        // src: PC_PDB_2019 (Scaleform::GFx::InteractiveObject, reduced)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            virtual void OnEventLoad();

            char InteractiveObjectData[0x80];
        };

        // src: PC_PDB_2019 (Scaleform::GFx::TextField, reduced)
        class TextField : public InteractiveObject
        {
        public:
            enum
            {
                Flags_Html = 0x2
            };

            virtual void OnEventLoad();

            bool SetTextValue(const char* pnewText, bool html, bool notifyVariable = false);
            GeomDataType& UpdateAndGetGeomData(GeomDataType* pgeomData, bool force);
            bool IsHtml() const { return (Flags & Flags_Html) != 0; }

            TextFieldDef* pDef;                 // d8
            Render::Text::DocView* pDocument;   // e0
            char TextFieldData[0x14];
            unsigned Flags;                     // fc
        };

        // src: PC_PDB_2019 0x142295d90
        void TextField::OnEventLoad()
        {
            // The text is set here rather than in the constructor: the instance name is not known before.
            if (pDef->DefaultText.GetLength() > 0)
                SetTextValue(pDef->DefaultText.ToCStr(), IsHtml());
            else
                SetTextValue("", IsHtml());
            pDocument->Format();

            InteractiveObject::OnEventLoad();

            if (!pGeomData)
            {
                GeomDataType geomData;
                UpdateAndGetGeomData(&geomData, true);
            }
        }
    }
}
}   // namespace f4m_142295d90

// @f4 0x142299820
// Scaleform::GFx::TextField::SetText   gfx_textfield.cpp:2443
namespace f4m_142299830 {
// Scaleform stand-in declarations (not in include/ yet). Layouts match PC_PDB_2019
// and the Scaleform::MemoryHeapPT vftable at 0x142eb9a40.

namespace Scaleform
{
typedef size_t      UPInt;
typedef __int64     SInt64;

struct MemoryHeap_AllocInfo;

class MemoryHeap;

// Root heap pointer (initialized at run time by CreateRootHeapMH).
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform::MemoryHeap virtual table layout: Free at slot 12 (0x60), AllocAutoHeap at slot 14 (0x70).
class MemoryHeap
{
public:
    virtual void            slot00();
    virtual void            slot01();
    virtual void            slot02();
    virtual void            slot03();
    virtual void            slot04();
    virtual void            slot05();
    virtual void            slot06();
    virtual void            slot07();
    virtual void            slot08();
    virtual void            slot09();
    virtual void            slot10();
    virtual void            slot11();
    virtual void            Free(void* ptr);
    virtual void*           LookupAndDispatchGlobal(void* heapPtr, UPInt size, UPInt align);
    virtual void*           AllocAutoHeap(const void* ownerAddr, UPInt size, const MemoryHeap_AllocInfo* pallocInfo);
};

UPInt SFwcslen(const wchar_t* str);

namespace UTF8Util
{
    void EncodeString(char* pdest, const wchar_t* pcharStr, SInt64 length = -1);
}

namespace GFx
{
class TextFieldDef;
class ResourceBinding;

// Base class of TextField (0xD8 bytes in PC_PDB_2019).
class InteractiveObject
{
public:
    virtual ~InteractiveObject();
    unsigned char           unk08[0xD0];
};

// Display-list text field (0x148 bytes in PC_PDB_2019).
class TextField : public InteractiveObject
{
public:
    // src: PC_PDB_2019 0x142299830
    void                    SetText(const wchar_t* pnewText, bool reqHtml);
    bool                    SetTextValue(const char* ptext, bool reqHtml, bool fontChanged = true);

    enum FlagConstants
    {
        Flags_HTML          = 0x00000002
    };

    TextFieldDef*           pDef;                  // 0xD8  Ptr<TextFieldDef>
    void*                   pDocument;             // 0xE0  Ptr<Render::Text::DocView>
    ResourceBinding*        pBinding;              // 0xE8
    void*                   pFilters;              // 0xF0  Ptr<Render::FilterSet>
    int                     Alignment;             // 0xF8  TextFieldDef::alignment
    unsigned long           Flags;                 // 0xFC
    void*                   OriginalTextValue;     // 0x100 StringLH
    void*                   pCSSData[2];           // 0x108 AutoPtr<CSSHolderBase>
    void*                   pShadow;               // 0x118
    void*                   pImageDescAssoc;       // 0x120
    unsigned int            FocusedControllerIdx;  // 0x128
    unsigned int            unk12C;
    void*                   TextDocListener[3];    // 0x130
};

// src: PC_PDB_2019 0x142299830
void TextField::SetText(const wchar_t* pnewText, bool reqHtml)
{
    // Q14: extracting the HTML bit into a bool local produces the shr/and/test sequence and single store.
    const bool isHtml = (Flags & Flags_HTML) != 0;
    if (reqHtml)
    {
        if (!isHtml)
            Flags |= Flags_HTML;
    }
    else
    {
        if (isHtml)
            Flags &= ~Flags_HTML;
    }

    // Q14: routing reqHtml through an indexed local keeps the compiler from reserving home slot 3 under /GS
    // while folding back into r14b, matching the game's [rsp+0x18]/[rsp+0x20] home-slot saves and epilogue.
    bool htmlArg;
    (&htmlArg)[0] = reqHtml;

    UPInt textLen = SFwcslen(pnewText);
    UPInt buffLen = textLen * 3 + 1;
    char stackBuff[512];
    char* pbuff;
    if (buffLen <= sizeof(stackBuff))
        pbuff = stackBuff;
    else
        pbuff = (char*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, buffLen, 0);

    UTF8Util::EncodeString(pbuff, pnewText);
    SetTextValue(pbuff, htmlArg);

    if (textLen >= sizeof(stackBuff))
        Scaleform_Memory_pGlobalHeap->Free(pbuff);
}
}
}
}   // namespace f4m_142299830

// @f4 0x14229a350
// Scaleform::GFx::TextField::SetWidth   gfx_textfield.cpp:2361
namespace f4m_14229a360 {
namespace Scaleform {

namespace GFx { class TextField; }

namespace Render {

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

class TreeNode {};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

namespace Text {

class DocView
{
public:
    enum UseType { UseExternally = 1 };
    const Rect<float>& GetViewRect();
protected:
    void SetViewRect(const Rect<float>& rect, UseType where);
    friend class GFx::TextField;
};

}

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual void vf0();
    Render::TreeNode* GetRenderNode() const;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    char pad[0xe0 - 8];
};

class TextField : public InteractiveObject
{
public:
    virtual void SetWidth(double width);

    Render::Text::DocView* pDocument;       // 0xe0
    char pad[0xfc - 0xe8];
    unsigned long Flags;                    // 0xfc
};

// src: PC_PDB_2019 0x14229a360
void TextField::SetWidth(double width)
{
    const Render::Rect<float>& cur = pDocument->GetViewRect();
    float top = cur.y1;
    float left = cur.x1;
    float bottom = cur.y2;
    Render::Rect<float> viewRect;
    viewRect.y1 = top;
    viewRect.x1 = left;
    viewRect.y2 = bottom;
    viewRect.x2 = left + (float)(width * 20.0);
    pDocument->SetViewRect(viewRect, Render::Text::DocView::UseExternally);
    Flags |= 0x2000;
    ((Render::TreeText*)GetRenderNode())->NotifyLayoutChanged();
}

}
}
}   // namespace f4m_14229a360

