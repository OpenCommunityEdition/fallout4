#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <stdarg.h>
#include <string.h>

// @f4 0x1423186f0
// Scaleform::Render::ComputeBoundsFill<Scaleform::Render::Matrix2x4<float> >   render_boundbox.h:234
namespace f4m_142318700 {
uint64_t Scaleform_Render_ExpandBoundsToFill(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_ComputeBoundsFill(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0x7149f2ca;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0x7149f2ca;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xf149f2cau;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0xf149f2cau;
    Scaleform_Render_ExpandBoundsToFill(arg2, arg3, arg1, arg4);
    return arg1;
}
}   // namespace f4m_142318700

// @f4 0x142318bb0
// Scaleform::GFx::ConstShapeWithStyles::ConstShapeWithStyles   gfx_shapeswf.cpp:1361
namespace f4m_142318bc0 {
// src: PC_PDB_2019 0x142318bc0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eba650[];
extern uint8_t DAT_142eba6e0[];
void GFx_ConstShapeWithStyles_SetStyles(uint8_t*, uint32_t, uint8_t*, uint32_t, uint8_t*);

struct Vol142318bc0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint8_t* GFx_ConstShapeWithStyles_ctor(uint8_t* a0, uint8_t* a1)
{
    uint8_t t0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol142318bc0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eba650;
    *(uint64_t*)(a0 + 0x10) = *(uint64_t*)(a1 + 0x10);
    t0 = *(uint8_t*)(a1 + 0x18);
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint8_t*)(a0 + 0x18) = (uint8_t)t0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eba6e0;
    ((uint64_t*)(a0 + 0x30))[0] = (uint64_t)0;
    *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x48) = (uint64_t)0;
    GFx_ConstShapeWithStyles_SetStyles(a0, *(uint32_t*)(a1 + 0x28), (uint8_t*)*(uint64_t*)(a1 + 0x20), *(uint32_t*)(a1 + 0x2c), (uint8_t*)(((uint64_t)*(uint32_t*)(a1 + 0x28) << (uint8_t)0x4) + *(uint64_t*)(a1 + 0x20)));
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x48) = (uint64_t)0;
    ((uint64_t*)(a0 + 0x30))[0] = (uint64_t)0;
    ((uint64_t*)(a0 + 0x38))[0] = (uint64_t)0;
    return a0;
}
}   // namespace f4m_142318bc0

// @f4 0x1423192b0
// Scaleform::GFx::SwfShapeCharacterDef::SwfShapeCharacterDef   gfx_shapeswf.cpp:1517
namespace f4m_1423192c0 {
extern "C" char DAT_142eafc20[];
extern "C" char DAT_142eea5f0[];

namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef();
};

template <class T>
class AtomicValueBase {
public:
    volatile T Value;
    AtomicValueBase() {}
};

template <class T>
class AtomicInt : public AtomicValueBase<T> {
public:
    AtomicInt() {}
};

namespace Render {
class ShapeDataInterface : public RefCountVImpl {
public:
    uint64_t unk00;
    uint64_t unk08;
};

class MeshProvider_RCImpl {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void Release();
};

class ShapeMeshProvider {
public:
    uint64_t unk00;
    uint64_t unk08;
    MeshProvider_RCImpl rc;
};
}

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void vfn60();
    virtual void vfn68();
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const uint32_t* pinfo);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" Render::ShapeMeshProvider* Render_ShapeMeshProvider_ctor(void* mem, Render::ShapeDataInterface* pshape, Render::ShapeDataInterface* pother);

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
};

namespace GFx {
class ShapeDataBase : public Render::ShapeDataInterface {
public:
    const unsigned char* Paths;
    unsigned char Flags;
};

class ResourceId {
public:
    uint32_t Id;
    ResourceId() : Id(0x40000) {}
};

class ResourceBase {
public:
    void* vtable;
    ResourceBase() : vtable(DAT_142eafc20) {}
};

class Resource : public ResourceBase {
public:
    AtomicInt<int> RefCount;
    void* pLib;

    Resource() {
        RefCount.Value = 1;
        pLib = 0;
    }
};

class CharacterDef : public Resource {
public:
    ResourceId Id;
    uint32_t unk1c;
    CharacterDef() {}
};

class ShapeBaseCharacterDef : public CharacterDef {
public:
    Ptr<Render::ShapeMeshProvider> pShapeMeshProvider;
    ShapeBaseCharacterDef() {}
};

class SwfShapeCharacterDefBase : public ShapeBaseCharacterDef {
public:
    SwfShapeCharacterDefBase() {
        vtable = DAT_142eea5f0;
    }
};

class SwfShapeCharacterDef : public SwfShapeCharacterDefBase {
public:
    Ptr<ShapeDataBase> pShape;
    SwfShapeCharacterDef(ShapeDataBase* shp);
};

// src: PC_PDB_2019 0x1423192c0
SwfShapeCharacterDef::SwfShapeCharacterDef(ShapeDataBase* shp)
    : pShape(shp) {
    uint32_t allocStat = 2;
    void* mem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, 0x90, &allocStat);
    Render::ShapeMeshProvider* mesh = mem ? Render_ShapeMeshProvider_ctor(mem, pShape.pObject, 0) : 0;
    if (pShapeMeshProvider.pObject) {
        pShapeMeshProvider.pObject->rc.Release();
    }
    pShapeMeshProvider.pObject = mesh;
}
}
}
}   // namespace f4m_1423192c0

