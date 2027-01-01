#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "BSSimpleList.h"
#include <stdint.h>
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "NiPoint3.h"
#include <type_traits>
#include "BSPointerHandle.h"
#include <stdarg.h>
#include <stdio.h>
#include "TESObjectREFR.h"
#include <atomic>

// @f4 0x140c8c560
// TESAudio::DoUpdates   tesaudio.cpp:1066
namespace f4m_140c8c570 {
void BGSAnimSoundStateManager_Update();
void BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds();
void RefrAudioUtils_UpdateRefrLoopingSounds();
void TESAudio_UpdateVoiceCategories();
void TESAudio_UpdateTimeSensitiveAudio();
void TESAudio_UpdateRegionSounds();
void TESAudio_UpdateCategoryDucking();
void TESAudio_UpdateRepeaterRefs();
void TESAudio_UpdateActiveSnapshot();
void RadioManager_Update();
void BGSAcousticSpaceListener_Update();

void TESAudio_DoUpdates()
{
    TESAudio_UpdateTimeSensitiveAudio();
    TESAudio_UpdateVoiceCategories();
    TESAudio_UpdateRegionSounds();
    RadioManager_Update();
    TESAudio_UpdateActiveSnapshot();
    TESAudio_UpdateCategoryDucking();
    BGSAcousticSpaceListener_Update();
    TESAudio_UpdateRepeaterRefs();
    RefrAudioUtils_UpdateRefrLoopingSounds();
    BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds();
    BGSAnimSoundStateManager_Update();
}
}   // namespace f4m_140c8c570

// @f4 0x140c8d0f0
// TESAudio::AudioThreadPostProc   tesaudio.cpp:963
namespace f4m_140c8d100 {
namespace BSResource {
class IEntryDB
{
public:
    bool LoadIfSameOrBetter(unsigned int priority, bool wait);
};
}
extern BSResource::IEntryDB* DAT_1458d0790;     // entry database served while the audio system waits

// Callback given to BSAudioManager::Initialize.
void TESAudio_AudioThreadPostProc()
{
    DAT_1458d0790->LoadIfSameOrBetter(1, true);
}
}   // namespace f4m_140c8d100

// @f4 0x140c8de00
// TESAudio::ActivateCategoryDucking   tesaudio.cpp:2683
namespace f4m_140c8de10 {
// A reader/writer spin lock.  src: modding community
class BSReadWriteLock {
public:
    void UnlockWrite();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

extern BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;
extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;

void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(uint32_t state, bool flag);

// On state 2 sets the pending flag under the write lock; otherwise forwards the state.
void TESAudio_ActivateCategoryDucking(uint32_t state) {
    if (state == 2) {
        BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
        TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = true;
        TESAudio_DuckingMgmt_DuckingLock.UnlockWrite();
    } else {
        TESAudio_DuckingMgmt_AddRemoveCategoryDucking(state, true);
    }
}
}   // namespace f4m_140c8de10

// @f4 0x140c8de40
// TESAudio::DisableCategoryDucking   tesaudio.cpp:2697
namespace f4m_140c8de50 {
extern unsigned char TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void TESAudio_DisableCategoryDucking(int apArg1)
{
    if (apArg1 == 2)
    {
        BSReadWriteLock_LockForWrite(TESAudio_DuckingMgmt_DuckingLock);
        TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = 0;
        BSReadWriteLock_UnlockWrite(TESAudio_DuckingMgmt_DuckingLock);
    }
    TESAudio_DuckingMgmt_AddRemoveCategoryDucking(apArg1, 0);
}
}   // namespace f4m_140c8de50

// @f4 0x140c8de80
// TESAudio::InitCategoryDucking   tesaudio.cpp:2707
namespace f4m_140c8de90 {
extern unsigned char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut[];
extern unsigned char TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn[];
extern unsigned char TESAudio_DuckingMgmt_DialogueAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_InterestingAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_HighlightAttenSettings[];
extern unsigned char TESAudio_DuckingMgmt_HolotapeAttenSettings[];
void TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange();
void TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange();
void DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(void*);
void SettingHandlerMap_InstallSettingHandler(void*, void (*)());

void TESAudio_InitCategoryDucking()
{
    SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut, TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange);
    SettingHandlerMap_InstallSettingHandler(TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn, TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange);
    DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_DialogueAttenSettings);
    DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_InterestingAttenSettings);
    DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_HolotapeAttenSettings);
    DuckingMgmt_DuckingAttenSettings_InstallSettingHandlers(TESAudio_DuckingMgmt_HighlightAttenSettings);
}
}   // namespace f4m_140c8de90

// @f4 0x140c8e8b0
// TESAudio::SetNoActivationSound   tesaudio.cpp:1621
namespace f4m_140c8e8c0 {
// The global task owner.  src: reasoned name
extern "C" void* DAT_145a6b0c8;

// The task owner getter.  src: traced callee
extern "C" void* BSAudioManager_QInstance();

// The task registration.  src: traced callee
extern "C" void BSAudioManager_PrecacheDescriptor(void* a1, void* a2, float a3, uint32_t a4, void* a5);

// The task owner.  src: reasoned name
struct TaskOwner {
    uint8_t m_pad000[0x20];
    uint8_t m_field20[4];   // +0x20
};

// Registers the owner with the task system.  src: reasoned name
void TESAudio_SetNoActivationSound(TaskOwner* self)
{
    DAT_145a6b0c8 = self;
    if (!self)
        return;

    BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), &self->m_field20, 0.0f, 0x10, 0);
}
}   // namespace f4m_140c8e8c0

// @f4 0x140c8e970
// TESAudio::UpdatePlayerHeartbeatSound   tesaudio.cpp:1630
namespace f4m_140c8e980 {
extern unsigned char DAT_143787ea0[];
void UpdateHeartbeatSound_f(void*, void*);

void TESAudio_UpdatePlayerHeartbeatSound(void* apArg1)
{
    UpdateHeartbeatSound_f(apArg1, DAT_143787ea0);
}
}   // namespace f4m_140c8e980

