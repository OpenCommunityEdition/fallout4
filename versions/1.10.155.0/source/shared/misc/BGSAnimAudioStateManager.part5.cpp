#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <cstdint>
#include <cstring>

// @f4 0x14016cb10
// BGSAnimSoundStateManager::QPlayTag   bgsanimaudiostatemanager.cpp:386
namespace f4m_14016cb20 {
// src: reasoned name

extern unsigned char PlayTagC_f[];

void* BGSAnimSoundStateManager_QPlayTag()
{
    return PlayTagC_f;
}
}   // namespace f4m_14016cb20

// @f4 0x14016cb20
// BGSAnimSoundStateManager::QPlayAtTag   bgsanimaudiostatemanager.cpp:393
namespace f4m_14016cb30 {
// src: reasoned name

extern unsigned char PlayAtTagC_f[];

void* BGSAnimSoundStateManager_QPlayAtTag()
{
    return PlayAtTagC_f;
}
}   // namespace f4m_14016cb30

// @f4 0x14016cb30
// BGSAnimSoundStateManager::QStopTag   bgsanimaudiostatemanager.cpp:400
namespace f4m_14016cb40 {
// src: reasoned name

extern unsigned char StopTagC_f[];

void* BGSAnimSoundStateManager_QStopTag()
{
    return StopTagC_f;
}
}   // namespace f4m_14016cb40

// @f4 0x14016cb40
// BGSAnimSoundStateManager::QReleaseTag   bgsanimaudiostatemanager.cpp:407
namespace f4m_14016cb50 {
struct SharedState;
extern SharedState ReleaseTagC_f;

SharedState* BGSAnimSoundStateManager_QReleaseTag()
{
    return &ReleaseTagC_f;
}
}   // namespace f4m_14016cb50

// @f4 0x14016cb50
// BGSAnimSoundStateManager::QReleaseAllTag   bgsanimaudiostatemanager.cpp:414
namespace f4m_14016cb60 {
// src: reasoned name

extern unsigned char ReleaseAllTagC_f[];

void* BGSAnimSoundStateManager_QReleaseAllTag()
{
    return ReleaseAllTagC_f;
}
}   // namespace f4m_14016cb60
