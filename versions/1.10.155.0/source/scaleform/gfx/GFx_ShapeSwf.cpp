#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <stdarg.h>
#include <string.h>

// @f4 0x142318680
// Scaleform::HashSet<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scalefor   sf_hash.h:933
namespace f4m_142318690 {
extern void Scaleform_HashSetBase_add(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSet_Add(uint64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 4;
  value3 = 0x1505;
  do {
    value1 = value2 + -1;
    value2 = value2 + -1;
    value3 = value3 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);
  } while (value2 != 0);
  Scaleform_HashSetBase_add((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value3));
  return;
}
}   // namespace f4m_142318690

// @f4 0x1423186c0
// Scaleform::HashSetBase<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scal   sf_hash.h:283
namespace f4m_1423186d0 {
void Scaleform_HashSetBase_add(const void* object, const void* key, const uint8_t* source, uint64_t hash);

void Scaleform_HashSetBase_Add(const void* object, const void* key, const uint8_t* source)
{
    uint64_t count = 4;
    uint64_t hash = 0x1505;
    do {
        uint8_t value = source[--count];
        hash = hash * 0x1003f + value;
    } while (count != 0);
    Scaleform_HashSetBase_add(object, key, source, hash);
}
}   // namespace f4m_1423186d0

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

// @f4 0x142318740
// Scaleform::Construct<Scaleform::Render::FillStyleType>   sf_allocator.h:73
namespace f4m_142318750 {
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);

uint64_t Scaleform_Construct(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        const uint32_t value211 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1) = value211;
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        if (!(value251 == 0)) {
            Scaleform_RefCountImpl_AddRef(value251);
        }
        const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value391;
        return arg1;
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_142318750

// @f4 0x1423187a0
// Scaleform::HashSetBase<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scal   sf_hash.h:741
namespace f4m_1423187b0 {
// Open-addressing hash set with cached hashes (Scaleform GFx HashSetBase layout).
struct HashEntry
{
    int64_t nextInChain;  // -2 empty, -1 end of chain
    uint64_t hashValue;
    uint32_t value;

    HashEntry(const uint32_t& key, int64_t next) : nextInChain(next), value(key) {}
    HashEntry(const HashEntry& other) : nextInChain(other.nextInChain), hashValue(other.hashValue), value(other.value) {}

    bool IsEmpty() const { return nextInChain == -2; }
};

struct HashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    // entries follow

    HashEntry& E(uint64_t index) { return reinterpret_cast<HashEntry*>(this + 1)[index]; }
};

struct HashSetUInt32
{
    HashTable* table;

    void SetRawCapacity(void* heapAddr, uint64_t newSize);
    void Add(void* heapAddr, const uint32_t& key, uint64_t hashValue);
};

void Scaleform_HashSetBase_setRawCapacity(HashSetUInt32* set, void* heapAddr, uint64_t newSize);

// src: reasoned name (Scaleform HashSetBase::add with CheckExpand inlined)
void HashSetUInt32::Add(void* heapAddr, const uint32_t& key, uint64_t hashValue)
{
    if (table == nullptr) {
        Scaleform_HashSetBase_setRawCapacity(this, heapAddr, 8);
    } else if (table->entryCount * 5 > (table->sizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity(this, heapAddr, (table->sizeMask + 1) * 2);
    }

    hashValue &= table->sizeMask;
    table->entryCount++;

    int64_t index = hashValue;
    HashEntry* naturalEntry = &table->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & table->sizeMask;
        } while (!table->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &table->E(blankIndex);

        if (naturalEntry->hashValue == (uint64_t)index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->value = key;
            naturalEntry->nextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->hashValue;
            HashEntry* prev = &table->E(collidedIndex);
            while (prev->nextInChain != index) {
                prev = &table->E(prev->nextInChain);
            }
            new (blankEntry) HashEntry(*naturalEntry);
            prev->nextInChain = blankIndex;
            naturalEntry->value = key;
            naturalEntry->nextInChain = -1;
        }
    }

    naturalEntry->hashValue = hashValue;
}
}   // namespace f4m_1423187b0

// @f4 0x142318a20
// Scaleform::Ptr<Scaleform::Render::GradientData>::Ptr<Scaleform::Render::GradientData>   sf_refcount.h:402
namespace f4m_142318a30 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142318a30

// @f4 0x142318a70
// Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::Ptr<Scaleform::GFx::ShapeDataBase>   sf_refcount.h:397
namespace f4m_142318a80 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_142318a80