// @f4 0x142319370
// Scaleform::GFx::SwfShapeDecoder::SwfShapeDecoder   gfx_shapeswf.cpp:433
namespace f4m_142319380 {
// src: PDB 1.10.155 (function name)
// src: PDB 1.10.155 (parameter names, layouts, member names, the stream reader's names)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        struct ShapePosInfo
        {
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
        // src: PDB 1.10.155 (members, constructor and its parameters, ReadUInt4): a bit reader over SWF data, most
        // significant bit first. ReadUInt4 is forced inline because the library itself declares it so.
        struct StreamContext
        {
            // reads from the start of the data, with no size limit unless one is given
            StreamContext(const unsigned char* pdata, unsigned __int64 sz = static_cast<unsigned __int64>(-1))
                : pData(pdata), DataSize(sz), CurByteIndex(0), CurBitIndex(0)
            {
            }

            // a four-bit field starting at the current bit, which may run into the next byte
            __forceinline unsigned int ReadUInt4()
            {
                unsigned int value;
                switch (CurBitIndex)
                {
                case 0:
                    value = pData[CurByteIndex] >> 4;
                    CurBitIndex += 4;
                    break;
                case 1:
                    value = (pData[CurByteIndex] >> 3) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 2:
                    value = (pData[CurByteIndex] >> 2) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 3:
                    value = (pData[CurByteIndex] >> 1) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 4:
                    value = pData[CurByteIndex] & 0x0F;
                    CurBitIndex = 0;
                    ++CurByteIndex;
                    break;
                case 5:
                    value = ((pData[CurByteIndex] & 0x07) << 1) | (pData[CurByteIndex + 1] >> 7);
                    CurBitIndex = 1;
                    ++CurByteIndex;
                    break;
                case 6:
                    value = ((pData[CurByteIndex] & 0x03) << 2) | (pData[CurByteIndex + 1] >> 6);
                    CurBitIndex = 2;
                    ++CurByteIndex;
                    break;
                case 7:
                    value = ((pData[CurByteIndex] & 0x01) << 3) | (pData[CurByteIndex + 1] >> 5);
                    CurBitIndex = 3;
                    ++CurByteIndex;
                    break;
                default:
                    value = 0;
                    break;
                }
                return value;
            }

            const unsigned char* pData;
            unsigned __int64 DataSize;
            unsigned __int64 CurByteIndex;
            unsigned int CurBitIndex;
        };

        // src: PDB 1.10.155 (members)
        class SwfShapeDecoder
        {
        public:
            SwfShapeDecoder(Render::ShapePosInfo* pos, const unsigned char* shapeData, float sfactor);

            StreamContext Stream;
            Render::ShapePosInfo* Pos;
        };

        // Starts decoding shapeData at the position pos holds. The first time, the shape's header is read: the bit
        // widths of the fill and stroke style indices, taken from the data, or from the packed position when decoding
        // resumes inside the data; the pen and the styles are reset. Later, the reader just moves to the position.
        SwfShapeDecoder::SwfShapeDecoder(Render::ShapePosInfo* pos, const unsigned char* shapeData, float sfactor)
            : Stream(shapeData), Pos(pos)
        {
            if (!Pos->Initialized)
            {
                Pos->Sfactor = sfactor;
                Pos->FillBase = Pos->StrokeBase = 0;
                if (pos->Pos == 0)
                {
                    Pos->NumFillBits = Stream.ReadUInt4();
                    Pos->NumStrokeBits = Stream.ReadUInt4();
                }
                else
                {
                    // the packed position: byte index above bit 11, the two widths, the bit index in the low bits
                    Pos->NumFillBits = (pos->Pos >> 7) & 0xF;
                    Pos->NumStrokeBits = (pos->Pos >> 3) & 0xF;
                    Stream.CurByteIndex = pos->Pos >> 11;
                    Stream.CurBitIndex = pos->Pos & 7;
                }
                Pos->LastX = Pos->LastY = 0;
                Pos->Fill0 = Pos->Fill1 = Pos->Stroke = 0;
                Pos->Initialized = true;
            }
            else
            {
                Stream.CurByteIndex = pos->Pos >> 11;
                Stream.CurBitIndex = pos->Pos & 7;
            }
        }
    }
}
}   // namespace f4m_142319380

// @f4 0x1423198a0
// Scaleform::GFx::ConstShapeWithStyles::~ConstShapeWithStyles   gfx_shapeswf.cpp:1369
namespace f4m_1423198b0 {
extern char DAT_142eba6e0;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* obj);
void Scaleform_RefCountImplCore_dtor(void* self);

// Slot 12 of the global heap allocator's vtable releases a block.
struct AllocVTable {
    void* reserved[12];
    void (*release)(void* allocator, void* block);
};

struct Allocator {
    AllocVTable* vtable;
};

struct Target {
    void* vptr;
    char reserved08[0x18];
    char* data;
    uint32_t firstCount;
    uint32_t secondCount;
};

// GFx_ConstShapeWithStyles_dtor: releases the two pointer tables held by the target.
void GFx_ConstShapeWithStyles_dtor(Target* self)
{
    char* p = self->data;
    uint32_t j = 0;
    uint32_t i = 0;

    self->vptr = &DAT_142eba6e0;

    if (self->firstCount > j) {
        do {
            void* q = *(void**)(p + 8);
            if (q != NULL) Scaleform_RefCountImpl_Release(q);
            ++i;
            p += 0x10;
        } while (i < self->firstCount);
    }

    if (self->secondCount > j) {
        p += 0x18;
        do {
            void* second = *(void**)(p + 8);
            if (second != NULL) Scaleform_RefCountImpl_Release(second);
            void* first = *(void**)(p);
            if (first != NULL) Scaleform_RefCountImpl_Release(first);
            ++j;
            p += 0x28;
        } while (j < self->secondCount);
    }

    Allocator* allocator = (Allocator*)Scaleform_Memory_pGlobalHeap;
    allocator->vtable->release(allocator, self->data);
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_1423198b0

// @f4 0x1423199e0
// Scaleform::GFx::ShapeSwfReader::~ShapeSwfReader
namespace f4m_1423199f0 {
struct Object;

struct Member10_Object
{
	char data[0x18];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member28_Object k28;
};

void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*);

void GFx_ShapeSwfReader_dtor(Object* apThis)
{
	Scaleform_ArrayDataBase_dtor(&apThis->k28);
	Scaleform_ArrayDataBase_dtor_2(&apThis->k10);
}
}   // namespace f4m_1423199f0

