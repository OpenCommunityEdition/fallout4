#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141bcf760
// NiAlphaAccumulator::CreateClone   nialphaaccumulator.cpp:47
namespace f4m_141bcf770 {
// src: checked FO4 clone template; target RTTI identifies NiAlphaAccumulator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141bda940{virtual ~Ctor_FUN_141bda940();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;Ctor_FUN_141bda940();void NiBackToFrontAccumulator_CopyMembers(Ctor_FUN_141bda940*,Clone*);};struct NiAlphaAccumulator:Ctor_FUN_141bda940{bool field50,field51,field52;NiAlphaAccumulator():field50(true),field51(false),field52(false){}virtual ~NiAlphaAccumulator();NiAlphaAccumulator* NiAlphaAccumulator_CreateClone(Clone&);};
NiAlphaAccumulator* NiAlphaAccumulator::NiAlphaAccumulator_CreateClone(Clone& clone){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiAlphaAccumulator),0,false);NiAlphaAccumulator* result=memory?new(memory)NiAlphaAccumulator:0;NiBackToFrontAccumulator_CopyMembers(result,&clone);result->field50=field50;result->field51=field51;return result;}
}   // namespace f4m_141bcf770
