#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>

// @f4 0x141b66d90
// IDDQueueCollection::UnregisterQueue   ideferreddeleter.cpp:26
namespace f4m_141b66da0 {
struct Table {};

struct Owner {
    char prefix[8];
    Table table;
};

void* RemoveFirstEqualFast_f(Table* table, void* const* key);

void* IDDQueueCollection_UnregisterQueue(Owner* owner, void* key)
{
    return RemoveFirstEqualFast_f(&owner->table, &key);
}
}   // namespace f4m_141b66da0
