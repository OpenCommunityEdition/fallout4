#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x140d6a290
// TextureUpdateStage::Update   texturemanager.cpp:1204
namespace f4m_140d6a2a0 {
struct TextureUpdateTask {
    virtual bool Process();
};

extern BSSpinLock DAT_145ac6630;
extern bool TextureUpdateStage_bEnabledS;
extern bool DAT_143791ee0;
extern int DAT_145ac6658;
extern bool DAT_145ac665c;
extern int TextureUpdateStage_uiFrameS;
extern unsigned TextureUpdateStage_uiUpdateStageS;
extern int64_t TextureUpdateStage_Timer;
extern int64_t DAT_145ac6650;
extern float BSPrecisionTimer_fFrequencyMS;
extern TextureUpdateTask* TextureUpdateStage_StageA[];
extern __declspec(thread) int etMemContextS;
int64_t BSPrecisionTimer_GetTimer();

struct ScopedThreadTag {
    int previous;
    explicit ScopedThreadTag(int tag) : previous(etMemContextS) { etMemContextS = tag; }
    ~ScopedThreadTag() { etMemContextS = previous; }
};

struct TextureUpdateStage {
    static void Update(float afTime);
};

// src: PC_PDB_2019 0x140d6a2a0
void TextureUpdateStage::Update(float afTime)
{
    BSSpinLock& lock = DAT_145ac6630;
    uint32_t threadId = GetCurrentThreadId();
    if (lock.owningThread == threadId) {
        _InterlockedIncrement((long*)&lock.lockCount);
    } else {
        bool acquired = _InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) == 0;
        if (!acquired) {
            return;
        }
        lock.owningThread = threadId;
        _mm_mfence();
    }
    if (TextureUpdateStage_bEnabledS && DAT_143791ee0) {
        DAT_145ac6658 = 0;
        ScopedThreadTag scopedTag(0x56);
        DAT_145ac665c = false;
        TextureUpdateStage_Timer = BSPrecisionTimer_GetTimer();
        ++TextureUpdateStage_uiFrameS;
        DAT_145ac6650 = (int64_t)(BSPrecisionTimer_fFrequencyMS * afTime);
        while (!TextureUpdateStage_StageA[TextureUpdateStage_uiUpdateStageS]->Process()) {
        }
    }
    lock.Unlock();
}
}   // namespace f4m_140d6a2a0
