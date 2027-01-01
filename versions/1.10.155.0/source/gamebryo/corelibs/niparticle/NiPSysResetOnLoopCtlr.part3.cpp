#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c77c20
// NiPSysResetOnLoopCtlr::CreateClone   nipsysresetonloopctlr.cpp:60
namespace f4m_141c77c30 {
// src: checked FO4 clone template; target RTTI identifies NiPSysResetOnLoopCtlr. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141ba68d0{virtual ~Ctor_FUN_141ba68d0();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;Ctor_FUN_141ba68d0();void NiTimeController_CopyMembers(Ctor_FUN_141ba68d0*,Clone*);};struct NiPSysResetOnLoopCtlr:Ctor_FUN_141ba68d0{float radius;NiPSysResetOnLoopCtlr():radius(-3.402823466e+38F){}virtual ~NiPSysResetOnLoopCtlr();NiPSysResetOnLoopCtlr* NiPSysResetOnLoopCtlr_CreateClone(Clone&);};NiPSysResetOnLoopCtlr* NiPSysResetOnLoopCtlr::NiPSysResetOnLoopCtlr_CreateClone(Clone& clone){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiPSysResetOnLoopCtlr),0,false);NiPSysResetOnLoopCtlr* result=memory?new(memory)NiPSysResetOnLoopCtlr:0;NiTimeController_CopyMembers(result,&clone);return result;}
}   // namespace f4m_141c77c30
