#include "f4_common.h"
#include <new>

// @f4 0x141bc43b0
// NiIntegersExtraData::CreateClone   niintegersextradata.cpp:86
namespace f4m_141bc43c0 {
// src: checked FO4 clone template; target RTTI identifies NiIntegersExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* field8;void* field10;Ctor_FUN_141b965e0();void NiExtraData_CopyMembers(Ctor_FUN_141b965e0*,Clone*);};struct NiIntegersExtraData:Ctor_FUN_141b965e0{unsigned count;int* data;NiIntegersExtraData(){data=0;count=0;}virtual ~NiIntegersExtraData();void NiIntegersExtraData_CopyMembers(NiIntegersExtraData*,Clone*);NiIntegersExtraData* NiIntegersExtraData_CreateClone(Clone&);};
NiIntegersExtraData* NiIntegersExtraData::NiIntegersExtraData_CreateClone(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiIntegersExtraData),0,false);NiIntegersExtraData* result=memory?new(memory)NiIntegersExtraData:0;NiIntegersExtraData_CopyMembers(result,&clone);return result;}
}   // namespace f4m_141bc43c0