// @f4 0x140c8e990
// TESAudio::StopPlayerHeartbeatSound   tesaudio.cpp:1636
namespace f4m_140c8e9a0 {
extern uint32_t DAT_14372a7a0;
extern unsigned char DAT_143787ea0[];

void BSSoundHandle_FadeOutAndRelease(void*, uint32_t);
uint16_t BSAudioUtil_ClampFadeTimeMS(uint32_t);

void TESAudio_StopPlayerHeartbeatSound()
{
    BSSoundHandle_FadeOutAndRelease(DAT_143787ea0, BSAudioUtil_ClampFadeTimeMS(DAT_14372a7a0));
}
}   // namespace f4m_140c8e9a0

// @f4 0x140c8e9c0
// TESAudio::SaveGame   tesaudio.cpp:1643
namespace f4m_140c8e9d0 {
extern void* DAT_1459da110;
extern void* DAT_145a6b0c8;

void TESAudio_ScriptedMusicState_SaveGame(void*, void*);
void TESAudio_SnapshotSaveGame(void*);
void* BSTSingletonImplicit_QInstance_2();
void BGSSaveGameBuffer_SaveFormID(void*, void*, int);
void BGSAcousticSpaceListener_SaveGame(void*);
void BGSPlayerMusicChanger_SaveGame(void*, void*);

void TESAudio_SaveGame(void* object)
{
    BGSSaveGameBuffer_SaveFormID(object, DAT_145a6b0c8, 0);
    TESAudio_ScriptedMusicState_SaveGame(DAT_1459da110, object);
    BGSPlayerMusicChanger_SaveGame(BSTSingletonImplicit_QInstance_2(), object);
    TESAudio_SnapshotSaveGame(object);
    BGSAcousticSpaceListener_SaveGame(object);
}
}   // namespace f4m_140c8e9d0

// @f4 0x140c8ec30
// TESAudio::QMasterAudioVolumeSetting   tesaudio.cpp:969
namespace f4m_140c8ec40 {
extern char TESAudio_fAudioMasterVolume;

class BGSProcedureRangeExecState
{
public:
    const void* TESAudio_QMasterAudioVolumeSetting() const;
};

const void* BGSProcedureRangeExecState::TESAudio_QMasterAudioVolumeSetting() const
{
    return &TESAudio_fAudioMasterVolume;
}
}   // namespace f4m_140c8ec40

// @f4 0x140c8f3f0
// `anonymous namespace'::HandleWeatherFadeOutIniChange   tesaudio.cpp:119
namespace f4m_140c8f400 {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t DAT_145a6b0a0;

void HandleWeatherFadeOutIniChange_f(ValueHolder* object)
{
    DAT_145a6b0a0 = BSAudioUtil_ClampFadeTimeSeconds(object->value);
}
}   // namespace f4m_140c8f400

// @f4 0x140c8f410
// `anonymous namespace'::HandleWeatherFadeInIniChange   tesaudio.cpp:120
namespace f4m_140c8f420 {
// Converts a duration in seconds to whole milliseconds, saturating at 0xffff.
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float seconds);

extern unsigned short DAT_145a6b0a4;

// Stores the settings object's third float, a duration in seconds, as the
// global timeout in milliseconds.
void HandleWeatherFadeInIniChange_f(const float* settings)
{
    DAT_145a6b0a4 = BSAudioUtil_ClampFadeTimeSeconds(settings[2]);
}
}   // namespace f4m_140c8f420

// @f4 0x140c8f430
// `anonymous namespace'::ApplyWeatherAtten   tesaudio.cpp:125
namespace f4m_140c8f440 {
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

class CategoryBase
{
public:
    virtual ~CategoryBase();
    char pad8[0x28];
};

class BGSSoundCategory : public CategoryBase, public BSISoundCategory
{
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void FadeTo(bool abImmediate, uint16_t ausVolume, uint16_t ausTime);
    void* pCategory;
};

BGSSoundCategory* BGSAudio_QWeatherSoundCategory();

extern uint16_t DAT_145a6b0a0;
extern uint16_t DAT_145a6b0a4;

struct AcousticSpace
{
    char pad0[0x80];
    uint16_t usWeatherAttenuation;
};

namespace {
void ApplyWeatherAtten(AcousticSpace* apSpace)
{
    BGSSoundCategory* pCategory = BGSAudio_QWeatherSoundCategory();
    if (pCategory)
    {
        BSSoundCategoryHandle kHandle(pCategory);
        uint16_t usAtten = apSpace ? apSpace->usWeatherAttenuation : 0;
        kHandle.FadeTo(false, usAtten, !usAtten ? DAT_145a6b0a4 : DAT_145a6b0a0);
    }
}
}

void (*g_keep_140c8f440)(AcousticSpace*) = ApplyWeatherAtten;
}   // namespace f4m_140c8f440

// @f4 0x140c8f4a0
// `anonymous namespace'::RandomizeXZPosition   tesaudio.cpp:141
namespace f4m_140c8f4b0 {
float BSRandom_Float(float low, float high);
uint32_t BSRandom_UnsignedInt();

struct Offset2D
{
    float x;
    float y;

    void RandomizeXZPosition_f(float low, float high);
};

// Adds an independent random offset to each axis, flipping its sign about half of the time.
void Offset2D::RandomizeXZPosition_f(float low, float high)
{
    float deltaX = BSRandom_Float(low, high);
    if (BSRandom_UnsignedInt() < 0x7fffffff)
    {
        deltaX *= -1.0f;
    }
    x += deltaX;
    float deltaY = BSRandom_Float(low, low);
    if (BSRandom_UnsignedInt() < 0x7fffffff)
    {
        deltaY *= -1.0f;
    }
    y += deltaY;
}
}   // namespace f4m_140c8f4b0

// @f4 0x140c8f530
// `anonymous namespace'::PauseUnpauseCategory   tesaudio.cpp:458
namespace f4m_140c8f540 {
extern "C" void BSSoundCategoryHandle_ctor(void* self);
extern "C" void BSSoundCategoryHandle_Pause(void* self, uint8_t a, uint16_t b);
extern "C" void BSSoundCategoryHandle_Unpause(void* self, uint8_t a, uint16_t b);

extern "C" void PauseUnpauseCategory_f(uint8_t flag, void* arg, uint8_t a, uint16_t b)
{
    if (arg == nullptr) {
        return;
    }
    uint8_t local[8];
    BSSoundCategoryHandle_ctor(local);
    if (flag != 0) {
        BSSoundCategoryHandle_Pause(local, a, b);
    } else {
        BSSoundCategoryHandle_Unpause(local, a, b);
    }
}
}   // namespace f4m_140c8f540