// @f4 0x142318ac0
// Scaleform::Render::ComplexFill::ComplexFill   render_shapedatadefs.h:131
namespace f4m_142318ad0 {
// src: PC_PDB_2019 0x142318ad0

extern "C" char DAT_142eafd50[]; // ComplexFill vftable
extern "C" char DAT_142d274a0[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" void Scaleform_RefCountImpl_AddRef(void*);

struct ImageVTable { void* pad0; void (*addRef)(void*); };

namespace Scaleform {
namespace Render {

struct ComplexFill {
    void* vptr;                 // +0x00
    volatile int RefCount;      // +0x08
    int padC;                   // +0x0c
    void* pImage;               // +0x10
    void* pGradient;            // +0x18
    int data[8];                // +0x20 .. +0x3f
    unsigned char FillMode;     // +0x40
    unsigned char pad41[3];
    int BindIndex;              // +0x44
    int pad48[2];

    ComplexFill(ComplexFill const& o);
};

ComplexFill::ComplexFill(ComplexFill const& o)
{
    this->vptr = DAT_142d274a0;
    this->RefCount = 1;
    this->vptr = DAT_142eafd50;

    void* img = o.pImage;
    if (img) {
        ImageVTable* vt = *(ImageVTable**)img;
        vt->addRef(img);
    }
    this->pImage = o.pImage;

    void* grad = o.pGradient;
    if (grad) Scaleform_RefCountImpl_AddRef(grad);
    this->pGradient = o.pGradient;

    for (int i = 0; i < 8; ++i) this->data[i] = o.data[i];
    this->FillMode = o.FillMode;
    this->BindIndex = o.BindIndex;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142318ad0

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

// @f4 0x142319240
// Scaleform::GFx::ShapeDataBase::ShapeDataBase   gfx_shapeswf.cpp:1215
namespace f4m_142319250 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	void** pVtable10;
	volatile unsigned char u18;
};
extern void* DAT_142d274a0[];
extern void* DAT_142eba650[];
extern void* emptyShp[];

Object* GFx_ShapeDataBase_ctor(Object* apThis)
{
	apThis->u18 = 0;
	apThis->pVtable = DAT_142d274a0;
	apThis->u8 = 1;
	apThis->pVtable = DAT_142eba650;
	apThis->pVtable10 = emptyShp;
	return apThis;
}
}   // namespace f4m_142319250

// @f4 0x142319270
// Scaleform::GFx::ShapeSwfReader::ShapeSwfReader   gfx_shapeswf.cpp:680
namespace f4m_142319280 {
struct Object;

struct Object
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



Object* GFx_ShapeSwfReader_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_142319280

// @f4 0x1423192a0
// Scaleform::GFx::StrokeStyleSwfReader::StrokeStyleSwfReader   gfx_shapeswf.cpp:296
namespace f4m_1423192b0 {
void* GFx_StrokeStyleSwfReader_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1423192b0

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

// @f4 0x142319730
// Scaleform::Array<Scaleform::Render::FillStyleType,259,Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Render::FillStyleType,259,Scaleform::ArrayDefaultPolicy>
namespace f4m_142319740 {
namespace Scaleform
{
    struct ArrayDefaultPolicy;
    template <class T, int SID> struct AllocatorGH;
    template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
        ~ArrayDataBase();
    };
    namespace Render
    {
        struct FillStyleType;
    }
}

typedef Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType,
    Scaleform::AllocatorGH<Scaleform::Render::FillStyleType, 259>,
    Scaleform::ArrayDefaultPolicy> FUN_142319740_FillStyleArrayData;

// Destroys the fill-style array data (a destructor thunk that only forwards). Name unknown.
void Scaleform_Array_dtor(FUN_142319740_FillStyleArrayData* apData)
{
    apData->~FUN_142319740_FillStyleArrayData();
}
}   // namespace f4m_142319740

// @f4 0x142319740
// Scaleform::Array<Scaleform::Render::StrokeStyleType,259,Scaleform::ArrayDefaultPolicy>::~Array<Scaleform::Render::StrokeStyleType,259,Scaleform::ArrayDefaultPolicy>
namespace f4m_142319750 {
void Scaleform_ArrayDataBase_dtor();

void Scaleform_Array_dtor_2(void)
{
    Scaleform_ArrayDataBase_dtor();
    return;
}
}   // namespace f4m_142319750

// @f4 0x142319750
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType,Scaleform::AllocatorGH<Scaleform::Render::FillStyleType,259>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Scaleform::ArrayDat
namespace f4m_142319760 {
void Scaleform_ArrayDataBase_dtor_2();

void Scaleform_ArrayBase_dtor(void)
{
    Scaleform_ArrayDataBase_dtor_2();
    return;
}
}   // namespace f4m_142319760

// @f4 0x142319760
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy> >::~ArrayBase<Scaleform::Arra
namespace f4m_142319770 {
void Scaleform_ArrayDataBase_dtor();

void Scaleform_ArrayBase_dtor_2(void)
{
    Scaleform_ArrayDataBase_dtor();
    return;
}
}   // namespace f4m_142319770

// @f4 0x142319770
// Scaleform::ArrayData<Scaleform::Render::FillStyleType,Scaleform::AllocatorGH<Scaleform::Render::FillStyleType,259>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Render::FillStyleType,Scaleform
namespace f4m_142319780 {
void Scaleform_ArrayDataBase_dtor_2();

void Scaleform_ArrayData_dtor(void)
{
    Scaleform_ArrayDataBase_dtor_2();
    return;
}
}   // namespace f4m_142319780

// @f4 0x142319780
// Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform::Render::StrokeStyleType,Sca
namespace f4m_142319790 {
void Scaleform_ArrayDataBase_dtor();

void Scaleform_ArrayData_dtor_2(void)
{
    Scaleform_ArrayDataBase_dtor();
    return;
}
}   // namespace f4m_142319790

// @f4 0x142319790
// Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType,Scaleform::AllocatorGH<Scaleform::Render::FillStyleType,259>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::FillStyleType,S   sf_array.h:94
namespace f4m_1423197a0 {
struct SharedObject;

// Heap interface; only Free (slot 12) is used here.
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(SharedObject* object);

// Key paired with a reference to a shared object.
struct KeyedReference
{
    uint64_t key;
    SharedObject* object;  // 0x08
};

// Plain array of keyed references on the global heap.
struct KeyedReferenceArray
{
    KeyedReference* data;  // 0x00
    uint64_t size;         // 0x08

    void Scaleform_ArrayDataBase_dtor_2();
};

// Drops the references, last first, then frees the storage.
void KeyedReferenceArray::Scaleform_ArrayDataBase_dtor_2()
{
    KeyedReference* entry = data + size - 1;
    for (uint64_t count = size; count; --count)
    {
        if (entry->object)
            Scaleform_RefCountImpl_Release(entry->object);
        --entry;
    }
    if (data)
        Scaleform_Memory_pGlobalHeap->Free(data);
}
}   // namespace f4m_1423197a0

// @f4 0x142319810
// Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::Render::StrokeStyle   sf_array.h:94
namespace f4m_142319820 {
struct Allocator_14231e5d0;

struct Object_142319820
{
    uint8_t unk00[0x18];     
    void* unk18;             
    void* unk20;             
};

struct Owner_142319820
{
    Object_142319820* data;   
    uint64_t count;          
};

void Scaleform_RefCountImpl_Release(void* ptr);

struct Manager_142319820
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
    virtual void unk50();           
    virtual void unk58();           
    virtual void unk60(void* data); 
};

extern Allocator_14231e5d0* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(Owner_142319820* owner)
{
    uint64_t count = owner->count;
    Object_142319820* entry = owner->data + count - 1;
    while (count != 0)
    {
        if (entry->unk20)
            Scaleform_RefCountImpl_Release(entry->unk20);
        if (entry->unk18)
            Scaleform_RefCountImpl_Release(entry->unk18);
        --entry;
        --count;
    }
    if (owner->data)
        (*reinterpret_cast<Manager_142319820**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->data);
}
}   // namespace f4m_142319820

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

// @f4 0x142319950
// Scaleform::GFx::ImageShapeCharacterDef::~ImageShapeCharacterDef
namespace f4m_142319960 {
struct Vtable_142319960 {
    void* unk00;                          
    void* unk08;                          
    void* unk10;                          
};

struct Inner_142319960 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Target_142319960 {
    uint64_t unk00;                       
    uint64_t unk08;                       
    Inner_142319960 inner;                
};

struct Object_142319960 {
    const Vtable_142319960* vtable;       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    Target_142319960* unk20;              
    void* unk28;                          
};

extern const char DAT_142eea570;
extern void* DAT_142eafc20;

void Scaleform_RefCountImpl_Release(void* obj);

void GFx_ImageShapeCharacterDef_dtor(Object_142319960* self)
{
    void* field = self->unk28;
    if (field)
        Scaleform_RefCountImpl_Release(field);

    (&self->vtable)[0] = (const Vtable_142319960*)&DAT_142eea570;

    Target_142319960* target = self->unk20;
    if (target)
        target->inner.unk10();

    self->vtable = (const Vtable_142319960*)&DAT_142eafc20;
}
}   // namespace f4m_142319960

// @f4 0x1423199a0
// Scaleform::GFx::ShapeBaseCharacterDef::~ShapeBaseCharacterDef   gfx_shape.h:116
namespace f4m_1423199b0 {
typedef uint64_t (*MemberCallback1423199b0_24)(uint64_t);

extern unsigned char DAT_142eea570[];
extern unsigned char DAT_142eafc20[];

uint64_t GFx_ShapeBaseCharacterDef_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eea570);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value191 == 0)) {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value191 + 0x10);
        (*reinterpret_cast<const MemberCallback1423199b0_24*>(value281 + 0x10))((value191 + 16));
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
    return reinterpret_cast<uintptr_t>(DAT_142eafc20);
}
}   // namespace f4m_1423199b0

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

