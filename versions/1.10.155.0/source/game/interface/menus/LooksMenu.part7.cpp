// @f4 0x140b42ae0
// LooksMenuUtils::PreCacheCharGenData   looksmenu.cpp:136
#include "f4_common.h"

class BGSChargenUtils;
class MemoryManager;
class TESObjectREFR;
namespace LooksMenuUtils { void PreCacheCharGenData(); }
class BGSChargenUtils {
public:
    enum EditMode {};
public:
    void Initialize(::TESObjectREFR *, ::BGSChargenUtils::EditMode);
    void PreLoadAllPresetTextures();
};
class MemoryManager {
    friend void ::LooksMenuUtils::PreCacheCharGenData();
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * LooksMenuUtils_pTarget1;
extern uint8_t * LooksMenuUtils_pVendor;
extern uint8_t * LooksMenuUtils_pChargenUtils;
extern uint32_t LooksMenuUtils_EditMode;
extern uint8_t * pPlayer;
extern __declspec(thread) uint32_t etMemContextS;
uint64_t BGSChargenUtils_ctor(uint8_t *, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140b42af0
void LooksMenuUtils::PreCacheCharGenData()
{
    uint8_t *v2;
    uint8_t *self;
    uint8_t *v3;
    uint8_t *v4;

    MemoryContextScope ctx0(0x42);
    v3 = LooksMenuUtils_pChargenUtils;
    if (v3 != (uint8_t *)0x0) goto LAB_140b42bdd;
    v3 = (uint8_t *)0x0;
    if (LooksMenuUtils_pTarget1 != (uint8_t *)0x0) {
        v2 = v3;
        if (LooksMenuUtils_pTarget1[0x1a] == (uint8_t)0x41) {
            v2 = LooksMenuUtils_pTarget1;
        }
        v4 = LooksMenuUtils_pTarget1;
        if (v2 == (uint8_t *)0x0) goto LAB_140b42b57;
    }
    else {
LAB_140b42b57:
        v4 = pPlayer;
    }
    if (DAT_1438cce00 != 2) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x548, 0, false)));
    if (self != (uint8_t *)0x0) {
        if (v4[0x1a] == (uint8_t)0x41) {
            v3 = v4;
        }
        v3 = (uint8_t *)BGSChargenUtils_ctor(self,v3,true);
    }
    LooksMenuUtils_pChargenUtils = v3;
    ((::BGSChargenUtils *)(v3))->Initialize((::TESObjectREFR *)(LooksMenuUtils_pVendor), (::BGSChargenUtils::EditMode)(LooksMenuUtils_EditMode));
    v3 = LooksMenuUtils_pChargenUtils;
LAB_140b42bdd:
    ((::BGSChargenUtils *)(v3))->PreLoadAllPresetTextures();
    return;
}
