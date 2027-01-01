#include "f4_common.h"
#include <new>
#include <float.h>
#include <string.h>

// @f4 0x1422652e0
// Scaleform::GFx::DrawingContext::DrawingContext   gfx_drawingcontext.cpp:33
namespace f4m_1422652f0 {
extern const void* const DAT_142edf568[];
extern const void* const DAT_142eb44e0[];

struct AllocatorSource_1422652f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* allocate(uint32_t size, uint32_t flags);
};

struct SourceWrapper_1422652f0
{
    AllocatorSource_1422652f0* allocator;   
};

struct RefCounted_1422652f0
{
    void* unk00;              
    uint64_t refCount;        
};

struct AllocatedObject_1422652f0
{
    const void* vtable;       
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
    uint64_t unk80;           
    uint64_t unk88;           
    void* unk90;              
    void* unk98;              
};

struct TargetObject_1422652f0
{
    const void* vtable;                   
    uint32_t count;                       
    uint32_t unk0c;                       
    void* unk10;                          
    void* unk18;                          
    RefCounted_1422652f0* previous;       
    SourceWrapper_1422652f0* source;      
    void* third;                          
    void* unk38;                          
    void* unk40;                          
    void* unk48;                          
    void* unk50;                          
    void* unk58;                          
    void* unk60;                          
    void* unk68;                          
    void* unk70;                          
    uint32_t unk78;                       
    uint32_t unk7c;                       
    uint32_t unk80;                       
    uint32_t unk84[12];                   
    float scale;                          
    uint8_t flagB8;                       
    uint32_t unkbc;                       
    uint32_t unkc0;                       
    uint32_t unkc4;                       
    uint32_t unkc8;                       
    uint8_t flagCC;                       
};

void Scaleform_RefCountImpl_AddRef(void* obj);
void TreeNode_NodeData_ctor(AllocatedObject_1422652f0* obj, uint32_t flags);
RefCounted_1422652f0* ContextImpl_Context_createEntryHelper(SourceWrapper_1422652f0* source, AllocatedObject_1422652f0* obj);
void ContextImpl_Entry_destroyHelper(RefCounted_1422652f0* obj);
void GFx_DrawingContext_Clear(TargetObject_1422652f0* owner);

TargetObject_1422652f0* GFx_DrawingContext_ctor(TargetObject_1422652f0* target,
                                      SourceWrapper_1422652f0* source, void* third)
{
    target->vtable = DAT_142edf568;
    target->count = 1;
    (&target->previous)[0] = nullptr;
    target->source = source;

    if (third)
        Scaleform_RefCountImpl_AddRef(third);

    target->third = third;
    target->unk38 = nullptr;
    target->unk48 = nullptr;
    target->unk68 = nullptr;
    target->unk70 = nullptr;
    uint64_t* qwords = (uint64_t*)target->unk84;
    qwords[0] = 0;
    qwords[1] = 0;
    qwords[2] = 0;
    qwords[3] = 0;
    qwords[4] = 0;
    qwords[5] = 0;
    target->scale = 1.0f;
    (&target->flagB8)[0] = 0;
    SourceWrapper_1422652f0* wrapper = target->source;
    target->flagCC = 1;
    target->unk10 = nullptr;
    target->unk18 = nullptr;

    AllocatedObject_1422652f0* allocated = (AllocatedObject_1422652f0 *)(wrapper->allocator->allocate(0xa0, 0));
    if (allocated) {
        TreeNode_NodeData_ctor(allocated, 2);
        allocated->vtable = DAT_142eb44e0;
        (&allocated->unk98)[0] = nullptr;
        allocated->unk90 = nullptr;
    }

    RefCounted_1422652f0* newRef = ContextImpl_Context_createEntryHelper(wrapper, allocated);
    RefCounted_1422652f0* oldRef = target->previous;
    if (oldRef) {
        if (--oldRef->refCount == 0)
            ContextImpl_Entry_destroyHelper(oldRef);
    }
    target->previous = newRef;
    GFx_DrawingContext_Clear(target);
    return target;
}
}   // namespace f4m_1422652f0

// @f4 0x142265560
// Scaleform::GFx::DrawingContext::~DrawingContext   gfx_drawingcontext.cpp:41
namespace f4m_142265570 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    Object3* m18; // +0x18
    Object4* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    uint8_t pad50[0x18];
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

