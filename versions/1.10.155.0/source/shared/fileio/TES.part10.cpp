#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x140104710
// MemoryLevelManager::OnMemoryFree<<lambda_089a2d41720dd5713f93e4b39fcd751b> >   memorylevelmanager.h:35
namespace f4m_140104720 {
extern "C" {
void MemoryLevelManager_BeginMemoryFree(void* context, uint64_t* state, uint32_t index, bool enabled);
void lambda_089a2d41_op_call(void* object);
void MemoryLevelManager_FreeReleasedObjects(void* context);
void MemoryLevelManager_EndMemoryFree(void* context, uint64_t* state);
}

// src: reasoned name from the paired calls that save and restore context state.
void ProcessObjectWithSavedContext(void* context, void* object)
{
    uint64_t state;
    MemoryLevelManager_BeginMemoryFree(context, &state, 0, true);
    lambda_089a2d41_op_call(object);
    MemoryLevelManager_FreeReleasedObjects(context);
    MemoryLevelManager_EndMemoryFree(context, &state);
}
}   // namespace f4m_140104720
