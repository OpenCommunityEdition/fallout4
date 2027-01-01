#include "f4_common.h"
#include <math.h>
#include <new>
#include <string.h>
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1421e48c0
// Scaleform::GFx::DisplayObjectBase::ConcatenateCxform   gfx_displayobject.cpp:473
namespace f4m_1421e48d0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        // src: PC_PDB_2019 (Scaleform::Render::Cxform: a 2x4 colour transform, multiply row then add row)
        class __declspec(align(16)) Cxform
        {
        public:
            void Prepend(const Cxform& cx);

            float M[2][4];
        };

        namespace ContextImpl
        {
            // src: Scaleform SDK (ContextImpl::EntryData, reduced)
            class EntryData
            {
            };

            // src: Scaleform SDK (ContextImpl::SnapshotPage, reduced: the entries' data pointers of the snapshot)
            struct SnapshotPage
            {
                char unk00[0x28];
                EntryData* pData[1];    // 28
            };

            // src: Scaleform SDK (ContextImpl::EntryPage, reduced: 4 KB aligned page of 0x38-byte entries)
            struct EntryPage
            {
                enum { PageSize = 0x1000 };

                char unk00[0x20];
                SnapshotPage* pSnapshotPage;    // 20
                char unk28[0x38 - 0x28];
            };

            // src: Scaleform SDK (ContextImpl::Entry, reduced)
            class Entry
            {
            public:
                EntryPage* GetEntryPage() const
                {
                    return (EntryPage*)((UPInt)this & ~(UPInt)(EntryPage::PageSize - 1));
                }
                unsigned GetEntryIndex() const
                {
                    return (unsigned)(this - (const Entry*)(GetEntryPage() + 1));
                }
                const EntryData* GetDisplayDataBase() const
                {
                    return GetEntryPage()->pSnapshotPage->pData[GetEntryIndex()];
                }

            protected:
                EntryData* getWritableData(unsigned changeBits);

                char unk00[0x38];
            };
        }

        // src: Scaleform SDK (Render::Change_CxForm)
        enum { Change_CxForm = 0x2 };

        // src: PC_PDB_2019 (Scaleform::Render::TreeNode)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: Scaleform SDK (TreeNode::NodeData, reduced)
            struct NodeData : public ContextImpl::EntryData
            {
                char unk00[0x50];
                Cxform Cx;      // 50
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
            NodeData* GetWritableData(unsigned changeBits) { return (NodeData*)getWritableData(changeBits); }

            const Cxform& GetCxform() const { return GetDisplayData()->Cx; }
            void SetCxform(const Cxform& cx) { GetWritableData(Change_CxForm)->Cx = cx; }
        };
    }

}

// Scaleform::Render::Cxform::Identity
extern const Scaleform::Render::Cxform Render_Cxform_Identity;

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 (Scaleform::GFx::DisplayObjectBase, reduced to the fields used here)
        class DisplayObjectBase
        {
        public:
            Render::TreeNode* GetRenderNode() const;

            Render::Cxform GetCxform() const
            {
                return pRenNode ? pRenNode->GetCxform() : Render_Cxform_Identity;
            }
            void SetCxform(const Render::Cxform& cx) { GetRenderNode()->SetCxform(cx); }

            void ConcatenateCxform(const Render::Cxform& cx);

            char unk00[0x48];
            Render::TreeNode* pRenNode;     // 48
        };

        // src: PC_PDB_2019 0x1421e48d0
        void DisplayObjectBase::ConcatenateCxform(const Render::Cxform& cx)
        {
            Render::Cxform cxform = GetCxform();
            cxform.Prepend(cx);
            SetCxform(cxform);
        }
    }
}
}   // namespace f4m_1421e48d0

// @f4 0x1421e57e0
// Scaleform::GFx::DisplayObjectBase::GetBoundsIn3D   gfx_displayobject.cpp:1354
namespace f4m_1421e57f0 {
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
    T x, y;
    Point() {}
    Point(const Point& p) : x(p.x), y(p.y) {}
    Point& operator=(const Point& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};
template <class T> class Point3 {
public:
    T x, y, z;
    Point3(T x_, T y_, T z_) : x(x_), y(y_), z(z_) {}
};
template <class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template <class T> class Rect : public RectData<T> {
public:
    Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
    Rect(T x, T y, T width, T height) {
        this->x1 = x;
        this->y1 = y;
        this->x2 = x + width;
        this->y2 = y + height;
    }
};
template <class T> class Matrix2x4;
}
}

extern const Scaleform::Render::Matrix2x4<float> Render_Matrix2x4_Identity;

namespace Scaleform {
namespace GFx {
struct DisplayMethods;
class DisplayObjectBase {
public:
    const DisplayMethods* methods;
    unsigned char weakSupportState[16];
    const void* logVTable;
    void* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    DisplayObjectBase* pParent;

