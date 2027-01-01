#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c79400
// NiPSysSphereEmitter::CreateClone   nipsyssphereemitter.cpp:71
namespace f4m_141c79410 {
// src: checked FO4 clone template; target RTTI identifies NiPSysSphereEmitter. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c7f930{virtual ~Ctor_FUN_141c7f930();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;Ctor_FUN_141c7f930();void NiPSysVolumeEmitter_CopyMembers(Ctor_FUN_141c7f930*,Clone*);};struct NiPSysSphereEmitter:Ctor_FUN_141c7f930{float radius;NiPSysSphereEmitter():radius(0){}virtual ~NiPSysSphereEmitter();NiPSysSphereEmitter* NiPSysSphereEmitter_CreateClone(Clone&);};NiPSysSphereEmitter* NiPSysSphereEmitter::NiPSysSphereEmitter_CreateClone(Clone& clone){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiPSysSphereEmitter),0,false);NiPSysSphereEmitter* result=memory?new(memory)NiPSysSphereEmitter:0;NiPSysVolumeEmitter_CopyMembers(result,&clone);result->radius=radius;return result;}
}   // namespace f4m_141c79410
