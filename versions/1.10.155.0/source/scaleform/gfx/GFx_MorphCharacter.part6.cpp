#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x14231fae0
// Scaleform::GFx::ConstShapeWithStyles::ConstShapeWithStyles   gfx_shapeswf.h:196
namespace f4m_14231faf0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
extern void* DAT_142eba6e0[];
void GFx_ShapeDataBase_ctor(Object* apThis);

Object* GFx_ConstShapeWithStyles_ctor(Object* apThis)
{
	GFx_ShapeDataBase_ctor(apThis);
	apThis->pVtable = DAT_142eba6e0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_14231faf0

// @f4 0x14231fb20
// Scaleform::GFx::MorphCharacterDef::MorphCharacterDef   gfx_morphcharacter.cpp:31
namespace f4m_14231fb30 {
extern "C" {
extern char DAT_142eafc20;
extern char DAT_142eeabd0;
}

struct TargetObj {
    void* vtable;
    uint32_t counter;
    uint32_t reserved0c;
    uint64_t field10;
    uint32_t field18;
    uint32_t reserved1c;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
};

extern "C" TargetObj* GFx_MorphCharacterDef_ctor(volatile TargetObj* self)
{
    self->vtable = &DAT_142eafc20;
    (void)self->counter;
    (void)self->counter;
    self->counter = 1;
    self->field10 = 0;
    self->field18 = 0x40000;
    self->field20 = 0;
    self->vtable = &DAT_142eeabd0;
    self->field28 = 0;
    self->field30 = 0;
    return (TargetObj*)self;
}
}   // namespace f4m_14231fb30

// @f4 0x14231fb60
// Scaleform::Array<Scaleform::Render::FillStyleType,2,Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Render::FillStyleType,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_14231fb70 {
void Scaleform_ArrayDataBase_dtor();

void Scaleform_Array_dtor(void)
{
    Scaleform_ArrayDataBase_dtor();
    return;
}
}   // namespace f4m_14231fb70

// @f4 0x14231fb70
// Scaleform::Array<Scaleform::Render::StrokeStyleType,2,Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Render::StrokeStyleType,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_14231fb80 {
namespace Scaleform
{
    // src: PC_PDB_2019 0x14231fb80
    namespace Render
    {
        struct StrokeStyleType;
    }

    template <class T, int Stat>
    struct AllocatorGH;

    // src: Reasoned from the array's storage size and default growth policy.
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        ~ArrayDataBase();
    };

    // src: PC_PDB_2019 0x14231fb80
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {};

    template <class DataType>
    class ArrayBase
    {
    protected:
        DataType Data;
    };

    template <class T, int Stat, class SizePolicy>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Stat>, SizePolicy> >
    {
    public:
        ~Array();
    };

    // src: PC_PDB_2019 0x14231fb80
    template <>
    Array<Render::StrokeStyleType, 2, ArrayDefaultPolicy>::~Array()
    {}
}
}   // namespace f4m_14231fb80

// @f4 0x14231fcd0
// Scaleform::GFx::MorphCharacterDef::~MorphCharacterDef   gfx_morphcharacter.cpp:36
namespace f4m_14231fce0 {
// src: PC_PDB_2019 0x14231fce0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eafc20[];
extern uint8_t DAT_142eea570[];
extern uint8_t DAT_142eeabd0[];
void Scaleform_RefCountImpl_Release(uint8_t*);

void GFx_MorphCharacterDef_dtor(uint8_t* a0)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142eeabd0;
    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(a0 + 0x30));
    }
    if ((*(uint64_t*)(a0 + 0x28) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(a0 + 0x28));
    }
    *(uint64_t*)(a0) = (uint64_t)DAT_142eea570;
    if ((((uint64_t*)(a0 + 0x20))[0] != (uint64_t)0)) {
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x20) + 0x10) + 0x10))((*(uint64_t*)(a0 + 0x20) + (uint64_t)0x10));
    }
    *(uint64_t*)(a0) = (uint64_t)DAT_142eafc20;
}
}   // namespace f4m_14231fce0

// @f4 0x14231fd30
// Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles>::operator=   sf_refcount.h:462
namespace f4m_14231fd40 {
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_op_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        Scaleform_RefCountImpl_Release(value1);
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    return arg1;
}
}   // namespace f4m_14231fd40

// @f4 0x14231fd80
// Scaleform::GFx::MorphCharacterDef::`scalar deleting destructor'
namespace f4m_14231fd90 {
struct ConstShapeWithStyles;
struct ShapeBaseCharacterDef;
struct GFxObjectInterface;
struct GCInterface;

struct ConstShapeWithStyles
{
    void* vfptr;
};

struct ShapeBaseCharacterDef
{
    void* vfptr;
    uint8_t pad08[0x18];
    GFxObjectInterface* pObject;
};

struct Scaleform_GFx_MorphCharacterDef
{
    ShapeBaseCharacterDef base;
    ConstShapeWithStyles* __restrict pShape1;
    ConstShapeWithStyles* pShape2;
};

struct GFxObjectInterface
{
    void* vfptr;
};

struct GCInterface
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf11();
    virtual void vf10();
    virtual void* vf12(void*);
};

extern void* DAT_142eeabd0;
extern void* __restrict DAT_142eea570;
extern void* DAT_142eafc20;
extern GCInterface* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountImpl_Release(ConstShapeWithStyles*);

