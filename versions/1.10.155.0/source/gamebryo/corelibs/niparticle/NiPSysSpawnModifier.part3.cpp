#include "f4_common.h"
#include <new>

// @f4 0x141c78cc0
// NiPSysSpawnModifier::CreateClone   nipsysspawnmodifier.cpp:249
namespace f4m_141c78cd0 {
// src: checked FO4 clone template; target RTTI identifies NiPSysSpawnModifier. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c65180{virtual ~Ctor_FUN_141c65180();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c65180();void NiPSysModifier_CopyMembers(Ctor_FUN_141c65180*,Clone*);};
struct NiPSysSpawnModifier:Ctor_FUN_141c65180{unsigned short field30,field32;float field34;unsigned short field38,field3a;unsigned field3c,field40,field44,field48;NiPSysSpawnModifier():field30(1),field34(1.f),field38(1),field3a(1),field3c(0),field40(0),field44(0),field48(0){}virtual ~NiPSysSpawnModifier();NiPSysSpawnModifier* NiPSysSpawnModifier_CreateClone(Clone&);};
NiPSysSpawnModifier* NiPSysSpawnModifier::NiPSysSpawnModifier_CreateClone(Clone& clone){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiPSysSpawnModifier),0,false);NiPSysSpawnModifier* result=memory?new(memory)NiPSysSpawnModifier:0;NiPSysModifier_CopyMembers(result,&clone);result->field30=field30;result->field34=field34;result->field38=field38;result->field3a=field3a;result->field3c=field3c;result->field40=field40;result->field44=field44;result->field48=field48;return result;}
}   // namespace f4m_141c78cd0
