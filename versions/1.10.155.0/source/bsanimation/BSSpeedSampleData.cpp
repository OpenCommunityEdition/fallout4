#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "BSTArray.h"

// @f4 0x141897ac0
// BSSpeedSampleStateData::BSSpeedSampleStateData   bsspeedsampledata.cpp:14
namespace f4m_141897ad0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned int m18; // +0x18
    int m1c; // +0x1c
    unsigned int m20; // +0x20
    int m24; // +0x24
    unsigned int m28; // +0x28
};

void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSSpeedSampleStateData_ctor(Object* apArg1)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor(&apArg1->m10);
    apArg1->m18 = 0xffffffff;
    apArg1->m1c = 0x7f7fffff;
    apArg1->m20 = 0xff7fffff;
    apArg1->m24 = 0x7f7fffff;
    apArg1->m28 = 0xff7fffff;
    return apArg1;
}
}   // namespace f4m_141897ad0

// @f4 0x141897b10
// BSSpeedSampleStateData::LoadBinary   bsspeedsampledata.cpp:61
namespace f4m_141897b20 {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool Good() const;
    virtual void Seek(int);
    virtual size_t Tell() const;
    virtual void SetEndianSwap(bool);
    virtual size_t DoRead(void*, size_t);
    size_t m_uiAbsoluteCurrentPos;
    template<class T> void Read(T& value) { m_uiAbsoluteCurrentPos += DoRead(&value, sizeof(value)); }
};
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned);
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
};
struct BSSpeedSampleStateData {
    struct SpeedSample { float input, speed; };
    struct DirectionSampleData { BSTArray<SpeedSample> samples; float direction; };
    BSTArray<DirectionSampleData> DirSampleA;
    int iState;
    float fDirectionMin, fDirectionMax, fInputSpeedMin, fInputSpeedMax;
    void LoadBinary(NiBinaryStream& arStream);
};
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
template<> inline bool BSTArray<BSSpeedSampleStateData::SpeedSample>::SetSize(unsigned count) {
    if (!count) {
        if (data) size = 0;
    } else if (count != size && count > capacity) {
        bool ok;
        if (capacity == 0) ok = BSTArrayHeapAllocator_Allocate(this, count, sizeof(BSSpeedSampleStateData::SpeedSample));
        else ok = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(BSSpeedSampleStateData::SpeedSample));
        if (!ok) return false;
    }
    size = count;
    return true;
}

// src: PC_PDB_2019 0x141897b20
void BSSpeedSampleStateData::LoadBinary(NiBinaryStream& arStream) {
    unsigned uinumDirections = 0, uinumSpeedSamples = 0;
    arStream.Read(iState);
    arStream.Read(fDirectionMin);
    arStream.Read(fDirectionMax);
    arStream.Read(fInputSpeedMin);
    arStream.Read(fInputSpeedMax);
    arStream.Read(uinumDirections);
    DirSampleA.SetSize(uinumDirections);
    for (unsigned row = 0; row < uinumDirections; ++row) {
        arStream.Read(DirSampleA[row].direction);
        arStream.Read(uinumSpeedSamples);
        DirSampleA[row].samples.SetSize(uinumSpeedSamples);
        for (unsigned i = 0; i < uinumSpeedSamples; ++i) {
            SpeedSample* speeds = static_cast<SpeedSample*>(DirSampleA[row].samples.data);
            arStream.Read(speeds[i].input);
            speeds = static_cast<SpeedSample*>(DirSampleA[row].samples.data);
            arStream.Read(speeds[i].speed);
        }
    }
}
}   // namespace f4m_141897b20

// @f4 0x141897d00
// BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>::BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141897d10 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141897d10

// @f4 0x141897d20
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::BSTArray<NiPoint2,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141897d30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_ctor_2(Object* apArg1)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141897d30

// @f4 0x141897d40
// BSSpeedSampleStateData::DirectionSampleData::DirectionSampleData
namespace f4m_141897d50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSSpeedSampleStateData_DirectionSampleData_ctor(Object* apArg1)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141897d50

// @f4 0x141897d80
// BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141897d90 {
void BSTArrayHeapAllocator_ctor(void* object);
void BSTArrayBase_ctor(void* object);

struct Entry_141897d90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Owner_141897d90
{
    Entry_141897d90* entries;
};

void BSTArray_ConstructDefaultItems(Owner_141897d90* owner, uint32_t index, uint32_t count)
{
    Entry_141897d90* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            BSTArrayHeapAllocator_ctor(entry);
            BSTArrayBase_ctor(&entry->unk10);
        }
        ++entry;
    }
}
}   // namespace f4m_141897d90

// @f4 0x141897de0
// BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141897df0 {
struct DirectionSampleData : public BSTArrayHeapAllocator, public BSTArrayBase
{
    uint64_t m18;
};

extern "C" void BSTArray_DestructItems(void*, uint32_t, uint32_t);
extern "C" void BSTArray_ConstructDefaultItems(void*, uint32_t, uint32_t);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

class BSTArray_DirectionSampleData : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize(uint32_t aiNewSize);
};

bool BSTArray_DirectionSampleData::BSTArray_SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                DirectionSampleData* entry = (DirectionSampleData*)data;
                uint64_t count = size;
                do
                {
                    if (entry->data != nullptr)
                    {
                        entry->Deallocate();
                        entry->size = 0;
                    }
                    BSTArrayBase_dtor((BSTArrayBase*)entry);
                    BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)entry);
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x20);
            }
            else
            {
                result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, 0x20);
            }
            if (result)
            {
                BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            BSTArray_DestructItems(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace f4m_141897df0

// @f4 0x141897ee0
// BSTArray<NiPoint2,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141897ef0 {
struct NiPoint2
{
    float x;
    float y;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                               uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x141897ef0
template <>
bool BSTArray<NiPoint2, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
            success = true;
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                success = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(NiPoint2));
            else
                success = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, sizeof(NiPoint2));
        }
    }

    return CommitSize(aiNewSize, success);
}
}   // namespace f4m_141897ef0
