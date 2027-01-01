#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include <cstdlib>

// @f4 0x1413bc480
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eeee8a2b7599902d348807be9d50ed4b> >::CachedErrorMessageImpl<<lambda_eeee8a2b7599902d348807be9d50ed4b> >   bsscripterrorlogger.h:159
namespace f4m_1413bc490 {
extern char DAT_142d9ca68;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d9ca68;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413bc490