extern unsigned char DAT_142edf568[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void ContextImpl_Entry_destroyHelper(void*);

void GFx_DrawingContext_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142edf568;
    if (apArg1->m10 != 0 && (&apArg1->m18)[0] != 0)
    {
        apArg1->m10->m18 = apArg1->m18;
        apArg1->m18->m10 = apArg1->m10;
        (*(__int64*)&apArg1->m10) = -1;
        (*(__int64*)&apArg1->m18) = -1;
    }
    if (apArg1->m70 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m70);
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m48);
    }
    if (apArg1->m38 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m20 != 0)
    {
        void* value8 = apArg1->m20;
        if (--apArg1->m20->m8 == 0)
        {
            ContextImpl_Entry_destroyHelper(value8);
        }
    }
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace f4m_142265570

// @f4 0x1422658a0
// Scaleform::GFx::DrawingContext::AcquirePath   gfx_drawingcontext.cpp:331
namespace f4m_1422658b0 {
struct Object_142266b30;

struct ChildObject_1422658b0
{
    virtual bool unk00();
    virtual bool unk08();
    uint64_t field08;               
    uint64_t unk10;               
    uint8_t unk18[0x14];          
    float unk2c;                  
};

struct MainObject_1422658b0
{
    uint8_t unk00[0x38];          
    ChildObject_1422658b0* child; 
    uint8_t unk40[0x8c];          
    uint8_t flags;                
};

struct Temp_1422658b0
{
    uint64_t unk00;               
    float field08;                  
};
void GFx_DrawingContext_FinishPath(Object_142266b30*);
void Render_PathDataEncoder_WriteEndPath(Temp_1422658b0* temp);

bool GFx_DrawingContext_AcquirePath(MainObject_1422658b0* object, bool flag)
{
    ChildObject_1422658b0* child = object->child;
    if (child == 0 || child->unk08())
        return false;

    object->flags |= 0x80;

    if (flag && (object->flags & 0x10) != 0)
        GFx_DrawingContext_FinishPath(reinterpret_cast<Object_142266b30*>(object));

    if ((object->flags & 8) != 0)
    {
        ChildObject_1422658b0* __restrict current = object->child;
        Temp_1422658b0 temp = { current->unk10, current->unk2c };
        Render_PathDataEncoder_WriteEndPath(&temp);
        object->flags &= 0xf7;
    }

    if (flag)
        object->flags |= 1;
    else
        object->flags &= 0xfe;

    return true;
}
}   // namespace f4m_1422658b0

// @f4 0x142265e00
// Scaleform::GFx::DrawingContext::BeginSolidFill   gfx_drawingcontext.cpp:200
namespace f4m_142265e10 {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();

    T* Data;
    size_t Size;
    Policy policy;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill.pObject)
            Scaleform_RefCountImpl_AddRef(src.pFill.pObject);
        pFill.pObject = src.pFill.pObject;
    }

    uint32_t Color;
    Ptr<RefCountVImpl> pFill;
};

}

namespace GFx {

struct PackedShape
{
    unsigned AddFillStyle(const Render::FillStyleType& style)
    {
        FillStyles.ResizeNoConstruct(&FillStyles, FillStyles.Size + 1);
        Render::FillStyleType* p = FillStyles.Data + FillStyles.Size - 1;
        if (p)
            new (p) Render::FillStyleType(style);
        return (unsigned)FillStyles.Size;
    }
    char pad00[0x30];
    ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x30
};

class DrawingContext
{
public:
    void BeginSolidFill(unsigned int rgba);
    void EndFill() throw();

    char pad00[0x38];
    PackedShape* Shapes;                // 0x38
    Render::FillStyleType mFillStyle;   // 0x40
    char pad50[0x7c - 0x50];
    uint32_t FillStyle0;                // 0x7c
    uint32_t FillStyle1;                // 0x80
    char pad84[0xcc - 0x84];
    uint8_t States;                     // 0xcc
};

// src: PC_PDB_2019 0x142265e10
void DrawingContext::BeginSolidFill(unsigned int rgba)
{
    mFillStyle.Color = rgba;
    mFillStyle.pFill = 0;
    FillStyle0 = Shapes->AddFillStyle(mFillStyle);
    FillStyle1 = 0;
    if (States & 0x10)
        EndFill();
    States |= 0x14;
}

}}
}   // namespace f4m_142265e10

// @f4 0x142265eb0
// Scaleform::GFx::DrawingContext::ChangeLineStyle   gfx_drawingcontext.cpp:94
namespace f4m_142265ec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38;
    uint8_t pad40[0x38];
    int32_t m78;
    uint8_t pad7c[0x50];
    unsigned char mcc;
};