    Render::Rect<float> GetBoundsIn3D() const;
    Render::Point<float> Local3DToGlobal(const Render::Point3<float>&) const;
    Render::Point<float> GlobalToLocal(const Render::Point<float>&) const;
};
struct DisplayMethods {
    void* beforeGetBounds[61];
    Render::Rect<float> (DisplayObjectBase::*GetBounds)(const Render::Matrix2x4<float>&) const;
};

// src: PC_PDB_2019 0x1421e57f0
Render::Rect<float> DisplayObjectBase::GetBoundsIn3D() const
{
    const Render::Rect<float>& r = (this->*methods->GetBounds)(Render_Matrix2x4_Identity);
    const Render::Point<float>& global1 = Local3DToGlobal(Render::Point3<float>(r.x1, r.y1, 0));
    const Render::Point<float>& global2 = Local3DToGlobal(Render::Point3<float>(r.x2, r.y2, 0));
    Render::Point<float> p1, p2;
    if (pParent) {
        p1 = pParent->GlobalToLocal(global1);
        p2 = pParent->GlobalToLocal(global2);
    } else {
        p1.y = global1.y;
        p1.x = global1.x;
        p2.y = global2.y;
        p2.x = global2.x;
    }
    return Render::Rect<float>(p1.x, p1.y, p2.x - p1.x, p2.y - p1.y);
}
}
}



}   // namespace f4m_1421e57f0

// @f4 0x1421e5c70
// Scaleform::GFx::DisplayObjectBase::GetHeight   gfx_displayobject.cpp:1343
namespace f4m_1421e5c80 {
extern const double DAT_142c68000;
extern const double DAT_142d46b20;

namespace Scaleform {
namespace Render {
template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    Rect& operator=(const Rect& other) {
        this->x1 = other.x1;
        this->y1 = other.y1;
        this->x2 = other.x2;
        this->y2 = other.y2;
        return *this;
    }
    T Height() const { return this->y2 - this->y1; }
};
template<class T> class Matrix2x4;

namespace ContextImpl {
struct Entry {
    Entry* prev;
    Entry* next;
    void* native;
    void* renderer;
    Entry* parent;
    Entry* propagatePrev;
    Entry* propagateNext;
};
struct EntryData {
    virtual ~EntryData();
    unsigned short type;
    unsigned short flags;
};
struct EntryPage;
struct SnapshotPage {
    SnapshotPage* prev;
    SnapshotPage* next;
    EntryPage* entryPage;
    SnapshotPage* olderSnapshotPage;
    SnapshotPage* newerSnapshotPage;
    EntryData* data[72];
};
struct EntryPage {
    EntryPage* prev;
    EntryPage* next;
    unsigned useCount;
    void* snapshot;
    SnapshotPage* snapshotPage;
    SnapshotPage* displaySnapshotPage;
    SnapshotPage* tempPage;
    Entry entries[72];
};
}
class TreeNode : public ContextImpl::Entry {
public:
    bool Has3D() const {
        using namespace ContextImpl;
        const EntryPage* page = reinterpret_cast<const EntryPage*>(
            reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
        unsigned index = static_cast<unsigned>(static_cast<const Entry*>(this) - page->entries);
        return ((page->snapshotPage->data[index]->flags >> 9) & 1) != 0;
    }
};
}
namespace GFx {
class DisplayObjectBase {
public:
    virtual double GetHeight() const;
    Render::Rect<float> GetBoundsIn3D() const;
    unsigned char weakSupportState[16];
    const void* logVTable;
    void* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    DisplayObjectBase* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
};

struct DisplayMethods {
    void* beforeGetMatrix[2];
    const Render::Matrix2x4<float>& (DisplayObjectBase::*GetMatrix)() const;
    void* beforeGetBounds[58];
    Render::Rect<float> (DisplayObjectBase::*GetBounds)(
        const Render::Matrix2x4<float>&) const;
};

static_assert(sizeof(Render::Rect<float>) == 16, "Unexpected rectangle layout");
static_assert(sizeof(Render::ContextImpl::Entry) == 56, "Unexpected entry stride");

// src: PC_PDB_2019 0x1421e5c80
double DisplayObjectBase::GetHeight() const
{
    Render::Rect<float> bounds;
    if (pRenNode && pRenNode->Has3D()) {
        bounds = GetBoundsIn3D();
    } else {
        const DisplayMethods* methods = *reinterpret_cast<const DisplayMethods* const*>(this);
        bounds = (this->*methods->GetBounds)((this->*methods->GetMatrix)());
    }
    return floor(double(bounds.Height()) + DAT_142c68000) * DAT_142d46b20;
}
}
}
}   // namespace f4m_1421e5c80

