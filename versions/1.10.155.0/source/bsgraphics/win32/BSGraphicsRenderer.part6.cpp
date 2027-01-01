#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x141d1f480
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSGraphics::ResourceCacheAllocator>::ExternalDealloc   bssmallblockallocator.h:165
namespace f4m_141d1f490 {
// A block of the arena's circular block list.  src: reasoned name
struct ArenaBlock {
    char pad00[0x08];
    ArenaBlock* next;   // +0x08
};

// The arena owning the block list.  src: reasoned name
struct Arena {
    ArenaBlock* head;   // +0x00
};

extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(void* memory, void* state);
uint64_t BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(ArenaBlock* block);
void BSSmallBlockAllocatorUtil_Pool_RemovePage(Arena* arena, ArenaBlock* block);
bool BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(Arena* arena, ArenaBlock* block, uint64_t address);

// Releases the arena block holding the address.  src: reasoned name
bool BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc(void* unused, uint64_t address, Arena* arena)
{
    ArenaBlock* head = arena->head;
    if (head != NULL) {
        ArenaBlock* block = head;
        do {
            uint64_t base = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(block);
            if (address >= base && address < base + 0x2000) {
                if (BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(arena, block, address)) {
                    BSSmallBlockAllocatorUtil_Pool_RemovePage(arena, block);

                    uint64_t start = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(block);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

                    DAT_1438cc980.Deallocate((void*)start, false);
                }
                return true;
            }

            block = block->next;
        } while (block != head);
        return false;
    }
    return false;
}
}   // namespace f4m_141d1f490