// @f4 0x140c8f7a0
// `anonymous namespace'::MenuModeHandler::HandleMenuFadeOutIniChange   tesaudio.cpp:492
namespace f4m_140c8f7b0 {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t DAT_145a6b074;

void MenuModeHandler_HandleMenuFadeOutIniChange(ValueHolder* object)
{
    DAT_145a6b074 = BSAudioUtil_ClampFadeTimeSeconds(object->value);
}
}   // namespace f4m_140c8f7b0

// @f4 0x140c8f7c0
// `anonymous namespace'::MenuModeHandler::HandleMenuFadeInIniChange   tesaudio.cpp:493
namespace f4m_140c8f7d0 {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t DAT_145a6b078;

void MenuModeHandler_HandleMenuFadeInIniChange(ValueHolder* object)
{
    DAT_145a6b078 = BSAudioUtil_ClampFadeTimeSeconds(object->value);
}
}   // namespace f4m_140c8f7d0

// @f4 0x140c90560
// TESAudio::VoiceCategoryMgmt::InitVoiceCategorizer   tesaudio.cpp:2191
namespace f4m_140c90570 {
extern unsigned char TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs[];
extern unsigned char TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs[];
void TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI();
void TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI();
void TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI();
void TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI();
void SettingHandlerMap_InstallSettingHandler(void*, void (*)());

void TESAudio_VoiceCategoryMgmt_InitVoiceCategorizer()
{
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs, TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI);
    SettingHandlerMap_InstallSettingHandler(TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs, TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI);
}
}   // namespace f4m_140c90570

// @f4 0x140c91950
// TESAudio::VoiceCategoryMgmt::HandleVoiceCatFadeINI   tesaudio.cpp:2183
namespace f4m_140c91960 {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

extern uint16_t TESAudio_VoiceCategoryMgmt_VoiceCategoryChangeFadeMS;

void TESAudio_VoiceCategoryMgmt_HandleVoiceCatFadeINI(ValueHolder* object)
{
    TESAudio_VoiceCategoryMgmt_VoiceCategoryChangeFadeMS = BSAudioUtil_ClampFadeTimeSeconds(object->value);
}
}   // namespace f4m_140c91960

// @f4 0x140c91a10
// TESAudio::DuckingMgmt::ResolveQueuedDialogueDucking   tesaudio.cpp:2667
namespace f4m_140c91a20 {
extern unsigned char TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(int, unsigned char);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void TESAudio_DuckingMgmt_ResolveQueuedDialogueDucking()
{
    BSReadWriteLock_LockForWrite(TESAudio_DuckingMgmt_DuckingLock);
    if (TESAudio_DuckingMgmt_DialogueMenuDuckingQueued != 0)
    {
        TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = 0;
        TESAudio_DuckingMgmt_AddRemoveCategoryDucking(2, 1);
    }
    BSReadWriteLock_UnlockWrite(TESAudio_DuckingMgmt_DuckingLock);
}
}   // namespace f4m_140c91a20

// @f4 0x140c91fd0
// TESAudio::DuckingMgmt::HandleDuckingFadeOutIniChange   tesaudio.cpp:2370
namespace f4m_140c91fe0 {
// Caches a saturating float-to-word conversion in a process-wide slot.

int BSAudioUtil_ClampFadeTimeSeconds(float input);
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;

// Object carrying the scale factor used by the conversion.
struct ScaleSource {
    uint64_t header;    // fields preceding the scale
    float scale;        // location of the scale factor
};

void TESAudio_DuckingMgmt_HandleDuckingFadeOutIniChange(ScaleSource* self) {
    TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS = BSAudioUtil_ClampFadeTimeSeconds(self->scale);
}
}   // namespace f4m_140c91fe0

// @f4 0x140c91ff0
// TESAudio::DuckingMgmt::HandleDuckingFadeInIniChange   tesaudio.cpp:2371
namespace f4m_140c92000 {
struct Setting_140c92000
{
    char pad00[8];
    float value;            // 0x08
};

extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;

uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);

void TESAudio_DuckingMgmt_HandleDuckingFadeInIniChange(Setting_140c92000* setting)
{
    TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS = BSAudioUtil_ClampFadeTimeSeconds(setting->value);
}
}   // namespace f4m_140c92000

// @f4 0x140c92010
// TESAudio::DuckingMgmt::FadeCategory   tesaudio.cpp:2564
namespace f4m_140c92020 {
// A handle to an object, built from its pointer.
struct Handle140c92020 {
    void* value;
};
void BSSoundCategoryHandle_ctor(Handle140c92020* handle, void* object);
void BSSoundCategoryHandle_FadeTo(Handle140c92020* handle, uint8_t kind, uint16_t first, uint16_t second);

// Send (kind, first, second) to `object` through a handle, when there is an object.
void TESAudio_DuckingMgmt_FadeCategory(void* object, uint16_t first, uint16_t second, uint8_t kind)
{
    if (object != NULL)
    {
        Handle140c92020 handle;
        BSSoundCategoryHandle_ctor(&handle, object);
        BSSoundCategoryHandle_FadeTo(&handle, kind, first, second);
    }
}
}   // namespace f4m_140c92020

// @f4 0x140c92960
// TESAudio::DuckingMgmt::SetDialogueDuckingQueued   tesaudio.cpp:2660
namespace f4m_140c92970 {
extern uint8_t TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];

void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void TESAudio_DuckingMgmt_SetDialogueDuckingQueued(uint8_t value)
{
    BSReadWriteLock_LockForWrite(TESAudio_DuckingMgmt_DuckingLock);
    TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = value;
    BSReadWriteLock_UnlockWrite(TESAudio_DuckingMgmt_DuckingLock);
}
}   // namespace f4m_140c92970