// @f4 0x1421e6810
// Scaleform::GFx::DisplayObjectBase::GetWidth   gfx_displayobject.cpp:1332
namespace f4m_1421e6820 {
extern const double DAT_142c68000;
extern const double DAT_142d46b20;

namespace Scaleform {
namespace Render {
template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    Rect& operator=(const Rect& other) {
        this->x1 = other.x1;
        this->y1 = other.y1;
        this->x2 = other.x2;
        this->y2 = other.y2;
        return *this;
    }
    T Width() const { return this->x2 - this->x1; }
};
template<class T> class Matrix2x4;

namespace ContextImpl {
struct Entry {
    Entry* prev;
    Entry* next;
    void* native;
    void* renderer;
    Entry* parent;
    Entry* propagatePrev;
    Entry* propagateNext;
};
struct EntryData {
    virtual ~EntryData();
    unsigned short type;
    unsigned short flags;
};
struct EntryPage;
struct SnapshotPage {
    SnapshotPage* prev;
    SnapshotPage* next;
    EntryPage* entryPage;
    SnapshotPage* olderSnapshotPage;
    SnapshotPage* newerSnapshotPage;
    EntryData* data[72];
};
struct EntryPage {
    EntryPage* prev;
    EntryPage* next;
    unsigned useCount;
    void* snapshot;
    SnapshotPage* snapshotPage;
    SnapshotPage* displaySnapshotPage;
    SnapshotPage* tempPage;
    Entry entries[72];
};
}
class TreeNode : public ContextImpl::Entry {
public:
    bool Has3D() const {
        using namespace ContextImpl;
        const EntryPage* page = reinterpret_cast<const EntryPage*>(
            reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
        unsigned index = static_cast<unsigned>(static_cast<const Entry*>(this) - page->entries);
        return ((page->snapshotPage->data[index]->flags >> 9) & 1) != 0;
    }
};
}
namespace GFx {
class DisplayObjectBase {
public:
    virtual double GetWidth() const;
    Render::Rect<float> GetBoundsIn3D() const;
    unsigned char weakSupportState[16];
    const void* logVTable;
    void* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    DisplayObjectBase* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
};

struct DisplayMethods {
    void* beforeGetMatrix[2];
    const Render::Matrix2x4<float>& (DisplayObjectBase::*GetMatrix)() const;
    void* beforeGetBounds[58];
    Render::Rect<float> (DisplayObjectBase::*GetBounds)(
        const Render::Matrix2x4<float>&) const;
};

static_assert(sizeof(Render::Rect<float>) == 16, "Unexpected rectangle layout");
static_assert(sizeof(Render::ContextImpl::Entry) == 56, "Unexpected entry stride");

// src: PC_PDB_2019 0x1421e6820
double DisplayObjectBase::GetWidth() const
{
    Render::Rect<float> bounds;
    if (pRenNode && pRenNode->Has3D()) {
        bounds = GetBoundsIn3D();
    } else {
        const DisplayMethods* methods = *reinterpret_cast<const DisplayMethods* const*>(this);
        bounds = (this->*methods->GetBounds)((this->*methods->GetMatrix)());
    }
    return floor(double(bounds.Width()) + DAT_142c68000) * DAT_142d46b20;
}
}
}



}   // namespace f4m_1421e6820

// @f4 0x1421e73b0
// Scaleform::GFx::DisplayObjectBase::Local3DToGlobal   gfx_displayobject.cpp:676
namespace f4m_1421e73c0 {
// src: PC_PDB_2019 0x1421e73c0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
// src: PDB 1.10.155 (class, the non-threadsafe reference count core: the count at 0x8)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;
};

// src: PDB 1.10.155 (class, the non-threadsafe reference count base: AddRef inline, Release out of line)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

// src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

// src: PDB 1.10.155 (class, the reference count base)
class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, the reference count base with a weak proxy pointer at 0x10)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
template <class ParentT, int Tag>
class RefCountBaseStatImpl : public ParentT
{
public:
    virtual ~RefCountBaseStatImpl();
};

// src: PDB 1.10.155 (class template, the weak-supporting reference counted base)
template <class OwnerT, int Tag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
{
public:
    virtual ~RefCountBaseWeakSupport();
};

// src: PDB 1.10.155 (class template, the reference counted base)
template <class OwnerT, int Tag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
{
public:
    virtual ~RefCountBase();
};

// src: PDB 1.10.155 (class template, the smart pointer)
template <class ObjT>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(ObjT* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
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

    ObjT* GetPtr() const { return pObject; }
    operator ObjT*() const { return pObject; }
    ObjT* operator->() const { return pObject; }

    ObjT* pObject;
};

// src: PDB 1.10.155 (class, the base of classes that only overload operator new)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (struct template, the list node base: the two link unions, not used here)
template <class T>
struct ListNode
{
    unsigned char unknown000[0x10];
};

namespace Render
{
// src: PDB 1.10.155 (class template, the 2D point)
template <class T>
class Point
{
public:
    Point() {}
    Point(T x2, T y2) { SetPoint(x2, y2); }
    Point(const Point& pt) { SetPoint(pt); }

    void SetPoint(T x2, T y2)
    {
        x = x2;
        y = y2;
    }

    void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

    const Point& operator=(const Point& pt)
    {
        SetPoint(pt);
        return *this;
    }

    T x;
    T y;
};

// src: PDB 1.10.155 (class template, the rectangle data: its four edges)
template <class T>
class RectData
{
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

// src: PDB 1.10.155 (class template, the rectangle over its data: the null test)
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    Rect() {}

    bool IsNull() const { return (x2 == x1) && (y2 == y1); }
};

// src: PDB 1.10.155 (class template, the 3D point)
template <class T>
class Point3
{
public:
    // The library declares the point's constructors and helpers force-inline.
    __forceinline Point3() {}
    __forceinline Point3(T x2, T y2, T z2) { SetPoint(x2, y2, z2); }
    __forceinline Point3(const Point3& pt) { SetPoint(pt); }