// @f4 0x142319fb0
// Scaleform::GFx::SwfShapeCharacterDef::BindResourcesInStyles   gfx_shapeswf.cpp:1535
namespace f4m_142319fc0 {
namespace Scaleform {
class RefCountVImpl;
}
uint8_t * GFx_SwfShapeCharacterDef_BindResourcesInStyles(uint8_t *self,uint8_t *a1, uint8_t *a2);
namespace Scaleform {
class RefCountVImpl {
public:
    void Release();
};
}

extern int64_t * Scaleform_Memory_pGlobalHeap;

uint64_t Render_ShapeMeshProvider_ctor(uint8_t *, uint8_t *, uint8_t *);

uint8_t * GFx_SwfShapeCharacterDef_BindResourcesInStyles(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *this_00;
    uint64_t v2;
    uint32_t home_8;

    w_v1.v = (uint8_t *)(*(uint64_t (**)(int64_t *))(**(int64_t **)(self + 0x28) + 0x80))(*(int64_t **)(self + 0x28));
    (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)w_v1.v + 0x88))(w_v1.v,a2);
    home_8 = 2;
    this_00 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint8_t *, uint64_t, uint32_t *))(*Scaleform_Memory_pGlobalHeap + 0x70))(Scaleform_Memory_pGlobalHeap,self,0x90,&home_8);
    v2 = 0;
    *(uint64_t *)a1 = (this_00 != (uint8_t *)0x0 ? Render_ShapeMeshProvider_ctor(this_00,w_v1.v,(uint8_t *)0x0) : v2);
    ((Scaleform::RefCountVImpl *)(w_v1.v))->Release();
    return a1;
}
}   // namespace f4m_142319fc0

// @f4 0x14231a100
// Scaleform::GFx::ConstShapeNoStyles::Clone   gfx_shapeswf.cpp:1354
namespace f4m_14231a110 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object2* vf14(void*, int, void*);
};

struct Object2
{
    void* m0;
    volatile unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    unsigned char m18;
    __forceinline Object2(const Object2& rhs_) : m0(rhs_.m0), m8(rhs_.m8), m10(rhs_.m10), m18(rhs_.m18) { memcpy(padc, rhs_.padc, sizeof(padc)); }
    Object2() {}
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10;
    unsigned char m18;
    Object3& operator=(const Object3& rhs_) { m10 = rhs_.m10; m18 = rhs_.m18; memcpy(pad0, rhs_.pad0, sizeof(pad0)); return *this; }
    Object2* GFx_ConstShapeNoStyles_Clone();
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eba650[];
extern unsigned char DAT_142eca500[];

Object2* Object3::GFx_ConstShapeNoStyles_Clone()
{
    int tmp;
    tmp = 0x47;
    Object2* result = Scaleform_Memory_pGlobalHeap->vf14(this, 0x20, &tmp);
    if (0 != result)
    {
        (&result->m0)[0] = DAT_142d274a0;
        result->m8 = 1;
        result->m0 = DAT_142eba650;
        result->m10 = this->m10;
        result->m18 = this->m18;
        result->m0 = DAT_142eca500;
        return result;
    }
    return 0;
}
}   // namespace f4m_14231a110

// @f4 0x14231a180
// Scaleform::GFx::ConstShapeWithStyles::Clone   gfx_shapeswf.cpp:1384
namespace f4m_14231a190 {
class DispatchInterface14231a190_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint64_t) = 0;
};
uint64_t GFx_ConstShapeWithStyles_ctor(uint64_t, uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t GFx_ConstShapeWithStyles_Clone(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value1 = Scaleform_Memory_pGlobalHeap;
    outputValue1 = 0x47;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14231a190_29*>(value1)->Invoke(arg1, 0x50, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = GFx_ConstShapeWithStyles_ctor(callResult1, arg1);
        return callResult2;
    }
    return callResult1;
}
}   // namespace f4m_14231a190

// @f4 0x14231a360
// Scaleform::GFx::StrokeStyleSwfReader::ConvertSwfLineStyles   gfx_shapeswf.cpp:302
namespace f4m_14231a370 {
// src: reasoned name — flag-mask normalizer. Copies the low ten flag bits into
// the result, with a combined-flag case for the pair of bits 1 and 2.
uint32_t NormalizeFlagMask(uint32_t flags) {
    uint32_t result = 0;
    if (flags & 1u) result = 1u;
    if (flags & 2u) result |= 2u;
    if (flags & 4u) result |= 4u;
    if ((flags & 6u) == 6u) result = 6u;
    if (flags & 0x10u) result |= 0x10u;
    if (flags & 0x20u) result |= 0x20u;
    if (flags & 0x40u) result |= 0x40u;
    if (flags & 0x80u) result |= 0x80u;
    if (flags & 0x100u) result |= 0x100u;
    if (flags & 0x200u) result |= 0x200u;
    if (flags & 8u) result |= 8u;
    return result;
}
}   // namespace f4m_14231a370

