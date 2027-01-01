#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <type_traits>
#include "TESForm.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include <cstdint>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140c20710
// PipboyManager::TriggerScreenEffect   pipboymanager.cpp:904
namespace f4m_140c20720 {
struct PipBoyScreen;

int BSRandom_Int(int arg0, int arg1);
void PipboyManager_TriggerLargeBurst(PipBoyScreen* screen);
void PipboyManager_TriggerSmallBurst(PipBoyScreen* screen);
void PipboyManager_TriggerShudder(PipBoyScreen* screen);
void PipboyManager_TriggerVHold(PipBoyScreen* screen);
void UIUtils_PlayPipboySound(const char* name);
extern int DAT_143730fb8;
extern int DAT_143730fd0;

void PipboyManager_TriggerScreenEffect(PipBoyScreen* screen, int mode)
{
    int value = BSRandom_Int(0, 100);
    switch (mode) {
    case 0:
        PipboyManager_TriggerVHold(screen);
        break;
    case 1:
        if (value < DAT_143730fb8) {
            PipboyManager_TriggerShudder(screen);
        } else {
            PipboyManager_TriggerSmallBurst(screen);
        }
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    case 2:
        if (value < DAT_143730fd0) {
            PipboyManager_TriggerVHold(screen);
        } else {
            PipboyManager_TriggerLargeBurst(screen);
        }
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    case 3:
        if (value < DAT_143730fb8) {
            PipboyManager_TriggerShudder(screen);
        }
        break;
    case 4:
        PipboyManager_TriggerVHold(screen);
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    }
}
}   // namespace f4m_140c20720