struct Object2
{
    virtual void vf0();
    virtual unsigned char vf1();
    virtual void vf2();
    virtual int vf3();
    uint8_t pad8[0x8];
    void* m10;
    char pad18[0x14];
    float m2c;
};

struct StackObj40
{
    void* m0;
    float m8;
};

extern float DAT_142c54428;

extern "C" bool GFx_DrawingContext_SameLineStyle(float, float, int, unsigned char, int, uint32_t, unsigned int, float);
extern "C" void GFx_DrawingContext_SetLineStyle(void*, float, int, unsigned char, int, int, int, float);
extern "C" unsigned int Render_PathDataEncoder_WriteEndPath(void*);

void GFx_DrawingContext_ChangeLineStyle(Object* apArg1, float apArg2, int apArg3, unsigned char apArg4, int apArg5, int apArg6, int apArg7, float apArg8)
{
    StackObj40 tmp;
    unsigned char hinting8 = apArg4;
    int rgba = apArg3;
    if ((rgba & 0xff000000) != 0)
    {
        float lineWidth;
        lineWidth = apArg2;
        if (0.0f >= apArg2)
        {
            lineWidth = DAT_142c54428;
        }
        if (!GFx_DrawingContext_SameLineStyle(0.0f, lineWidth, rgba, hinting8, apArg5, apArg6, apArg7, apArg8))
        {
            if (apArg1->m38 != 0)
            {
                if (!apArg1->m38->vf1())
                {
                    apArg1->mcc |= -0x80;
                    if ((apArg1->mcc & 8) != 0)
                    {
                        Object2* __restrict shapes = apArg1->m38;
                        tmp.m0 = shapes->m10;
                        (&tmp.m8)[0] = shapes->m2c;
                        Render_PathDataEncoder_WriteEndPath(&tmp);
                        (&apArg1->mcc)[0] &= -9;
                    }
                    apArg1->mcc &= -2;
                }
            }
            GFx_DrawingContext_SetLineStyle(apArg1, lineWidth, rgba, hinting8, apArg5, apArg6, apArg7, apArg8);
        }
        return;
    }
    if (apArg1->m38->vf3() != 0 && apArg1->m78)
    {
        if (0 != (&apArg1->m38)[0])
        {
            if (!apArg1->m38->vf1())
            {
                (&apArg1->mcc)[0] |= -0x80;
                if ((apArg1->mcc & 8) != 0)
                {
                    Object2* __restrict shapes = (&apArg1->m38)[0];
                    tmp.m0 = shapes->m10;
                    tmp.m8 = shapes->m2c;
                    Render_PathDataEncoder_WriteEndPath(&tmp);
                    (&apArg1->mcc)[0] &= -9;
                }
                (&apArg1->mcc)[0] &= -2;
            }
        }
        apArg1->mcc &= -3;
        apArg1->m78 = 0;
    }
}
}   // namespace f4m_142265ec0

// @f4 0x142266980
// Scaleform::GFx::DrawingContext::EndFill   gfx_drawingcontext.cpp:256
namespace f4m_142266990 {
// Minimal stand-in for the DrawingContext layout (pack.json pdb.types).
namespace Scaleform {
namespace Render {
struct TreeContainer {};
struct ContextImpl {
    struct Context {};
};
struct ImageCreator {};
struct FillStyleType { unsigned char reserved[16]; };
struct StrokeStyleType { unsigned char reserved[40]; };
struct ShapePosInfo { unsigned char reserved[56]; };
} // namespace Render

namespace GFx {

class DrawingContext {
    unsigned char base_[32];                       // RefCountBaseNTS + ListNode bases
    Scaleform::Render::TreeContainer* pTreeContainer_;   // +0x20
    Scaleform::Render::ContextImpl::Context& RenContext_; // +0x28
    Scaleform::Render::ImageCreator* ImgCreator_;   // +0x30
    void* Shapes_;                                 // +0x38
    Scaleform::Render::FillStyleType mFillStyle_;   // +0x40
    Scaleform::Render::StrokeStyleType mLineStyle_; // +0x50
    unsigned int StrokeStyle_;                     // +0x78
    unsigned int FillStyle0_;                      // +0x7c
    unsigned int FillStyle1_;                      // +0x80
    Scaleform::Render::ShapePosInfo PosInfo_;      // +0x84

public:
    float Ex;                                      // +0xbc
    float Ey;                                      // +0xc0
    float StX;                                     // +0xc4
    float StY;                                     // +0xc8
    unsigned char States;                          // +0xcc

