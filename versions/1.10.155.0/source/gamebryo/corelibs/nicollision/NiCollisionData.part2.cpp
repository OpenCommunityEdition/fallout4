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

// @f4 0x141be0270
// NiCollisionData::CreateObject   nicollisiondata.cpp:747
namespace f4m_141be0280 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiCollisionData : public NiObject {
public:
    // NiCollisionData::NiCollisionData  // src: modding community (Buffout 4 PDB)
    NiCollisionData* NiCollisionData_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiCollisionData::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x78, 0, false);  // sizeof(NiCollisionData)
    if (memory) {
        return static_cast<NiCollisionData*>(memory)->NiCollisionData_ctor();
    }
    return 0;
}
}   // namespace f4m_141be0280
