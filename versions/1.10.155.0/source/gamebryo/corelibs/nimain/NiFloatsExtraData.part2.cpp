#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stddef.h>

// @f4 0x141bd15c0
// NiFloatsExtraData::CreateClone   nifloatsextradata.cpp:87
namespace f4m_141bd15d0 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142e1a008[];
struct Base_FUN_141b965e0 {void** vtable;char fields[0x10];Base_FUN_141b965e0();};
struct Object:Base_FUN_141b965e0 {unsigned count;void* data;Object(){data=0;vtable=DAT_142e1a008;count=0;}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}void NiFloatsExtraData_CopyMembers(Object*,void*);Object* NiFloatsExtraData_CreateClone(void*);};
Object* Object::NiFloatsExtraData_CreateClone(void* args){Context context(0x3c);Object* result=new Object;NiFloatsExtraData_CopyMembers(result,args);return result;}
}   // namespace f4m_141bd15d0
