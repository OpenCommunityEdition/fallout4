#include "f4_common.h"
#include <new>
#include "NiObject.h"

// @f4 0x141bd7da0
// NiVectorExtraData::CreateClone   nivectorextradata.cpp:57
namespace f4m_141bd7db0 {
// src: checked FO4 clone template; target RTTI identifies NiVectorExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* field8;void* field10;Ctor_FUN_141b965e0();void NiExtraData_CopyMembers(Ctor_FUN_141b965e0*,Clone*);};struct NiVectorExtraData:Ctor_FUN_141b965e0{float x,y,z,w;NiVectorExtraData(){x=y=z=w=0.f;}virtual ~NiVectorExtraData();NiVectorExtraData* NiVectorExtraData_CreateClone(Clone&);};
NiVectorExtraData* NiVectorExtraData::NiVectorExtraData_CreateClone(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiVectorExtraData),0,false);NiVectorExtraData* result=memory?new(memory)NiVectorExtraData:0;NiExtraData_CopyMembers(result,&clone);result->x=x;result->y=y;result->z=z;result->w=w;return result;}
}   // namespace f4m_141bd7db0
