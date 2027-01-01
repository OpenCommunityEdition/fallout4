#include "f4_common.h"
#include <new>

// @f4 0x141c347d0
// NiBoolTimelineInterpolator::CreateClone   nibooltimelineinterpolator.cpp:136
namespace f4m_141c347e0 {
// src: checked FO4 clone template; target RTTI identifies NiBoolTimelineInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c34160{virtual ~Ctor_FUN_141c34160();void* f8;void* f10;void* f18;void* f20;void* f28;Ctor_FUN_141c34160(bool);void NiBoolInterpolator_CopyMembers(Ctor_FUN_141c34160*,Clone*);};struct NiBoolTimelineInterpolator:Ctor_FUN_141c34160{unsigned field30;bool field34;NiBoolTimelineInterpolator():Ctor_FUN_141c34160(false),field30(0),field34(false){}virtual ~NiBoolTimelineInterpolator();NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_CreateClone(Clone&);};NiBoolTimelineInterpolator* NiBoolTimelineInterpolator::NiBoolTimelineInterpolator_CreateClone(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiBoolTimelineInterpolator),0,false);NiBoolTimelineInterpolator* result=memory?new(memory)NiBoolTimelineInterpolator:0;NiBoolInterpolator_CopyMembers(result,&clone);return result;}
}   // namespace f4m_141c347e0
