#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1410a6570
// CombatThreat::GetThreatHeading   combatthreatmap.cpp:298
namespace f4m_1410a6580 {
extern "C" float sinf(float x);
extern "C" float cosf(float x);
extern "C" void NiPoint3_Unitize(void* self);
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Cls_1410a6580 {
    uint8_t unk00[0x2c];
    float unk2c;
    uint8_t unk30[8];
    float unk38;
    uint8_t unk3c[0x20];
    float unk5c;
    float unk60;
};

extern "C" void CombatThreat_GetThreatHeading(Cls_1410a6580* self, float* out)
{
    out[0] = NiPoint3_ZERO;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
    if (0.0f < self->unk38) {
        float angle = self->unk2c;
        out[0] = sinf(angle);
        out[1] = cosf(angle);
        return;
    }
    out[0] = self->unk5c;
    out[1] = self->unk60;
    out[2] = 0.0f;
    NiPoint3_Unitize(out);
}
}   // namespace f4m_1410a6580

// @f4 0x1410a75c0
// CombatThreat::CheckDetection   combatthreatmap.cpp:264
namespace f4m_1410a75d0 {
float GetAngleDelta(float a, float b);
float NiPoint3_GetUnclampedZAngleFromVector(NiPoint3 const* v);

extern float DAT_1437232d0;
extern float DEG_1;
extern float DAT_142c4b1a0;
extern float DAT_142c48f30[4];

class CombatThreat
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool CheckDetection(NiPoint3 const& arActorLocation, float afActorHeading) const;

    char pad10[0x10];
    NiPoint3 ThreatLocation;
};

// src: PC_PDB_2019 0x1410a75d0
bool CombatThreat::CheckDetection(NiPoint3 const& arActorLocation, float afActorHeading) const
{
    NiPoint3 vec;
    vec.x = ThreatLocation.x - arActorLocation.x;
    vec.y = ThreatLocation.y - arActorLocation.y;
    vec.z = ThreatLocation.z - arActorLocation.z;

    float angle;
    if (vec.x != 0.0f || vec.y != 0.0f)
        angle = NiPoint3_GetUnclampedZAngleFromVector(&vec);
    else
        angle = afActorHeading;

    float delta = GetAngleDelta(afActorHeading, angle);
    float limit = DEG_1 * DAT_1437232d0 * DAT_142c4b1a0;
    return limit > (delta >= 0.0f ? delta : -delta);
}
}   // namespace f4m_1410a75d0

// @f4 0x1410aae20
// FindFirstGreaterEqualSorted<NiPointer<CombatThreat>,SortThreatFunctor,BSScrapArrayAllocator,NiPointer<CombatThreat> >   bstarrayalg.inl:210
namespace f4m_1410aae30 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    // Field names inferred from the allocator layout.
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->pData)[index];
    }
};

// Only the field this function reads; its offset is real, the other members are unknown.
class CombatThreat {
public:
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint32_t uiUnknown30; // meaning unknown
    float fThreatValue;   // name inferred: the value threats are sorted by
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct SortThreatFunctor {
    int operator()(const NiPointer<CombatThreat>& akLeft, const NiPointer<CombatThreat>& akRight) const {
        return akLeft.m_pObject->fThreatValue > akRight.m_pObject->fThreatValue ? -1 : 1;
    }
};

// src: PC_PDB_2019 0x1410aae30
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison > 0)
                low = mid + 1;
            else if (comparison < 0)
                high = mid - 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

template unsigned int FindFirstGreaterEqualSorted<NiPointer<CombatThreat>, SortThreatFunctor, BSScrapArrayAllocator,
    NiPointer<CombatThreat> >(const BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>&,
    const NiPointer<CombatThreat>&, const SortThreatFunctor&, bool&);
}   // namespace f4m_1410aae30
