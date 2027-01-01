#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include <new>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <emmintrin.h>
#include "BSTEventSink.h"
#include <Windows.h>

// @f4 0x140c543b0
// ActorMagicCaster::SaveReticuleController   actormagiccaster.cpp:302
namespace f4m_140c543c0 {
// src: reasoned name

extern unsigned char DAT_143786528[];
void* ReticuleController_SaveGame(void*, void*);

void* ActorMagicCaster_SaveReticuleController(char* rcx)
{
    return ReticuleController_SaveGame(DAT_143786528, rcx);
}
}   // namespace f4m_140c543c0

// @f4 0x140c543d0
// ActorMagicCaster::LoadReticuleController   actormagiccaster.cpp:306
namespace f4m_140c543e0 {
// src: reasoned name

extern unsigned char DAT_143786528[];
void* ReticuleController_LoadGame(void*, void*);

void* ActorMagicCaster_LoadReticuleController(char* rcx)
{
    return ReticuleController_LoadGame(DAT_143786528, rcx);
}
}   // namespace f4m_140c543e0
