#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x141317710
// BSScript::ErrorLogger::PostError<<lambda_b5d608a1a9e396817ca6c52ee888439f> >   bsscripterrorlogger.h:236
namespace f4m_141317720 {
extern char DAT_142d8f6e0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_4(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8f6e0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141317720

// @f4 0x141318900
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b5d608a1a9e396817ca6c52ee888439f> >::CachedErrorMessageImpl<<lambda_b5d608a1a9e396817ca6c52ee888439f> >   bsscripterrorlogger.h:159
namespace f4m_141318910 {
extern char DAT_142d8f6c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8f6c8;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141318910

// @f4 0x14131b950
// std::_Func_impl<std::_Callable_obj<<lambda_b71d28fc0f58e163d52c746c9185a6bc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14131b960 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_b71d28fc_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_b71d28fc_op_call(&apArg1->m8);
}
}   // namespace f4m_14131b960