// @f4 0x14231a760
// Scaleform::GFx::ConstShapeWithStyles::GetFillStyle   gfx_shapeswf.cpp:1390
namespace f4m_14231a770 {
extern "C" void Scaleform_RefCountImpl_AddRef(void*);
extern "C" void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform {
namespace Render {

struct ComplexFill {
    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    void Release() { Scaleform_RefCountImpl_Release(this); }
};

struct Ptr {
    ComplexFill* pObject;
    Ptr& operator=(const Ptr& other) {
        if (other.pObject) other.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = other.pObject;
        return *this;
    }
};

struct FillStyleType {
    unsigned long Color;
    Ptr pFill;
};

}
namespace GFx {

struct ShapeDataBase {
    virtual void reservedVirtual() {}
    unsigned char reserved[24];
};

class ConstShapeWithStyles : public ShapeDataBase {
    Render::FillStyleType* Styles;
    unsigned int FillStylesNum;
    unsigned int StrokeStylesNum;
    double bounds[4];
public:
    virtual void GetFillStyle(unsigned int idx, Render::FillStyleType* p) const;
};

}
}

// src: PC_PDB_2019 0x14231a770
void Scaleform::GFx::ConstShapeWithStyles::GetFillStyle(unsigned int idx, Scaleform::Render::FillStyleType* p) const
{
    p[0] = Styles[idx - 1];
}
}   // namespace f4m_14231a770

// @f4 0x14231a990
// Scaleform::GFx::ConstShapeWithStyles::GetStrokeStyle   gfx_shapeswf.cpp:1397
namespace f4m_14231a9a0 {
namespace Scaleform {
namespace Render {
struct StrokeStyleType {
  StrokeStyleType& operator=(const StrokeStyleType& other);
};
}
}

struct ConstShapeWithStyles {
  uint64_t groups;
  uint32_t styleCount;
};

// Returns the stroke style at the given index through the caller's destination.
Scaleform::Render::StrokeStyleType& GFx_ConstShapeWithStyles_GetStrokeStyle(const ConstShapeWithStyles* self,
                                                    uint32_t index,
                                                    Scaleform::Render::StrokeStyleType& dest)
{
  uint32_t count = *(const uint32_t*)((const char*)self + 0x28);
  return dest = *(Scaleform::Render::StrokeStyleType*)((uint64_t)(index - 1) * 0x28 +
                                                         (uint64_t)count * 0x10 +
                                                         *(const uint64_t*)((const char*)self + 0x20));
}
}   // namespace f4m_14231a9a0

// @f4 0x14231a9c0
// Scaleform::GFx::ShapeSwfReader::GetStrokeStyleCount   gfx_shapeswf.cpp:685
namespace f4m_14231a9d0 {
struct Record_14231a9d0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int GFx_ShapeSwfReader_GetStrokeStyleCount(const Record_14231a9d0* record)
{
    return record->unk30;
}
}   // namespace f4m_14231a9d0

// @f4 0x14231ab30
// Scaleform::GFx::ConstShapeNoStyles::Read   gfx_shapeswf.cpp:1348
namespace f4m_14231ab40 {
struct Arg1;
struct Type1_38;
struct Localm48;

struct Arg1
{
	char pad00[0x38];
	Type1_38* p38;
};

struct Type1_38
{
	char pad00[0x30];
	unsigned __int64 u30;
};

struct Localm48
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

unsigned char GFx_ShapeSwfReader_Read(void*, Arg1*, unsigned __int64, unsigned __int64, unsigned char);
void Scaleform_ArrayDataBase_dtor(void*);
void Scaleform_ArrayDataBase_dtor_2(void*);

unsigned char GFx_ConstShapeNoStyles_Read(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	Localm48 kLocalm48;
	Type1_38* v0 = (Type1_38*)apArg1->p38;
	kLocalm48.u0 = auiArg0;
	unsigned __int64 v1 = v0->u30;
	kLocalm48.u10 = 0;
	kLocalm48.u18 = 0;
	kLocalm48.u20 = 0;
	kLocalm48.u28 = 0;
	kLocalm48.u30 = 0;
	kLocalm48.u38 = 0;
	kLocalm48.u8 = (unsigned __int64)v1;
	unsigned char r0 = GFx_ShapeSwfReader_Read(&kLocalm48, apArg1, auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4));
	unsigned int v2 = (unsigned char)r0;
	Scaleform_ArrayDataBase_dtor(&kLocalm48.u28);
	Scaleform_ArrayDataBase_dtor_2(&kLocalm48.u10);
	return (unsigned char)v2;
}
}   // namespace f4m_14231ab40

// @f4 0x14231c1e0
// Scaleform::GFx::ShapeDataBase::ReadEdge   gfx_shapeswf.cpp:1322
namespace f4m_14231c1f0 {
// Shape decoding state carried across ReadEdge calls.
namespace Scaleform { namespace Render {

enum PathEdgeType {
    PathEdge_None,
    PathEdge_Line,
    PathEdge_Quadratic,
    PathEdge_Cubic
};

// Where the decoder is in the shape's path stream, plus the scale and fill/stroke bits read so far.
struct ShapePosInfo {
    unsigned int Pos;          // 0x00  packed byte, bit and fill/stroke position
    int StartX;                // 0x04
    int StartY;                // 0x08
    int LastX;                 // 0x0c
    int LastY;                 // 0x10
    unsigned int FillBase;     // 0x14
    unsigned int StrokeBase;   // 0x18
    unsigned int NumFillBits;  // 0x1c
    unsigned int NumStrokeBits;// 0x20
    unsigned int Fill0;        // 0x24
    unsigned int Fill1;        // 0x28
    unsigned int Stroke;       // 0x2c
    float Sfactor;             // 0x30
    bool Initialized;          // 0x34
};

// The shape data interface the path readers derive from.
class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();