    void LineTo(float x, float y);                 // 0x142266e00
    void EndFill();
};

// src: PC_PDB_2019 0x142266990
void DrawingContext::EndFill()
{
    if (States & 0x10u)
    {
        States &= (unsigned char)~0x10u;
        if (Ex != StX || Ey != StY)
            LineTo(StX, StY);
    }
    StY = FLT_MIN;
    StX = FLT_MIN;
    FillStyle0_ = 0;
    FillStyle1_ = 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142266990

// @f4 0x142266b20
// Scaleform::GFx::DrawingContext::FinishPath   gfx_drawingcontext.cpp:319
namespace f4m_142266b30 {
struct Object_142266b30 {
    uint8_t unk00[0xbc];
    float x0;        
    float y0;        
    float x1;        
    float y1;        
    uint8_t unkcc;   
};

void GFx_DrawingContext_LineTo(Object_142266b30* object, float x1, float y1);

void GFx_DrawingContext_FinishPath(Object_142266b30* object)
{
    if ((object->unkcc & 0x10) != 0)
    {
        float x0 = object->x0;
        float x1 = object->x1;
        object->unkcc &= 0xef;
        if (x0 != x1 || object->y0 != object->y1)
        {
            GFx_DrawingContext_LineTo(object, object->x1, object->y1);
        }
    }
}
}   // namespace f4m_142266b30

// @f4 0x142266bf0
// Scaleform::Render::TreeShape::GetShape   render_treeshape.h:70
namespace f4m_142266c00 {
namespace Scaleform
{
	namespace Render
	{
		class ShapeMeshProvider;

		namespace ContextImpl
		{
			struct EntryData
			{
				uint8_t unk00[0x90];
				ShapeMeshProvider* pShape;  // 90
			};

			struct SnapshotPage
			{
				uint8_t unk00[0x28];
				EntryData* pData[1];  // 28
			};

			class Entry;

			struct EntryPage
			{
				uint8_t unk00[0x20];
				SnapshotPage* pSnapshotPage;  // 20
				uint8_t unk28[0x10];
				// Entry entries[] follow at 38
			};

			class Entry
			{
			public:
				EntryPage* getEntryPage() const { return reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF)); }
				unsigned getEntryIndex() const
				{
					const Entry* first = reinterpret_cast<const Entry*>(reinterpret_cast<const char*>(getEntryPage()) + 0x38);
					return static_cast<unsigned>(this - first);
				}
				EntryData* getDisplayData() const { return getEntryPage()->pSnapshotPage->pData[getEntryIndex()]; }

				uint8_t unk00[0x38];
			};
		}

		class TreeShape : public ContextImpl::Entry
		{
		public:
			ShapeMeshProvider* GetShape() const;
		};

		// src: PC_PDB_2019 0x142266c00
		ShapeMeshProvider* TreeShape::GetShape() const
		{
			return getDisplayData()->pShape;
		}
	}
}
}   // namespace f4m_142266c00

// @f4 0x142266e70
// Scaleform::GFx::DrawingContext::MoveTo   gfx_drawingcontext.cpp:263
namespace f4m_142266e80 {
// src: PC_PDB_2019 0x142266e80 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
                  Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, MoveTo, LineTo, NewPath)
        class DrawingContext
        {
        public:
            void MoveTo(float x, float y);
            void LineTo(float x, float y);

            uint8_t unknown000[0x84];
            Render::ShapePosInfo PosInfo;
            float Ex;
            float Ey;
            float StX;
            float StY;
            unsigned char States;

        protected:
            void NewPath(float x, float y);
        };

        void DrawingContext::MoveTo(float x, float y)
        {
            Render::ShapePosInfo pos;
            PosInfo = pos;

            // 4: a fill style was just begun; 0x10: the open path still needs closing
            if (!(States & 4) && (States & 0x10) != 0 && (Ex != StX || Ey != StY))
            {
                // close the path back to its start before moving
                LineTo(StX, StY);
            }
            NewPath(x, y);
            StX = x;
            StY = y;
            States &= ~4;
        }
    }
}
}   // namespace f4m_142266e80

