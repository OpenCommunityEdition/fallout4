#include "f4_common.h"
#include <new>

// @f4 0x141ba9de0
// NiStringExtraData::CreateClone   nistringextradata.cpp:36
namespace f4m_141ba9df0 {
// src: checked FO4 clone template; target RTTI identifies NiStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* field8;void* field10;Ctor_FUN_141b965e0();void NiExtraData_CopyMembers(Ctor_FUN_141b965e0*,Clone*);};struct Ctor_FUN_141b41ca0{const char* value;Ctor_FUN_141b41ca0();void BSFixedString_op_assign(const Ctor_FUN_141b41ca0*);};struct NiStringExtraData:Ctor_FUN_141b965e0{Ctor_FUN_141b41ca0 value;NiStringExtraData(){}virtual ~NiStringExtraData();NiStringExtraData* NiStringExtraData_CreateClone(Clone&);};
NiStringExtraData* NiStringExtraData::NiStringExtraData_CreateClone(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiStringExtraData),0,false);NiStringExtraData* result=memory?new(memory)NiStringExtraData:0;NiExtraData_CopyMembers(result,&clone);result->value.BSFixedString_op_assign(&value);return result;}
}   // namespace f4m_141ba9df0
