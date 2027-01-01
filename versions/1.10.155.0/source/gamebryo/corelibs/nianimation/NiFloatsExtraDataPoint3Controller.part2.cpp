#include "f4_common.h"
#include <stddef.h>

// @f4 0x141c3a9d0
// NiFloatsExtraDataPoint3Controller::CreateClone   nifloatsextradatapoint3controller.cpp:148
namespace f4m_141c3a9e0 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;

extern void* DAT_142e22058[];
struct Base_FUN_141c553b0 {void** vtable;char rest[0x58];Base_FUN_141c553b0();};
struct Member_FUN_141b41ca0 {void* data;void BSFixedString_ctor();};
struct Object_FUN_141c3a9e0:Base_FUN_141c553b0 {int index;Member_FUN_141b41ca0 member;Object_FUN_141c3a9e0(){vtable=DAT_142e22058;index=-1;member.BSFixedString_ctor();}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(size,0,false);}void NiExtraDataController_CopyMembers(Object_FUN_141c3a9e0*,void*);Object_FUN_141c3a9e0* NiFloatsExtraDataPoint3Controller_CreateClone(void*);};
Object_FUN_141c3a9e0* Object_FUN_141c3a9e0::NiFloatsExtraDataPoint3Controller_CreateClone(void* args){Context context(0x74);Object_FUN_141c3a9e0* result=new Object_FUN_141c3a9e0;NiExtraDataController_CopyMembers(result,args);result->index=index;return result;}
}   // namespace f4m_141c3a9e0
