#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <utility>
#include "BSScrapArray.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include <functional>

// @f4 0x14132c500
// BSScript::ErrorLogger::PostError<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >   bsscripterrorlogger.h:236
namespace f4m_14132c510 {
extern char DAT_142d901d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d901d0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_14132c510

// @f4 0x14132d4c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >::CachedErrorMessageImpl<<lambda_93e4c1ed6052968f3e710a5d4f1266f5> >   bsscripterrorlogger.h:159
namespace f4m_14132d4d0 {
extern char DAT_142d901d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d901d0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_14132d4d0