    long long Reserved;  // 0x08  base member this reader does not touch
};

}}

namespace Scaleform { namespace GFx {

// One decoded path edge: the control point and the end point, both in twips.
struct Edge {
    int Cx;          // 0x00
    int Cy;          // 0x04
    int Ax;          // 0x08
    int Ay;          // 0x0c
    bool IsCurve;    // 0x10
};

// Reads bit-packed SWF shape records; keeps the stream and bit position between edges.
class SwfShapeDecoder {
public:
    const unsigned char* pData;         // 0x00  the path bytes
    long long LastPos;                  // 0x08
    unsigned long long BytePos;         // 0x10  byte offset of the bit stream cursor
    unsigned int BitPos;                // 0x18  bit inside that byte, 0 to 7
    Scaleform::Render::ShapePosInfo* pPos; // 0x20
};

class ShapeDataBase : public Scaleform::Render::ShapeDataInterface {
public:
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo* pos, float* coord) const;

    const unsigned char* Paths;  // 0x10
    unsigned char Flags;         // 0x18
};

}}

static_assert(offsetof(Scaleform::GFx::ShapeDataBase, Paths) == 0x10, "Paths offset");
static_assert(offsetof(Scaleform::GFx::ShapeDataBase, Flags) == 0x18, "Flags offset");
static_assert(sizeof(Scaleform::GFx::Edge) == 0x14, "Edge size");

void* GFx_SwfShapeDecoder_ctor(Scaleform::GFx::SwfShapeDecoder* apThis, Scaleform::Render::ShapePosInfo* apPos,
                    const unsigned char* apData, float aScale);
Scaleform::Render::PathEdgeType GFx_SwfShapeDecoder_ReadEdge(Scaleform::GFx::SwfShapeDecoder* apThis, Scaleform::GFx::Edge* apEdge);

extern const float DAT_142c54428;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x14231c1f0
Scaleform::Render::PathEdgeType Scaleform::GFx::ShapeDataBase::ReadEdge(Scaleform::Render::ShapePosInfo* pos, float* coord) const
{
    const float scale = (Flags & 2) ? DAT_142c54428 : DAT_142c48d60;
    Scaleform::GFx::SwfShapeDecoder decoder;
    GFx_SwfShapeDecoder_ctor(&decoder, pos, Paths, scale);
    Scaleform::GFx::Edge edge;
    Scaleform::Render::PathEdgeType edgeType = Scaleform::Render::PathEdge_None;

    if (decoder.pData[decoder.BytePos] & (1 << (7 - decoder.BitPos))) {
        edgeType = GFx_SwfShapeDecoder_ReadEdge(&decoder, &edge);
        if (edgeType == Scaleform::Render::PathEdge_Quadratic) {
            coord[0] = (float)edge.Cx * pos->Sfactor;
            coord[1] = (float)edge.Cy * pos->Sfactor;
            coord[2] = (float)edge.Ax * pos->Sfactor;
            coord[3] = (float)edge.Ay * pos->Sfactor;
        } else {
            coord[0] = (float)edge.Ax * pos->Sfactor;
            coord[1] = (float)edge.Ay * pos->Sfactor;
        }
    }

    Scaleform::Render::ShapePosInfo* pPos = decoder.pPos;
    pPos->Pos = ((((unsigned int)decoder.BytePos << 4) | (pPos->NumFillBits & 0xF)) << 4
                 | (pPos->NumStrokeBits & 0xF)) << 3 | (decoder.BitPos & 7);
    return edgeType;
}
}   // namespace f4m_14231c1f0

// @f4 0x14231c310
// Scaleform::GFx::SwfShapeDecoder::ReadEdge   gfx_shapeswf.cpp:488
namespace f4m_14231c320 {
// Decodes one edge record of a packed shape: a quadratic curve (control and anchor deltas) or a straight
// line (general, horizontal or vertical), relative to the current pen position.

struct PenPosition
{
    uint8_t unk00[0xc];
    int32_t x;   // +0x0c
    int32_t y;   // +0x10
};

struct ShapeEdge
{
    int32_t controlX;
    int32_t controlY;
    int32_t anchorX;
    int32_t anchorY;
    bool curve;
};

inline void SkipStreamBit(uint64_t& bytePos, uint32_t& bitPos)
{
    ++bitPos;
    if (bitPos >= 8)
    {
        ++bytePos;
        bitPos = 0;
    }
}

inline uint32_t ReadStreamBit(const uint8_t* data, uint64_t& bytePos, uint32_t& bitPos)
{
    uint32_t pos = bitPos;
    uint32_t bit = (1 << (7 - pos)) & data[bytePos];
    bitPos = pos + 1;
    if (bitPos >= 8)
    {
        bitPos = 0;
        ++bytePos;
    }
    return bit;
}

struct ShapeEdgeReader
{
    const uint8_t* data;
    uint64_t size;
    uint64_t bytePos;      // +0x10
    uint32_t bitPos;       // +0x18
    PenPosition* pen;      // +0x20

    uint32_t GFx_StreamContext_ReadUInt(uint32_t bitCount);

    void SkipBit() { SkipStreamBit(bytePos, bitPos); }
    uint32_t ReadBit() { return ReadStreamBit(data, bytePos, bitPos); }

    int32_t ReadSInt(uint32_t bitCount)
    {
        int32_t value = GFx_StreamContext_ReadUInt(bitCount);
        if (value & (1 << (bitCount - 1)))
            value |= -1 << bitCount;
        return value;
    }