// @f4 0x142319a80
// Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider>::operator=   sf_refcount.h:462
namespace f4m_142319a90 {
struct HandleOwner_142319a90;

struct HandleInner_142319a90 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg);
};

struct HandleTarget_142319a90 {
    uint64_t unk00;
    uint64_t unk08;
    HandleInner_142319a90 inner;
};

struct HandleHolder_142319a90 {
    HandleTarget_142319a90* target;
};

HandleHolder_142319a90* Scaleform_Ptr_op_assign(HandleHolder_142319a90* holder, void* value)
{
    HandleTarget_142319a90* current = holder->target;
    if (current) {
        current->inner.unk10(value);
    }
    holder->target = (HandleTarget_142319a90*)value;
    return holder;
}
}   // namespace f4m_142319a90

// @f4 0x142319af0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy> >::operator[]   sf_array.h:487
namespace f4m_142319b00 {
struct BSTArrayBase_142319b00 {
    void* data;
};

void* Scaleform_ArrayBase_op_at(const BSTArrayBase_142319b00* array, uint64_t index)
{
    return (char*)array->data + index * 5 * 8;
}
}   // namespace f4m_142319b00

// @f4 0x142319b00
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy> >::operator[]   sf_array.h:492
namespace f4m_142319b10 {
struct BSTArrayBase_142319b10 {
    void* data;
};

void* Scaleform_ArrayBase_op_at_2(const BSTArrayBase_142319b10* array, uint64_t index)
{
    return (char*)array->data + index * 5 * 8;
}
}   // namespace f4m_142319b10

