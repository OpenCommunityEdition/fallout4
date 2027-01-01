#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141bd5390
// NiSwitchStringExtraData::CreateClone   niswitchstringextradata.cpp:84
namespace f4m_141bd53a0 {
// src: checked FO4 clone template; target RTTI identifies NiSwitchStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* field8;void* field10;Ctor_FUN_141b965e0();void NiExtraData_CopyMembers(Ctor_FUN_141b965e0*,Clone*);};struct NiSwitchStringExtraData:Ctor_FUN_141b965e0{unsigned count;const char** data;int selected;NiSwitchStringExtraData(){data=0;count=0;selected=-1;}virtual ~NiSwitchStringExtraData();void NiSwitchStringExtraData_CopyMembers(NiSwitchStringExtraData*,Clone*);NiSwitchStringExtraData* NiSwitchStringExtraData_CreateClone(Clone&);};
NiSwitchStringExtraData* NiSwitchStringExtraData::NiSwitchStringExtraData_CreateClone(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void* memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiSwitchStringExtraData),0,false);NiSwitchStringExtraData* result=memory?new(memory)NiSwitchStringExtraData:0;NiSwitchStringExtraData_CopyMembers(result,&clone);return result;}
}   // namespace f4m_141bd53a0
