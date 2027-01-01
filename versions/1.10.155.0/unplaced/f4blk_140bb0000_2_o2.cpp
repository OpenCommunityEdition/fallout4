#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "TESForm.h"


// 1.10.163: 0x140bb2570
namespace f4m_140bb2570 {
struct Entry16 {
    void* item;
    uint64_t extra;
};

struct EntryList {
    Entry16* data;
    uint64_t capacity;
    uint32_t size;
};

struct Registry;
extern Registry* DAT_145a5fc90;
bool FUN_141270710(Registry* registry, void* item);
void FUN_1412704b0(Registry* registry, void* item);

struct Range {
    Range(EntryList* list)
    {
        end = 0;
        begin = 0;
        if (list->size) {
            begin = list->data;
            end = begin + list->size;
        }
    }
    Entry16* end;
    Entry16* begin;
};

uint32_t FUN_140bb2570(EntryList* list)
{
    Range range(list);
    for (Entry16* it = range.begin; it != range.end; ++it) {
        void* item = it->item;
        if (!FUN_141270710(DAT_145a5fc90, item))
            FUN_1412704b0(DAT_145a5fc90, item);
    }
    return 1;
}
}   // namespace f4m_140bb2570
