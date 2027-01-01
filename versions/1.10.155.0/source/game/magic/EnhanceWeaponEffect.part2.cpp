#include "f4_common.h"
#include <new>

// @f4 0x140d23cc0
// EnhanceWeaponEffect::Instantiate   enhanceweaponeffect.cpp:54
namespace f4m_140d23cd0 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x140d23cd0
class Actor;class MagicItem;class EffectItem;class ActorValueInfo;struct ActorInventoryEvent;class ActiveEffect{public:virtual ~ActiveEffect();void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;};class DualValueModifierEffect:public ActiveEffect{public:void*f98;void*fA0;void*fA8;void*fB0;DualValueModifierEffect(Actor*,MagicItem*,EffectItem*);};template<class T>class BSTEventSink{public:virtual ~BSTEventSink(){}virtual void ProcessEvent(const T*);};class EnhanceWeaponEffect:public DualValueModifierEffect,public BSTEventSink<ActorInventoryEvent>{public:const ActorValueInfo*pSecondaryActorValue;EnhanceWeaponEffect(Actor*c,MagicItem*s,EffectItem*e):DualValueModifierEffect(c,s,e),pSecondaryActorValue(0){}virtual ~EnhanceWeaponEffect();static ActiveEffect*Instantiate(Actor*,MagicItem*,EffectItem*);};
ActiveEffect* EnhanceWeaponEffect::Instantiate(Actor*apCaster,MagicItem*apSpell,EffectItem*apEffect){Tag tag(0x5c);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void*memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(EnhanceWeaponEffect),0,false);return memory?new(memory)EnhanceWeaponEffect(apCaster,apSpell,apEffect):0;}
}   // namespace f4m_140d23cd0