    __forceinline void SetPoint(T x2, T y2, T z2)
    {
        x = x2;
        y = y2;
        z = z2;
    }

    __forceinline void SetPoint(const Point3& pt) { SetPoint(pt.x, pt.y, pt.z); }

    __forceinline Point3& Div(T x2, T y2, T z2)
    {
        x /= x2;
        y /= y2;
        z /= z2;
        return *this;
    }

    __forceinline Point3& Div(T val) { return Div(val, val, val); }

    __forceinline const Point3& operator/=(T val) { return Div(val); }

    T x;
    T y;
    T z;
};

// src: PDB 1.10.155 (class, the hardware viewport)
class Viewport
{
public:
    Viewport()
    {
        BufferWidth = 0;
        BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = 0;
    }

    // From the -1..1 range to pixels across the viewport (y grows downwards).
    static float scaleX(int, int width, float x) { return width * (x + 1) / 2.f; }
    static float scaleY(int, int height, float y) { return height * (-y + 1) / 2.f; }

    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned int Flags;
};

// Twenty twips to the pixel.
template <class T>
T PixelsToTwips(T x)
{
    return T(x * T(20.));
}

// src: PDB 1.10.155 (class template, the matrix data base: 16-byte aligned for float)
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <>
class Matrix2x4Data<float>
{
public:
    __declspec(align(16)) float M[2][4];
};

// src: PDB 1.10.155 (class template, the 2x4 matrix: copy, Prepend, Transform)
template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;

    Matrix2x4() { SetIdentity(); }

    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    const Matrix2x4& operator=(const Matrix2x4& m)
    {
        SetMatrix(m);
        return *this;
    }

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

    // Concatenates m before this matrix: when transforming points m acts first.
    Matrix2x4& Prepend(const Matrix2x4& m);

    const Matrix2x4& operator*=(const Matrix2x4& m) { return Prepend(m); }

    friend const Point<T> operator*(const Matrix2x4& m, const Point<T>& pt) { return m.Transform(pt); }

    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }

    Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }
};

template <class T>
Matrix2x4<T>& Matrix2x4<T>::Prepend(const Matrix2x4& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}

// src: PDB 1.10.155 (class template, the 3x4 matrix data base: 16-byte aligned for float)
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

// src: PDB 1.10.155 (class template, the 3x4 matrix: identity, copy, Prepend)
template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    Matrix3x4() { SetIdentity(); }
    Matrix3x4(const Matrix3x4& mat) { *this = mat; }

    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }

    const Matrix3x4& operator=(const Matrix3x4& m)
    {
        Set(m);
        return *this;
    }

    void MultiplyMatrix(const Matrix3x4& m1, const Matrix3x4& m2);

    // m acts first, then this matrix.
    void Prepend(const Matrix3x4& matrixA)
    {
        Matrix3x4 matrixThis = *this;
        MultiplyMatrix(matrixThis, matrixA);
    }

    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }

    void Clear() { memset(M, 0, sizeof(M)); }
};

// src: PDB 1.10.155 (class template, the 4x4 matrix data base: 16-byte aligned for float)
template <class T>
class Matrix4x4Data
{
public:
    T M[4][4];
};

template <>
class Matrix4x4Data<float>
{
public:
    __declspec(align(16)) float M[4][4];
};

// src: PDB 1.10.155 (class template, the 4x4 matrix: identity, product with a 3x4 matrix, homogeneous transform)
template <class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    enum NoInitType { NoInit };

    Matrix4x4() { SetIdentity(); }
    Matrix4x4(NoInitType) {}

    void SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }

    void Clear() { memset(M, 0, sizeof(M)); }

    void MultiplyMatrix(const Matrix4x4& m1, const Matrix3x4<T>& m2);

    // The point through the matrix, divided by the W component.
    Point3<T> TransformHomogeneous(const Point3<T>& p) const
    {
        Point3<T> result(
            M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3],
            M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3],
            M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]);
        float w = M[3][0] * p.x + M[3][1] * p.y + M[3][2] * p.z + M[3][3];
        result /= w;
        return result;
    }
};

template <class T>
inline const Matrix4x4<T> operator*(const Matrix4x4<T>& m1, const Matrix3x4<T>& m2)
{
    Matrix4x4<T> outMat(Matrix4x4<T>::NoInit);
    outMat.MultiplyMatrix(m1, m2);
    return outMat;
}

// src: PDB 1.10.155 (class, the context entry data base: the type and the flags at 0x8 and 0xa)
class EntryData
{
public:
    virtual ~EntryData();

    unsigned short Type;
    unsigned short Flags;
};

// src: PDB 1.10.155 (class, the render context: its entry paging types)
class ContextImpl
{
public:
    class Entry;
    struct EntryPage;
    struct SnapshotPage;
    class Snapshot;

    // src: PDB 1.10.155 (struct, the common part of an entry page)
    struct EntryPageBase : public Scaleform::ListNode<EntryPageBase>
    {
        unsigned int UseCount;
        Snapshot* pSnapshot;
        SnapshotPage* pSnapshotPage;
        SnapshotPage* pDisplaySnapshotPage;
        SnapshotPage* pTempPage;
    };

