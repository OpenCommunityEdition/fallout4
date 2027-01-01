#include "f4_common.h"


// @f4 0x140d555b0
// `anonymous namespace'::MemoryManagerFileFactory::Create   memorymanagerfile.cpp:170
namespace f4m_140d555c0 {
class MemoryManager;
uint8_t MemoryManagerFileFactory_Create(uint64_t a1,char *a2,uint64_t *a3);
class MemoryManager {
    friend uint8_t MemoryManagerFileFactory_Create(uint64_t a1,char *a2,uint64_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142d3d9f0;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t BSSystemFile_ctor(uint8_t *, char *, uint32_t, uint32_t, bool, uint64_t, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t MemoryManagerFileFactory_Create(uint64_t a1,char *a2,uint64_t *a3)
{
    uint64_t *v2;
    bool v4;

    v4 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(9);
    if (v4) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v2 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false))));
    if (v2 != (uint64_t *)0x0) {
        *v2 = (uint64_t)(&DAT_142d3d9f0);
        BSSystemFile_ctor((uint8_t *)(v2 + 1),a2,1,2,false,0,false);
    }
    else {
        v2 = (uint64_t *)0x0;
    }
    *a3 = (uint64_t)(v2);
    return v2 != (uint64_t *)0x0;
}
}   // namespace f4m_140d555c0