// @f4 0x140c95be0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:438
namespace f4m_140c95bf0 {
struct RefObj_140c95bf0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTScatterTableBase_dtor(uint64_t* m);
}

struct SmartPtr_140c95bf0 {
    RefObj_140c95bf0* ptr;

    __forceinline SmartPtr_140c95bf0& operator=(const SmartPtr_140c95bf0& other) {
        RefObj_140c95bf0* old = ptr;
        RefObj_140c95bf0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor(&old->member10);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_140c95bf0(const SmartPtr_140c95bf0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_140c95bf0 {
    uint32_t key;
    SmartPtr_140c95bf0 value;
    ScatterEntry_140c95bf0* next;

    ScatterEntry_140c95bf0(const uint32_t& newKey, const SmartPtr_140c95bf0& newValue, ScatterEntry_140c95bf0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140c95bf0;
extern ScatterEntry_140c95bf0* BSTScatterTableKernel_GetNewEntry_6(ScatterTable_140c95bf0* table, ScatterEntry_140c95bf0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c95bf0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c95bf0* sentinel;

    bool SetAt(ScatterEntry_140c95bf0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95bf0* value);
};

// src: PC_PDB_2019 0x140c95bf0
bool ScatterTable_140c95bf0::SetAt(ScatterEntry_140c95bf0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95bf0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c95bf0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c95bf0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c95bf0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c95bf0* freeEntry = BSTScatterTableKernel_GetNewEntry_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140c95bf0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c95bf0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c95bf0), entry, sizeof(ScatterEntry_140c95bf0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c95bf0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95bf0

// @f4 0x140c97a70
// `anonymous namespace'::NotInRegionFinder::NotInRegionFinder   tesaudio.cpp:188
namespace f4m_140c97a80 {
void BSTArrayBase_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* NotInRegionFinder_ctor(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((arg0 + 0x18) - 0x8)) = 0;
    BSTArrayBase_ctor((arg0 + 0x18));
    *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
    return arg0;
}
}   // namespace f4m_140c97a80

// @f4 0x140c99d10
// `anonymous namespace'::CellAcousticSpaceListener::`scalar deleting destructor'
namespace f4m_140c99d20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSActorCellEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorCellEvent@@@@)
template <>
class BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVCellAcousticSpaceListener@?A0x001ea148@@; in an anonymous namespace in the original)
class CellAcousticSpaceListener : public BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~CellAcousticSpaceListener() {}
};

// src: RTTI (slot 0 of CellAcousticSpaceListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CellAcousticSpaceListener* object, unsigned int flags)
{
    object->CellAcousticSpaceListener::~CellAcousticSpaceListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99d20

// @f4 0x140c9a750
// `anonymous namespace'::AudioPrefSetting::BuildSettingName   tesaudio.cpp:754
namespace f4m_140c9a760 {
extern "C" int BSsprintf(char* buffer, uint64_t size, const char* format, ...);

extern "C" char* AudioPrefSetting_BuildSettingName(char* buffer, uint32_t value, const char* str, uint32_t extra, uint64_t arg)
{
    BSsprintf(buffer, static_cast<uint64_t>(value), "%s%u%s", str, extra, arg);
    return buffer;
}
}   // namespace f4m_140c9a760

// @f4 0x140c9a810
// `anonymous namespace'::NonDialogSubCategory::CategoryMute   tesaudio.cpp:274
namespace f4m_140c9a820 {
extern "C" void* DAT_145a6b0d8;

struct FUN_140c9a820_Struct {
    uint8_t unk00[0x1e];
    uint8_t unk1e;
    uint8_t unk1f;
};

extern "C" bool NonDialogSubCategory_CategoryMute(FUN_140c9a820_Struct* self)
{
    if (self->unk1e != 0 || self->unk1f != 0) {
        return true;
    }
    void* obj = DAT_145a6b0d8;
    if (obj != nullptr) {
        typedef bool (*Func)(void*);
        bool result = (*reinterpret_cast<Func**>(obj))[0x50 / 8](obj);
        if (result) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c9a820

// @f4 0x140c9a850
// `anonymous namespace'::NonDialogSubCategory::CategoryPaused   tesaudio.cpp:256
namespace f4m_140c9a860 {
extern "C" void* DAT_145a6b0d8;

struct Cls_140c9a860 {
    uint8_t unk00[0x1c];
    uint8_t b1c;
    uint8_t b1d;
};

extern "C" bool NonDialogSubCategory_CategoryPaused(Cls_140c9a860* self)
{
    if (self->b1c != 0 || self->b1d != 0) {
        return true;
    }
    void* obj = DAT_145a6b0d8;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn)(void*);
        if (reinterpret_cast<Fn>(vtable[8])(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c9a860

// @f4 0x140c9b810
// `anonymous namespace'::NonDialogSubCategory::GetBlockSpeedChange   tesaudio.cpp:236
namespace f4m_140c9b820 {
extern char* DAT_145a6b0d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool NonDialogSubCategory_GetBlockSpeedChange()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[13](value1);
    }
    return false;
}
}   // namespace f4m_140c9b820

// @f4 0x140c9b930
// `anonymous namespace'::NonDialogSubCategory::GetCategoryFrequency   tesaudio.cpp:234
namespace f4m_140c9b940 {
extern char* DAT_145a6b0d8;
extern float DAT_142c48d60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetCategoryFrequency()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[4](value1);
    }
    float value2 = DAT_142c48d60;
    return value2;
}
}   // namespace f4m_140c9b940

// @f4 0x140c9b950
// `anonymous namespace'::NonDialogSubCategory::GetCategoryVolume   tesaudio.cpp:233
namespace f4m_140c9b960 {
extern char* DAT_145a6b0d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetCategoryVolume()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[2](value1);
    }
    return 0.0f;
}
}   // namespace f4m_140c9b960

// @f4 0x140c9b970
// `anonymous namespace'::NonDialogSubCategory::GetDebugID   tesaudio.cpp:328
namespace f4m_140c9b980 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* NonDialogSubCategory_GetDebugID(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140c9b980

// @f4 0x140c9bac0
// `anonymous namespace'::NonDialogSubCategory::GetMinFrequencyMult   tesaudio.cpp:235
namespace f4m_140c9bad0 {
extern char* DAT_145a6b0d8;
extern float DAT_142c5442c;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float NonDialogSubCategory_GetMinFrequencyMult()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[12](value1);
    }
    float value2 = DAT_142c5442c;
    return value2;
}
}   // namespace f4m_140c9bad0

// @f4 0x140c9bea0
// `anonymous namespace'::NonDialogSubCategory::GetSkipOPMOverrides   tesaudio.cpp:237
namespace f4m_140c9beb0 {
extern char* DAT_145a6b0d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool NonDialogSubCategory_GetSkipOPMOverrides()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[14](value1);
    }
    return false;
}
}   // namespace f4m_140c9beb0

