#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141c3c110
// NiLightColorController::CreateClone   nilightcolorcontroller.cpp:132
namespace f4m_141c3c120 {
// src: checked FO4 clone template; target RTTI identifies NiLightColorController. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern unsigned char NiInterpolator_INVALID_BOOL;
struct Clone;struct Ctor_FUN_141c56350{virtual ~Ctor_FUN_141c56350();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;Ctor_FUN_141c56350();void NiPoint3InterpController_CopyMembers(Ctor_FUN_141c56350*,Clone*);};struct NiLightColorController:Ctor_FUN_141c56350{unsigned short value;NiLightColorController():value(0){}virtual ~NiLightColorController();NiLightColorController* NiLightColorController_CreateClone(Clone&);};
NiLightColorController* NiLightColorController::NiLightColorController_CreateClone(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiLightColorController),0,false);NiLightColorController* result=memory?new(memory)NiLightColorController:0;NiPoint3InterpController_CopyMembers(result,&clone);result->value=value;return result;}
}   // namespace f4m_141c3c120
