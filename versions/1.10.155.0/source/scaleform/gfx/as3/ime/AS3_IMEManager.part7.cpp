#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14241aba0
// Scaleform::GFx::AS3::NotifyLoadInitCandidateList::ErrorEventCallback   as3_imemanager.cpp:259
namespace f4m_14241abb0 {
// Does nothing (an empty override or callback).
void AS3_NotifyLoadInitCandidateList_ErrorEventCallback()
{
}
}   // namespace f4m_14241abb0

// @f4 0x14241bcc0
// Scaleform::GFx::AS3::NotifyLoadInitCandidateList::LoadEventCallback   as3_imemanager.cpp:219
namespace f4m_14241bcd0 {
// Does nothing (an empty override or callback).
void AS3_NotifyLoadInitCandidateList_LoadEventCallback()
{
}
}   // namespace f4m_14241bcd0

// @f4 0x14241be20
// Scaleform::GFx::AS3::IMEManager::Reset   as3_imemanager.cpp:481
namespace f4m_14241be30 {
struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	char pad28[0x58];
	unsigned __int64 u80;
};


void AS3_IMEManager_Reset(Object* apThis)
{
	apThis->u80 = 0;
	apThis->u20 = 0;
}
}   // namespace f4m_14241be30

// @f4 0x14241be80
// Scaleform::GFx::AS3::IMEManager::SetIMEMoviePath   as3_imemanager.cpp:113
namespace f4m_14241be90 {
extern "C" void Scaleform_String_op_assign(void* self, const char* text);
// src: PC_PDB_2019 0x14241be90
void AS3_IMEManager_SetIMEMoviePath(void* self, const char* text) { Scaleform_String_op_assign((char*)self + 0x10, text); }
}   // namespace f4m_14241be90
