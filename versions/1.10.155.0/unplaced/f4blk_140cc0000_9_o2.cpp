#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <xmmintrin.h>


// 1.10.163: 0x140cc9280
namespace f4m_140cc9280 {
struct SceneChannelHandles {
    uint32_t data[4];
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
}

extern "C" {
    int __fastcall FUN_140cc85d0(void* ctx, uint32_t* key, SceneChannelHandles* val, bool* removeFlag);
}

struct ScatterTableEntry {
    uint32_t key;
    SceneChannelHandles val;
    uint32_t pad;
    ScatterTableEntry* next;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterTableEntry* sentinel;
    uint64_t pad18;
    ScatterTableEntry* entries;

    // Iterates scatter-table entries with a visitor callback and erases flagged items.
    // src: PC_PDB_2019 0x140cc9280
    void ConditionalRemoveImpl(void* ctx);
};

void ScatterTable::ConditionalRemoveImpl(void* ctx) {
    ScatterTableEntry* cur = 0;
    ScatterTableEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    ScatterTableEntry* end2 = entries ? entries + capacity : 0;
    int cont = 1;
    __declspec(align(16)) SceneChannelHandles val;
    while (cur != end2 && cont == 1) {
        bool removeItem = false;
        val = cur->val;
        uint32_t key = cur->key;
        cont = FUN_140cc85d0(ctx, &key, &val, &removeItem);
        if (removeItem) {
            ScatterTableEntry* next = cur->next;
            if (next) {
                ScatterTableEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32::GenerateCRC(h, cur->key, 0);
                    ScatterTableEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_140cc9280

// 1.10.163: 0x140cc9420
namespace f4m_140cc9420 {
struct SceneChannel_140cc9420 {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
};

struct OuterCtx_140cc9420 {
    void* arg0;
};

struct SubCtx_140cc9420 {
    void* arg0;
    bool* flagPtr;
    SceneChannel_140cc9420** chanPtr;
};

extern "C" {
extern uint8_t DAT_145a6ce70;
void __fastcall FUN_140cc9280(void* subTable, SubCtx_140cc9420* subCtx);
void __fastcall FUN_140cd4640(void* cache, SceneChannel_140cc9420* chan);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry_140cc9420 {
    uint32_t key;
    uint32_t pad04;
    SceneChannel_140cc9420* val;
    IterEntry_140cc9420* next;
};

struct IterScatterTable_140cc9420 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry_140cc9420* sentinel;
    uint64_t pad18;
    IterEntry_140cc9420* entries;

    // Updates scene channels and releases and removes any that become empty.
    // src: PC_PDB_2019 0x140cc9420
    void PurgeEmptyChannels(OuterCtx_140cc9420* ctx);
};

void IterScatterTable_140cc9420::PurgeEmptyChannels(OuterCtx_140cc9420* ctx) {
    IterEntry_140cc9420* cur = 0;
    IterEntry_140cc9420* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry_140cc9420* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        SceneChannel_140cc9420* chan = cur->val;
        bool flag = false;
        SubCtx_140cc9420 sub = { ctx->arg0, &flag, &chan };
        FUN_140cc9280(&chan->pad08, &sub);
        if (chan->capacity - chan->freeCount == 0) {
            FUN_140cd4640(&DAT_145a6ce70, chan);
            IterEntry_140cc9420* next = cur->next;
            if (next) {
                IterEntry_140cc9420* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b107a0(&h, cur->key, 0);
                    IterEntry_140cc9420* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_140cc9420

// 1.10.163: 0x140cc99b0
namespace f4m_140cc99b0 {
void FUN_140ccadc0(void* self, void** value);

void FUN_140cc99b0(void* self, void* value)
{
    void* saved = value;
    FUN_140ccadc0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc99b0

// 1.10.163: 0x140cc9a90
namespace f4m_140cc9a90 {
void FUN_140ccaeb0(void* self, void** value);

void FUN_140cc9a90(void* self, void* value)
{
    void* saved = value;
    FUN_140ccaeb0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9a90

// 1.10.163: 0x140cc9b20
namespace f4m_140cc9b20 {
void FUN_140ccafa0(void* self, void** value);

void FUN_140cc9b20(void* self, void* value)
{
    void* saved = value;
    FUN_140ccafa0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9b20

// 1.10.163: 0x140cc9b70
namespace f4m_140cc9b70 {
void FUN_140ccb050(void* self, void** value);

void FUN_140cc9b70(void* self, void* value)
{
    void* saved = value;
    FUN_140ccb050((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9b70

// 1.10.163: 0x140cc9b90
namespace f4m_140cc9b90 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_140cc84c0(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_140cc9b90(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_140cc84c0(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140cc9b90

// 1.10.163: 0x140cc9c30
namespace f4m_140cc9c30 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc8090(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cc9c30(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc8090(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cc9c30

// 1.10.163: 0x140cc9ce0
namespace f4m_140cc9ce0 {
// Subtracts the current delta from the value of every used entry in the table.

struct SlotTarget
{
    void* f00; void* f08; void* f10; void* f18;
    void* f20; void* f28; float value;
};

struct SlotEntry
{
    void* key;              // 0x00
    SlotTarget* target;     // 0x08
    void* used;             // 0x10
};

struct SlotTable
{
    unsigned int capacity;  // 0x00
    unsigned int count;     // 0x04
    void* f08; void* f10; void* f18;
    SlotEntry* entries;     // 0x20
};

static bool IsFree(const SlotEntry* cur, const SlotEntry* end)
{
    return cur < end && cur->used == 0;
}

void FUN_140cc9ce0(SlotTable* table, const float* const* amount)
{
    SlotEntry* end = nullptr;
    SlotEntry* entry = nullptr;
    SlotEntry* limit = nullptr;

    if (table->entries)
    {
        limit = table->entries + table->count;
        entry = table->entries;
        while (IsFree(entry, limit))
            ++entry;
    }

    if (table->entries)
        end = table->entries + table->count;

    if (entry == end)
        return;

    const float* delta = *amount;
    do
    {
        entry->target->value -= *delta;
        do
        {
            ++entry;
        } while (entry < limit && entry->used == 0);
    } while (entry != end);
}
}   // namespace f4m_140cc9ce0

// 1.10.163: 0x140cc9d60
namespace f4m_140cc9d60 {
extern "C" int FUN_140cc5040(void* argument, uint32_t* id, void* value);

#pragma pack(push, 4)
// The four-component payload.
// src: reasoned name
struct Vec4 {
    float x, y, z, w;
};

// One node: an id, a 16-byte value and the marker that ends a run.
// src: reasoned name
struct Node {
    uint32_t id;      // +0x00
    Vec4 value;       // +0x04
    uint32_t unknown; // +0x14
    void* endMark;    // +0x18
};

// The list: a 32-bit count at +0x04 and the node array at +0x20.
// src: reasoned name
struct NodeList {
    char pad0[4];
    uint32_t count;  // +0x04
    char pad8[0x18];
    Node* data;  // +0x20
};
#pragma pack(pop)

// Feeds every marked node to the callback until it stops accepting.
// src: reasoned name
void ProcessNodes(NodeList* list, void* argument)
{
    Node* data = list->data;
    Node* node = NULL;
    Node* end = NULL;
    if (data != NULL) {
        end = data + list->count;
        node = data;
        for (;;) {
            bool stop = node >= end || node->endMark != NULL;
            if (stop)
                break;
            ++node;
        }
    }
    Node* limit = NULL;
    if (data != NULL)
        limit = data + list->count;

    int keepGoing = 1;
    if (node == limit)
        return;
    do {
        if (keepGoing != 1)
            break;
        __m128 value;
        memcpy(&value, &node->value, sizeof(value));
        uint32_t id = node->id;
        keepGoing = FUN_140cc5040(argument, &id, &value);
        do {
            ++node;
            if (node >= end)
                break;
        } while (node->endMark == NULL);
    } while (node != limit);
}
}   // namespace f4m_140cc9d60

// 1.10.163: 0x140cc9fd0
namespace f4m_140cc9fd0 {
extern "C" {
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, int seed);
    void FUN_140cd4640(void* mgr, void* val);
    extern char DAT_145a6ce70[];
}

struct InnerEntry_140cc9fd0 {
    uint32_t key;
    uint32_t pad04;
    void* val;
    InnerEntry_140cc9fd0* next;
};

struct InnerTable_140cc9fd0 {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad14;
    InnerEntry_140cc9fd0* sentinel;
    uint64_t pad20;
    InnerEntry_140cc9fd0* entries;

    bool Remove(const uint32_t& key, void*& outVal) {
        uint32_t h;
        FUN_141b107a0(&h, key, 0);
        InnerEntry_140cc9fd0* pEntries = entries;
        if (!pEntries) {
            return false;
        }
        InnerEntry_140cc9fd0* cur = &pEntries[(capacity - 1) & h];
        if (!cur->next) {
            return false;
        }
        uint32_t k = key;
        InnerEntry_140cc9fd0* prev = 0;
        do {
            if (cur->key == k) {
                InnerEntry_140cc9fd0* next = cur->next;
                InnerEntry_140cc9fd0* sent = sentinel;
                outVal = cur->val;
                if (next == sent) {
                    if (prev) {
                        prev->next = sent;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(InnerEntry_140cc9fd0), next, sizeof(InnerEntry_140cc9fd0));
                    next->next = 0;
                }
                ++freeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != sentinel);
        return false;
    }
};

struct OuterEntry_140cc9fd0 {
    uint64_t key;
    InnerTable_140cc9fd0* val;
    OuterEntry_140cc9fd0* next;
};

struct KeyWrap_140cc9fd0 {
    const uint32_t* pKey;
};

struct OuterTable_140cc9fd0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    OuterEntry_140cc9fd0* entries;

    void RemoveFromAllInner(KeyWrap_140cc9fd0* wrap);
};

// Iterates outer scatter-table entries, removes *wrap->pKey from each inner table, and releases removed values.
// src: reasoned name
void OuterTable_140cc9fd0::RemoveFromAllInner(KeyWrap_140cc9fd0* wrap) {
    OuterEntry_140cc9fd0* cur = NULL;
    OuterEntry_140cc9fd0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    OuterEntry_140cc9fd0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        void* removed = NULL;
        if (cur->val->Remove(*wrap->pKey, removed)) {
            FUN_140cd4640(DAT_145a6ce70, removed);
        }
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_140cc9fd0
