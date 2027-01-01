#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141c31280
// NiBlendBoolInterpolator::CreateClone   niblendboolinterpolator.cpp:155
namespace f4m_141c31290 {
// src: checked FO4 clone template; target RTTI identifies NiBlendBoolInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern unsigned char NiInterpolator_INVALID_BOOL;
struct Clone;struct Ctor_FUN_141c2aaa0{virtual ~Ctor_FUN_141c2aaa0();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;Ctor_FUN_141c2aaa0();void NiBlendInterpolator_CopyMembers(Ctor_FUN_141c2aaa0*,Clone*);};struct NiBlendBoolInterpolator:Ctor_FUN_141c2aaa0{unsigned char value;NiBlendBoolInterpolator():value(NiInterpolator_INVALID_BOOL){}virtual ~NiBlendBoolInterpolator();NiBlendBoolInterpolator* NiBlendBoolInterpolator_CreateClone(Clone&);};
NiBlendBoolInterpolator* NiBlendBoolInterpolator::NiBlendBoolInterpolator_CreateClone(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiBlendBoolInterpolator),0,false);NiBlendBoolInterpolator* result=memory?new(memory)NiBlendBoolInterpolator:0;NiBlendInterpolator_CopyMembers(result,&clone);result->value=value;return result;}
}   // namespace f4m_141c31290