// @f4 0x142267930
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::ReadEdge   render_shapedatapacked.h:114
namespace f4m_142267940 {
namespace Scaleform {
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy> class ArrayDH;

namespace Render {
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

struct ShapePosInfo {
    unsigned int Pos;
    int StartX;
    int StartY;
    int LastX;
    int LastY;
    unsigned int FillBase;
    unsigned int StrokeBase;
    unsigned int NumFillBits;
    unsigned int NumStrokeBits;
    unsigned int Fill0;
    unsigned int Fill1;
    unsigned int Stroke;
    float Sfactor;
    bool Initialized;
};

template <class Container> class PathDataDecoder {
public:
    unsigned int ReadEdge(unsigned int pos, int* edge) const;

private:
    const Container* Data;
};

template <class Container> class ShapeDataPackedDecoder {
public:
    PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;

private:
    enum PackedEdgeType { Edge_HLine, Edge_VLine, Edge_Line, Edge_Quad };

    PathDataDecoder<Container> Decoder;
    float Scale;
};

// src: PC_PDB_2019 0x142267940
template <>
PathEdgeType ShapeDataPackedDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadEdge(
    ShapePosInfo* pos, float* coordinates) const {
    int edge[5];
    pos->Pos += Decoder.ReadEdge(pos->Pos, edge);
    switch (edge[0]) {
    case Edge_HLine:
        pos->LastX += edge[1];
        break;
    case Edge_VLine:
        pos->LastY += edge[1];
        break;
    case Edge_Line:
        pos->LastX += edge[1];
        pos->LastY += edge[2];
        break;
    case Edge_Quad: {
        edge[1] += pos->LastX;
        edge[3] += pos->LastX;
        edge[2] += pos->LastY;
        edge[4] += pos->LastY;
        coordinates[0] = float(edge[1]) * Scale;
        coordinates[1] = float(edge[2]) * Scale;
        coordinates[2] = float(edge[3]) * Scale;
        coordinates[3] = float(edge[4]) * Scale;
        pos->LastX = edge[3];
        pos->LastY = edge[4];
        return Edge_QuadTo;
    }
    default:
        return Edge_EndPath;
    }
    coordinates[0] = float(pos->LastX) * Scale;
    coordinates[1] = float(pos->LastY) * Scale;
    return Edge_LineTo;
}
}
}
}   // namespace f4m_142267940

// @f4 0x142268240
// Scaleform::GFx::DrawingContext::SetNewFill   gfx_drawingcontext.cpp:153
namespace f4m_142268250 {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();

    T* Data;
    size_t Size;
    Policy policy;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill.pObject)
            Scaleform_RefCountImpl_AddRef(src.pFill.pObject);
        pFill.pObject = src.pFill.pObject;
    }

    uint32_t Color;
    Ptr<RefCountVImpl> pFill;
};

}

namespace GFx {

struct PackedShape
{
    unsigned AddFillStyle(const Render::FillStyleType& style)
    {
        FillStyles.ResizeNoConstruct(&FillStyles, FillStyles.Size + 1);
        Render::FillStyleType* p = FillStyles.Data + FillStyles.Size - 1;
        if (p)
            new (p) Render::FillStyleType(style);
        return (unsigned)FillStyles.Size;
    }
    char pad00[0x30];
    ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x30
};

class DrawingContext
{
public:
    unsigned int SetNewFill();

    char pad00[0x38];
    PackedShape* Shapes;                // 0x38
    Render::FillStyleType mFillStyle;   // 0x40
    char pad50[0x7c - 0x50];
    uint32_t FillStyle0;                // 0x7c
    uint32_t FillStyle1;                // 0x80
};

// src: PC_PDB_2019 0x142268250
unsigned int DrawingContext::SetNewFill()
{
    mFillStyle.Color = 0;
    mFillStyle.pFill = 0;
    FillStyle0 = Shapes->AddFillStyle(mFillStyle);
    FillStyle1 = 0;
    return FillStyle0;
}

}}
}   // namespace f4m_142268250

// @f4 0x142269060
// Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::WriteQuad   render_pathdatapacker.h:550
namespace f4m_142269070 {
// src: PC_PDB_2019 0x142269070 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseDH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const T& source) { ::new (place) T(source); }

