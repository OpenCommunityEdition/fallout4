#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x140c46a70
// PipboyThrottleManager::PipboyThrottleManager   pipboythrottlemanager.cpp:17
namespace f4m_140c46a80 {
extern char DAT_143786158;

void* PipboyThrottleManager_ctor(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_143786158;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace f4m_140c46a80

// @f4 0x140c46aa0
// PipboyThrottleManager::~PipboyThrottleManager   pipboythrottlemanager.cpp:22
namespace f4m_140c46ab0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void PipboyThrottleManager_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140c46ab0

// @f4 0x140c46ab0
// PipboyThrottleManager::Register   pipboythrottlemanager.cpp:29
namespace f4m_140c46ac0 {
unsigned char BSTScatterTableKernel_SetAt(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash(__int64);
void BSCRC32_GenerateCRC(__int64, int, int);

void PipboyThrottleManager_Register(__int64 a0, __int64 a1, int a2)
{
    __int64 v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1020;
    int v_lh3;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned char v1031;
    __int64 v1040;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1059;
    unsigned char v1064;
    char v_lh0;
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
    v1004 = (unsigned int)((unsigned int)(a2));
    v1005 = (__int64)((__int64)&v_lh3);
    v1006 = (unsigned int)((unsigned int)0);
    BSCRC32_GenerateCRC((__int64)(v1005), (int)((int)(v1004)), (int)((int)(v1006)));
    v1020 = (unsigned int)(v_lh3);
    v1021 = (__int64)(*(__int64*)((char*)(v1003) + 32));
    v1022 = (__int64)((__int64)&v_lh0);
    v1023 = (__int64)((__int64)&a2);
    v1024 = (unsigned int)(v1020);
    v1025 = (__int64)((__int64)&a1);
    v1026 = (__int64)(v1003);
    v1031 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1026), (__int64)(v1021), (int)((int)(v1024)), (__int64)(v1023), (__int64)(v1025), (__int64)(v1022));
    if (v1031 == (unsigned char)0) {
        do {
            v1040 = (__int64)(v1003);
            BSTScatterTableBase_Rehash((__int64)(v1040));
            v1054 = (__int64)(*(__int64*)((char*)(v1003) + 32));
            v1055 = (__int64)((__int64)&v_lh0);
            v1056 = (__int64)((__int64)&a1);
            v1057 = (__int64)((__int64)&a2);
            v1058 = (unsigned int)(v1020);
            v1059 = (__int64)(v1003);
            v1064 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1059), (__int64)(v1054), (int)((int)(v1058)), (__int64)(v1057), (__int64)(v1056), (__int64)(v1055));
        } while (v1064 == (unsigned char)0);
    }
    return;
}
}   // namespace f4m_140c46ac0

// @f4 0x140c46b50
// PipboyThrottleManager::Unregister   pipboythrottlemanager.cpp:37
namespace f4m_140c46b60 {
// src: PC_PDB_2019 0x140c46b60 (declaration types; members are read and written at byte offsets)

extern uint8_t* imp_memcpy_s;
void BSCRC32_GenerateCRC(uint8_t*, uint32_t, uint32_t);

void PipboyThrottleManager_Unregister(uint8_t* self, uint8_t* a1, uint32_t a2)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    BSCRC32_GenerateCRC((uint8_t*)&h8, a2, 0);
    if ((*(uint64_t*)(self + 0x28) != (uint64_t)0)) {
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x28) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (*(uint64_t*)(self + 0x28) + ((((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) * (uint64_t)2)) * (uint64_t)8));
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1) == a2)) {
                    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t1 == *(uint64_t*)(self + 0x18))) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = *(uint64_t*)(self + 0x18);
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
                        return;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))imp_memcpy_s)(v1, 0x18, t1, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10) = (uint64_t)0;
                        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
                        return;
                    }
                }
                v0 = v1;
                v1 = t0;
            } while ((v1 != *(uint64_t*)(self + 0x18)));
            t2 = *(uint64_t*)(self + 0x18);
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140c46b60