// @f4 0x142319b10
// Scaleform::Ptr<Scaleform::Render::Scale9GridInfo>::operator->   sf_refcount.h:532
namespace f4m_142319b20 {
__int64 Scaleform_Ptr_op_arrow(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142319b20

// @f4 0x142319b20
// Scaleform::Ptr<Scaleform::GFx::ShapeDataBase>::operator->   sf_refcount.h:532
namespace f4m_142319b30 {
__int64 Scaleform_Ptr_op_arrow_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142319b30

// @f4 0x142319b30
// Scaleform::Ptr<Scaleform::Render::ComplexFill>::operator*   sf_refcount.h:531
namespace f4m_142319b40 {
__int64 Scaleform_Ptr_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142319b40

// @f4 0x142319b40
// Scaleform::GFx::ImageShapeCharacterDef::`scalar deleting destructor'
namespace f4m_142319b50 {
// Shared header externs (declared by the unit too; redeclaration is fine):
extern const unsigned char DAT_142eafc20[];
extern const unsigned char DAT_142eea570[];
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// Pack-declared callee:
void Scaleform_RefCountImpl_Release(void* pObject);

// Forward declarations for pointer types used in Object_142319b50
struct ShapeMeshProvider;
struct ShapeDataInterface;

// Fields below 0x20 are unknown members; name them by offset rather than pad arrays.
struct Object_142319b50 {
    void* volatile            vftable;            // 0x00
    uint64_t                  unk08;              // 0x08
    uint64_t                  unk10;              // 0x10
    uint64_t                  unk18;              // 0x18
    ShapeMeshProvider* volatile pShapeMeshProvider; // 0x20
    ShapeDataInterface*       pShape;             // 0x28
};

struct MeshProviderSubobject {
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Release() {}          // slot 2
};

struct ShapeMeshProvider {
    uint64_t                unk00;          // 0x00
    uint64_t                unk08;          // 0x08
    MeshProviderSubobject   provider;       // 0x10
};

struct ShapeDataInterface {
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Release() {}
};

struct Heap_142319b50 {
    virtual void Unk00() {}
    virtual void Unk01() {}
    virtual void Unk02() {}
    virtual void Unk03() {}
    virtual void Unk04() {}
    virtual void Unk05() {}
    virtual void Unk06() {}
    virtual void Unk07() {}
    virtual void Unk08() {}
    virtual void Unk09() {}
    virtual void Unk10() {}
    virtual void Unk11() {}
    virtual void Free(void* block) {}  // slot 12 -> [vtable + 0x60]
};

void Scaleform_RefCountImpl_Release(void* pObject);

void* GFx_ImageShapeCharacterDef_scalar_deleting_destructor(void* thisptr, int flags) {
    Object_142319b50* obj = (Object_142319b50*)thisptr;

    // this->pShape  (release first refcounted object)
    ShapeDataInterface* pShape = obj->pShape;
    if (pShape != nullptr)
        Scaleform_RefCountImpl_Release(pShape);

    obj->vftable = (void*)DAT_142eea570;      // ShapeBaseCharacterDef vtable

    // this->pShapeMeshProvider -> subobject->Release()
    ShapeMeshProvider* provider = obj->pShapeMeshProvider;
    if (provider != nullptr)
        provider->provider.Release();

    obj->vftable = (void*)DAT_142eafc20;      // Resource vtable

    if ((flags & 1) != 0)
        ((Heap_142319b50*)Scaleform_Memory_pGlobalHeap)->Free(thisptr);

    return thisptr;
}
}   // namespace f4m_142319b50

// @f4 0x142319bb0
// Scaleform::GFx::ShapeBaseCharacterDef::`scalar deleting destructor'
namespace f4m_142319bc0 {
// src: PC_PDB_2019 0x142319bc0
// Scaleform::GFx::ShapeBaseCharacterDef::`scalar deleting destructor'

extern void* DAT_142eea570; // ShapeBaseCharacterDef vftable
extern void* DAT_142eafc20; // base vftable

struct ShapeInterface {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
};

struct ShapeTarget {
    char pad00[0x10];
    ShapeInterface iface; // +0x10
};

struct ShapeBaseCharacterDef {
    void* vtable;        // +0x00
    char unk08[0x18];    // +0x08
    ShapeTarget* target; // +0x20
};

struct MemoryHeap {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* memory); // +0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* GFx_ShapeBaseCharacterDef_scalar_deleting_destructor(ShapeBaseCharacterDef* self, unsigned int flags)
{
    self->vtable = &DAT_142eea570;
    if (self->target)
        self->target->iface.Unk10();
    self->vtable = &DAT_142eafc20;
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace f4m_142319bc0

// @f4 0x142319ca0
// Scaleform::AllocatorBaseGH<259>::Alloc   sf_allocator.h:242
namespace f4m_142319cb0 {
class DispatchInterface142319cb0_1b {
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
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_AllocatorBaseGH_Alloc(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint64_t value1 = Scaleform_Memory_pGlobalHeap;
    outputValue1 = 0x103;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142319cb0_1b*>(value1)->Invoke(arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4);
    return callResult1;
}
}   // namespace f4m_142319cb0

// @f4 0x142319f70
// Scaleform::GFx::ShapeBaseCharacterDef::BindResourcesInStyles   gfx_shape.h:139
namespace f4m_142319f80 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
};

struct Holder
{
    uint8_t unknown000[0x10];
    VirtualObject unknown010;
};

struct Object
{
    uint8_t unknown000[0x20];
    Holder* unknown020;
};

Holder** GFx_ShapeBaseCharacterDef_BindResourcesInStyles(Object* object, Holder** destination)
{
    Holder* holder = object->unknown020;
    if (holder != NULL)
        holder->unknown010.unknown008();
    *destination = object->unknown020;
    return destination;
}
}   // namespace f4m_142319f80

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

// @f4 0x14231a0a0
// Scaleform::HashSetBase<unsigned int,Scaleform::FixedSizeHash<unsigned int>,Scaleform::FixedSizeHash<unsigned int>,Scaleform::AllocatorLH<unsigned int,2>,Scaleform::HashsetCachedEntry<unsigned int,Scal   sf_hash.h:236
namespace f4m_14231a0b0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14231a0b0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14231a0b0* data;
};

void Scaleform_HashSetBase_Clear(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14231a0b0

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

// @f4 0x14231a320
// Scaleform::GFx::ImageShapeCharacterDef::ComputeGeometryHash   gfx_shapeswf.h:285
namespace f4m_14231a330 {
// Returns zero.
int GFx_ImageShapeCharacterDef_ComputeGeometryHash() { return 0; }
}   // namespace f4m_14231a330

// @f4 0x14231a330
// Scaleform::GFx::ShapeDataBase::ComputeGeometryHash   gfx_shapeswf.cpp:1287
namespace f4m_14231a340 {
// Returns zero.
int GFx_ShapeDataBase_ComputeGeometryHash() { return 0; }
}   // namespace f4m_14231a340

// @f4 0x14231a340
// Scaleform::GFx::SwfShapeCharacterDef::ComputeGeometryHash   gfx_shapeswf.h:251
namespace f4m_14231a350 {
// Returns zero.
int GFx_SwfShapeCharacterDef_ComputeGeometryHash() { return 0; }
}   // namespace f4m_14231a350

// @f4 0x14231a350
// Scaleform::GFx::ConvertSwfLineStyles   gfx_shapeswf.cpp:400
namespace f4m_14231a360 {
void GFx_StrokeStyleSwfReader_ConvertSwfLineStyles();

void Scaleform_GFx_ConvertSwfLineStyles(void)
{
    GFx_StrokeStyleSwfReader_ConvertSwfLineStyles();
    return;
}
}   // namespace f4m_14231a360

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

// @f4 0x14231a5f0
// Scaleform::GFx::SwfShapeCharacterDef::DefPointTestLocal   gfx_shapeswf.h:249
namespace f4m_14231a600 {
// Applies the arguments to the two payload pointers.  src: traced callee
extern "C" void GFx_ShapeDataBase_DefPointTestLocal(void* pFirst, void* pSecond, void* pArg,
                              unsigned char ucMode, void* pExtra);

// The object holding the two payload pointers.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x20];
    void* m_pField20;   // +0x20
    void* m_pField28;   // +0x28
};

// Runs the operation on the object's two payloads.  src: reasoned name
void GFx_SwfShapeCharacterDef_DefPointTestLocal(Self* self, void* pArg, uint8_t uMode, void* pExtra)
{
    GFx_ShapeDataBase_DefPointTestLocal(self->m_pField28, self->m_pField20, pArg, uMode, pExtra);
}
}   // namespace f4m_14231a600

// @f4 0x14231a640
// Scaleform::GFx::ImageShapeCharacterDef::GetBoundsLocal   gfx_shapeswf.h:271
namespace f4m_14231a650 {
struct VirtualClass
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

struct Inner
{
    uint8_t unknown000[0x10];
    VirtualClass unknown010;
};

struct Object
{
    uint8_t unknown000[0x20];
    Inner* unknown020;
};

Object* GFx_ImageShapeCharacterDef_GetBoundsLocal(Object* object, Object* source)
{
    object->unknown020->unknown010.unknown028();
    return source;
}
}   // namespace f4m_14231a650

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

// @f4 0x14231a850
// Scaleform::GFx::ImageShapeCharacterDef::GetRectBoundsLocal   gfx_shapeswf.h:278
namespace f4m_14231a860 {
class Object_14231a860
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void Apply(void* target, float value);
};

void* GFx_ImageShapeCharacterDef_GetRectBoundsLocal(Object_14231a860* object, void* target)
{
    object->Apply(target, 0.0f);
    return target;
}
}   // namespace f4m_14231a860

// @f4 0x14231a940
// Scaleform::GFx::ShapeBaseCharacterDef::GetResourceTypeCode   gfx_shape.h:134
namespace f4m_14231a950 {
int GFx_ShapeBaseCharacterDef_GetResourceTypeCode(void* self) { return 34048; }
}   // namespace f4m_14231a950

// @f4 0x14231a950
// Scaleform::GFx::ImageShapeCharacterDef::GetShape   gfx_shapeswf.h:292
namespace f4m_14231a960 {
// GFx_ImageShapeCharacterDef_GetShape: getter at offset 0x28 (src: reasoned from mov rax,[rcx+0x28]; ret).
struct Self14231a960 {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long value;
};

long long GFx_ImageShapeCharacterDef_GetShape(Self14231a960* self)
{
    return self->value;
}
}   // namespace f4m_14231a960

// @f4 0x14231a960
// Scaleform::GFx::SwfShapeCharacterDef::GetShape   gfx_shapeswf.h:256
namespace f4m_14231a970 {
// GFx_SwfShapeCharacterDef_GetShape: getter at offset 0x28 (src: reasoned from mov rax,[rcx+0x28]; ret).
struct Self14231a970 {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long value;
};

long long GFx_SwfShapeCharacterDef_GetShape(Self14231a970* self)
{
    return self->value;
}
}   // namespace f4m_14231a970

// @f4 0x14231a970
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType,Scaleform::AllocatorGH<Scaleform::Render::FillStyleType,259>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_14231a980 {
// Scaleform_ArrayBase_GetSize: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self14231a980 {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayBase_GetSize(Self14231a980* self)
{
    return self->value;
}
}   // namespace f4m_14231a980

// @f4 0x14231a980
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy> >::GetSize   sf_array.h:451
namespace f4m_14231a990 {
// Stand-in for the class this getter belongs to; only the field it reads is known.
class Unk14231a990 {
public:
    void* unk00;
    void* unk08;

    void* Scaleform_ArrayBase_GetSize_2();
};

// Returns the pointer stored at offset 8.
void* Unk14231a990::Scaleform_ArrayBase_GetSize_2()
{
    return unk08;
}
}   // namespace f4m_14231a990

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

// @f4 0x14231a9b0
// Scaleform::GFx::ShapeSwfReader::GetStrokeStyle   gfx_shapeswf.cpp:688
namespace f4m_14231a9c0 {
// One entry of the 40-byte-stride table held by the owner below.
struct TableEntry {
    uint64_t field0;
    uint64_t field1;
    uint64_t field2;
    uint64_t field3;
    uint64_t field4;
};

// Owner whose table pointer lives at offset 0x28.
struct TableOwner {
    uint64_t header0;   // 0x00
    uint64_t header1;   // 0x08
    uint64_t header2;   // 0x10
    uint64_t header3;   // 0x18
    uint64_t header4;   // 0x20
    TableEntry* table;  // 0x28
};

// GFx_ShapeSwfReader_GetStrokeStyle: returns the entry at the given index in the owner's table.
TableEntry* GFx_ShapeSwfReader_GetStrokeStyle(TableOwner* owner, size_t index) {
    return &owner->table[index];
}
}   // namespace f4m_14231a9c0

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

// @f4 0x14231a9d0
// Scaleform::GFx::LoadProcess::GetTempBindData   gfx_loadprocess.h:505
namespace f4m_14231a9e0 {
struct Obj {
    char m_pad_0x0[0x370];
    void* m_value;
};

void* GFx_LoadProcess_GetTempBindData(Obj* self) { return self->m_value; }
}   // namespace f4m_14231a9e0

// @f4 0x14231a9e0
// Scaleform::GFx::ShapeBaseCharacterDef::GetType   gfx_shape.h:118
namespace f4m_14231a9f0 {
int GFx_ShapeBaseCharacterDef_GetType(void* self) { return 1; }
}   // namespace f4m_14231a9f0

// @f4 0x14231a9f0
// Scaleform::GFx::FillStyleSwfReader::HasTextureFill   gfx_shapeswf.cpp:63
namespace f4m_14231aa00 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x8];
	Type2_8* p8;
};

struct Type2_8
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x2c];
	unsigned int u44;
};