        // destroys count elements, the last one first
        static void DestructArray(T* first, unsigned __int64 count)
        {
            T* last = first + (count - 1);
            for (unsigned __int64 done = 0; done < count; ++done)
            {
                last->~T();
                --last;
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorDH : AllocatorBaseDH<Id>, ConstructorMov<T>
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

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }

        const MemoryHeap* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteQuad)
        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one quadratic curve edge: a 4-bit edge code, then the control point and the anchor point as four
        // signed values of the smallest width that holds all of them (5, 7, 9, 11, 13, 15 or 31 bits each), packed
        // from the low bits up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::WriteQuad(int cx, int cy, int ax,
                                                                                               int ay)
        {
            int lowest = cx;
            int highest = cx;
            if (cy < lowest)
                lowest = cy;
            if (cy > highest)
                highest = cy;
            if (ax < lowest)
                lowest = ax;
            if (ax > highest)
                highest = ax;
            if (ay < lowest)
                lowest = ay;
            if (ay > highest)
                highest = ay;

            // src: PDB 1.10.155 (enumerators): masks of 1, 2, 3, 5, 6 and 7 bits
            enum
            {
                m1 = 1,
                m2 = 3,
                m3 = 7,
                m5 = 0x1F,
                m6 = 0x3F,
                m7 = 0x7F
            };

            // 5 bits each: edge code 8, three bytes
            if (lowest >= -16 && highest <= 15)
            {
                Data->PushBack((unsigned char)((cx << 4) | 8));
                Data->PushBack((unsigned char)(((cx >> 4) & m1) | ((cy << 1) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m3) | (ay << 3)));
                return 3;
            }
            // 7 bits each: edge code 9, four bytes
            if (lowest >= -64 && highest <= 63)
            {
                Data->PushBack((unsigned char)((cx << 4) | 9));
                Data->PushBack((unsigned char)(((cx >> 4) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(((cy >> 5) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m1) | (ay << 1)));
                return 4;
            }
            // 9 bits each: edge code 10, five bytes
            if (lowest >= -256 && highest <= 255)
            {
                Data->PushBack((unsigned char)((cx << 4) | 10));
                Data->PushBack((unsigned char)(((cx >> 4) & m5) | (cy << 5)));
                Data->PushBack((unsigned char)(((cy >> 3) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m7) | (ay << 7)));
                Data->PushBack((unsigned char)(ay >> 1));
                return 5;
            }
            // 11 bits each: edge code 11, six bytes
            if (lowest >= -1024 && highest <= 1023)
            {
                Data->PushBack((unsigned char)((cx << 4) | 11));
                Data->PushBack((unsigned char)(((cx >> 4) & m7) | (cy << 7)));
                Data->PushBack((unsigned char)(cy >> 1));
                Data->PushBack((unsigned char)(((cy >> 9) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m5) | (ay << 5)));
                Data->PushBack((unsigned char)(ay >> 3));
                return 6;
            }
            // 13 bits each: edge code 12, seven bytes
            if (lowest >= -4096 && highest <= 4095)
            {
                Data->PushBack((unsigned char)((cx << 4) | 12));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m1) | (cy << 1)));
                Data->PushBack((unsigned char)(((cy >> 7) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(ax >> 2));
                Data->PushBack((unsigned char)(((ax >> 10) & m3) | (ay << 3)));
                Data->PushBack((unsigned char)(ay >> 5));
                return 7;
            }
            // 15 bits each: edge code 13, eight bytes
            if (lowest >= -16384 && highest <= 16383)
            {
                Data->PushBack((unsigned char)((cx << 4) | 13));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(cy >> 5));
                Data->PushBack((unsigned char)(((cy >> 13) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(ax >> 6));
                Data->PushBack((unsigned char)(((ax >> 14) & m1) | (ay << 1)));
                Data->PushBack((unsigned char)(ay >> 7));
                return 8;
            }

            // 31 bits each: edge code 14, sixteen bytes
            Data->PushBack((unsigned char)((cx << 4) | 14));
            Data->PushBack((unsigned char)(cx >> 4));
            Data->PushBack((unsigned char)(cx >> 12));
            Data->PushBack((unsigned char)(cx >> 20));
            Data->PushBack((unsigned char)(((cx >> 28) & m3) | (cy << 3)));
            Data->PushBack((unsigned char)(cy >> 5));
            Data->PushBack((unsigned char)(cy >> 13));
            Data->PushBack((unsigned char)(cy >> 21));
            Data->PushBack((unsigned char)(((cy >> 29) & m2) | (ax << 2)));
            Data->PushBack((unsigned char)(ax >> 6));
            Data->PushBack((unsigned char)(ax >> 14));
            Data->PushBack((unsigned char)(ax >> 22));
            Data->PushBack((unsigned char)(((ax >> 30) & m1) | (ay << 1)));
            Data->PushBack((unsigned char)(ay >> 7));
            Data->PushBack((unsigned char)(ay >> 15));
            Data->PushBack((unsigned char)(ay >> 23));
            return 16;
        }
    }
}
}   // namespace f4m_142269070

// @f4 0x142b21240
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b21250 {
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
}   // namespace f4m_142b21250
