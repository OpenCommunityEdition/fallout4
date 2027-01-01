#include "f4_common.h"
#include <new>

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