    // src: PDB 1.10.155 (class, the render tree entry: 0x38 bytes)
    class Entry
    {
    public:
        inline const EntryData* GetReadOnlyDataBase() const;

        unsigned char unknown000[0x38];
    };

    // src: PDB 1.10.155 (struct, a page of 72 entries)
    struct EntryPage : public EntryPageBase
    {
        Entry Entries[72];
    };

    // src: PDB 1.10.155 (struct, the page of data pointers that belongs to an entry page)
    struct SnapshotPage : public Scaleform::ListNode<SnapshotPage>
    {
        EntryPage* pEntryPage;
        SnapshotPage* pOlderSnapshotPage;
        SnapshotPage* pNewerSnapshotPage;
        EntryData* pData[72];
    };

    // src: PDB 1.10.155 (class, an entry located by its page and index)
    class EntryRef
    {
    public:
        EntryRef(const Entry* pentry)
        {
            pPage = (EntryPage*)(((unsigned __int64)pentry) & ~(unsigned __int64)(0x1000 - 1));
            Index = unsigned(pentry - &pPage->Entries[0]);
        }

        EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }

        EntryPage* pPage;
        unsigned int Index;
    };
};

const EntryData* ContextImpl::Entry::GetReadOnlyDataBase() const
{
    return ContextImpl::EntryRef(this).GetData();
}

// src: PDB 1.10.155 (class, the render tree node: only the 3D flag test is used)
class TreeNode : public ContextImpl::Entry
{
public:
    enum { NF_3D = 0x200 };

    // src: PDB 1.10.155 (class, the node data: the flags come from the entry data base)
    class NodeData : public EntryData
    {
    public:
        bool Is3D() const { return (Flags & NF_3D) != 0; }

        Matrix3x4<float> M34;
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetReadOnlyDataBase(); }
    bool Is3D() const { return GetReadOnlyData()->Is3D(); }
};
}

namespace GFx
{
class ASMovieRootBase;
class MovieImpl;
class InteractiveObject;

// src: PDB 1.10.155 (class, the viewport of a movie: the hardware viewport with a scale and an aspect ratio)
class Viewport : public Render::Viewport
{
public:
    Viewport() { Scale = AspectRatio = 1.0f; }

    float Scale;
    float AspectRatio;
};

// src: PDB 1.10.155 (class, the resource identifier)
class ResourceId
{
public:
    unsigned long Id;
};

// src: PDB 1.10.155 (class, the script root base: the movie at 0x10)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    // The library declares this accessor force-inline.
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    MovieImpl* pMovieImpl;
};

// src: PDB 1.10.155 (class template, the log base: the log interface pointer slot)
template <class OwnerT>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (class, the display object base: the parent at 0x38, the render node at 0x48; virtual slots by offset)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;

    virtual ~DisplayObjectBase();
    virtual void unknown008();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void unknown018();
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void unknown028();
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>* m, bool bInherit) const;
    virtual void unknown038();
    virtual void unknown040();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>* m, bool bInherit) const;

    bool Is3D(bool bInherit) const;
    bool Is3D() const { return (pRenNode && pRenNode->Is3D()); }

    void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

    Render::Matrix2x4<float> GetWorldMatrix() const
    {
        Render::Matrix2x4<float> m;
        GetWorldMatrix(&m);
        return m;
    }

    void GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const;

    Render::Point<float> Local3DToGlobal(const Render::Point3<float>& ptIn) const;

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
};

// src: PDB 1.10.155 (class, the display object)
class DisplayObject : public DisplayObjectBase
{
};

// src: PDB 1.10.155 (class, the interactive object)
class InteractiveObject : public DisplayObject
{
};

// src: PC_PDB_2019 0x1421e71c0 (function name, parameter name)
// @f4-second-body 0x1421e71c0
bool DisplayObjectBase::Is3D(bool bInherit) const
{
    bool selfIs3D = Is3D();
    if (bInherit)
    {
        if (selfIs3D)
            return true;

        if (pParent)
            return pParent->Is3D(bInherit);
    }

    return selfIs3D;
}

// src: PC_PDB_2019 0x1421e6a90 (function name, parameter name)
// @f4-second-body 0x1421e6a90
void DisplayObjectBase::GetWorldMatrix(Render::Matrix2x4<float>* pmat) const
{
    if (pParent)
    {
        pParent->GetWorldMatrix(pmat);
        pmat->Prepend(GetMatrix());
    }
    else
    {
        *pmat = GetMatrix();
    }
}

// src: PC_PDB_2019 0x1421e69f0 (function name, parameter name)
// @f4-second-body 0x1421e69f0
void DisplayObjectBase::GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const
{
    if (pParent)
    {
        pParent->GetWorldMatrix3D(pmat);
        pmat->Prepend(GetMatrix3D());
    }
    else
    {
        *pmat = GetMatrix3D();
    }
}

// src: PDB 1.10.155 (class, the file type constants: an empty base)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, the state bag interface: its own virtual table over the file type constants)
class StateBag : public FileTypeConstants
{
public:
    virtual ~StateBag();
};

// src: PDB 1.10.155 (class, the movie interface: the viewport slot at 0x68)
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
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
    virtual void GetViewport(Viewport* pviewport) const = 0;

    Ptr<ASMovieRootBase> pASMovieRoot;
};