    int GFx_SwfShapeDecoder_ReadEdge(ShapeEdge* edge);
};

int ShapeEdgeReader::GFx_SwfShapeDecoder_ReadEdge(ShapeEdge* edge)
{
    SkipBit();
    if (ReadBit() == 0)
    {
        // Four-bit field: the bit count of each delta, minus two.
        uint32_t countField;
        switch (bitPos)
        {
        case 0:
            countField = data[bytePos] >> 4;
            bitPos = 4;
            break;
        case 1:
            countField = (data[bytePos] >> 3) & 0xf;
            bitPos = 5;
            break;
        case 2:
            countField = (data[bytePos] >> 2) & 0xf;
            bitPos = 6;
            break;
        case 3:
            countField = (data[bytePos] >> 1) & 0xf;
            bitPos = 7;
            break;
        case 4:
            countField = data[bytePos] & 0xf;
            bitPos = 0;
            ++bytePos;
            break;
        case 5:
            countField = ((data[bytePos] & 7) << 1) | (data[bytePos + 1] >> 7);
            bitPos = 1;
            ++bytePos;
            break;
        case 6:
            countField = ((data[bytePos] & 3) << 2) | (data[bytePos + 1] >> 6);
            bitPos = 2;
            ++bytePos;
            break;
        case 7:
            countField = ((data[bytePos] & 1) << 3) | (data[bytePos + 1] >> 5);
            bitPos = 3;
            ++bytePos;
            break;
        default:
            countField = 0;
            break;
        }
        uint32_t bitCount = countField + 2;
        int32_t controlX = ReadSInt(bitCount);
        int32_t controlY = ReadSInt(bitCount);
        int32_t anchorX = ReadSInt(bitCount);
        int32_t anchorY = ReadSInt(bitCount);

        edge->controlX = pen->x + controlX;
        edge->controlY = pen->y + controlY;
        pen->x += controlX + anchorX;
        pen->y += controlY + anchorY;
        edge->anchorX = pen->x;
        edge->anchorY = pen->y;
        edge->curve = true;
        return 2;
    }

    uint32_t countField;
    switch (bitPos)
    {
    case 0:
        countField = data[bytePos] >> 4;
        bitPos = 4;
        break;
    case 1:
        countField = (data[bytePos] >> 3) & 0xf;
        bitPos = 5;
        break;
    case 2:
        countField = (data[bytePos] >> 2) & 0xf;
        bitPos = 6;
        break;
    case 3:
        countField = (data[bytePos] >> 1) & 0xf;
        bitPos = 7;
        break;
    case 4:
        countField = data[bytePos] & 0xf;
        bitPos = 0;
        ++bytePos;
        break;
    case 5:
        countField = ((data[bytePos] & 7) << 1) | (data[bytePos + 1] >> 7);
        bitPos = 1;
        ++bytePos;
        break;
    case 6:
        countField = ((data[bytePos] & 3) << 2) | (data[bytePos + 1] >> 6);
        bitPos = 2;
        ++bytePos;
        break;
    case 7:
        countField = ((data[bytePos] & 1) << 3) | (data[bytePos + 1] >> 5);
        bitPos = 3;
        ++bytePos;
        break;
    default:
        countField = 0;
        break;
    }
    uint32_t bitCount = countField + 2;
    bool general = ReadBit() != 0;
    edge->curve = false;
    int32_t deltaX = 0;
    int32_t deltaY = 0;
    if (general)
    {
        deltaX = GFx_StreamContext_ReadUInt(bitCount);
        if (deltaX & (1 << (bitCount - 1)))
            deltaX |= -1 << bitCount;
        deltaY = ReadSInt(bitCount);
    }
    else
    {
        uint32_t pos = bitPos;
        uint32_t vertical = (1 << (7 - pos)) & data[bytePos];
        bitPos = pos + 1;
        if (bitPos >= 8)
        {
            bitPos = 0;
            ++bytePos;
        }
        if (vertical == 0)
            deltaX = ReadSInt(bitCount);
        else
            deltaY = ReadSInt(bitCount);
    }

    edge->anchorX = pen->x + deltaX;
    edge->anchorY = pen->y + deltaY;
    pen->x += deltaX;
    pen->y += deltaY;
    return 1;
}
}   // namespace f4m_14231c320

// @f4 0x14231c9f0
// Scaleform::GFx::SwfShapeDecoder::ReadNonEdgeRec   gfx_shapeswf.cpp:557
namespace f4m_14231ca00 {
// src: PC_PDB_2019 0x14231ca00 (function name)
// src: PDB 1.10.155 (parameter name, layouts, member and enumerator names, the stream readers' names)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (members)
        struct ShapePosInfo
        {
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
        // src: PDB 1.10.155 (members and readers): a bit reader over SWF data, most significant bit first. The readers
        // below are forced inline because the library declares them so.
        struct StreamContext
        {
            unsigned int ReadUInt(unsigned int width);

            // moves to the start of the next byte unless already there
            __forceinline void Align()
            {
                if (CurBitIndex != 0)
                    ++CurByteIndex;
                CurBitIndex = 0;
            }

            __forceinline unsigned char ReadU8()
            {
                Align();
                return pData[CurByteIndex++];
            }

            __forceinline bool ReadUInt1()
            {
                unsigned int bit = pData[CurByteIndex] & (1 << (7 - CurBitIndex));
                ++CurBitIndex;
                if (CurBitIndex >= 8)
                {
                    CurBitIndex = 0;
                    ++CurByteIndex;
                }
                return bit != 0;
            }

