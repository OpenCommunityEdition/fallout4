#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a31b0
// ??1TomeCollection@Umbra@@QEAA@XZ
namespace f4m_1428a31c0 {
extern const void* const DAT_14309b3c0[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

inline ImpTomeCollection::~ImpTomeCollection()
{
    RuntimeTomeGenerator::Result::RuntimeTomeGenerator_Result_clear(&m_result, m_ownsResult);
    m_ownsResult = false;
}

class TomeCollection
{
public:
    ~TomeCollection();

private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a31c0 (Umbra::TomeCollection::~TomeCollection)
TomeCollection::~TomeCollection()
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    imp->~ImpTomeCollection();
}
}
}   // namespace f4m_1428a31c0

// @f4 0x1428a3210
// ??1UserCallbackAllocator@Umbra@@UEAA@XZ
namespace f4m_1428a3220 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14309b3c0[];
}

void Umbra_UserCallbackAllocator_dtor(void* self)
{
    *(void**)self = DAT_14309b3c0;
}
}   // namespace f4m_1428a3220

// @f4 0x1428a3220
// ??4?$AlignedPtr@$$CBVImpTile@Umbra@@@Umbra@@QEAAAEAU01@PEBVImpTile@1@@Z
namespace f4m_1428a3230 {
void* Umbra_AlignedPtr_op_assign(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1428a3230

// @f4 0x1428a3230
// ??7DataArray@Umbra@@QEBA_NXZ
namespace f4m_1428a3240 {
struct Object_1428a3240
{
    bool Umbra_DataArray_op_not() const;

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Compares the field with zero.
bool Object_1428a3240::Umbra_DataArray_op_not() const
{
    return value == 0;
}
}   // namespace f4m_1428a3240

// @f4 0x1428a3240
// ??7DataPtr@Umbra@@QEBA_NXZ
namespace f4m_1428a3250 {
struct Obj {
    int m_value;
};

bool Umbra_DataPtr_op_not(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1428a3250

// @f4 0x1428a3250
// ??AVector3@Umbra@@QEAAAEAMH@Z
namespace f4m_1428a3260 {
struct Object_1428a3260
{
    uint32_t* Umbra_Vector3_op_at(int32_t index);

    uint32_t values[1]; // 0x00
};

// The address of the value at the index.
uint32_t* Object_1428a3260::Umbra_Vector3_op_at(int32_t index)
{
    return &values[index];
}
}   // namespace f4m_1428a3260

// @f4 0x1428a3260
// ??AVector3@Umbra@@QEBAAEBMH@Z
namespace f4m_1428a3270 {
struct Object_1428a3270
{
    uint32_t* Umbra_Vector3_op_at_2(int32_t index);

    uint32_t values[1]; // 0x00
};

// The address of the value at the index.
uint32_t* Object_1428a3270::Umbra_Vector3_op_at_2(int32_t index)
{
    return &values[index];
}
}   // namespace f4m_1428a3270

// @f4 0x1428a3270
// ??B?$AlignedPtr@$$CBVImpTile@Umbra@@@Umbra@@QEAAPEBVImpTile@1@XZ
namespace f4m_1428a3280 {
struct Holder
{
    void* unk00;
};

// Returns the pointer stored at the start of the object.
void* AlignedPtr_operator_class_Umbra_ImpTile_const(Holder* self)
{
    return self->unk00;
}
}   // namespace f4m_1428a3280

// @f4 0x1428a3280
// ??B?$AlignedPtr@$$CBVImpTome@Umbra@@@Umbra@@QEBAPEBVImpTome@1@XZ
namespace f4m_1428a3290 {
struct UnkObject {
    void* unk00;
};

void* AlignedPtr_operator_class_Umbra_ImpTome_const(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428a3290

// @f4 0x1428a3290
// ??_GAllocator@Umbra@@UEAAPEAXI@Z
namespace f4m_1428a32a0 {
void op_delete(void *object);

extern void *DAT_14309b3c0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1428a32a0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_14309b3c0;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1428a32a0

// @f4 0x1428a32c0
// ??_GImpTomeCollection@Umbra@@QEAAPEAXI@Z
namespace f4m_1428a32d0 {
void RuntimeTomeGenerator_Result_clear(void* arg, unsigned char value);
extern "C" void op_delete(void* ptr);
extern const void* const DAT_14309b3c0[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// Umbra::ImpTomeCollection::~ImpTomeCollection
inline ImpTomeCollection::~ImpTomeCollection()
{
    f4m_1428a32d0::RuntimeTomeGenerator_Result_clear(&m_result, m_ownsResult);
    m_ownsResult = false;
}

}

// src: PC_PDB_2019 0x1428a32d0
Umbra::ImpTomeCollection* FUN_1428a32c0(Umbra::ImpTomeCollection* obj, int flags)
{
    obj->~ImpTomeCollection();
    if (flags & 1)
        op_delete(obj);
    return obj;
}
}   // namespace f4m_1428a32d0

// @f4 0x1428a3330
// ??_GInputStream@Umbra@@UEAAPEAXI@Z
namespace f4m_1428a3340 {
extern void* DAT_14309b3d8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1428a3330(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_14309b3d8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1428a3340

// @f4 0x1428a3360
// ??_GMemInputStream@Umbra@@UEAAPEAXI@Z
namespace f4m_1428a3370 {
extern void* DAT_14309b3d8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1428a3360(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_14309b3d8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1428a3370

// @f4 0x1428a3390
// ??_GSingleBlockAllocator@Umbra@@UEAAPEAXI@Z
namespace f4m_1428a33a0 {
extern void* DAT_14309b3c0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1428a3390(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_14309b3c0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1428a33a0

// @f4 0x1428a33c0
// ??_GUserCallbackAllocator@Umbra@@UEAAPEAXI@Z
namespace f4m_1428a33d0 {
extern void* DAT_14309b3c0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1428a33c0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_14309b3c0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1428a33d0

// @f4 0x1428a3420
// ?allocTome@Umbra@@YAPEAVTome@1@_KPEAVAllocator@1@@Z
namespace f4m_1428a3430 {
struct Allocator;
struct AllocatorVTable {
    void* (*reserved)(Allocator*);
    void* (*allocate)(Allocator*, size_t, unsigned int);
};
struct Allocator {
    AllocatorVTable* vtable;
};

// Allocates size bytes plus a header, returns a 16-byte aligned pointer whose
// preceding word records the adjustment.
void* Umbra_allocTome(size_t size, Allocator* alloc)
{
    size_t total = size + 0x14;
    void* base;
    if (alloc)
        base = alloc->vtable->allocate(alloc, total, 0);
    else
        base = malloc(total);
    if (!base)
        return base;
    char* aligned = (char*)(((uintptr_t)base + 0x14) & ~(uintptr_t)0xF);
    *(unsigned int*)(aligned - 4) = (unsigned int)(aligned - (char*)base);
    return aligned;
}
}   // namespace f4m_1428a3430

// @f4 0x1428a4f40
// ?init@TomeCollection@Umbra@@QEAAXPEAVAllocator@2@@Z
namespace f4m_1428a4f50 {
extern const void* const DAT_14309b3c0[];
extern const void* const DAT_14309b3e8[];
extern const void* const DAT_14309b400[];

namespace Umbra
{
class Allocator;
Allocator* Umbra_getAllocator();

class AllocatorBase
{
 public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
 public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(DAT_14309b3e8), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
 public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(DAT_14309b400), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
 public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
 public:
    ImpTomeCollection(Allocator* allocator)
        : m_allocator(allocator), m_bufferAllocator(0, 0), m_ownsResult(false)
    {
    }

    ImpTomeCollection(void* buffer, size_t size)
        : m_allocator(0), m_bufferAllocator(buffer, size), m_ownsResult(false)
    {
    }

    ~ImpTomeCollection()
    {
        RuntimeTomeGenerator::Result::RuntimeTomeGenerator_Result_clear(&m_result, m_ownsResult);
        m_ownsResult = false;
    }

 private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

class TomeCollection
{
 public:
    void init(Allocator* allocator);

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a4f50 (Umbra::TomeCollection::init(Allocator*))
void TomeCollection::init(Allocator* allocator)
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    if (!allocator)
        allocator = Umbra_getAllocator();
    imp->~ImpTomeCollection();
    new (m_mem) ImpTomeCollection(allocator);
}
}
}   // namespace f4m_1428a4f50

// @f4 0x1428a5000
// ?init@TomeCollection@Umbra@@QEAAXPEAX_K@Z
namespace f4m_1428a5010 {
extern const void* const DAT_14309b3c0[];
extern const void* const DAT_14309b3e8[];
extern const void* const DAT_14309b400[];

namespace Umbra
{
class Allocator;
Allocator* Umbra_getAllocator();

class AllocatorBase
{
 public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
 public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(DAT_14309b3e8), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
 public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(DAT_14309b400), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
 public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
 public:
    ImpTomeCollection(Allocator* allocator)
        : m_allocator(allocator), m_bufferAllocator(0, 0), m_ownsResult(false)
    {
    }

    ImpTomeCollection(void* buffer, size_t size)
        : m_allocator(0), m_bufferAllocator(buffer, size), m_ownsResult(false)
    {
    }

    ~ImpTomeCollection()
    {
        RuntimeTomeGenerator::Result::RuntimeTomeGenerator_Result_clear(&m_result, m_ownsResult);
        m_ownsResult = false;
    }

 private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

class TomeCollection
{
 public:
    void init(void* buffer, size_t size);

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a5010 (Umbra::TomeCollection::init(void*, size_t))
void TomeCollection::init(void* buffer, size_t size)
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    imp->~ImpTomeCollection();
    new (m_mem) ImpTomeCollection(buffer, size);
}
}
}   // namespace f4m_1428a5010

// @f4 0x1428a52f0
// ?loadFromBuffer@TomeLoader@Umbra@@SAPEBVTome@2@PEBE_KPEAVAllocator@2@@Z
namespace f4m_1428a5300 {
extern const void* const DAT_14309b418[];

namespace Umbra
{
class Allocator;
class Tome;

class MemInputStream
{
 public:
    MemInputStream(const void* buffer, unsigned int size) : m_vtable(DAT_14309b418), m_buffer(buffer), m_size(size)
    {
    }

    ~MemInputStream()
    {
        m_vtable = DAT_14309b418;
    }

 private:
    const void* const* m_vtable;
    const void* m_buffer;
    unsigned int m_size;
};

class TomeLoader
{
 public:
    static const Tome* loadFromBuffer(const unsigned char* buffer, size_t size, Allocator* allocator);
    static const Tome* Umbra_TomeLoader_load(MemInputStream& stream, Allocator* allocator);
};

// src: PDB 1.10.155 0x1428a5300 (Umbra::TomeLoader::loadFromBuffer)
const Tome* TomeLoader::loadFromBuffer(const unsigned char* buffer, size_t size, Allocator* allocator)
{
    MemInputStream stream(buffer, (unsigned int)size);
    return Umbra_TomeLoader_load(stream, allocator);
}
}
}   // namespace f4m_1428a5300

// @f4 0x1428a53e0
// ?setObjectUserIDs@Tome@Umbra@@QEAA_NHPEBIH@Z
namespace f4m_1428a53f0 {
// Variable-width slot table: each slot holds a run of 32-bit values (reasoned name).
struct SlotTable
{
    int32_t pad0;
    uint32_t stamp;       // 0x4
    char pad8[0x38];
    int32_t slotCount;    // 0x40
    char pad44[8];
    uint32_t offsetsRel;  // 0x4c
    uint32_t dataRel;     // 0x50

    uint32_t* At(uint32_t rel)
    {
        uint32_t* p = 0;
        if (rel)
            p = (uint32_t*)((char*)this + rel);
        return p;
    }
    uint32_t* AtWide(uint64_t rel) { return rel ? (uint32_t*)((char*)this + rel) : 0; }
};

// SlotTable::SetSlot  // src: reasoned name
bool Umbra_Tome_setObjectUserIDs(SlotTable* table, int slot, const uint32_t* values, int count)
{
    if (slot < 0 || slot >= table->slotCount || !values)
        return false;

    uint32_t rel = table->offsetsRel;
    uint32_t* first = (rel ? table->AtWide(rel) : 0);
    int width = first ? first[slot + 1] - first[slot] : 1;
    if (width != count)
        return false;

    uint32_t* offsets = (rel ? table->AtWide(rel) : 0);
    if (offsets) {
        uint32_t* data = table->At(table->dataRel);
        uint32_t dst = 0;
        for (int64_t i = 0; i < count; i++)
            data[offsets[slot] + dst++] = values[i];
    } else {
        (!table->dataRel ? 0 : (uint32_t*)((char*)table + table->dataRel))[slot] = values[0];
    }
    table->stamp = 0xd15ab1ed;
    return true;
}
}   // namespace f4m_1428a53f0