// src: PC_PDB_2019 0x14231fd90
void* Scaleform_GFx_MorphCharacterDef_ScalarDeletingDestructor(Scaleform_GFx_MorphCharacterDef* __restrict self, unsigned int flags)
{
    self->base.vfptr = &DAT_142eeabd0;
    if (self->pShape2 != nullptr)
        Scaleform_RefCountImpl_Release(self->pShape2);
    if (self->pShape1 != nullptr)
        Scaleform_RefCountImpl_Release(self->pShape1);
    (&self->base.vfptr)[0] = &DAT_142eea570;
    if (self->base.pObject != nullptr)
    {
        void** vfptr = (void**)self->base.pObject;
        void* __restrict target = (int8_t*)self->base.pObject + 0x10;
        ((void(__fastcall*)(void*))((void**)vfptr[2])[2])(target);
    }
    self->base.vfptr = &DAT_142eafc20;
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->vf12(self);
    return self;
}
}   // namespace f4m_14231fd90

// @f4 0x14231fed0
// Scaleform::GFx::MorphCharacterDef::ComputeGeometryHash   gfx_morphcharacter.h:53
namespace f4m_14231fee0 {
// Returns zero.
int GFx_MorphCharacterDef_ComputeGeometryHash() { return 0; }
}   // namespace f4m_14231fee0

// @f4 0x142320110
// Scaleform::GFx::MorphCharacterDef::GetRectBoundsLocal   gfx_morphcharacter.h:46
namespace f4m_142320120 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
};



unsigned __int64 GFx_MorphCharacterDef_GetRectBoundsLocal(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V7();
	return auiArg1;
}
}   // namespace f4m_142320120

// @f4 0x142320130
// Scaleform::GFx::MorphCharacterDef::GetShape   gfx_morphcharacter.h:55
namespace f4m_142320140 {
// Owner of an 8-byte pointer at 0x28; the class is not identified yet.
class Unknown142320140 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void* GFx_MorphCharacterDef_GetShape();
};

// Returns the pointer stored at 0x28.
void* Unknown142320140::GFx_MorphCharacterDef_GetShape()
{
    return unk28;
}
}   // namespace f4m_142320140

// @f4 0x142320140
// Scaleform::GFx::MorphCharacterDef::IsEqualGeometry   gfx_morphcharacter.cpp:423
namespace f4m_142320150 {
// Always false (a trivial override).
bool GFx_MorphCharacterDef_IsEqualGeometry()
{
    return false;
}
}   // namespace f4m_142320150

// @f4 0x142320150
// Scaleform::GFx::MorphCharacterDef::NeedsResolving   gfx_morphcharacter.h:59
namespace f4m_142320160 {
struct FUN_142320160_Part
{
    uint8_t unk00[0x18];
    uint8_t flags; // 0x18
};

// Reasoned: whether either part (0x28, 0x30) has flag 4.
struct FUN_142320160_Object
{
    bool GFx_MorphCharacterDef_NeedsResolving() const;

    uint8_t              unk00[0x28];
    FUN_142320160_Part* first;  // 0x28
    FUN_142320160_Part* second; // 0x30
};

bool FUN_142320160_Object::GFx_MorphCharacterDef_NeedsResolving() const
{
    if ((first->flags & 4) || (second->flags & 4))
        return true;
    return false;
}
}   // namespace f4m_142320160

// @f4 0x142321c10
// Scaleform::GFx::Stream::ReadVariableCount   gfx_stream.h:330
namespace f4m_142321c20 {
// Buffered byte stream reader.
struct StreamReader
{
    void* vtable;           // 00
    uint64_t unk08;         // 08
    uint64_t unk10;         // 10
    uint64_t unk18;         // 18
    void* file;             // 20
    uint8_t currentByte;    // 28
    uint8_t unusedBits;     // 29
    uint16_t unk2A;         // 2A
    uint32_t unk2C;         // 2C
    uint64_t unk30;         // 30
    uint64_t unk38;         // 38
    uint64_t unk40;         // 40
    uint32_t unk48;         // 48
    uint32_t position;      // 4C
    uint32_t dataSize;      // 50
    uint32_t unk54;         // 54
    uint64_t unk58;         // 58
    uint8_t* buffer;        // 60

    void Align() { unusedBits = 0; }
    void GFx_Stream_PopulateBuffer1();
    void GFx_Stream_PopulateBuffer(int size);

    void EnsureBuffer(int size)
    {
        if (static_cast<int>(dataSize - position) < size)
            GFx_Stream_PopulateBuffer(size);
    }

    uint8_t ReadU8()
    {
        Align();
        if (static_cast<int>(dataSize - position) < 1)
            GFx_Stream_PopulateBuffer1();
        return buffer[position++];
    }

    uint16_t ReadU16()
    {
        Align();
        EnsureBuffer(2);
        uint16_t value = static_cast<uint16_t>(buffer[position]) | static_cast<uint16_t>(buffer[position + 1] << 8);
        position += 2;
        return value;
    }

    uint32_t GFx_Stream_ReadVariableCount();
};

uint32_t StreamReader::GFx_Stream_ReadVariableCount()
{
    uint32_t count = ReadU8();
    if (count == 0xFF)
        count = ReadU16();
    return count;
}
}   // namespace f4m_142321c20

// @f4 0x142b245e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_refcount.h:402
namespace f4m_142b245f0 {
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
}   // namespace f4m_142b245f0
