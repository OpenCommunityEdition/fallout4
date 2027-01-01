#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x14231e240
// Scaleform::GFx::ButtonDef::ButtonDef   gfx_buttondef.cpp:129
namespace f4m_14231e250 {
// src: PC_PDB_2019 0x14231e250 (declaration types; members are read and written at byte offsets)
// Constructor of Scaleform::GFx::ButtonDef (??0ButtonDef@GFx@Scaleform@@QEAA@XZ): Resource and CharacterDef bases inline.

extern uint8_t DAT_142eafc20[];
extern uint8_t DAT_142eeaa40[];

struct AtomicInt14231e250
{
    volatile int32_t Value;

    void Store_Release(int32_t val)
    {
        Value;
        Value;
        Value = val;
    }
};

class Resource14231e250
{
public:
    Resource14231e250()
    {
        vtbl = DAT_142eafc20;
        RefCount.Store_Release(1);
        pLib = 0;
    }

    void* vtbl;
    AtomicInt14231e250 RefCount;
    void* pLib;
};

class CharacterDef14231e250 : public Resource14231e250
{
public:
    CharacterDef14231e250() { Id = 0x40000; }

    uint32_t Id;
};

template <class T>
struct ArrayLH14231e250
{
    void Init()
    {
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    T* Data;
    size_t Size;
    size_t Capacity;
};

struct ButtonRecord14231e250;
struct ButtonAction14231e250;
struct ButtonSoundDef14231e250;

class GFx_ButtonDef_ctor : public CharacterDef14231e250
{
public:
    GFx_ButtonDef_ctor();

    ArrayLH14231e250<ButtonRecord14231e250> ButtonRecords;
    ArrayLH14231e250<ButtonAction14231e250> ButtonActions;
    ButtonSoundDef14231e250* pSound;
    bool Menu;
};

GFx_ButtonDef_ctor::GFx_ButtonDef_ctor()
{
    vtbl = DAT_142eeaa40;
    ButtonRecords.Init();
    ButtonActions.Init();
    pSound = 0;
    Menu = false;
}
}   // namespace f4m_14231e250

// @f4 0x14231e340
// Scaleform::GFx::ButtonRecord::ButtonRecord   gfx_buttondef.h:86
namespace f4m_14231e350 {
struct UVTransformBlock {
    float row0[4];
    float row1[4];
    uint8_t member20[0x20];
    void* data;
    uint32_t flags;
    uint32_t unknown4c;
    uint32_t unknown50;
    bool dirty;
};

void Render_Cxform_ctor(void* member);

// src: reasoned name (initializes the two identity rows, the embedded member and the default flags)
UVTransformBlock* UVTransformBlock_Init(UVTransformBlock* block)
{
    block->row0[0] = 1.0f;
    block->row0[1] = 0.0f;
    block->row0[2] = 0.0f;
    block->row0[3] = 0.0f;
    block->row1[0] = 0.0f;
    block->row1[1] = 1.0f;
    block->row1[2] = 0.0f;
    block->row1[3] = 0.0f;
    Render_Cxform_ctor(block->member20);
    block->data = 0;
    block->flags = 0x40000;
    block->dirty = false;
    return block;
}
}   // namespace f4m_14231e350

// @f4 0x14231e5c0
// Scaleform::GFx::ButtonDef::~ButtonDef   gfx_buttondef.cpp:134
namespace f4m_14231e5d0 {
struct Allocator_14231e5d0 {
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
    virtual void unk60(void* ptr);
};

struct Object_14231e5d0 {
    void* vtable;
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
    void** items;
    uint64_t count;
    uint8_t unk48[8];
    void* unk50;
};

extern void* DAT_142eeaa40;
extern void* DAT_142eafc20;
extern Allocator_14231e5d0* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_ArrayDataBase_dtor(void* obj);

void GFx_ButtonDef_dtor(Object_14231e5d0* obj)
{
    obj->vtable = &DAT_142eeaa40;
    Scaleform_Memory_pGlobalHeap->unk60(obj->unk50);

    uint64_t count = obj->count;
    void** items = obj->items;
    void** end = items + (count - 1);
    for (uint64_t i = count; i != 0; i--)
    {
        void* item = *end;
        if (item != 0)
            Scaleform_RefCountImpl_Release(item);
        end--;
    }

    Scaleform_Memory_pGlobalHeap->unk60(obj->items);
    Scaleform_ArrayDataBase_dtor(&obj->unk20);
    obj->vtable = &DAT_142eafc20;
}
}   // namespace f4m_14231e5d0

// @f4 0x14231e730
// Scaleform::GFx::ButtonDef::AddButtonAction   gfx_buttondef.cpp:279
namespace f4m_14231e740 {
struct GFxRefCounted14231e740;
void Scaleform_RefCountImpl_AddRef(GFxRefCounted14231e740* object) throw();
void Scaleform_RefCountImpl_Release(GFxRefCounted14231e740* object) throw();

// A reference-holding pointer: adds a reference on copy and drops it on destruction.
struct GFxRefPtr14231e740 {
    GFxRefCounted14231e740* object;

    GFxRefPtr14231e740(GFxRefCounted14231e740* p) : object(p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
    }
    GFxRefPtr14231e740(const GFxRefPtr14231e740& other)
    {
        if (other.object)
            Scaleform_RefCountImpl_AddRef(other.object);
        object = other.object;
    }
    ~GFxRefPtr14231e740()
    {
        if (object)
            Scaleform_RefCountImpl_Release(object);
    }
};

struct GFxRefPtrArray14231e740;
void Scaleform_ArrayDataBase_ResizeNoConstruct(GFxRefPtrArray14231e740* array, const void* heapAddr, uint64_t newSize) throw();

struct GFxRefPtrArray14231e740 {
    GFxRefPtr14231e740* data;
    uint64_t size;
    uint64_t capacity;

