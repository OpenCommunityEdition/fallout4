#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140f5f430
// DetectionLevels::Merge   detectiondefs.cpp:30
namespace f4m_140f5f440 {
class DetectionLevels {
public:
    short sVisualLevel;
    short sSoundLevel;

    short GetMaxLevel() const {
        return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel;
    }

    bool IsOutrankedBy(DetectionLevels aOther) const {
        short myMax = GetMaxLevel();
        return aOther.GetMaxLevel() >= myMax;
    }

    bool Merge(DetectionLevels aDetectionLevel);
};

// src: PC_PDB_2019 0x140f5f440
bool DetectionLevels::Merge(DetectionLevels aDetectionLevel) {
    sVisualLevel = sVisualLevel > aDetectionLevel.sVisualLevel ? sVisualLevel : aDetectionLevel.sVisualLevel;
    sSoundLevel = sSoundLevel > aDetectionLevel.sSoundLevel ? sSoundLevel : aDetectionLevel.sSoundLevel;
    return (aDetectionLevel.sVisualLevel > 0 && aDetectionLevel.sVisualLevel >= sVisualLevel) || IsOutrankedBy(aDetectionLevel);
}
}   // namespace f4m_140f5f440

// @f4 0x140f5f490
// DetectionLevels::SaveGame   detectiondefs.cpp:41
namespace f4m_140f5f4a0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_140f5f4a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void DetectionLevels_SaveGame(uint16_t* src, Cls_140f5f4a0* dst)
{
    uint32_t edi = dst->unk14 + 2;
    uint16_t bp = src[0];
    if (edi > dst->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(dst, edi);
    }
    uint32_t ecx = dst->unk14;
    uint8_t* rax = dst->data;
    *reinterpret_cast<uint16_t*>(rax + ecx) = bp;
    dst->unk14 = edi;
    uint16_t si = src[1];
    edi += 2;
    if (edi > dst->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(dst, edi);
    }
    uint32_t ecx2 = dst->unk14;
    uint8_t* rax2 = dst->data;
    *reinterpret_cast<uint16_t*>(rax2 + ecx2) = si;
    dst->unk14 = edi;
}
}   // namespace f4m_140f5f4a0

// @f4 0x140f5f5c0
// DetectionData::DetectionData   detectiondefs.cpp:64
namespace f4m_140f5f5d0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO;

// Search record built on the stack by its owner.
struct TargetRecord
{
    uint32_t id;
    float score;
    void* links[10];
    float scale;
    uint32_t flags;
    void* unk60;
    void* unk68;
    bool active;
    bool pending;
    NiPoint3 position;
    int16_t minLevel;
    int16_t maxLevel;
    uint32_t count;

    TargetRecord* DetectionData_ctor();
};

// Constructor body: clears the record with the lowest score, unit scale, the default position and -1000 levels.
TargetRecord* TargetRecord::DetectionData_ctor()
{
    id = 0;
    float* slot = &score;
    *slot = -FLT_MAX;
    for (int i = 0; i < 10; ++i)
        links[i] = 0;
    scale = 1.0f;
    flags = 0;
    unk60 = 0;
    unk68 = 0;
    active = false;
    pending = false;
    position = NiPoint3_ZERO;
    minLevel = -1000;
    maxLevel = -1000;
    count = 0;
    return this;
}
}   // namespace f4m_140f5f5d0