// @f4 0x140c9c370
// TESAudio::DuckingMgmt::InstancedIni::InitSettingHandler   tesaudio.cpp:2438
namespace f4m_140c9c380 {
void DuckingMgmt_InstancedIni_RegisterII(char*, char*);
void SettingHandlerMap_InstallSettingHandler(char*, char*);
extern char DuckingMgmt_InstancedIni_HandleINIChange[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DuckingMgmt_InstancedIni_InitSettingHandler(char* arg0)
{
    DuckingMgmt_InstancedIni_RegisterII((arg0 + 0x8), arg0);
    SettingHandlerMap_InstallSettingHandler((arg0 + 0x8), DuckingMgmt_InstancedIni_HandleINIChange);
}
}   // namespace f4m_140c9c380

// @f4 0x140c9c640
// `anonymous namespace'::NonDialogSubCategory::Matches   tesaudio.cpp:228
namespace f4m_140c9c650 {
struct Callback
{
    virtual void unknown000();
    virtual bool unknown008();
};

extern Callback* DAT_145a6b0d8;

bool NonDialogSubCategory_Matches(const void* first, const void* second)
{
    if (second != first)
    {
        Callback* callback = DAT_145a6b0d8;
        if (callback != NULL && callback->unknown008())
            return true;
        return false;
    }
    return true;
}
}   // namespace f4m_140c9c650

// @f4 0x140c9fb90
// `anonymous namespace'::NonDialogSubCategory::SetCategoryFrequency   tesaudio.cpp:240
namespace f4m_140c9fba0 {
// Does nothing (an empty override or callback).
void NonDialogSubCategory_SetCategoryFrequency()
{
}
}   // namespace f4m_140c9fba0

// @f4 0x140c9fba0
// `anonymous namespace'::NonDialogSubCategory::SetCategoryMute   tesaudio.cpp:264
namespace f4m_140c9fbb0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NonDialogSubCategory_SetCategoryMute(char* arg0, uint8_t arg1, uint8_t arg2)
{
    if (arg2 != 0) {
        *reinterpret_cast<uint8_t*>((arg0 + 0x1E)) = arg1;
        return;
    }
    *reinterpret_cast<uint8_t*>((arg0 + 0x1F)) = arg1;
}
}   // namespace f4m_140c9fbb0

// @f4 0x140c9fbb0
// `anonymous namespace'::NonDialogSubCategory::SetCategoryPaused   tesaudio.cpp:246
namespace f4m_140c9fbc0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NonDialogSubCategory_SetCategoryPaused(char* arg0, uint8_t arg1, uint8_t arg2)
{
    if (arg2 != 0) {
        *reinterpret_cast<uint8_t*>((arg0 + 0x1C)) = arg1;
        return;
    }
    *reinterpret_cast<uint8_t*>((arg0 + 0x1D)) = arg1;
}
}   // namespace f4m_140c9fbc0

// @f4 0x140c9fbc0
// `anonymous namespace'::NonDialogSubCategory::SetCategoryVolume   tesaudio.cpp:239
namespace f4m_140c9fbd0 {
// Does nothing (an empty override or callback).
void NonDialogSubCategory_SetCategoryVolume()
{
}
}   // namespace f4m_140c9fbd0

// @f4 0x140c9fbd0
// TESAudio::VoiceCategoryMgmt::DuckingModeManager::SetCooldownMS   tesaudio.cpp:2133
namespace f4m_140c9fbe0 {
// The state the setter stores into.
struct UnkState_140c9fbe0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
};

void VoiceCategoryMgmt_DuckingModeManager_SetCooldownMS(UnkState_140c9fbe0 *state, int32_t value)
{
    state->unk08 = value;
}
}   // namespace f4m_140c9fbe0

// @f4 0x140ca0300
// TESAudio::DuckingMgmt::AttenInstancedIni::UpdateCachedVal   tesaudio.cpp:2461
namespace f4m_140ca0310 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	float f8;
};

struct Object
{
	char pad00[0x20];
	unsigned short u20;
};

unsigned short BSAudioUtil_ClampAttenDecibels(float);

void DuckingMgmt_AttenInstancedIni_UpdateCachedVal(Object* apThis, Arg1* apArg1)
{
	float v0 = apArg1->f8 * -1.0f;
	unsigned short r0 = BSAudioUtil_ClampAttenDecibels(v0);
	unsigned __int64 v1 = r0;
	apThis->u20 = (unsigned short)v1;
}
}   // namespace f4m_140ca0310

// @f4 0x142a99b10
// `anonymous namespace'::`dynamic initializer for 'bRegionSoundsEnabled''   tesaudio.cpp:70
namespace f4m_142a99b20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting DAT_143787cc0;   // INISetting "bRegionSoundsEnabled:Audio"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bRegionSoundsEnabled();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegionSoundsEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bRegionSoundsEnabled:Audio" (the key of the setting at DAT_143787cc0)
void InitINISetting_bRegionSoundsEnabled_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&DAT_143787cc0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bRegionSoundsEnabled);
}
}   // namespace f4m_142a99b20

// @f4 0x142a99b70
// `anonymous namespace'::`dynamic initializer for 'fASFadeInTime''   tesaudio.cpp:79
namespace f4m_142a99b80 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143787d38;
void SettingDestructor_fASFadeInTime_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fASFadeInTime:Audio"
void InitINISetting_fASFadeInTime_Audio()
{
    INISettingCollection::Register(&DAT_143787d38, 1.5f);
    atexit_f(SettingDestructor_fASFadeInTime_Audio);
}
}   // namespace f4m_142a99b80

