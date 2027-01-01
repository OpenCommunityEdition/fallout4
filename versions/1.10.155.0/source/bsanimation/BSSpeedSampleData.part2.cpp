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