// src: PDB 1.10.155 (class, the movie implementation: the view scale and offset at 0xd8)
class MovieImpl : public Movie
{
public:
    virtual void GetViewport(Viewport* pviewport) const;

    unsigned char unknown020[0xd8 - 0x20];
    float ViewScaleX;
    float ViewScaleY;
    float ViewOffsetX;
    float ViewOffsetY;
};

// src: PC_PDB_2019 0x1421e73c0 (function name, parameter name, local names vp, mvp, view, proj and world)
Render::Point<float> DisplayObjectBase::Local3DToGlobal(const Render::Point3<float>& ptIn) const
{
    if (Is3D(true))
    {
        Render::Matrix3x4<float> view;
        GetViewMatrix3D(&view, true);

        Render::Matrix4x4<float> proj;
        GetProjectionMatrix3D(&proj, true);

        Render::Matrix3x4<float> world;
        GetWorldMatrix3D(&world);

        Render::Matrix4x4<float> mvp = proj * view * world;

        Render::Point3<float> point = mvp.TransformHomogeneous(ptIn);

        Viewport vp;
        pASRoot->GetMovieImpl()->GetViewport(&vp);

        // From the normalised range to window pixels.
        point.x = vp.scaleX(vp.Left, vp.Width, point.x);
        point.y = vp.scaleY(vp.Top, vp.Height, point.y);

        // From window pixels to stage twips.
        const MovieImpl* movie = pASRoot ? pASRoot->GetMovieImpl() : 0;
        if (movie)
        {
            point.x = Render::PixelsToTwips(movie->ViewOffsetX + (point.x * movie->ViewScaleX));
            point.y = Render::PixelsToTwips(movie->ViewOffsetY + (point.y * movie->ViewScaleY));
        }
        return Render::Point<float>(point.x, point.y);
    }
    else
    {
        return GetWorldMatrix().Transform(Render::Point<float>(ptIn.x, ptIn.y));
    }
}
}
}
}   // namespace f4m_1421e73c0

// @f4 0x1421e7b40
// Scaleform::Render::Matrix3x4<float>::Prepend   render_matrix3x4.h:221
namespace f4m_1421e7b50 {
extern uint64_t security_cookie;
extern void Render_Matrix3x4_MultiplyMatrix(uint64_t, uint64_t, uint64_t);

void Render_Matrix3x4_Prepend(uint32_t *argument1,uint64_t argument2)
{
  uint8_t buffer68 [32];
  uint32_t frame48[12];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  frame48[0] = *argument1;
  frame48[1] = argument1[1];
  frame48[2] = argument1[2];
  frame48[3] = argument1[3];
  frame48[4] = argument1[4];
  frame48[5] = argument1[5];
  frame48[6] = argument1[6];
  frame48[7] = argument1[7];
  frame48[8] = argument1[8];
  frame48[9] = argument1[9];
  frame48[10] = argument1[10];
  frame48[11] = argument1[0xb];
  Render_Matrix3x4_MultiplyMatrix((uint64_t)(argument1), (uint64_t)(frame48), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1421e7b50

// @f4 0x1421eacd0
// Scaleform::GFx::DisplayObjectBase::SetX   gfx_displayobject.cpp:920
namespace f4m_1421eace0 {
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
    }

    T& Tx() { return M[0][3]; }

    bool IsValid() const
    {
        return M[0][0] >= -FLT_MAX && M[0][0] <= FLT_MAX &&
               M[0][1] >= -FLT_MAX && M[0][1] <= FLT_MAX &&
               M[0][2] >= -FLT_MAX && M[0][2] <= FLT_MAX &&
               M[0][3] >= -FLT_MAX && M[0][3] <= FLT_MAX &&
               M[1][0] >= -FLT_MAX && M[1][0] <= FLT_MAX &&
               M[1][1] >= -FLT_MAX && M[1][1] <= FLT_MAX &&
               M[1][2] >= -FLT_MAX && M[1][2] <= FLT_MAX &&
               M[1][3] >= -FLT_MAX && M[1][3] <= FLT_MAX;
    }
};

template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
template <class T> class Rect;
enum BlendMode : int;
namespace ContextImpl { class Context; }
class TreeNode;
}

template <class T> class Ptr;

namespace GFx {
namespace NumberUtil {
union DoubleBits {
    double Value;
    uint64_t Bits;
    explicit DoubleBits(double value) : Value(value) {}
};

inline bool IsNaN(double value)
{
    DoubleBits number(value);
    return (number.Bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
           (number.Bits & 0x000fffffffffffffULL) != 0;
}

inline bool IsNEGATIVE_INFINITY(double value)
{
    return DoubleBits(value).Bits == 0xfff0000000000000ULL;
}

inline bool IsPOSITIVE_INFINITY(double value)
{
    return DoubleBits(value).Bits == 0x7ff0000000000000ULL;
}
}

class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const;
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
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
    virtual void PropagateScale9GridExists();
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

private:
    struct GeomDataType {
        int X, Y;
    };