            // a four-bit field starting at the current bit, which may run into the next byte
            __forceinline unsigned int ReadUInt4()
            {
                unsigned int value;
                switch (CurBitIndex)
                {
                case 0:
                    value = pData[CurByteIndex] >> 4;
                    CurBitIndex += 4;
                    break;
                case 1:
                    value = (pData[CurByteIndex] >> 3) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 2:
                    value = (pData[CurByteIndex] >> 2) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 3:
                    value = (pData[CurByteIndex] >> 1) & 0x0F;
                    CurBitIndex += 4;
                    break;
                case 4:
                    value = pData[CurByteIndex] & 0x0F;
                    CurBitIndex = 0;
                    ++CurByteIndex;
                    break;
                case 5:
                    value = ((pData[CurByteIndex] & 0x07) << 1) | (pData[CurByteIndex + 1] >> 7);
                    CurBitIndex = 1;
                    ++CurByteIndex;
                    break;
                case 6:
                    value = ((pData[CurByteIndex] & 0x03) << 2) | (pData[CurByteIndex + 1] >> 6);
                    CurBitIndex = 2;
                    ++CurByteIndex;
                    break;
                case 7:
                    value = ((pData[CurByteIndex] & 0x01) << 3) | (pData[CurByteIndex + 1] >> 5);
                    CurBitIndex = 3;
                    ++CurByteIndex;
                    break;
                default:
                    value = 0;
                    break;
                }
                return value;
            }

            // a five-bit field starting at the current bit, which may run into the next byte
            __forceinline unsigned int ReadUInt5()
            {
                unsigned int value;
                switch (CurBitIndex)
                {
                case 0:
                    value = pData[CurByteIndex] >> 3;
                    CurBitIndex += 5;
                    break;
                case 1:
                    value = (pData[CurByteIndex] >> 2) & 0x1F;
                    CurBitIndex += 5;
                    break;
                case 2:
                    value = (pData[CurByteIndex] >> 1) & 0x1F;
                    CurBitIndex += 5;
                    break;
                case 3:
                    value = pData[CurByteIndex] & 0x1F;
                    CurBitIndex = 0;
                    ++CurByteIndex;
                    break;
                case 4:
                    value = ((pData[CurByteIndex] & 0x0F) << 1) | (pData[CurByteIndex + 1] >> 7);
                    CurBitIndex = 1;
                    ++CurByteIndex;
                    break;
                case 5:
                    value = ((pData[CurByteIndex] & 0x07) << 2) | (pData[CurByteIndex + 1] >> 6);
                    CurBitIndex = 2;
                    ++CurByteIndex;
                    break;
                case 6:
                    value = ((pData[CurByteIndex] & 0x03) << 3) | (pData[CurByteIndex + 1] >> 5);
                    CurBitIndex = 3;
                    ++CurByteIndex;
                    break;
                case 7:
                    value = ((pData[CurByteIndex] & 0x01) << 4) | (pData[CurByteIndex + 1] >> 4);
                    CurBitIndex = 4;
                    ++CurByteIndex;
                    break;
                default:
                    value = 0;
                    break;
                }
                return value;
            }

            // a two's complement field of the given width
            __forceinline int ReadSInt(unsigned int width)
            {
                int value = (int)ReadUInt(width);
                if (value & (1 << (width - 1)))
                    value |= -1 << width;
                return value;
            }

            const unsigned char* pData;
            unsigned __int64 DataSize;
            unsigned __int64 CurByteIndex;
            unsigned int CurBitIndex;
        };

        // src: PDB 1.10.155 (members)
        class SwfShapeDecoder
        {
        public:
            Render::ShapePathType ReadNonEdgeRec(Render::ShapePathType retVal);

            StreamContext Stream;
            Render::ShapePosInfo* Pos;
        };

        // Reads a shape record that is not an edge: the end of the shape, or a change of position and styles, which may
        // start a new layer with its own style numbering. Returns retVal unless the record ends the shape or starts a
        // layer.
        Render::ShapePathType SwfShapeDecoder::ReadNonEdgeRec(Render::ShapePathType retVal)
        {
            Stream.ReadUInt1(); // the record kind, known to be zero here

            unsigned int changes = Stream.ReadUInt5();
            if (changes == 0)
            {
                retVal = Render::Shape_EndShape;
            }
            else
            {
                if (changes & 0x01)
                {
                    // a new pen position
                    unsigned int moveBits = Stream.ReadUInt5();
                    Pos->LastX = Stream.ReadSInt(moveBits);
                    Pos->LastY = Stream.ReadSInt(moveBits);
                }
                if ((changes & 0x02) && Pos->NumFillBits > 0)
                {
                    unsigned int fill = Stream.ReadUInt(Pos->NumFillBits);
                    if (fill > 0)
                        fill += Pos->FillBase;
                    Pos->Fill0 = fill;
                }
                if ((changes & 0x04) && Pos->NumFillBits > 0)
                {
                    int fill = Stream.ReadUInt(Pos->NumFillBits);
                    if (fill > 0)
                        fill += Pos->FillBase;
                    Pos->Fill1 = fill;
                }
                if ((changes & 0x08) && Pos->NumStrokeBits > 0)
                {
                    int stroke = Stream.ReadUInt(Pos->NumStrokeBits);
                    if (stroke > 0)
                        stroke += Pos->StrokeBase;
                    Pos->Stroke = stroke;
                }
                if (changes & 0x10)
                {
                    // a new layer: its styles are numbered after the ones read so far
                    retVal = Render::Shape_NewLayer;
                    Pos->Fill0 = Pos->Fill1 = Pos->Stroke = 0;
                    Stream.Align();

                    unsigned int fillBase = Stream.ReadU8();
                    if (fillBase != 0)
                    {
                        fillBase = (unsigned int)Stream.ReadU8() << 16;
                        fillBase |= (unsigned int)Stream.ReadU8() << 8;
                        fillBase |= (unsigned int)Stream.ReadU8();
                    }
                    unsigned int strokeBase = Stream.ReadU8();
                    if (strokeBase == 0xFF)
                    {
                        strokeBase = (unsigned int)Stream.ReadU8() << 16;
                        strokeBase |= (unsigned int)Stream.ReadU8() << 8;
                        strokeBase |= (unsigned int)Stream.ReadU8();
                    }
                    Pos->FillBase = fillBase;
                    Pos->StrokeBase = strokeBase;
                    Pos->NumFillBits = Stream.ReadUInt4();
                    Pos->NumStrokeBits = Stream.ReadUInt4();
                }
            }
            return retVal;
        }
    }
}
}   // namespace f4m_14231ca00