unsigned char GFx_FillStyleSwfReader_HasTextureFill(Object* apThis)
{
	Type2_8* v0 = apThis->p0->p8;
	Type1_0* v1 = apThis->p0;
	if (v0)
	{
	if (v0->u10 || v0->u44 != 0xffffffff)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14231aa00

// @f4 0x14231aa10
// Scaleform::GFx::StrokeStyleSwfReader::HasTextureFill   gfx_shapeswf.cpp:298
namespace f4m_14231aa20 {
struct Object;
struct Type1_0;
struct Type2_18;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x18];
	Type2_18* p18;
};

struct Type2_18
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x2c];
	unsigned int u44;
};



unsigned char GFx_StrokeStyleSwfReader_HasTextureFill(Object* apThis)
{
	Type2_18* v0 = apThis->p0->p18;
	Type1_0* v1 = apThis->p0;
	if (v0)
	{
	if (v0->u10 || v0->u44 != 0xffffffff)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14231aa20

// @f4 0x14231aa30
// Scaleform::GFx::SwfShapeDecoder::IsEdgeNext   gfx_shapeswf.cpp:478
namespace f4m_14231aa40 {
// Reads bits most significant first.
struct BitReader_14231aa40
{
    bool GFx_SwfShapeDecoder_IsEdgeNext() const;

    const uint8_t* data;      // 0x00
    uint64_t       unk08;
    uint64_t       byteIndex; // 0x10
    int32_t        bitIndex;  // 0x18
};

// Whether the current bit is set.
bool BitReader_14231aa40::GFx_SwfShapeDecoder_IsEdgeNext() const
{
    return (data[byteIndex] & (1 << (7 - bitIndex))) != 0;
}
}   // namespace f4m_14231aa40

// @f4 0x14231aa60
// Scaleform::GFx::ImageShapeCharacterDef::IsEqualGeometry   gfx_shapeswf.h:287
namespace f4m_14231aa70 {
// Always false (a trivial override).
bool GFx_ImageShapeCharacterDef_IsEqualGeometry()
{
    return false;
}
}   // namespace f4m_14231aa70

// @f4 0x14231aa70
// Scaleform::GFx::ShapeDataBase::IsEqualGeometry   gfx_shapeswf.cpp:1292
namespace f4m_14231aa80 {
// Always false (a trivial override).
bool GFx_ShapeDataBase_IsEqualGeometry()
{
    return false;
}
}   // namespace f4m_14231aa80

// @f4 0x14231aa80
// Scaleform::GFx::SwfShapeCharacterDef::IsEqualGeometry   gfx_shapeswf.h:253
namespace f4m_14231aa90 {
// Always false (a trivial override).
bool GFx_SwfShapeCharacterDef_IsEqualGeometry()
{
    return false;
}
}   // namespace f4m_14231aa90

// @f4 0x14231aa90
// Scaleform::GFx::Stream::LogParseClass   gfx_stream.h:179
namespace f4m_14231aaa0 {
// Does nothing (an empty override or callback).
void GFx_Stream_LogParseClass()
{
}
}   // namespace f4m_14231aaa0

// @f4 0x14231aaa0
// Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::LogParseShape   gfx_log.h:253
namespace f4m_14231aab0 {
void GFx_LogBase_LogParseShape(void* a, void* b, ...)
{
    va_list arguments;
    va_start(arguments, b);
    va_end(arguments);
}
}   // namespace f4m_14231aab0

// @f4 0x14231aae0
// Scaleform::GFx::ShapeBaseCharacterDef::NeedsResolving   gfx_shape.h:145
namespace f4m_14231aaf0 {
// Always false (a trivial override).
bool GFx_ShapeBaseCharacterDef_NeedsResolving()
{
    return false;
}
}   // namespace f4m_14231aaf0

// @f4 0x14231aaf0
// Scaleform::GFx::StrokeStyleSwfReader::NeedsResolving   gfx_shapeswf.cpp:299
namespace f4m_14231ab00 {
struct Object;
struct Type1_0;
struct Type2_18;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x18];
	Type2_18* p18;
};

struct Type2_18
{
	char pad00[0x44];
	unsigned int u44;
};



unsigned char GFx_StrokeStyleSwfReader_NeedsResolving(Object* apThis)
{
	Type2_18* v0 = apThis->p0->p18;
	Type1_0* v1 = apThis->p0;
	if (v0)
	{
	if (v0->u44 != 0xffffffff)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14231ab00

// @f4 0x14231ab10
// Scaleform::GFx::SwfShapeCharacterDef::NeedsResolving   gfx_shapeswf.h:259
namespace f4m_14231ab20 {
struct Object;
struct Type1_28;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x18];
	unsigned char u18;
};



unsigned int GFx_SwfShapeCharacterDef_NeedsResolving(Object* apThis)
{

	return (apThis->p28->u18 >> 2) & 1;
}
}   // namespace f4m_14231ab20

// @f4 0x14231ab20
// Scaleform::GFx::LogBase<Scaleform::GFx::Stream>::P_IsVerboseParseShape   gfx_log.h:142
namespace f4m_14231ab30 {
// Always false (a trivial override).
bool GFx_LogBase_P_IsVerboseParseShape()
{
    return false;
}
}   // namespace f4m_14231ab30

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

// @f4 0x14231d310
// Scaleform::GFx::LoadProcess::ReadS16   gfx_loadprocess.h:225
namespace f4m_14231d320 {
namespace Scaleform
{
    namespace GFx
    {
        class LoadProcess;

        class Stream
        {
        public:
            char pad00[0x29];
            uint8_t UnusedBits;             // 0x29
            char pad2a[0x4c - 0x2a];
            unsigned Pos;                       // 0x4c
            int DataSize;                  // 0x50
            char pad54[0x60 - 0x54];
            uint8_t* pBuffer;               // 0x60
            char pad68[0x3c8 - 0x68];

            int16_t ReadS16()
            {
                UnusedBits = 0;
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                uint16_t value = (uint16_t)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return (int16_t)value;
            }

        private:
            bool PopulateBuffer(int needBytes);
        };

        class LoadProcess
        {
        public:
            char pad00[0x50];
            Stream ProcessInfo;             // 0x50
            Stream* pAltStream;             // 0x418

            short ReadS16();
        };

        // src: PC_PDB_2019 0x14231d320
        short LoadProcess::ReadS16()
        {
            Stream* s = pAltStream ? pAltStream : &ProcessInfo;
            return s->ReadS16();
        }
    }
}
}   // namespace f4m_14231d320

// @f4 0x14231d370
// Scaleform::GFx::ShapeSwfReader::ReadStrokeStyles   gfx_shapeswf.cpp:725
namespace f4m_14231d380 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ShapeSwf.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14231d380
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C *pobj);
    inline ~Ptr();
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    inline UInt32          ToColor32       () const                 ;
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform {
enum LogMessageType
{
    LogMessage_Text    = 0x00000,
    LogMessage_Warning = 0x20000,
    LogMessage_Error   = 0x30000,
    LogMessage_Assert  = 0x40000,
    LogMessage_Report  = 0x50000,
    LogMessage_Mask    = 0xF0000
};
enum LogChannel
{
    LogChannel_General  = 0x1000,
    LogChannel_Debug    = 0x2000,
    LogChannel_Render   = 0x3000,
    LogChannel_Script   = 0x4000,
    LogChannel_Parse    = 0x5000,
    LogChannel_Action   = 0x6000,
    LogChannel_Memory   = 0x7000,
    LogChannel_Performance  = 0x8000,
    LogChannel_Mask     = 0xF000,
};
class LogMessageId
{
};
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
    class File;
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
struct ImageFillMode
{
};
}}
namespace Scaleform { namespace Render {
class GradientRecord
{
public:
    Color   ColorV;
};
enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
public:
    UInt16          GetRecordCount() const      ;
    GradientRecord& At(unsigned index);
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Ptr<GradientData>   pGradient;
    Matrix2F            ImageMatrix;
    ImageFillMode       FillMode;
    unsigned            BindIndex;
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
typedef Array<FillStyleType, StatMD_ShapeData_Mem> FillStyleArrayTemp;
typedef Array<StrokeStyleType, StatMD_ShapeData_Mem> StrokeStyleArrayTemp;
enum
{
    Default_MiterSize = 3
};
class ShapeDataBase : public ShapeDataInterface
{
    friend class ShapeSwfReader;
public:
    enum
    {
        Flags_TexturedFill       = 1,
        Flags_Sfactor20          = 2,
        Flags_NeedsResolving     = 4,
        Flags_NonZeroFill        = 8,
        Flags_ValidBounds        = 0x10,
        Flags_StylesSupport      = 0x40,
        Flags_S9GSupport         = 0x80
    };
private:
    const UByte*    Paths;
    UByte           Flags;
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class ParseControl : public State
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UByte   ReadU8();
    inline UInt16  ReadU16();
    inline int   Tell();
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    UByte           UnusedBits;
    StringDH        FileName;
    enum {
        Stream_TagStackSize = 2,
        Stream_BufferSize   = 512,
    };
    int             TagStack[Stream_TagStackSize];
    unsigned        TagStackEntryCount;
    unsigned        Pos;
    unsigned        DataSize;
    unsigned        FilePos;
    bool            ResyncFile;
    UByte*          pBuffer;
    unsigned        BufferSize;
    UByte           BuiltinBuffer[Stream_BufferSize];
    inline bool  EnsureBufferSize1();
    inline bool  EnsureBufferSize(int size);
    bool            PopulateBuffer(int size);
    bool            PopulateBuffer1();
};
bool    Stream::EnsureBufferSize1()
{
    Align();
    if (((int)DataSize-(int)Pos) < 1)
        return PopulateBuffer1();
    return true;
}
bool    Stream::EnsureBufferSize(int size)
{
    Align();
    if (((int)DataSize-(int)Pos) < size)
        return PopulateBuffer(size);
    return true;
}
UByte       Stream::ReadU8()
{
    EnsureBufferSize1();
    return pBuffer[Pos++];
}
UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
}
int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
    enum TaskId
    {
        Id_Unknown          = Type_Computation | 1,
        Id_MovieDecoding    = Type_Computation | 2,
        Id_MovieDataLoad    = Type_IO | 1,
        Id_MovieImageLoad   = Type_IO | 2,
        Id_MovieBind        = Type_IO | 3,
    };
protected:
    TaskId               ThisTaskId;
};
}}
namespace Scaleform {
namespace GFx {
class MovieBindProcess;
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileStartPos;
    MovieHeaderData  Header;
    UInt16           FileAttributes;
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
    };
};
}}
namespace Scaleform {
namespace GFx {
struct TempBindData : public NewOverrideBase<Stat_Default_Mem>
{
};
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
    MovieDataDef*           pDataDef_Unsafe;
    SWFProcessInfo          ProcessInfo;
    Ptr<Render::JPEG::TablesHeader> pJpegTables;
    unsigned                LoadFlags;
    TempBindData*           pTempBindData;
    unsigned                ImportDataCount;
    unsigned                ResourceDataCount;
    unsigned                FontDataCount;
    ImportData*          pImportDataLast;
    ImportData*          pImportData;
    ResourceDataNode*    pResourceData;
    ResourceDataNode*    pResourceDataLast;
    FontDataUseNode*     pFontData;
    FontDataUseNode*     pFontDataLast;
    enum LoadStateType
    {
        LS_LoadingRoot      = 0,
        LS_LoadingSprite    = 1,
        LS_LoadState_Count
    };
    LoadStateType           LoadState;
    TimelineIODef*           pTimelineDef;
    typedef ArrayConstPolicy<32, 16, false> SizePolicyType;
    typedef Array<ExecuteTag*, Stat_Default_Mem, SizePolicyType> ExecuteTagArrayType;
    ExecuteTagArrayType     FrameTags[LS_LoadState_Count];
    ExecuteTagArrayType     InitActionTags;
    unsigned                ASInitActionTagsNum;
    Stream*                 pAltStream;
public:
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline UInt8    ReadU8()                { return GetStream()->ReadU8(); }
    inline UInt16   ReadU16()               { return GetStream()->ReadU16(); }
    inline void     AlignStream()           { return GetStream()->Align(); }
    inline int      Tell()                  { return GetStream()->Tell();  }
    void            ReadRgbaTag(Color *pc, TagType tagType);
};
}}
namespace Scaleform { namespace GFx {
class FillStyleSwfReader
{
public:
    FillStyleSwfReader(FillStyleType& fillStyle) ;
    void    Read(LoadProcess* p, TagType tagType);
};
class StrokeStyleSwfReader
{
    enum Style
    {
        LineFlag_StrokeHinting  = 0x0001,
        LineScaling_Normal      = 0x0000,
        LineScaling_Horizontal  = 0x0002,
        LineScaling_Vertical    = 0x0004,
        LineScaling_None        = 0x0006,
        LineScaling_Mask        = 0x0006,
        LineFlag_ComplexFill    = 0x0008,
        LineJoin_Round          = 0x0000,
        LineJoin_Bevel          = 0x0010,
        LineJoin_Miter          = 0x0020,
        LineJoin_Mask           = 0x0030,
        LineCap_Round           = 0x0000,
        LineCap_None            = 0x0040,
        LineCap_Square          = 0x0080,
        LineCap_Mask            = 0x00C0,
        LineEndCap_Round        = 0x0000,
        LineEndCap_None         = 0x0100,
        LineEndCap_Square       = 0x0200,
        LineEndCap_Mask         = 0x0300,
        LineEndCap_ShiftToCap   = 2
    };
    StrokeStyleType& StrokeStyle;
public:
    StrokeStyleSwfReader(StrokeStyleType& strokeStyle) : StrokeStyle(strokeStyle) {}
    bool HasTextureFill() const { return StrokeStyle.pFill && (StrokeStyle.pFill->pImage || StrokeStyle.pFill->BindIndex != ~0u); }
    bool NeedsResolving() const { return StrokeStyle.pFill && StrokeStyle.pFill->BindIndex != ~0u; }
    static unsigned ConvertSwfLineStyles(unsigned swfLineStyle);
    void    Read(LoadProcess* p, TagType tagType)
    {
        unsigned width = p->ReadU16();
        float miterSize = Default_MiterSize;
        UInt16 styleFlags = 0;
        if (tagType == Tag_DefineShape4)
        {
            styleFlags = p->ReadU16();
            if (styleFlags & LineJoin_Miter)
            {
                miterSize = (float)(p->ReadU16()) / 256.0f;
            }
        }
        unsigned flags = ConvertSwfLineStyles(styleFlags);
        if (flags & StrokeFlag_ComplexFill)
        {
            FillStyleType      fs;
            FillStyleSwfReader fsr(fs);
            fsr.Read(p, tagType);
            StrokeStyle.Color = fs.Color;
            StrokeStyle.Miter = miterSize;
            StrokeStyle.Width = (float)width;
            StrokeStyle.pFill = fs.pFill;
            if (!fs.pFill)
                StrokeStyle.Color = fs.Color;
            else if (fs.pFill->pGradient)
            {
                GradientData *pgdata = fs.pFill->pGradient;
                if (pgdata && pgdata->GetRecordCount() > 0)
                    StrokeStyle.Color = pgdata->At(0).ColorV.ToColor32();
            }
        }
        else
        {
            Color color;
            p->ReadRgbaTag(&color, tagType);
            StrokeStyle.Color = color.ToColor32();
            StrokeStyle.Miter = miterSize;
            StrokeStyle.pFill = 0;
            StrokeStyle.Width = (float)width;
        }
        StrokeStyle.Units = 0.05f;
        StrokeStyle.Flags = flags;
    }
};
class ShapeSwfReader
{
    ShapeDataBase&       Shape;
    PathAllocator*       pAllocator;
    FillStyleArrayTemp   FillStyles;
    StrokeStyleArrayTemp StrokeStyles;
private:
    int ReadStrokeStyles(LoadProcess* p, TagType tagType);
};
int    ShapeSwfReader::ReadStrokeStyles(LoadProcess* p, TagType tagType)
{
    unsigned lineStyleCount = p->ReadU8();
    p->LogParse("  GFx_ReadStrokeStyles: count = %d\n", lineStyleCount);
    if (lineStyleCount == 0xFF)
    {
        lineStyleCount = p->ReadU16();
        p->LogParse("  GFx_ReadStrokeStyles: count2 = %d\n", lineStyleCount);
    }
    int off = p->Tell();
    unsigned baseIndex = (unsigned)StrokeStyles.GetSize();
    StrokeStyles.Resize(baseIndex + lineStyleCount);
    for (unsigned i = 0; i < lineStyleCount; i++)
    {
        p->AlignStream();
        StrokeStyleSwfReader sr(StrokeStyles[baseIndex + i]);
        sr.Read(p, tagType);
        if (sr.HasTextureFill())
            Shape.Flags |= ShapeDataBase::Flags_TexturedFill;
        if (sr.NeedsResolving())
            Shape.Flags |= ShapeDataBase::Flags_NeedsResolving;
    }
    return off;
}
}}
}   // namespace f4m_14231d380