    unsigned char objectState[0x48];
    GeomDataType* pGeomData;
};

// src: PC_PDB_2019 0x1421eace0
void DisplayObjectBase::SetX(double x)
{
    if (NumberUtil::IsNaN(x))
        return;
    if (NumberUtil::IsNEGATIVE_INFINITY(x) || NumberUtil::IsPOSITIVE_INFINITY(x))
        x = 0.0;

    SetAcceptAnimMoves(false);
    __declspec(align(16)) Render::Matrix2x4<float> matrix(GetMatrix());
    pGeomData->X = static_cast<int>(floor(x * 20.0));
    matrix.Tx() = static_cast<float>(pGeomData->X);
    if (matrix.IsValid())
        SetMatrix(matrix);
}
}
}
}   // namespace f4m_1421eace0

// @f4 0x1421eb230
// Scaleform::GFx::DisplayObjectBase::SetY   gfx_displayobject.cpp:937
namespace f4m_1421eb240 {
// src: PC_PDB_2019 0x1421eb240 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, called virtual slots, helper names)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, copy constructor, SetMatrix, Ty, IsValid)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            float& Ty() { return M[1][3]; }

            bool IsValid() const
            {
                return M[0][0] >= -FLT_MAX && M[0][0] <= FLT_MAX && M[0][1] >= -FLT_MAX && M[0][1] <= FLT_MAX &&
                       M[0][2] >= -FLT_MAX && M[0][2] <= FLT_MAX && M[0][3] >= -FLT_MAX && M[0][3] <= FLT_MAX &&
                       M[1][0] >= -FLT_MAX && M[1][0] <= FLT_MAX && M[1][1] >= -FLT_MAX && M[1][1] <= FLT_MAX &&
                       M[1][2] >= -FLT_MAX && M[1][2] <= FLT_MAX && M[1][3] >= -FLT_MAX && M[1][3] <= FLT_MAX;
            }
        };

        // src: PDB 1.10.155 (function name)
        template <class T>
        inline T PixelsToTwips(T x)
        {
            return x * 20;
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (function names)
        namespace NumberUtil
        {
            inline bool IsNaN(double v)
            {
                union
                {
                    double d;
                    unsigned __int64 bits;
                } u;
                u.d = v;
                return (u.bits & 0x7FF0000000000000ull) == 0x7FF0000000000000ull &&
                       (u.bits & 0x000FFFFFFFFFFFFFull) != 0;
            }

            inline bool IsNEGATIVE_INFINITY(double v)
            {
                union
                {
                    double d;
                    unsigned __int64 bits;
                } u;
                u.d = v;
                return u.bits == 0xFFF0000000000000ull;
            }

            inline bool IsPOSITIVE_INFINITY(double v)
            {
                union
                {
                    double d;
                    unsigned __int64 bits;
                } u;
                u.d = v;
                return u.bits == 0x7FF0000000000000ull;
            }
        }

        // src: PDB 1.10.155 (members, called slots, SetY)
        class DisplayObjectBase
        {
        public:
            struct GeomDataType
            {
                int X;
                int Y;
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>& m);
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
            virtual void SetY(double y);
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
            virtual void SetAcceptAnimMoves(bool accept);

            uint8_t unknown008[0x48];
            GeomDataType* pGeomData;
        };

        void DisplayObjectBase::SetY(double y)
        {
            if (NumberUtil::IsNaN(y))
            {
                return;
            }
            if (NumberUtil::IsNEGATIVE_INFINITY(y) || NumberUtil::IsPOSITIVE_INFINITY(y))
            {
                y = 0;
            }
            SetAcceptAnimMoves(0);

            Render::Matrix2x4<float> m = GetMatrix();
            pGeomData->Y = int(floor(Render::PixelsToTwips(y)));
            m.Ty() = (float)pGeomData->Y;
            if (m.IsValid())
            {
                SetMatrix(m);
            }
        }
    }
}
}   // namespace f4m_1421eb240

// @f4 0x1421eba30
// Scaleform::GFx::DisplayObjectBase::TransformPointToLocal   gfx_displayobject.cpp:744
namespace f4m_1421eba40 {
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
    T x, y;
};

template <class T> class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4()
    {
        _mm_store_ps(M[0], _mm_setr_ps(1, 0, 0, 0));
        _mm_store_ps(M[1], _mm_setr_ps(0, 1, 0, 0));
    }

    Matrix2x4& operator=(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        return *this;
    }

    void TransformByInverse(Point<T>* result, const Point<T>& point) const;
};

template <class T> class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];

    Matrix3x4()
    {
        memset(M, 0, sizeof M);
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }

    Matrix3x4(const Matrix3x4& other)
    {
        *this = other;
    }

    Matrix3x4& operator=(const Matrix3x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        M[2][0] = other.M[2][0];
        M[2][1] = other.M[2][1];
        M[2][2] = other.M[2][2];
        M[2][3] = other.M[2][3];
        return *this;
    }

    void MultiplyMatrix(const Matrix3x4& left, const Matrix3x4& right);
};

template <class T> class __declspec(align(16)) Matrix4x4 {
public:
    T M[4][4];

    Matrix4x4()
    {
        memset(M, 0, sizeof M);
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        M[2][0] = other.M[2][0];
        M[2][1] = other.M[2][1];
        M[2][2] = other.M[2][2];
        M[2][3] = other.M[2][3];
        M[3][0] = other.M[3][0];
        M[3][1] = other.M[3][1];
        M[3][2] = other.M[3][2];
        M[3][3] = other.M[3][3];
        return *this;
    }
};

