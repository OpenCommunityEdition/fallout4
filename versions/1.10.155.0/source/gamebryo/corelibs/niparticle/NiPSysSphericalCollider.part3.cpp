#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c79ac0
// NiPSysSphericalCollider::CreateClone   nipsyssphericalcollider.cpp:178
namespace f4m_141c79ad0 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x141c79ad0
class NiCloningProcess;class NiPSysSpawnModifier;class NiAVObject;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class NiPSysCollider:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void CopyMembers(NiPSysCollider*,NiCloningProcess&);};class NiPoint3{public:float x,y,z;};class NiTransform{public:float matrix[3][4];NiPoint3 translation;float scale;};class NiPSysSphericalCollider:public NiPSysCollider{public:NiAVObject*m_pkColliderObj;float m_fRadius,m_fScaledRadius,m_fRadiusSq;NiPoint3 m_kPosition;NiTransform m_kLastColliderTransform,m_kLastPSysTransform;NiPSysSphericalCollider(float,bool,bool,NiPSysSpawnModifier*,NiAVObject*,float);virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* NiPSysSphericalCollider::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void*memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiPSysSphericalCollider),0,false);NiPSysSphericalCollider*result=memory?new(memory)NiPSysSphericalCollider(1.f,false,false,0,0,1.f):0;CopyMembers(result,kCloning);result->m_fRadius=m_fRadius;return result;}
}   // namespace f4m_141c79ad0