    void PushBack(const GFxRefPtr14231e740& value)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, this, size + 1);
        new (&data[size - 1]) GFxRefPtr14231e740(value);
    }
};

struct GFxObjectOwner14231e740 {
    char unk00[0x38];
    GFxRefPtrArray14231e740 objects;

    void AddObject(GFxRefCounted14231e740* object);
};

// src: reasoned name (appends a referenced object to the owner's array)
void GFxObjectOwner14231e740::AddObject(GFxRefCounted14231e740* object)
{
    GFxRefPtr14231e740 ref(object);
    objects.PushBack(ref);
}
}   // namespace f4m_14231e740

// @f4 0x14231e9a0
// Scaleform::GFx::ButtonDef::GetBoundsLocal   gfx_buttondef.h:142
namespace f4m_14231e9b0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

Object* GFx_ButtonDef_GetBoundsLocal(void* context, Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = 0;
    return object;
}
}   // namespace f4m_14231e9b0

// @f4 0x14231f5c0
// Scaleform::ArrayData<Scaleform::GFx::ButtonRecord,Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord,258>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14231f5d0 {
struct DisplayResource;

struct DisplayEntry
{
    float transform[2][4];
    void* resourceState[4];
    DisplayResource* resource;
    uint32_t depthAndFlags;
    uint32_t characterId;
    uint32_t clipDepth;
    bool active;
    uintptr_t renderState;
};

struct DisplayEntryArray
{
    DisplayEntry* entries;
    size_t count;
    size_t capacity;

    void Scaleform_ArrayData_Resize(size_t newCount);
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(DisplayEntryArray* array, const void* heapAddress, size_t newCount);
void Scaleform_ConstructorMov_ConstructArray(DisplayEntry* first, size_t count);

void DisplayEntryArray::Scaleform_ArrayData_Resize(size_t newCount)
{
    const size_t oldCount = count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(this, this, newCount);
    if (newCount > oldCount)
        Scaleform_ConstructorMov_ConstructArray(entries + oldCount, newCount - oldCount);
}
}   // namespace f4m_14231f5d0

// @f4 0x14231f7a0
// Scaleform::GFx::SkipButtonSoundDef   gfx_buttondef.cpp:142
namespace f4m_14231f7b0 {
namespace Scaleform
{
namespace GFx
{
// src: PC_PDB_2019 Scaleform::GFx::Stream
class Stream
{
public:
    unsigned int ReadUInt(unsigned int bitcount);  // src: PC_PDB_2019 0x1422fbc20

    void Align_14231f7b0()
    {
        UnusedBits = 0;
    }

    void EnsureBufferSize1_14231f7b0()
    {
        if (static_cast<int>(DataSize - Pos) < 1)
        {
            PopulateBuffer1();
        }
    }

    void EnsureBufferSize_14231f7b0(int size)
    {
        if (static_cast<int>(DataSize - Pos) < size)
        {
            PopulateBuffer(size);
        }
    }

    unsigned char ReadU8_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize1_14231f7b0();
        return pBuffer[Pos++];
    }

    unsigned short ReadU16_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize_14231f7b0(2);
        unsigned short value = static_cast<unsigned short>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return value;
    }

    void SkipU32_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize_14231f7b0(4);
        Pos += 4;
    }

private:
    bool PopulateBuffer1();  // src: PC_PDB_2019 0x1422fa580
    bool PopulateBuffer(int size);  // src: PC_PDB_2019 0x1422fa590

    char m_pad00[0x29];
    unsigned char UnusedBits;
    char m_pad2A[0x22];
    unsigned int Pos;
    unsigned int DataSize;
    char m_pad54[0xc];
    unsigned char* pBuffer;
};

// src: PC_PDB_2019 Scaleform::GFx::LoadProcess
class LoadProcess
{
public:
    Stream* GetStream_14231f7b0()
    {
        return pAltStream ? pAltStream : reinterpret_cast<Stream*>(unk50);
    }

    unsigned short ReadU16_14231f7b0()
    {
        return GetStream_14231f7b0()->ReadU16_14231f7b0();
    }

private:
    char m_pad000[0x50];
    char unk50[0x3c8];
    Stream* pAltStream;
};

// src: PC_PDB_2019 0x14231f7b0
void SkipButtonSoundDef(LoadProcess* p)
{
    Stream* in = p->GetStream_14231f7b0();
    for (int i = 0; i < 4; ++i)
    {
        if (p->ReadU16_14231f7b0() == 0)
        {
            continue;
        }
        in->ReadUInt(2);
        in->ReadUInt(1);
        in->ReadUInt(1);
        bool hasEnvelope = in->ReadUInt(1) != 0;
        bool hasLoops = in->ReadUInt(1) != 0;
        bool hasOutPoint = in->ReadUInt(1) != 0;
        if (in->ReadUInt(1) != 0)
        {
            in->SkipU32_14231f7b0();
        }
        if (hasOutPoint)
        {
            in->SkipU32_14231f7b0();
        }
        if (hasLoops)
        {
            in->ReadU16_14231f7b0();
        }
        if (hasEnvelope)
        {
            int pointCount = in->ReadU8_14231f7b0();
            for (int j = 0; j < pointCount; ++j)
            {
                in->SkipU32_14231f7b0();
                in->ReadU16_14231f7b0();
                in->ReadU16_14231f7b0();
            }
        }
    }
}
}
}
}   // namespace f4m_14231f7b0

// @f4 0x142b245a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b245b0 {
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
}   // namespace f4m_142b245b0