// @f4 0x142a9a1d0
// `anonymous namespace'::`dynamic initializer for 'fRegionLoopFadeInTime''   tesaudio.cpp:87
namespace f4m_142a9a1e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143787d98;
void SettingDestructor_fRegionLoopFadeInTime_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fRegionLoopFadeInTime:Audio"
void InitINISetting_fRegionLoopFadeInTime_Audio()
{
    INISettingCollection::Register(&DAT_143787d98, 6.0f);
    atexit_f(SettingDestructor_fRegionLoopFadeInTime_Audio);
}
}   // namespace f4m_142a9a1e0

// @f4 0x142a9a240
// `anonymous namespace'::`dynamic initializer for 'fRegionLoopFadeOutTime''   tesaudio.cpp:88
namespace f4m_142a9a250 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143787db0;
void SettingDestructor_fRegionLoopFadeOutTime_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fRegionLoopFadeOutTime:Audio"
void InitINISetting_fRegionLoopFadeOutTime_Audio()
{
    INISettingCollection::Register(&DAT_143787db0, 8.0f);
    atexit_f(SettingDestructor_fRegionLoopFadeOutTime_Audio);
}
}   // namespace f4m_142a9a250

// @f4 0x142a9a540
// TESAudio::`anonymous namespace'::`dynamic initializer for 'fSnapshotTransitionSecsQuick''   tesaudio.cpp:1816
namespace f4m_142a9a550 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_143787ff8;
void SettingDestructor_fSnapshotTransitionSecsQuick_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fSnapshotTransitionSecsQuick:Audio"
void InitINISetting_fSnapshotTransitionSecsQuick_Audio()
{
    INISettingCollection::Register(&DAT_143787ff8, 0.125f);
    atexit_f(SettingDestructor_fSnapshotTransitionSecsQuick_Audio);
}
}   // namespace f4m_142a9a550

// @f4 0x142a9a5b0
// TESAudio::VoiceCategoryMgmt::`dynamic initializer for 'fVoiceCategoryChangeFadeSecs''   tesaudio.cpp:2171
namespace f4m_142a9a5c0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs;
void SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio();
int atexit_f(void (*apFunc)());

// src: STRING "fVoiceCategoryChangeFadeSecs:Audio"
void InitINISetting_fVoiceCategoryChangeFadeSecs_Audio()
{
    INISettingCollection::Register(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs, 1.0f);
    atexit_f(SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio);
}
}   // namespace f4m_142a9a5c0

// @f4 0x142a9a630
// `anonymous namespace'::`dynamic initializer for 'uAudioThreadSleepTimeGameMode''   tesaudio.cpp:102
namespace f4m_142a9a640 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting DAT_143787e40;   // INISetting "uAudioThreadSleepTimeGameMode:Audio"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_uAudioThreadSleepTimeGameMode();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uAudioThreadSleepTimeGameMode:Audio": registers it with the INISettingCollection.
// src: STRING "uAudioThreadSleepTimeGameMode:Audio" (the key of the setting at DAT_143787e40)
void InitINISetting_uAudioThreadSleepTimeGameMode_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&DAT_143787e40);
    etMemContextS = uiSaved;
    atexit_f(destroy_uAudioThreadSleepTimeGameMode);
}
}   // namespace f4m_142a9a640

// @f4 0x142a9a690
// `anonymous namespace'::`dynamic initializer for 'uAudioThreadSleepTimeMenuMode''   tesaudio.cpp:101
namespace f4m_142a9a6a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting DAT_143787e28;   // INISetting "uAudioThreadSleepTimeMenuMode:Audio"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_uAudioThreadSleepTimeMenuMode();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uAudioThreadSleepTimeMenuMode:Audio": registers it with the INISettingCollection.
// src: STRING "uAudioThreadSleepTimeMenuMode:Audio" (the key of the setting at DAT_143787e28)
void InitINISetting_uAudioThreadSleepTimeMenuMode_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&DAT_143787e28);
    etMemContextS = uiSaved;
    atexit_f(destroy_uAudioThreadSleepTimeMenuMode);
}
}   // namespace f4m_142a9a6a0

// @f4 0x142a9a6f0
// `anonymous namespace'::`dynamic initializer for 'uRegionSoundsAllowedPerUpdate''   tesaudio.cpp:76
namespace f4m_142a9a700 {
// Static initializer: with the thread's context value temporarily set to 99, registers the descriptor at
// DAT_143787d20 with the registry singleton, then queues its exit-time teardown.

extern __declspec(thread) int32_t etMemContextS;

struct Registry
{
	virtual void Unk00();
	virtual void Register(const void* a_descriptor);
};

extern Registry* SettingT_pCollection_2;

struct Descriptor
{
	uint64_t unk00;  // 00
};

extern Descriptor DAT_143787d20;

void SettingT_InitCollection_2();
void destroy_uRegionSoundsAllowedPerUpdate();
int atexit_f(void (*a_func)());

void init_uRegionSoundsAllowedPerUpdate()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&DAT_143787d20);
	etMemContextS = saved;
	atexit_f(destroy_uRegionSoundsAllowedPerUpdate);
}
}   // namespace f4m_142a9a700

// @f4 0x142a9a750
// `anonymous namespace'::`dynamic initializer for 'uWeaponSoundOverlapFadeMSecs''   tesaudio.cpp:91
namespace f4m_142a9a760 {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting DAT_143787dc8;
extern IniSettingCollection* SettingT_pCollection_2;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_InitCollection_2();
void destroy_uWeaponSoundOverlapFadeMSecs();
void atexit_f(void (*cleanup)());

void init_uWeaponSoundOverlapFadeMSecs()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&DAT_143787dc8);
    *context = previous;
    return atexit_f(destroy_uWeaponSoundOverlapFadeMSecs);
}
}   // namespace f4m_142a9a760

// @f4 0x142bd6a60
// `anonymous namespace'::`dynamic atexit destructor for 'bRegionSoundsEnabled''
namespace f4m_142bd6a70 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "bRegionSoundsEnabled:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787cc0;

