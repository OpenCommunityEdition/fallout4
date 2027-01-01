#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <functional>
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1427a1c90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:342
namespace f4m_1427a1ca0 {
// BSTScatterTableKernel<...>::GetAt<BSScript::ByteCode::Argument>  // src: PDB 1.10.155

struct ScriptArgument {
    char data[16];
};

struct StringKey {
    const char* pData;
};

struct ArgumentEntry {
    StringKey Key;          // 0x00
    ScriptArgument Value;   // 0x08
    ArgumentEntry* pNext;   // 0x18
};

struct ScatterTableKernel {
    char gap0;
    uint32_t uiSize;             // 0x04
    uint32_t uiFree;
    uint32_t uiLastFree;
    ArgumentEntry* pTerminator;  // 0x10
};

// BSScript::ByteCode::Argument::operator=  // src: PDB 1.10.155
void ByteCode_Argument_op_assign(ScriptArgument* destination, const ScriptArgument* source);

bool BSTScatterTableKernel_GetAt_4(ScatterTableKernel* table, const ArgumentEntry* apTable,
                   uint32_t auiHashValue, const StringKey* aKey,
                   ScriptArgument* aValue)
{
    const ArgumentEntry* found = nullptr;
    if (apTable != nullptr)
    {
        const ArgumentEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
        checkEntry:
            if (entry->Key.pData == aKey->pData)
                goto foundEntry;
            entry = entry->pNext;
            if (entry == nullptr)
                goto done;
            if (entry != table->pTerminator)
                goto checkEntry;
            goto done;
        foundEntry:
            found = entry;
        }
    }
done:

    const bool result = found != nullptr;
    if (result)
        ByteCode_Argument_op_assign(aValue, &found->Value);
    return result;
}
}   // namespace f4m_1427a1ca0

// @f4 0x1427a8e00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_1427a8e10 {
extern "C" void BSCRC32_GenerateCRC(void* out, void* data, uint32_t len);
extern "C" void ByteCode_Argument_op_assign(void* self, void* value);

struct Cls_1426ea5a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node_1426ea5a0 {
    void* key;
    uint8_t unk08[0x10];
    Node_1426ea5a0* next;
};

extern "C" bool BSTScatterTableBase_GetAtImpl_3(Cls_1426ea5a0* self, void** keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    Node_1426ea5a0* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node_1426ea5a0* node = reinterpret_cast<Node_1426ea5a0*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        ByteCode_Argument_op_assign(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace f4m_1427a8e10
