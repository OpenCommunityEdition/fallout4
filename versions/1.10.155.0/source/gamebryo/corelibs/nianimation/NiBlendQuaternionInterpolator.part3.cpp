#include "f4_common.h"
#include <new>

// @f4 0x141c32db0
// NiBlendQuaternionInterpolator::CreateObject   niblendquaternioninterpolator.cpp:184
namespace f4m_141c32dc0 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x141c32dc0
class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class NiBlendInterpolator:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;protected:NiBlendInterpolator();};class NiQuaternion{public:float w,x,y,z;};extern NiQuaternion NiInterpolator_INVALID_QUATERNION;class NiBlendQuaternionInterpolator:public NiBlendInterpolator{public:NiQuaternion m_kQuaternionValue;NiBlendQuaternionInterpolator():m_kQuaternionValue(NiInterpolator_INVALID_QUATERNION){}virtual ~NiBlendQuaternionInterpolator();static NiObject*CreateObject();};
NiObject* NiBlendQuaternionInterpolator::CreateObject(){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void*memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiBlendQuaternionInterpolator),0,false);return memory?new(memory)NiBlendQuaternionInterpolator:0;}
}   // namespace f4m_141c32dc0