void SettingDestructor_bRegionSoundsEnabled_Audio()
{
    DAT_143787cc0 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787cc0);

    Setting_dtor(&DAT_143787cc0);
}
}   // namespace f4m_142bd6a70

// @f4 0x142bd6aa0
// `anonymous namespace'::`dynamic atexit destructor for 'fASFadeInTime''
namespace f4m_142bd6ab0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fASFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d38;

void SettingDestructor_fASFadeInTime_Audio()
{
    DAT_143787d38 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787d38);

    Setting_dtor(&DAT_143787d38);
}
}   // namespace f4m_142bd6ab0

// @f4 0x142bd6ae0
// `anonymous namespace'::`dynamic atexit destructor for 'fASFadeOutTime''
namespace f4m_142bd6af0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fASFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d50;

void SettingDestructor_fASFadeOutTime_Audio()
{
    DAT_143787d50 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787d50);

    Setting_dtor(&DAT_143787d50);
}
}   // namespace f4m_142bd6af0

// @f4 0x142bd6b20
// `anonymous namespace'::`dynamic atexit destructor for 'fASWeatherFadeInSecs''
namespace f4m_142bd6b30 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fASWeatherFadeInSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d80;

void SettingDestructor_fASWeatherFadeInSecs_Audio()
{
    DAT_143787d80 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787d80);

    Setting_dtor(&DAT_143787d80);
}
}   // namespace f4m_142bd6b30

// @f4 0x142bd6b60
// `anonymous namespace'::`dynamic atexit destructor for 'fASWeatherFadeOutSecs''
namespace f4m_142bd6b70 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fASWeatherFadeOutSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d68;

void SettingDestructor_fASWeatherFadeOutSecs_Audio()
{
    DAT_143787d68 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787d68);

    Setting_dtor(&DAT_143787d68);
}
}   // namespace f4m_142bd6b70

// @f4 0x142bd6ba0
// TESAudio::`dynamic atexit destructor for 'fAudioMasterVolume''
namespace f4m_142bd6bb0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fAudioMasterVolume:AudioMenu" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_fAudioMasterVolume;

void SettingDestructor_fAudioMasterVolume_AudioMenu()
{
    TESAudio_fAudioMasterVolume = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESAudio_fAudioMasterVolume);

    Setting_dtor(&TESAudio_fAudioMasterVolume);
}
}   // namespace f4m_142bd6bb0

// @f4 0x142bd6be0
// TESAudio::VoiceCategoryMgmt::`dynamic atexit destructor for 'fDialogueDuckingCooldownSecs''
namespace f4m_142bd6bf0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fDialogueDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs;

void SettingDestructor_fDialogueDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs);
}
}   // namespace f4m_142bd6bf0

// @f4 0x142bd6c20
// TESAudio::VoiceCategoryMgmt::`dynamic atexit destructor for 'fInterestingDuckingCooldownSecs''
namespace f4m_142bd6c30 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fInterestingDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs;

void SettingDestructor_fInterestingDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);
}
}   // namespace f4m_142bd6c30

// @f4 0x142bd6c60
// TESAudio::VoiceCategoryMgmt::`dynamic atexit destructor for 'fInterestingHighlightRadius''
namespace f4m_142bd6c70 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fInterestingHighlightRadius:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius;

void SettingDestructor_fInterestingHighlightRadius_Audio()
{
    TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);
}
}   // namespace f4m_142bd6c70

// @f4 0x142bd6ca0
// `anonymous namespace'::`dynamic atexit destructor for 'fMenuModeFadeInTime''
namespace f4m_142bd6cb0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fMenuModeFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787e10;

void SettingDestructor_fMenuModeFadeInTime_Audio()
{
    DAT_143787e10 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787e10);

    Setting_dtor(&DAT_143787e10);
}
}   // namespace f4m_142bd6cb0

// @f4 0x142bd6ce0
// `anonymous namespace'::`dynamic atexit destructor for 'fMenuModeFadeOutTime''
namespace f4m_142bd6cf0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fMenuModeFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787df8;

void SettingDestructor_fMenuModeFadeOutTime_Audio()
{
    DAT_143787df8 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787df8);

    Setting_dtor(&DAT_143787df8);
}
}   // namespace f4m_142bd6cf0

// @f4 0x142bd6d20
// TESAudio::VoiceCategoryMgmt::`dynamic atexit destructor for 'fNearbyDuckingCooldownSecs''
namespace f4m_142bd6d30 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fNearbyDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs;

void SettingDestructor_fNearbyDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);
}
}   // namespace f4m_142bd6d30

// @f4 0x142bd6d60
// TESAudio::VoiceCategoryMgmt::`dynamic atexit destructor for 'fNearbyHighlightRadius''
namespace f4m_142bd6d70 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fNearbyHighlightRadius:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius;

void SettingDestructor_fNearbyHighlightRadius_Audio()
{
    TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);
}
}   // namespace f4m_142bd6d70

// @f4 0x142bd6da0
// TESAudio::DuckingMgmt::`dynamic atexit destructor for 'fNonDialogVoiceDuckingFadeIn''
namespace f4m_142bd6db0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fNonDialogVoiceDuckingFadeIn:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn;

void SettingDestructor_fNonDialogVoiceDuckingFadeIn_Audio()
{
    TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);

    Setting_dtor(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);
}
}   // namespace f4m_142bd6db0

// @f4 0x142bd6de0
// TESAudio::DuckingMgmt::`dynamic atexit destructor for 'fNonDialogVoiceDuckingFadeOut''
namespace f4m_142bd6df0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fNonDialogVoiceDuckingFadeOut:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut;

void SettingDestructor_fNonDialogVoiceDuckingFadeOut_Audio()
{
    TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);

    Setting_dtor(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);
}
}   // namespace f4m_142bd6df0

// @f4 0x142bd6e20
// `anonymous namespace'::`dynamic atexit destructor for 'fRegionLoopFadeInTime''
namespace f4m_142bd6e30 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fRegionLoopFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d98;

void SettingDestructor_fRegionLoopFadeInTime_Audio()
{
    DAT_143787d98 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787d98);

    Setting_dtor(&DAT_143787d98);
}
}   // namespace f4m_142bd6e30

