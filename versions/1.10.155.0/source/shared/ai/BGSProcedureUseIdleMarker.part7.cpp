#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <math.h>

// @f4 0x1407094e0
// BGSProcedureUseIdleMarker::GetNumParamsExpected   bgsprocedureuseidlemarker.cpp:69
namespace f4m_1407094f0 {
// src: RTTI .?AVBGSProcedureUseIdleMarker@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarker {
public:
    virtual uint32_t BGSProcedureUseIdleMarker_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureUseIdleMarker::BGSProcedureUseIdleMarker_GetNumParamsExpected()
{
    return 1;
}
}   // namespace f4m_1407094f0

// @f4 0x140709a50
// BGSProcedureUseIdleMarkerExecState::RecycleChildren   bgsprocedureuseidlemarker.cpp:679
namespace f4m_140709a60 {
// src: RTTI .?AVBGSProcedureUseIdleMarkerExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarkerExecState {
public:
    virtual void BGSProcedureUseIdleMarkerExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureUseIdleMarkerExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureUseIdleMarkerExecState::BGSProcedureUseIdleMarkerExecState_RecycleChildren()
{
}
}   // namespace f4m_140709a60

// @f4 0x140709e30
// BGSProcedureUseIdleMarkerExecState::InitLoadGame   bgsprocedureuseidlemarker.cpp:587
namespace f4m_140709e40 {
// src: RTTI .?AVBGSProcedureUseIdleMarkerExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseIdleMarkerExecState {
public:
    virtual void BGSProcedureUseIdleMarkerExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureUseIdleMarkerExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureUseIdleMarkerExecState::BGSProcedureUseIdleMarkerExecState_InitLoadGame()
{
}
}   // namespace f4m_140709e40