// @f4 0x14231d8a0
// Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType,Scaleform::AllocatorGH<Scaleform::Render::FillStyleType,259>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14231d8b0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { struct FillStyleType { char data[16]; }; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14231d8b0
	template <>
	void ArrayDataBase<Render::FillStyleType, AllocatorGH<Render::FillStyleType, 259>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Render::FillStyleType, 259>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::FillStyleType*)AllocatorGH<Render::FillStyleType, 259>::Realloc(Data, sizeof(Render::FillStyleType) * newCapacity);
			else
				Data = (Render::FillStyleType*)AllocatorGH<Render::FillStyleType, 259>::Alloc(pheapAddr, sizeof(Render::FillStyleType) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_14231d8b0

// @f4 0x14231d940
// Scaleform::ArrayDataBase<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14231d950 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { struct StrokeStyleType { char data[40]; }; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14231d950
	template <>
	void ArrayDataBase<Render::StrokeStyleType, AllocatorGH<Render::StrokeStyleType, 259>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Render::StrokeStyleType, 259>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::StrokeStyleType*)AllocatorGH<Render::StrokeStyleType, 259>::Realloc(Data, sizeof(Render::StrokeStyleType) * newCapacity);
			else
				Data = (Render::StrokeStyleType*)AllocatorGH<Render::StrokeStyleType, 259>::Alloc(pheapAddr, sizeof(Render::StrokeStyleType) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_14231d950

// @f4 0x14231d9e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::FillStyleType,Scaleform::AllocatorGH<Scaleform::Render::FillStyleType,259>,Scaleform::ArrayDefaultPolicy> >::Resize   sf_array.h:458
namespace f4m_14231d9f0 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element* elements;
    uint64_t count;
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, count);
    if (count > oldCount)
    {
        Element* element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        while (remaining != 0)
        {
            if (element)
                element->unknown008 = 0;
            ++element;
            --remaining;
        }
    }
}
}   // namespace f4m_14231d9f0