// @f4 0x142bd6e60
// `anonymous namespace'::`dynamic atexit destructor for 'fRegionLoopFadeOutTime''
namespace f4m_142bd6e70 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fRegionLoopFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787db0;

void SettingDestructor_fRegionLoopFadeOutTime_Audio()
{
    DAT_143787db0 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787db0);

    Setting_dtor(&DAT_143787db0);
}
}   // namespace f4m_142bd6e70

// @f4 0x142bd6ea0
// `anonymous namespace'::`dynamic atexit destructor for 'fRegionSoundPlacementBase''
namespace f4m_142bd6eb0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fRegionRandomSoundPlacementBase:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787cd8;

void SettingDestructor_fRegionRandomSoundPlacementBase_Audio()
{
    DAT_143787cd8 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787cd8);

    Setting_dtor(&DAT_143787cd8);
}
}   // namespace f4m_142bd6eb0

// @f4 0x142bd6ee0
// `anonymous namespace'::`dynamic atexit destructor for 'fRegionSoundPlacementRandomOffset''
namespace f4m_142bd6ef0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fRegionSoundPlacementRandomOffset:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787cf0;

void SettingDestructor_fRegionSoundPlacementRandomOffset_Audio()
{
    DAT_143787cf0 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787cf0);

    Setting_dtor(&DAT_143787cf0);
}
}   // namespace f4m_142bd6ef0

// @f4 0x142bd6f20
// `anonymous namespace'::`dynamic atexit destructor for 'fRegionSoundPlacementZOffset''
namespace f4m_142bd6f30 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fRegionSoundPlacementZOffset:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d08;

void SettingDestructor_fRegionSoundPlacementZOffset_Audio()
{
    DAT_143787d08 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787d08);

    Setting_dtor(&DAT_143787d08);
}
}   // namespace f4m_142bd6f30

// @f4 0x142bd6f60
// `anonymous namespace'::`dynamic atexit destructor for 'fReverbTransitionTime''
namespace f4m_142bd6f70 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fReverbTransitionTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787de0;

void SettingDestructor_fReverbTransitionTime_Audio()
{
    DAT_143787de0 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787de0);

    Setting_dtor(&DAT_143787de0);
}
}   // namespace f4m_142bd6f70

// @f4 0x142bd6fa0
// TESAudio::`anonymous namespace'::`dynamic atexit destructor for 'fSnapshotTransitionSecsDefault''
namespace f4m_142bd6fb0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fSnapshotTransitionSecsDefault:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787fe0;

void SettingDestructor_fSnapshotTransitionSecsDefault_Audio()
{
    DAT_143787fe0 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787fe0);

    Setting_dtor(&DAT_143787fe0);
}
}   // namespace f4m_142bd6fb0

// @f4 0x142bd6fe0
// TESAudio::`anonymous namespace'::`dynamic atexit destructor for 'fSnapshotTransitionSecsQuick''
namespace f4m_142bd6ff0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fSnapshotTransitionSecsQuick:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787ff8;

void SettingDestructor_fSnapshotTransitionSecsQuick_Audio()
{
    DAT_143787ff8 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787ff8);

    Setting_dtor(&DAT_143787ff8);
}
}   // namespace f4m_142bd6ff0

// @f4 0x142bd7020
// TESAudio::VoiceCategoryMgmt::`dynamic atexit destructor for 'fVoiceCategoryChangeFadeSecs''
namespace f4m_142bd7030 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fVoiceCategoryChangeFadeSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs;

void SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs);
}
}   // namespace f4m_142bd7030

// @f4 0x142bd7080
// `anonymous namespace'::`dynamic atexit destructor for 'uAudioThreadSleepTimeGameMode''
namespace f4m_142bd7090 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uAudioThreadSleepTimeGameMode:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787e40;

void SettingDestructor_uAudioThreadSleepTimeGameMode_Audio()
{
    DAT_143787e40 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787e40);

    Setting_dtor(&DAT_143787e40);
}
}   // namespace f4m_142bd7090

// @f4 0x142bd70c0
// `anonymous namespace'::`dynamic atexit destructor for 'uAudioThreadSleepTimeMenuMode''
namespace f4m_142bd70d0 {
struct IniSetting
{
    const void* const* dispatch;
};

struct IniSettingCollection;

struct IniSettingCollectionDispatch
{
    void (*otherMethods[2])();
    void (*remove)(IniSettingCollection* collection, IniSetting* setting);
};

struct IniSettingCollection
{
    const IniSettingCollectionDispatch* dispatch;
};

extern const void* const DAT_142c4a930[];
extern IniSetting DAT_143787e28;
extern IniSettingCollection* SettingT_pCollection_2;

void SettingT_InitCollection_2();
void Setting_dtor(IniSetting* setting);

void destroy_uAudioThreadSleepTimeMenuMode()
{
    DAT_143787e28.dispatch = DAT_142c4a930;
    SettingT_InitCollection_2();
    IniSettingCollection* collection = SettingT_pCollection_2;
    collection->dispatch->remove(collection, &DAT_143787e28);
    Setting_dtor(&DAT_143787e28);
}
}   // namespace f4m_142bd70d0

// @f4 0x142bd7100
// `anonymous namespace'::`dynamic atexit destructor for 'uRegionSoundsAllowedPerUpdate''
namespace f4m_142bd7110 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uRegionSoundsAllowedPerUpdate:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787d20;

void SettingDestructor_uRegionSoundsAllowedPerUpdate_Audio()
{
    DAT_143787d20 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787d20);

    Setting_dtor(&DAT_143787d20);
}
}   // namespace f4m_142bd7110

// @f4 0x142bd7140
// `anonymous namespace'::`dynamic atexit destructor for 'uWeaponSoundOverlapFadeMSecs''
namespace f4m_142bd7150 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "uWeaponSoundOverlapFadeMSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143787dc8;

void SettingDestructor_uWeaponSoundOverlapFadeMSecs_Audio()
{
    DAT_143787dc8 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_143787dc8);

    Setting_dtor(&DAT_143787dc8);
}
}   // namespace f4m_142bd7150
