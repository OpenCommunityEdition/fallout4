#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14103d700
// CombatEquipment::CheckItemRange   combatinventory.cpp:87
namespace f4m_14103d710 {
// src: PC_PDB_2019 0x14103d710 (declaration types; members are read and written at byte offsets)

extern float DAT_143722b80;

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual float GetMaxRange();  // 30

    uint8_t unk08[0x20 - 0x08];
    float unk20;    // 20
    uint8_t unk24;  // 24
};

class CombatEquipment {
public:
    bool CheckItemRange(CombatInventoryItem* item) const;

    uint8_t unk00[0x18];
    float unk18;  // 18
    uint8_t unk1c[0x20 - 0x1c];
    float unk20;  // 20
    float unk24;  // 24
};

bool CombatEquipment::CheckItemRange(CombatInventoryItem* item) const
{
    bool result = true;
    float range = item->GetMaxRange();
    if (range > 0.0f && unk18 > 0.0f && range < unk20) {
        if (range < unk24) {
            result = false;
        } else if ((item->unk24 & 0xf) != 0 || unk18 * DAT_143722b80 > item->unk20) {
            result = false;
        }
    }
    return result;
}
}   // namespace f4m_14103d710

// @f4 0x141045040
// CombatInventory::CheckMinimumRange   combatinventory.cpp:1191
namespace f4m_141045050 {
extern "C" float CombatInventory_CalculateModifiedOptimalRange(void* self, void* obj);
extern "C" float DAT_14371ea70;
extern "C" float DAT_142c48d68;

struct Cls_141045050 {
    uint8_t unk00[0x1bc];
    float unk1bc;
    uint8_t unk1c0[0x14];
    float unk1d4;
    uint8_t unk1d8[0x10];
    int16_t unk1e8;
};

struct Vtbl_141045050 {
    uint8_t unk00[0x30];
    float (*unk30)(void* self);
};

extern "C" bool CombatInventory_CheckMinimumRange(Cls_141045050* self, void* obj)
{
    Vtbl_141045050* vtbl = *reinterpret_cast<Vtbl_141045050**>(obj);
    float xmm0 = vtbl->unk30(obj);
    if (xmm0 > 0.0f) {
        if (xmm0 < DAT_14371ea70) {
            int eax = self->unk1e8;
            eax = static_cast<unsigned int>(eax) >> 1;
            if ((static_cast<unsigned char>(eax) & 1) != 0) {
                xmm0 = CombatInventory_CalculateModifiedOptimalRange(self, obj);
            }
        }
        xmm0 += self->unk1bc;
    } else {
        xmm0 = DAT_142c48d68;
    }
    return xmm0 > self->unk1d4;
}
}   // namespace f4m_141045050

// @f4 0x1410451c0
// CombatInventoryResourceManager::CheckResourceUnused   combatinventory.cpp:2063
namespace f4m_1410451d0 {
class Actor;
class ActorValueInfo;
class CombatController;
class ScrapHeap;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class CombatInventoryItemResource {
public:
    CombatInventoryItemResource() : actorValue(0), cost(0.0f) {}
    const ActorValueInfo* actorValue;
    float cost;
};

class CombatInventoryItem {
public:
    // The magic-item vtable binds slot 13 to the named GetResource override.
    bool GetResource(CombatController* controller, CombatInventoryItemResource& resource) const {
        typedef bool (*Query)(const CombatInventoryItem*, CombatController*, CombatInventoryItemResource&);
        const Query* table = *reinterpret_cast<const Query* const*>(this);
        return table[13](this, controller, resource);
    }
};

class CombatInventory {
public:
    CombatController* controller;
};

class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        const ActorValueInfo* actorValue;
        float initialValue;
        float remainingValue;
        float restoreRate;
    };

    ActorValueEntry& GetActorValueEntry(CombatInventoryItem* item, const ActorValueInfo* actorValue);
    bool CheckResourceUnused(CombatInventoryItem* item);

private:
    BSTArray<ActorValueEntry, BSScrapArrayAllocator> entries;
    Actor* actor;
    CombatInventory* inventory;
};

// src: PC_PDB_2019 0x1410451d0
bool CombatInventoryResourceManager::CheckResourceUnused(CombatInventoryItem* item)
{
    CombatInventoryItemResource resource;
    if (item->GetResource(inventory->controller, resource)) {
        ActorValueEntry& entry = GetActorValueEntry(item, resource.actorValue);
        if (entry.remainingValue == entry.initialValue)
            entry.remainingValue -= resource.cost;
        else
            return false;
    }
    return true;
}
}   // namespace f4m_1410451d0

// @f4 0x141046280
// CompareSortedItems   combatinventory.cpp:1138
namespace f4m_141046290 {
extern "C" uint32_t CompareSortedItems_f(float* rcx, float* rdx)
{
    float val_rdx = *rdx;
    uint32_t result = 0xFFFFFFFFU;

    if (val_rdx < *rcx)
    {
        result = 1;
    }

    return result;
}
}   // namespace f4m_141046290

// @f4 0x14104b030
// CombatInventory::CalculateOptimalRange   combatinventory.h:222
namespace f4m_14104b040 {
extern "C" float DAT_143722b08;

struct VTable_14104b040 {
    uint64_t unk_field_1[7];
    float (*func38)(void*);
};

struct Obj_14104b040 {
    VTable_14104b040* vtable;
};

struct Self_14104b040 {
    uint64_t unk_field_2[59];
    float unk1d8;
};

extern "C" float CombatInventory_CalculateOptimalRange(Self_14104b040* self, Obj_14104b040* obj)
{
    float result = obj->vtable->func38(obj);
    float limit = DAT_143722b08;
    if (result < limit) {
        limit = result;
    }
    float scaled = result * self->unk1d8;
    if (scaled > limit) {
        return scaled;
    }
    return limit;
}
}   // namespace f4m_14104b040