class ScreenToWorld {
    float ScreenX, ScreenY, LastX, LastY;

public:
    Matrix4x4<float> Projection;
    Matrix3x4<float> View;
    Matrix3x4<float> World;

    void GetWorldPoint(Point<float>* result);
};

namespace ContextImpl {
struct EntryData {
    unsigned char Reserved[0xa];
    unsigned short Flags;
};

class Entry {
    unsigned char Reserved[0x38];

public:
    bool Is3D() const;
};

struct SnapshotPage {
    unsigned char Reserved[0x28];
    EntryData* Entries[72];
};

struct EntryPage {
    unsigned char Reserved[0x20];
    SnapshotPage* pSnapshot;
    unsigned char SnapshotState[0x10];
    Entry Entries[72];
};

inline bool Entry::Is3D() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xfff));
    unsigned index = static_cast<unsigned>(this - page->Entries);
    return ((page->pSnapshot->Entries[index]->Flags >> 9) & 1) != 0;
}
}
}

namespace GFx {
using Render::Matrix2x4;
using Render::Matrix3x4;
using Render::Matrix4x4;
using Render::Point;

class MovieImpl {
    unsigned char Reserved[0x130];

public:
    Render::ScreenToWorld ScreenToWorld;
};

class ASMovieRootBase {
    unsigned char Reserved[0x10];

public:
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void DisplayTypeSlot() = 0;
    virtual const Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Matrix2x4<float>& matrix);
    virtual const Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Matrix3x4<float>& matrix);
    virtual bool GetProjectionMatrix3D(Matrix4x4<float>* matrix, bool inherit) const;
    virtual void SetProjectionMatrix3D(const Matrix4x4<float>& matrix);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Matrix3x4<float>* matrix, bool inherit) const;

    bool Is3D(bool inherit) const;
    bool Is3D() const { return pRenderNode && pRenderNode->Is3D(); }
    void GetWorldMatrix(Matrix2x4<float>* matrix) const;
    void GetWorldMatrix3D(Matrix3x4<float>* matrix) const;
    void TransformPointToLocal(Point<float>* result, const Point<float>& point, bool inParentSpace,
                               const Matrix2x4<float>* matrix) const;

private:
    unsigned char ReferenceState[0x18];
    ASMovieRootBase* pASRoot;
    unsigned char DisplayState[0x10];
    DisplayObjectBase* pParent;
    unsigned char ResourceState[8];
    Render::ContextImpl::Entry* pRenderNode;
};

// src: DisplayObjectBase symbol map
void DisplayObjectBase::TransformPointToLocal(Point<float>* result, const Point<float>& point,
                                              bool inParentSpace, const Matrix2x4<float>* matrix) const
{
    const DisplayObjectBase* parent = nullptr;
    bool is3D;
    if (inParentSpace) {
        if (!Is3D()) {
            if (matrix)
                matrix->TransformByInverse(result, point);
            else
                GetMatrix().TransformByInverse(result, point);
            return;
        }
        is3D = true;
    } else if (Is3D()) {
        is3D = true;
    } else {
        parent = pParent;
        is3D = parent && parent->Is3D(true);
    }

    if (is3D) {
        Matrix3x4<float> view;
        Matrix4x4<float> projection;
        Matrix3x4<float> world;
        if (pParent) {
            pParent->GetWorldMatrix3D(&world);
            const Matrix3x4<float>& local = GetMatrix3D();
            const Matrix3x4<float> parentWorld(world);
            world.MultiplyMatrix(parentWorld, local);
        } else {
            world = GetMatrix3D();
        }

        Render::ScreenToWorld& screen = pASRoot->pMovieImpl->ScreenToWorld;
        if (GetProjectionMatrix3D(&projection, true))
            screen.Projection = projection;
        if (GetViewMatrix3D(&view, true))
            screen.View = view;
        screen.World = world;
        screen.GetWorldPoint(result);
    } else {
        Matrix2x4<float> world;
        if (parent) {
            parent->GetWorldMatrix(&world);
            const Matrix2x4<float>& local = GetMatrix();
            const float xx = world.M[0][0], xy = world.M[0][1];
            const float yx = world.M[1][0], yy = world.M[1][1];
            world.M[0][0] = local.M[0][0] * xx + local.M[1][0] * xy;
            world.M[1][0] = local.M[0][0] * yx + local.M[1][0] * yy;
            float newXY = xx;
            newXY *= local.M[0][1];
            newXY += xy * local.M[1][1];
            world.M[0][1] = newXY;
            world.M[1][1] = local.M[0][1] * yx + local.M[1][1] * yy;
            world.M[0][2] = world.M[1][2] = 0;
            world.M[0][3] += xx * local.M[0][3] + xy * local.M[1][3];
            world.M[1][3] += yx * local.M[0][3] + yy * local.M[1][3];
        } else {
            world = GetMatrix();
        }
        world.TransformByInverse(result, point);
    }
}
}
}
}   // namespace f4m_1421eba40

