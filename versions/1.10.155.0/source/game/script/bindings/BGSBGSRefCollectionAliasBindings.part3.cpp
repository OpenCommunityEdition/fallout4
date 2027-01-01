#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413b2f90
// GameScript::`anonymous namespace'::mem_RefCollectionAlias_Find   bgsbgsrefcollectionaliasbindings.cpp:47
namespace f4m_1413b2fa0 {
struct Source_1413b2fa0
{
    char pad[0x10];
    void* target;
};

uint32_t TESQuest_FindRefInCollectionAlias(void* target, Source_1413b2fa0* source, void* key);
int GameScript_mem_RefCollectionAlias_Find(void* self, void* unused, Source_1413b2fa0* source, void* key)
{
    int result = -1;
    if (key && source->target) {
        uint32_t index = TESQuest_FindRefInCollectionAlias(source->target, source, key);
        result = index == 0xFFFFFFFF ? -1 : index;
    }
    return result;
}
}   // namespace f4m_1413b2fa0

// @f4 0x1413b2fd0
// GameScript::`anonymous namespace'::mem_RefCollectionAlias_GetAt   bgsbgsrefcollectionaliasbindings.cpp:72
namespace f4m_1413b2fe0 {
// Papyrus native: returns the element at the given index of the alias's reference collection, or null when the
// index is outside the collection and reports the error to the script VM.
struct VirtualMachine;
struct RefCollectionAlias;

struct RefCountedBase {
    virtual void Destroy();
    virtual void Release();
    long refCount;
};

struct ObjectRef {
    uint8_t unk_0000[0x20];
    RefCountedBase refBase;
};

struct RefCollectionAlias {
    uint8_t unk_0000[0x10];
    void* collection;
};

uint32_t TESQuest_GetRefCollectionCount(void* collection, RefCollectionAlias* alias);
void TESQuest_GetAtRefCollection(void* collection, RefCollectionAlias* alias, int32_t index, ObjectRef** result);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void GameScript_LogAliasError(RefCollectionAlias* alias, const char* message, VirtualMachine* vm, uint32_t stackId, int32_t severity);

ObjectRef* GameScript_mem_RefCollectionAlias_GetAt(VirtualMachine* vm, uint32_t stackId, RefCollectionAlias* alias, int32_t index)
{
    ObjectRef* result = 0;
    void* collection = alias->collection;
    if (collection != 0) {
        uint32_t count = TESQuest_GetRefCollectionCount(collection, alias);
        if ((uint32_t)index < count) {
            ObjectRef* object = 0;
            TESQuest_GetAtRefCollection(collection, alias, index, &object);
            ObjectRef* found = object;
            if (found != 0) {
                RefCountedBase* base = &found->refBase;
                long remaining = _InterlockedExchangeAdd(&base->refCount, -1) - 1;
                if ((remaining & 0x3ff) == 0) {
                    base->Release();
                }
                result = found;
            }
        }
        else {
            char buffer[0x104];
            FormatTextBuffer(buffer, sizeof(buffer), "Index %u for GetAt is outside max range (%u)", index, count);
            GameScript_LogAliasError(alias, buffer, vm, stackId, 2);
        }
    }
    return result;
}
}   // namespace f4m_1413b2fe0