// @f4 0x14231da50
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy> >::Resize   sf_array.h:458
namespace f4m_14231da60 {
struct Element
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
};

struct ElementArray
{
    Element* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(ElementArray* array, ElementArray* other, uint64_t count);

void Scaleform_ArrayBase_Resize_2(ElementArray* array, uint64_t count)
{
    uint64_t oldCount = array->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(array, array, count);
    if (count <= oldCount)
        return;
    Element* element = array->elements + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->unknown018 = 0;
            element->unknown020 = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace f4m_14231da60

// @f4 0x14231dac0
// Scaleform::ArrayData<Scaleform::Render::FillStyleType,Scaleform::AllocatorGH<Scaleform::Render::FillStyleType,259>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14231dad0 {
// Sixteen-byte array element; construction clears its second field.
struct PairEntry
{
    uint64_t key;
    void* value;  // 0x08

    PairEntry() : value(0) {}
};

struct PairArrayData;

void Scaleform_ArrayDataBase_ResizeNoConstruct(PairArrayData* array, const void* heapAddress, size_t newSize);

// Constructs count default entries at items.
inline void ConstructEntries(PairEntry* items, size_t count)
{
    for (size_t i = 0; i < count; ++i)
        new (&items[i]) PairEntry;
}

// Scaleform-style array storage: data, size, policy.
struct PairArrayData
{
    PairEntry* data;  // 0x00
    size_t size;      // 0x08

    void Scaleform_ArrayData_Resize(size_t newSize);
};

// Resizes the storage and default-constructs any entries added at the end.
void PairArrayData::Scaleform_ArrayData_Resize(size_t newSize)
{
    size_t oldSize = size;
    Scaleform_ArrayDataBase_ResizeNoConstruct(this, this, newSize);
    if (newSize > oldSize)
        ConstructEntries(data + oldSize, newSize - oldSize);
}
}   // namespace f4m_14231dad0

// @f4 0x14231db30
// Scaleform::ArrayData<Scaleform::Render::StrokeStyleType,Scaleform::AllocatorGH<Scaleform::Render::StrokeStyleType,259>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14231db40 {
struct EntryResource;

struct Entry
{
    uint64_t key;
    uint64_t value;
    uint64_t flags;
    EntryResource* name;
    EntryResource* payload;

