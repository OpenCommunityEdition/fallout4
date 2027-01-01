#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"


// 1.10.163: 0x14142c6f0
namespace f4m_14142c6f0 {
// Stand-in for a std::function-style implementation object: the vtable pointer at 0 and the stored
// callable with its allocator at 0x8.
struct FuncImplStandIn {
    void* vtable;
    char storage_0008;
};

extern char DAT_142db0ea8;
extern char DAT_142db0d98;
void FUN_141b41e60(void* storage);

// Destroys the stored callable, then leaves the object with the base vtable.
void FUN_14142c6f0(FuncImplStandIn* object) {
    object->vtable = &DAT_142db0ea8;
    FUN_141b41e60(&object->storage_0008);
    object->vtable = &DAT_142db0d98;
}
}   // namespace f4m_14142c6f0