// @f4 0x14231d200
// Scaleform::GFx::ShapeDataBase::ReadPathInfo   gfx_shapeswf.cpp:1299
namespace f4m_14231d210 {
namespace Scaleform {
namespace Render {

enum ShapePathType {
    Shape_EndShape = 0,
    Shape_NewPath = 1,
    Shape_NewLayer = 2,
    Shape_NewLayerQuad = 3
};

struct ShapePosInfo {
    unsigned int Pos;           // 0x00
    int StartX;                 // 0x04
    int StartY;                 // 0x08
    int LastX;                  // 0x0c
    int LastY;                  // 0x10
    unsigned int FillBase;      // 0x14
    unsigned int StrokeBase;    // 0x18
    unsigned int NumFillBits;   // 0x1c
    unsigned int NumStrokeBits; // 0x20
    unsigned int Fill0;         // 0x24
    unsigned int Fill1;         // 0x28
    unsigned int Stroke;        // 0x2c
    float Sfactor;              // 0x30
    bool Initialized;           // 0x34
};

} // namespace Render

namespace GFx {

class SwfShapeDecoder {
public:
    Render::ShapePathType ReadNonEdgeRec(Render::ShapePathType retVal);

    const unsigned char* pData;       // 0x00
    unsigned __int64 DataSize;        // 0x08
    unsigned __int64 CurByteIndex;    // 0x10
    unsigned int CurBitIndex;         // 0x18
    unsigned int pad;                 // 0x1c
    Render::ShapePosInfo* Pos;        // 0x20
};

} // namespace GFx
} // namespace Scaleform

extern "C" {
extern const float DAT_142c54428;
extern const float DAT_142c48d60;
void* GFx_SwfShapeDecoder_ctor(void* decoder, Scaleform::Render::ShapePosInfo* pos,
                    const unsigned char* paths, float sfactor);
}

namespace Scaleform {
namespace GFx {

class ShapeDataBase {
public:
    virtual Render::ShapePathType ReadPathInfo(Render::ShapePosInfo* pos,
                                               float* coord, unsigned int* styles) const;
private:
    char pad0[8];
    const unsigned char* Paths;
    unsigned char Flags;
    char pad1[7];
};

// src: PC_PDB_2019 0x14231d210
Render::ShapePathType ShapeDataBase::ReadPathInfo(Render::ShapePosInfo* pos,
                                                  float* coord, unsigned int* styles) const
{
    float sfactor = (Flags & 2) ? DAT_142c54428 : DAT_142c48d60;
    SwfShapeDecoder decoder;
    GFx_SwfShapeDecoder_ctor(&decoder, pos, Paths, sfactor);

    Render::ShapePathType retVal = Render::Shape_NewPath;
    while (retVal != Render::Shape_EndShape &&
           !(decoder.pData[decoder.CurByteIndex] & (1 << (7 - decoder.CurBitIndex))))
    {
        retVal = decoder.ReadNonEdgeRec(retVal);
    }
    if (retVal != Render::Shape_EndShape)
    {
        styles[0] = pos->Fill0;
        styles[1] = pos->Fill1;
        styles[2] = pos->Stroke;
        coord[0] = float(pos->LastX * pos->Sfactor);
        coord[1] = float(pos->LastY * pos->Sfactor);
    }
    decoder.Pos->Pos = (unsigned(decoder.CurByteIndex) << 11) |
                       ((decoder.Pos->NumFillBits & 0xF) << 7) |
                       ((decoder.Pos->NumStrokeBits & 0xF) << 3) |
                       (decoder.CurBitIndex & 7);
    return retVal;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14231d210

// @f4 0x14231df70
// Scaleform::HashSetBase<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scal   sf_hash.h:829
namespace f4m_14231df80 {
// src: PC_PDB_2019 0x14231df80
// Scaleform/GFx/GFx_ShapeSwf.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    UPInt operator()(const C& data) const;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

// FixedSizeHash<unsigned int>::operator() was folded into FixedSizeHash<ShapeMeshProvider*>::operator() (0x1421f55a0).
Scaleform::UPInt Scaleform_FixedSizeHash_op_call(const void* pHash, const void* pData);

template <>
inline Scaleform::UPInt Scaleform::FixedSizeHash<unsigned int>::operator()(const unsigned int& data) const
{
    return Scaleform_FixedSizeHash_op_call(this, &data);
}

typedef Scaleform::HashSetBase<unsigned int, Scaleform::FixedSizeHash<unsigned int>, Scaleform::FixedSizeHash<unsigned int>, Scaleform::AllocatorLH<unsigned int, 2>,
                               Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int> > > HashSetUInt;

template <>
void HashSetUInt::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_14231df80

// @f4 0x142b24560
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:100
namespace f4m_142b24570 {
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
}   // namespace f4m_142b24570
