#include "f4_common.h"
#include <new>

// @f4 0x142268070
// Scaleform::GFx::DrawingContext::SameLineStyle   gfx_drawingcontext.cpp:125
namespace f4m_142268080 {
// src: PC_PDB_2019 0x142268080 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base)
        class ComplexFill : public RefCountImpl
        {
        };

        class DashArray : public RefCountImpl
        {
        };

        // src: PDB 1.10.155 (members)
        struct StrokeStyleType
        {
            float Width;
            float Units;
            unsigned int Flags;
            float Miter;
            unsigned long Color;
            Ptr<ComplexFill> pFill;
            Ptr<DashArray> pDashes;
        };

        struct FillStyleType;

        // src: PDB 1.10.155 (slots)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int idx, FillStyleType* style) const = 0;
            virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* style) const = 0;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (PackedShape, members, SameLineStyle)
        class DrawingContext
        {
        public:
            class PackedShape : public Render::ShapeDataInterface
            {
            };

            bool SameLineStyle(float lineWidth, unsigned int rgba, bool hinting, unsigned int scaling, unsigned int caps,
                               unsigned int joins, float miterLimit) const;

            uint8_t unknown000[0x38];
            Ptr<PackedShape> Shapes;
            uint8_t unknown040[0x38];
            unsigned int StrokeStyle;
        };

        bool DrawingContext::SameLineStyle(float lineWidth, unsigned int rgba, bool hinting, unsigned int scaling, unsigned int caps,
                                           unsigned int joins, float miterLimit) const
        {
            if (Shapes->GetStrokeStyleCount() == 0)
            {
                return false;
            }

            if (StrokeStyle == 0)
            {
                return false;
            }

            Render::StrokeStyleType style;
            Shapes->GetStrokeStyle(StrokeStyle, &style);

            // a filled stroke never counts as the same
            if (style.pFill)
            {
                return false;
            }

            // widths and miter limits compare in twips; 1 is the hinting flag
            return style.Color == rgba &&
                   int(style.Width * 20) == int(lineWidth * 20) &&
                   style.Flags == (((hinting) ? 1u : 0u) | scaling | caps | joins) &&
                   int(style.Miter * 20) == int(miterLimit * 20);
        }
    }
}
}   // namespace f4m_142268080

// @f4 0x142268190
// Scaleform::GFx::DrawingContext::SetLineStyle   gfx_drawingcontext.cpp:77
namespace f4m_1422681a0 {
// src: PC_PDB_2019 0x1422681a0
namespace Scaleform {

namespace Render {
struct StrokeStyleType
{
    float Width;
    float Units;
    unsigned int Flags;
    float Miter;
    unsigned int Color;
    void* pFill;
    void* pImage;
    StrokeStyleType(const StrokeStyleType& other);
};
}

template <class T, int SID> struct AllocatorLH
{
    template <class S> static void Construct(void* p, const S& source) { ::new (p) T(source); }
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };

template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
};

template <class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, int SID> struct ArrayLH
{
    ArrayData<T, AllocatorLH<T, SID>, ArrayDefaultPolicy> Data;
    void PushBack(const T& val) { Data.PushBack(val); }
    unsigned __int64 GetSize() const { return Data.Size; }
};

namespace GFx {

struct ShapeDataType_1422681a0
{
    char pad[0x48];
    ArrayLH<Render::StrokeStyleType, 2> StrokeStyles; // +0x48
};

class DrawingContext
{
public:
    char pad00[0x38];
    ShapeDataType_1422681a0* pShapes;    // +0x38
    char pad40[0x10];
    Render::StrokeStyleType CurrentStroke; // +0x50
    unsigned int StrokeStyle;             // +0x78
    char pad7c[0xcc - 0x7c];
    unsigned char States;                 // +0xcc
protected:
    void SetLineStyle(float lineWidth, unsigned int rgba, bool hinting, unsigned int scaling, unsigned int caps, unsigned int joins, float miterLimit);
};

void DrawingContext::SetLineStyle(float lineWidth, unsigned int rgba, bool hinting, unsigned int scaling, unsigned int caps, unsigned int joins, float miterLimit)
{
    ShapeDataType_1422681a0* pshapes = pShapes;
    CurrentStroke.Color = rgba;
    CurrentStroke.Width = lineWidth;
    CurrentStroke.Units = 0.05f;
    CurrentStroke.Miter = miterLimit;
    CurrentStroke.Flags = (hinting ? 1u : 0u) | scaling | caps | joins;
    pshapes->StrokeStyles.PushBack(CurrentStroke);
    StrokeStyle = (unsigned int)pshapes->StrokeStyles.GetSize();
    States |= 2;
}

}}
}   // namespace f4m_1422681a0

