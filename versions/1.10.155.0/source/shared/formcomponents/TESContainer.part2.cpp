#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14014e9c0
// TESContainer::AddObject   tescontainer.cpp:905
namespace f4m_14014e9d0 {
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct MemoryContextScope {
    uint32_t saved;

    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
};

struct ExtraData {
    void* unk00;
    void* unk08;
    float unk10;

    ExtraData* ContainerItemExtra_ctor();
    bool ContainerItemExtra_Compare(const ExtraData* other) const;
    void ContainerItemExtra_Copy(const ExtraData* other);
    bool ContainerItemExtra_IsEmpty() const;
};

struct CountedEntry {
    uint32_t count;     // +0x00
    const void* key;    // +0x08
    ExtraData* extra;   // +0x10

    CountedEntry() : count(1), key(0), extra(0) {}
};

struct CountedList {
    void* unk00;
    CountedEntry** entries;  // +0x08
    uint32_t size;           // +0x10

    void TESContainer_AddToHead(CountedEntry* entry);
    CountedEntry* TESContainer_AddObject(const void* key, uint32_t amount, ExtraData* extra);
};

CountedEntry* CountedList::TESContainer_AddObject(const void* key, uint32_t amount, ExtraData* extra)
{
    MemoryContextScope scope(0x62);
    if (!key || !amount)
        return 0;
    if (extra && extra->ContainerItemExtra_IsEmpty())
        extra = 0;
    CountedEntry* entry = 0;
    bool found = false;
    for (uint32_t i = 0; i < size; ++i) {
        entry = entries[i];
        if (entry && entry->key == key) {
            if (entry->extra) {
                if (extra && !entry->extra->ContainerItemExtra_Compare(extra)) {
                    found = true;
                    break;
                }
            } else if (!extra) {
                found = true;
                break;
            }
        }
    }
    if (!found) {
        void* memory = AllocateFromHeap(sizeof(CountedEntry));
        entry = memory ? new (memory) CountedEntry() : 0;
        entry->count = amount;
        entry->key = key;
        if (extra) {
            void* data = AllocateFromHeap(sizeof(ExtraData));
            ExtraData* copy = data ? static_cast<ExtraData*>(data)->ContainerItemExtra_ctor() : 0;
            entry->extra = copy;
            copy->ContainerItemExtra_Copy(extra);
        }
        TESContainer_AddToHead(entry);
    } else {
        entry->count += amount;
    }
    return entry;
}
}   // namespace f4m_14014e9d0
