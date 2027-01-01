#include "f4_common.h"
#include <new>

// @f4 0x141c322e0
// NiBlendPoint3Interpolator::CreateClone   niblendpoint3interpolator.cpp:142
namespace f4m_141c322f0 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x141c322f0
class NiCloningProcess;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class NiBlendInterpolator:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void CopyMembers(NiBlendInterpolator*,NiCloningProcess&);protected:NiBlendInterpolator();};class NiPoint3{public:float x,y,z;NiPoint3(const NiPoint3&o):x(o.x),y(o.y),z(o.z){}};extern NiPoint3 NiInterpolator_INVALID_POINT3;class NiBlendPoint3Interpolator:public NiBlendInterpolator{public:NiPoint3 m_kPoint3Value;bool m_bValidValue;NiBlendPoint3Interpolator():m_kPoint3Value(NiInterpolator_INVALID_POINT3),m_bValidValue(false){}virtual ~NiBlendPoint3Interpolator();virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* NiBlendPoint3Interpolator::CreateClone(NiCloningProcess&kCloning){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void*memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(NiBlendPoint3Interpolator),0,false);NiBlendPoint3Interpolator*result=memory?new(memory)NiBlendPoint3Interpolator:0;CopyMembers(result,kCloning);result->m_kPoint3Value=m_kPoint3Value;result->m_bValidValue=m_bValidValue;return result;}
}   // namespace f4m_141c322f0

// @f4 0x141c32560
// NiBlendPoint3Interpolator::CreateObject   niblendpoint3interpolator.cpp:157
namespace f4m_141c32570 {
class MemoryManager;
class NiBlendPoint3Interpolator;
class NiObject;
class MemoryManager {
    friend class NiBlendPoint3Interpolator;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiBlendPoint3Interpolator {
public:
    static NiObject * CreateObject();
};

extern uint8_t DAT_142e1fd88;
extern float NiInterpolator_INVALID_POINT3;
extern float DAT_14384aa64;
extern float DAT_14384aa68;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t NiBlendInterpolator_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c32570
NiObject * NiBlendPoint3Interpolator::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x74);
    if (v3) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x58, 0, false)));
    if (self != (uint8_t *)0x0) {
        NiBlendInterpolator_ctor(self);
        *(uint8_t ***)self = (uint8_t **)(&DAT_142e1fd88);
        *(float *)(self + 0x48) = NiInterpolator_INVALID_POINT3;
        *(float *)(self + 0x4c) = DAT_14384aa64;
        *(float *)(self + 0x50) = DAT_14384aa68;
        self[0x54] = (uint8_t)0x0;
    }
    return (NiObject *)((uint8_t *)self);
}
}   // namespace f4m_141c32570
