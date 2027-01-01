#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406c6dd0
// BGSProcedureActivateExecState::ActivationCompletionInfo::LoadGame   bgsprocedureactivate.cpp:1565
namespace f4m_1406c6de0 {
extern "C" void BGSLoadGameBuffer_LoadFormID(void* self, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t size, uint32_t count);

extern "C" void BGSProcedureActivateExecState_ActivationCompletionInfo_LoadGame(void* self, void* writer)
{
    BGSLoadGameBuffer_LoadFormID(writer, self);
    BGSLoadGameBuffer_LoadFormID(writer, reinterpret_cast<uint8_t*>(self) + 4);
    BGSLoadGameBuffer_LoadDataEndian(writer, reinterpret_cast<uint8_t*>(self) + 8, 4, 4);
}
}   // namespace f4m_1406c6de0
