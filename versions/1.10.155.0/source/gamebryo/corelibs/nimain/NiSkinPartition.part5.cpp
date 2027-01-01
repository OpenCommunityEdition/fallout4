#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bca7f0
// NiSkinPartition::LinkObject   niskinpartition.cpp:2526
namespace f4m_141bca800 {
void NiObject_LinkObject();

void NiSkinPartition_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141bca800

// @f4 0x141bca800
// NiSkinPartition::RegisterStreamables   niskinpartition.cpp:2531
namespace f4m_141bca810 {
void NiObject_RegisterStreamables();

void NiSkinPartition_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141bca810

// @f4 0x141bcb8d0
// NiSkinPartition::Partition::PostPrecache   niskinpartition.cpp:477
namespace f4m_141bcb8e0 {
extern "C" void NiFree_f(void* ptr);

struct Cls_141bcb8e0 {
    uint8_t unk00[0x20];
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

extern "C" void NiSkinPartition_Partition_PostPrecache(Cls_141bcb8e0* self, uint8_t flag)
{
    NiFree_f(self->unk20);
    self->unk20 = nullptr;
    if (flag == 0) {
        NiFree_f(self->unk28);
        self->unk28 = nullptr;
    }
    NiFree_f(self->unk30);
    self->unk30 = nullptr;
    if (flag == 0) {
        NiFree_f(self->unk38);
        self->unk38 = nullptr;
    }
}
}   // namespace f4m_141bcb8e0

// @f4 0x141bcb940
// NiSkinPartition::Partition::GetStripLengthSum   niskinpartition.cpp:803
namespace f4m_141bcb950 {
// src: PC_PDB_2019 0x141bcb950
// Gamebryo/CoreLibs/NiMain/NiSkinPartition.cpp

class NiSkinPartition
{
public:
    class Partition
    {
    public:
        unsigned int GetStripLengthSum() const;

        void* pRendererData;                    // +0x00
        unsigned __int64 uiVertexDesc;          // +0x08
        void* spSegmentData;                    // +0x10
        unsigned short* m_pusBones;             // +0x18
        float* m_pfWeights;                     // +0x20
        unsigned short* m_pusVertexMap;         // +0x28
        unsigned char* m_pucBonePalette;        // +0x30
        unsigned short* m_pusTriList;           // +0x38
        unsigned short* m_pusStripLengths;      // +0x40
        unsigned short m_usVertices;            // +0x48
        unsigned short m_usTriangles;           // +0x4a
        unsigned short m_usBones;               // +0x4c
        unsigned short m_usStrips;              // +0x4e
        unsigned short m_usBonesPerVertex;      // +0x50
        unsigned char m_ucLODLevel;             // +0x52
        bool m_bGlobalVB;                       // +0x53
    };
};

unsigned int NiSkinPartition::Partition::GetStripLengthSum() const
{
    unsigned int uiSum = 0;
    for (unsigned int i = 0; i < m_usStrips; ++i)
        uiSum += m_pusStripLengths[i];
    return uiSum;
}
}   // namespace f4m_141bcb950

// @f4 0x141bcba20
// NiSkinPartition::NiSkinPartition   niskinpartition.cpp:1118
namespace f4m_141bcba30 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* DAT_142e18e38[];
void NiObject_ctor(Object* apThis);

Object* NiSkinPartition_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e18e38;
	apThis->u18 = 0;
	apThis->u10 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141bcba30

// @f4 0x141bcbc80
// NiSkinPartition::BoneSet::Contains   niskinpartition.cpp:232
namespace f4m_141bcbc90 {
struct SortedIndexArray {
    const uint16_t* entries;
    uint32_t capacity;
    uint32_t size;

    bool NiSkinPartition_BoneSet_Contains(const SortedIndexArray& required) const;
};

bool SortedIndexArray::NiSkinPartition_BoneSet_Contains(const SortedIndexArray& required) const
{
    uint32_t index = 0;
    for (uint32_t needed = 0; needed < required.size; ++needed) {
        while (index < size && entries[index] < required.entries[needed]) {
            ++index;
        }
        if (index == size || entries[index] != required.entries[needed]) {
            return false;
        }
        ++index;
    }
    return true;
}
}   // namespace f4m_141bcbc90

// @f4 0x141bcc140
// NiSkinPartition::VertexInteractions::Unitize   niskinpartition.cpp:132
namespace f4m_141bcc150 {
struct WeightEntry_141bcc150 {
    uint8_t unk00[4];
    float weight;
};

struct WeightList_141bcc150 {
    WeightEntry_141bcc150* entries;
    uint8_t unk08[4];
    uint32_t count;
};

void NiSkinPartition_VertexInteractions_Unitize(WeightList_141bcc150* list)
{
    float total = 0.0f;
    uint32_t i = 0;
    for (; i < list->count; ++i)
        total += list->entries[i].weight;

    float scale = 1.0f / total;

    for (uint32_t j = 0; j < list->count; ++j)
        list->entries[j].weight *= scale;
}
}   // namespace f4m_141bcc150

// @f4 0x141bcc5a0
// NiSkinPartition::`scalar deleting destructor'
namespace f4m_141bcc5b0 {
struct Object;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiSkinPartition_dtor(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Object* NiSkinPartition_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    NiSkinPartition_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141bcc5b0
