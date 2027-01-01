#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include <stddef.h>

// @f4 0x1413d0460
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsActivateEnabled   bgsinputenablelayerbindings.cpp:309
namespace f4m_1413d0470 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsActivateEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 2);
}
}   // namespace f4m_1413d0470

// @f4 0x1413d0480
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsVATSEnabled   bgsinputenablelayerbindings.cpp:319
namespace f4m_1413d0490 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsVATSEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x10);
}
}   // namespace f4m_1413d0490

// @f4 0x1413d04a0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsCamSwitchEnabled   bgsinputenablelayerbindings.cpp:329
namespace f4m_1413d04b0 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsCamSwitchEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 8);
}
}   // namespace f4m_1413d04b0

// @f4 0x1413d04c0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsFastTravelEnabled   bgsinputenablelayerbindings.cpp:339
namespace f4m_1413d04d0 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsFastTravelEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 4);
}
}   // namespace f4m_1413d04d0

// @f4 0x1413d04e0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsFavoritesEnabled   bgsinputenablelayerbindings.cpp:349
namespace f4m_1413d04f0 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsFavoritesEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x20);
}
}   // namespace f4m_1413d04f0

// @f4 0x1413d0520
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsJournalEnabled   bgsinputenablelayerbindings.cpp:369
namespace f4m_1413d0530 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsJournalEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 1);
}
}   // namespace f4m_1413d0530

// @f4 0x1413d05a0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsMovementEnabled   bgsinputenablelayerbindings.cpp:410
namespace f4m_1413d05b0 {
struct Arg2;

struct Arg2
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1458d0780;
unsigned char BSInputEnableManager_UserEventEnabled(unsigned __int64, unsigned int, unsigned int);

unsigned char GameScript_mem_InputEnableLayer_IsMovementEnabled(void*, void*, Arg2* apArg2)
{
	unsigned char r0 = BSInputEnableManager_UserEventEnabled(DAT_1458d0780, apArg2->u0, 1);
	if ((unsigned char)r0)
	{
	unsigned char r1 = BSInputEnableManager_UserEventEnabled(DAT_1458d0780, apArg2->u0, 0x400);
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1413d05b0

// @f4 0x1413d05f0
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsRunningEnabled   bgsinputenablelayerbindings.cpp:420
namespace f4m_1413d0600 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsRunningEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x100);
}
}   // namespace f4m_1413d0600

// @f4 0x1413d0610
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsSprintingEnabled   bgsinputenablelayerbindings.cpp:430
namespace f4m_1413d0620 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsSprintingEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x400);
}
}   // namespace f4m_1413d0620

// @f4 0x1413d0630
// GameScript::`anonymous namespace'::mem_InputEnableLayer_IsZKeyEnabled   bgsinputenablelayerbindings.cpp:440
namespace f4m_1413d0640 {
extern void* DAT_1458d0780;
void BSInputEnableManager_OtherEventEnabled(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsZKeyEnabled(void*, void*, const unsigned* id)
{
    BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, *id, 0x80);
}
}   // namespace f4m_1413d0640

// @f4 0x1413d2190
// BSInputEnableManager::AllocateNewLayer<<lambda_c1a5d136e23c384256600c16035810b3> >   bsinputenablemanager.h:157
namespace f4m_1413d21a0 {
extern const void* const DAT_142d9fe00[];
struct DebugNameFunctor_1413d21a0 { const void* const* vtable; void* name; };
void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, DebugNameFunctor_1413d21a0* functor);
void ForEachWithDebugName_1413d21a0(void* a, void* b, void* name) { DebugNameFunctor_1413d21a0 f; f.vtable = DAT_142d9fe00; f.name = name; BSInputEnableManager_AllocateNewLayerImpl(a, b, &f); }
}   // namespace f4m_1413d21a0

// @f4 0x1413d2650
// BSInputEnableManager::DebugNameFunctor<<lambda_c1a5d136e23c384256600c16035810b3> >::operator()   bsinputenablemanager.h:148
namespace f4m_1413d2660 {
void GameVM_GetStackFrame(void*, uint32_t, uint32_t, void*);
extern void* DAT_1458d3308;

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls GameVM_GetStackFrame).
void BSInputEnableManager_DebugNameFunctor_op_call(void* p0, void* p1)
{
    GameVM_GetStackFrame(DAT_1458d3308, *static_cast<uint32_t*>(*static_cast<void**>(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8))), 0x1, p1);
}
}   // namespace f4m_1413d2660

// @f4 0x1413d2670
// BSInputEnableManager::DebugNameFunctor<<lambda_c1a5d136e23c384256600c16035810b3> >::`scalar deleting destructor'
namespace f4m_1413d2680 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d9fe00[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1413d2680 {
    const void* const* vftable;

    EventSink1413d2680* BSInputEnableManager_DebugNameFunctor_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1413d2680* EventSink1413d2680::BSInputEnableManager_DebugNameFunctor_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142d9fe00;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413d2680
