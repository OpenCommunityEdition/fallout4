// @f4 0x141c66700
// NiMeshPSysData::CreateObject   nimeshpsysdata.cpp:207
#include "f4_common.h"

class MemoryManager;
class NiMeshPSysData;
class NiObject;
class MemoryManager {
    friend class ::NiMeshPSysData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiMeshPSysData {
public:
    static ::NiObject * CreateObject();
};

extern uint8_t DAT_142e27c58;
extern uint8_t DAT_142e27c68;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t NiPSysData_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c66710
::NiObject * NiMeshPSysData::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x3e);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0xe0, 0, false)));
    if (self != (uint8_t *)0x0) {
        NiPSysData_ctor(self);
        *(uint8_t ***)self = (uint8_t **)(&DAT_142e27c68);
        *(uint64_t *)(self + 0xb0) = 0;
        self[0xb8] = (uint8_t)0x0;
        *(uint32_t *)(self + 0xbc) = 0;
        *(uint32_t *)(self + 0xd0) = 0;
        *(uint64_t *)(self + 200) = 0;
        *(uint8_t ***)(self + 0xc0) = (uint8_t **)(&DAT_142e27c58);
        *(uint32_t *)(self + 0xd4) = 0x10000;
        return (::NiObject *)((uint8_t *)self);
    }
    return (::NiObject *)((uint8_t *)0x0);
}
