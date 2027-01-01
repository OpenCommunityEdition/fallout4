#include "f4_common.h"
#include <new>
#include "NiObject.h"

// @f4 0x141bdfeb0
// NiCollisionData::CreateClone   nicollisiondata.cpp:711
namespace f4m_141bdfec0 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x141bdfec0
class NiCloningProcess;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class NiCollisionObject:public NiObject{public:void*target;void CopyMembers(NiCollisionObject*,NiCloningProcess&);};class NiBoundingVolume{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual NiBoundingVolume*Clone();};class NiPoint3{public:float x,y,z;};class NiCollisionData:public NiCollisionObject{public:NiPoint3 m_kLocalVelocity,m_kWorldVelocity;int m_ePropagationMode,m_eCollisionMode;NiBoundingVolume*m_pkModelABV;NiBoundingVolume*m_pkWorldABV;void*m_pkOBBRoot;void*m_pfnCollideCallback;void*m_pvCollideCallbackData;NiPoint3*m_pkWorldVertex,*m_pkWorldNormal;bool m_bWorldVerticesNeedUpdate,m_bWorldNormalsNeedUpdate;unsigned short m_usNumVertices,m_usNumTriangles;bool m_bAuxCallbacks;void SetModelSpaceABV(NiBoundingVolume*);virtual NiObject*CreateClone(NiCloningProcess&);protected:NiCollisionData();};
NiObject* NiCollisionData::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void*memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiCollisionData),0,false);NiCollisionData*result=memory?new(memory)NiCollisionData:0;CopyMembers(result,kCloning);result->m_ePropagationMode=m_ePropagationMode;result->m_eCollisionMode=m_eCollisionMode;if(m_pkModelABV)result->SetModelSpaceABV(m_pkModelABV->Clone());return result;}
}   // namespace f4m_141bdfec0
