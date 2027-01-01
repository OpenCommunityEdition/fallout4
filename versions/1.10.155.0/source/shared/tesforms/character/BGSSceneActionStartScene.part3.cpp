#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"

// @f4 0x1402c8450
// BGSSceneActionStartScene::BGSSceneActionStartScene   bgssceneactionstartscene.cpp:31
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1402c8460 {
#define BSTARRAY_SPECIAL_MEMBERS

extern char DAT_142c6bd88[];
extern __declspec(thread) volatile int etMemContextS;

struct BGSSceneAction {
    void* vtable;
    int32_t m8;
    int32_t mC;
    uint8_t pad10[0x4];
    uint8_t m14;
    uint8_t pad15[0x3];
    uint32_t m18;

    BGSSceneAction() {
        m14 &= 0xfc;
        m18 &= 0xc0000000;
        vtable = (void*)&DAT_142c6bd88;
        m8 = -1;
        *(uint64_t*)((uint8_t*)this + 0xc) = 0;
    }
};

struct BGSSceneActionStartScene : public BGSSceneAction {
    class ScenesAType : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        ScenesAType() : BSTArrayHeapAllocator(), BSTArrayBase() {}
    } ScenesA;
    void* pScene;
    uint16_t usSceneStartPhase;
    bool bEndSceneSayGreeting;

    BGSSceneActionStartScene();
};

BGSSceneActionStartScene::BGSSceneActionStartScene() {
    pScene = 0;
    usSceneStartPhase = 0;
    bEndSceneSayGreeting = false;
    etMemContextS = etMemContextS;
}
}   // namespace f4m_1402c8460
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