    Entry() : name(0), payload(0) {}
};

struct EntryArray
{
    Entry* entries;
    size_t count;
    size_t capacity;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(EntryArray* array, EntryArray* allocator, size_t count);

void Scaleform_ArrayData_Resize_2(EntryArray* array, size_t count)
{
    const size_t oldCount = array->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(array, array, count);
    if (count > oldCount)
    {
        Entry* entry = &array->entries[oldCount];
        for (size_t remaining = count - oldCount; remaining; --remaining, ++entry)
            new (entry) Entry;
    }
}
}   // namespace f4m_14231db40

// @f4 0x14231dba0
// Scaleform::ArrayDataBase<Scaleform::Render::FillStyleType,Scaleform::AllocatorGH<Scaleform::Render::FillStyleType,259>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_14231dbb0 {
void Scaleform_RefCountImpl_Release(void* object);   // Scaleform::RefCountVImpl::Release

namespace Scaleform {

template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
struct FillStyleType
{
    ~FillStyleType()
    {
        if (pFill)
            Scaleform_RefCountImpl_Release(pFill);
    }
    uint64_t Type;
    void* pFill;
};
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x14231dbb0
template<>
void ArrayDataBase<Render::FillStyleType, AllocatorGH<Render::FillStyleType, 259>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        uint64_t count = oldSize - newSize;
        Render::FillStyleType* p = Data + newSize - 1 + count;
        while (count != 0)
        {
            p->~FillStyleType();
            --p;
            --count;
        }
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_14231dbb0

// @f4 0x14231dd40
// Scaleform::GFx::SwfShapeCharacterDef::SetRectBoundsLocal   gfx_shapeswf.h:245
namespace f4m_14231dd50 {
// GFx_SwfShapeCharacterDef_SetRectBoundsLocal: calls virtual function 14 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_14231dd50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();  // 70
};

struct Object_14231dd50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_14231dd50* inner;  // 28

    void GFx_SwfShapeCharacterDef_SetRectBoundsLocal();
};

void Object_14231dd50::GFx_SwfShapeCharacterDef_SetRectBoundsLocal()
{
    inner->Unk0E();
}
}   // namespace f4m_14231dd50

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
