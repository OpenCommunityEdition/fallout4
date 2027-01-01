#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141c31980
// NiBlendColorInterpolator::CreateClone   niblendcolorinterpolator.cpp:141
namespace f4m_141c31990 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142e1fb78[];struct Values {unsigned x,y,z,w;};extern Values NiInterpolator_INVALID_COLORA;
struct Base_FUN_141c2aaa0 {void** vtable;char rest[0x40];Base_FUN_141c2aaa0();};
struct Object_FUN_141c31990:Base_FUN_141c2aaa0 { Values value;bool enabled;Object_FUN_141c31990(){vtable=DAT_142e1fb78;value=NiInterpolator_INVALID_COLORA;enabled=false;}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(size,0,false);}void NiBlendInterpolator_CopyMembers(Object_FUN_141c31990*,void*);Object_FUN_141c31990* NiBlendColorInterpolator_CreateClone(void*);};
Object_FUN_141c31990* Object_FUN_141c31990::NiBlendColorInterpolator_CreateClone(void* args){Context context(0x74);Object_FUN_141c31990* result=new Object_FUN_141c31990;NiBlendInterpolator_CopyMembers(result,args);result->value=value;result->enabled=enabled;return result;}
}   // namespace f4m_141c31990

// @f4 0x141c31c40
// NiBlendColorInterpolator::CreateObject   niblendcolorinterpolator.cpp:156
namespace f4m_141c31c50 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142e1fb78[];struct Values {unsigned x,y,z,w;};extern Values NiInterpolator_INVALID_COLORA;
struct Base_FUN_141c2aaa0 {void** vtable;char rest[0x40];Base_FUN_141c2aaa0();};
struct Object_FUN_141c31990:Base_FUN_141c2aaa0 { Values value;bool enabled;Object_FUN_141c31990(){vtable=DAT_142e1fb78;value=NiInterpolator_INVALID_COLORA;enabled=false;}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(size,0,false);}void NiBlendInterpolator_CopyMembers(Object_FUN_141c31990*,void*);Object_FUN_141c31990* NiBlendColorInterpolator_CreateClone(void*);};
Object_FUN_141c31990* NiBlendColorInterpolator_CreateObject(){Context context(0x74);return new Object_FUN_141c31990;}
}   // namespace f4m_141c31c50
