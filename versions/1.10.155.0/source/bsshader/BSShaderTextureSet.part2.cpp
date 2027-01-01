#include "f4_common.h"
#include <stddef.h>
#include <new>

// @f4 0x1427bd1c0
// BSShaderTextureSet::CreateObject   bsshadertextureset.cpp:147
namespace f4m_1427bd1d0 {
// src: PC_PDB_2019 0x1427bd1d0
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142c92da8[];struct String_FUN_141b41ca0{void* value;String_FUN_141b41ca0();};struct Base_FUN_141b94ee0{virtual void Slot0();unsigned count;Base_FUN_141b94ee0();};
class BSShaderTextureSet:Base_FUN_141b94ee0{public:virtual void Slot0();String_FUN_141b41ca0 strings[10];BSShaderTextureSet(){}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}};
BSShaderTextureSet* BSShaderTextureSet_CreateObject(){Context context(0x3b);return new BSShaderTextureSet;}
}   // namespace f4m_1427bd1d0