// @f4 0x140c46c20
// PipboyThrottleManager::Update   pipboythrottlemanager.cpp:43
namespace f4m_140c46c30 {
// addr: 0x140c46c30
// src: reasoned from PC_PDB_2019 0x140c46c30

struct IPipboyThrottledValue  // src: PDB 1.10.155
{
    virtual void Update() = 0;
};

struct BSTScatterTableEntry  // src: PDB 1.10.155
{
    unsigned int Key;                  // 0x00
    IPipboyThrottledValue* Value;      // 0x08
    BSTScatterTableEntry* pNext;       // 0x10
};  // size 0x18

struct BSTHashMap  // src: PDB 1.10.155
{
    char pad0[0x0c];                   // 0x00
    unsigned int uiSize;               // 0x0c
    char pad1[0x18];                   // 0x10
    BSTScatterTableEntry* pTable;      // 0x28
};  // size 0x30

struct PipboyThrottleManager  // src: PC_PDB_2019 0x140c46c30
{
    BSTHashMap ValueMap;               // 0x00
    void Update();
};

static inline bool IsSlotUnused(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void PipboyThrottleManager::Update()  // src: PC_PDB_2019 0x140c46c30
{
    BSTScatterTableEntry* end = nullptr;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* bound = nullptr;
    if (ValueMap.pTable != nullptr)
    {
        bound = &ValueMap.pTable[ValueMap.uiSize];
        current = ValueMap.pTable;
        while (IsSlotUnused(current, bound))
            ++current;
    }
    if (ValueMap.pTable != nullptr)
        end = &ValueMap.pTable[ValueMap.uiSize];
    while (current != end)
    {
        current->Value->Update();
        do
            ++current;
        while (current < bound && current->pNext == nullptr);
    }
}
}   // namespace f4m_140c46c30

// @f4 0x140c46cb0
// <lambda_e0892cdc2093f37ddd12af60430d9eaa>::operator()   pipboythrottlemanager.cpp:45
namespace f4m_140c46cc0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e0892cdc_op_call(void* arg0, void* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    (*reinterpret_cast<void (***)(char*)>(arg2))[0](arg2);
    return 1;
}
}   // namespace f4m_140c46cc0

// @f4 0x140c46cd0
// <lambda_e0892cdc2093f37ddd12af60430d9eaa>::<helper_func_cdecl>   pipboythrottlemanager.cpp:48
namespace f4m_140c46ce0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e0892cdc(void* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    (*reinterpret_cast<void (***)(char*)>(arg1))[0](arg1);
    return 1;
}
}   // namespace f4m_140c46ce0

// @f4 0x140c46d00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:606
namespace f4m_140c46d10 {
struct ScatterTableEntry140c46d10
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c46d10* next;
};

struct ScatterTable140c46d10
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c46d10* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140c46d10(ScatterTable140c46d10* table, ScatterTableEntry140c46d10* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c46d10* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c46d10* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c46d10* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c46d10

// @f4 0x140c46de0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_140c46df0 {
struct _140c46df0_Obj {
    void (**vtbl)(...);
    void Call0() {
        reinterpret_cast<void (*)(_140c46df0_Obj*)>(vtbl[0])(this);
    }
};
struct _140c46df0_Entry {
    uint64_t key;
    _140c46df0_Obj* val;
    _140c46df0_Entry* next;
};

struct _140c46df0_Iter {
    _140c46df0_Entry* cur;
    _140c46df0_Entry* end;

    _140c46df0_Iter(_140c46df0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140c46df0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140c46df0_Entry* entries;

    _140c46df0_Iter Begin() const {
        return _140c46df0_Iter(entries, cap);
    }

    _140c46df0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c46df0
void _140c46df0_TraverseEntries(_140c46df0_Table* table) {
    _140c46df0_Iter it = table->Begin();
    _140c46df0_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call0();
        it.Advance();
    }
}
}   // namespace f4m_140c46df0
