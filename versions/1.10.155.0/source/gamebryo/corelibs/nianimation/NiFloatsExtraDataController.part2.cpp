#include "f4_common.h"
#include <stddef.h>

// @f4 0x141c3a280
// NiFloatsExtraDataController::CreateClone   nifloatsextradatacontroller.cpp:137
namespace f4m_141c3a290 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;

extern void* DAT_142e21e38[];
struct Base_FUN_141c553b0 {void** vtable;char rest[0x58];Base_FUN_141c553b0();};
struct Member_FUN_141b41d40 {void* data;void BSFixedString_ctor(void*);};
struct Object_FUN_141c3a290:Base_FUN_141c553b0 {int index;Member_FUN_141b41d40 member;Object_FUN_141c3a290(){vtable=DAT_142e21e38;index=-1;member.BSFixedString_ctor(0);}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(size,0,false);}void NiExtraDataController_CopyMembers(Object_FUN_141c3a290*,void*);Object_FUN_141c3a290* NiFloatsExtraDataController_CreateClone(void*);};
Object_FUN_141c3a290* Object_FUN_141c3a290::NiFloatsExtraDataController_CreateClone(void* args){Context context(0x74);Object_FUN_141c3a290* result=new Object_FUN_141c3a290;NiExtraDataController_CopyMembers(result,args);result->index=index;return result;}
}   // namespace f4m_141c3a290
