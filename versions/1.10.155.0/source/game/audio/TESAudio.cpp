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

// @f4 0x140c8bde0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c8bdf0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8bdf0

// @f4 0x140c8be30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c8be40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c8be40

// @f4 0x140c8c180
// TESAudio::CategorizeVoice   tesaudio.cpp:2216
namespace f4m_140c8c190 {
// Builds a named entry for a form and adds it to the global entry list.

struct TESForm {
    void* vtable;      // 00
    void* unk08;
    uint32_t unk10;
    uint32_t formID;   // 14
    uint16_t unk18;
    uint8_t formType;  // 1A
};

struct Actor : TESForm {
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    uint32_t actorFlags;  // 440
};

struct NameSource {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* name;  // 30
};

struct NameBuffer {
    const char* text;  // 00
};

// A ref-counted list entry (count at +0).
struct ListEntry {
    long refCount;
};

extern TESForm* TESObjectREFR_pPlayerRefr;
extern uint8_t TESAudio_DuckingMgmt_DuckingLock;
extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;
extern const char DAT_143787e80[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern BSSpinLock TESAudio_VoiceCategoryMgmt_SpeechLock;
extern BSTArrayHeapAllocator TESAudio_VoiceCategoryMgmt_SpeakingA;
extern BSTArrayBase DAT_145a6b3f8;

NameSource* BGSAudio_QPlayerVoiceSoundCategory();
NameSource* BGSAudio_QDialogVoiceSoundCategory();
void BSSoundHandle_SetSoundCategory(NameBuffer* dst, const void* src, uint32_t maxLength);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(int mode, bool flag);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
ListEntry* VoiceCategoryMgmt_SpeechEntry_ctor(void* mem, TESForm* form, const char* name, void* arg3, void* arg4, void* arg5);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

void TESAudio_CategorizeVoice(TESForm* form, NameBuffer* name, void* arg3, void* arg4, void* arg5)
{
    if (form == TESObjectREFR_pPlayerRefr) {
        NameSource* source = BGSAudio_QPlayerVoiceSoundCategory();
        BSSoundHandle_SetSoundCategory(name, source ? &source->name : 0, 1000);
        BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
        if (TESAudio_DuckingMgmt_DialogueMenuDuckingQueued) {
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = false;
            TESAudio_DuckingMgmt_AddRemoveCategoryDucking(2, true);
        }
        BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
    } else {
        Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
        if (actor && (bool)((actor->actorFlags >> 3) & 1)) {
            NameSource* source = BGSAudio_QDialogVoiceSoundCategory();
            BSSoundHandle_SetSoundCategory(name, source ? &source->name : 0, 1000);
        } else {
            BSSoundHandle_SetSoundCategory(name, DAT_143787e80, 1000);
        }
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    ListEntry* entry;
    if (mem) {
        entry = VoiceCategoryMgmt_SpeechEntry_ctor(mem, form, name->text, arg3, arg4, arg5);
        if (entry)
            _InterlockedIncrement(&entry->refCount);
    } else {
        entry = 0;
    }
    BSSpinLock_Lock(&TESAudio_VoiceCategoryMgmt_SpeechLock, 0);
    {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
    uint32_t index = DAT_145a6b3f8.AddUninitialized(functor, TESAudio_VoiceCategoryMgmt_SpeakingA.capacity, 8);
    if (index != 0xffffffff) {
        ListEntry** slot = static_cast<ListEntry**>(TESAudio_VoiceCategoryMgmt_SpeakingA.data) + index;
        if (slot) {
            *slot = entry;
            if (entry)
                _InterlockedIncrement(&entry->refCount);
        }
    }
    }
    TESAudio_VoiceCategoryMgmt_SpeechLock.Unlock();
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
    }
}
}   // namespace f4m_140c8c190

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

// @f4 0x140c8cfe0
// TESAudio::SoundDistanceTest   tesaudio.cpp:1051
namespace f4m_140c8cff0 {
// addr: 0x140c8cff0
// src: PC_PDB_2019 0x140c8cff0
// src: public symbol name, PC_PDB_2019 0x140c8cff0

struct __declspec(align(16)) NiPoint3_140c8cff0
{
    float x;
    float y;
    float z;
};

struct BGSSoundDescriptorForm_140c8cff0;

struct TESObjectREFR_140c8cff0
{
    uint8_t aucForm[0xd0];
    NiPoint3_140c8cff0 location;
};

extern TESObjectREFR_140c8cff0* TESObjectREFR_pPlayerRefr;

bool BGSSoundDescriptorForm_GetIsLoop(BGSSoundDescriptorForm_140c8cff0 const& arSound, TESObjectREFR_140c8cff0 const& arRef);
bool TESObjectREFR_IsCellAttached(TESObjectREFR_140c8cff0 const& arRef);
void* BSAudioManager_QInstance();
NiPoint3_140c8cff0* BSAudioManager_GetListenerPosition(void* apAudioManager);
float BGSSoundDescriptorForm_GetMaxAudibleDistance(BGSSoundDescriptorForm_140c8cff0 const* apSound);

bool TESAudio_SoundDistanceTest(BGSSoundDescriptorForm_140c8cff0 const& arSound, TESObjectREFR_140c8cff0 const& arRef,
                   NiPoint3_140c8cff0 const* apOverrideLoc)
{
    if (&arRef == TESObjectREFR_pPlayerRefr || BGSSoundDescriptorForm_GetIsLoop(arSound, arRef))
        return true;

    if (TESObjectREFR_IsCellAttached(arRef))
    {
        const NiPoint3_140c8cff0& rSourceLoc = apOverrideLoc ? *apOverrideLoc : arRef.location;
        NiPoint3_140c8cff0 soundLoc;
        soundLoc.x = rSourceLoc.x;
        soundLoc.y = rSourceLoc.y;
        soundLoc.z = rSourceLoc.z;
        NiPoint3_140c8cff0 const& rListen = *BSAudioManager_GetListenerPosition(BSAudioManager_QInstance());
        NiPoint3_140c8cff0 listenLoc;
        listenLoc.x = rListen.x;
        listenLoc.y = rListen.y;
        listenLoc.z = rListen.z;
        float fDistance = BGSSoundDescriptorForm_GetMaxAudibleDistance(&arSound);

        __m128 vOffset = _mm_sub_ps(_mm_load_ps(&soundLoc.x), _mm_load_ps(&listenLoc.x));
        __m128 vAbsOffset = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), vOffset), vOffset);

        return (_mm_movemask_ps(_mm_cmple_ps(vAbsOffset, _mm_set1_ps(fDistance))) & 7) == 7 ? true : false;
    }

    return false;
}
}   // namespace f4m_140c8cff0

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

// @f4 0x140c8d110
// TESAudio::HandleParentedSoundMarkers   tesaudio.cpp:1352
namespace f4m_140c8d120 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : raw(aRhs.raw) {}
    bool operator==(const BSPointerHandle& aRhs) const { return raw.iHandle == aRhs.raw.iHandle; }
    bool operator!=(const BSPointerHandle& aRhs) const { return raw.iHandle != aRhs.raw.iHandle; }

    Handle raw;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSPointerHandle<TESObjectREFR> GetAcousticParent() const;
};

namespace TESAudio {
    bool HandleParentedSoundMarkers(TESObjectREFR& arMarkerRef, bool aAttach);
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;   // the null handle
extern BSPointerHandle<TESObjectREFR> DAT_145a6b10c;   // hCurrentSpaceRef
extern BSSpinLock DAT_145a6b110;                       // SpaceLock

void RegisterAcousticChildMarker_f(BSPointerHandle<TESObjectREFR> aSpaceHndl, BSPointerHandle<TESObjectREFR> aMarkerHndl);   // RegisterAcousticChildMarker
void UnregisterAcousticChildMarker_f(BSPointerHandle<TESObjectREFR> aSpaceHndl, BSPointerHandle<TESObjectREFR> aMarkerHndl);   // UnregisterAcousticChildMarker

// src: PC_PDB_2019 0x140c8d120
bool TESAudio::HandleParentedSoundMarkers(TESObjectREFR& arMarkerRef, bool aAttach)
{
    bool bResult = false;
    BSPointerHandle<TESObjectREFR> spaceHndl = arMarkerRef.GetAcousticParent();
    if (spaceHndl != BSUntypedPointerHandle_hNull) {
        if (aAttach) {
            RegisterAcousticChildMarker_f(spaceHndl, arMarkerRef.GetHandle());
            BSAutoLock<BSSpinLock> lock(DAT_145a6b110);
            bResult = spaceHndl != DAT_145a6b10c;
        } else {
            UnregisterAcousticChildMarker_f(spaceHndl, arMarkerRef.GetHandle());
        }
    }
    return bResult;
}
}   // namespace f4m_140c8d120

// @f4 0x140c8d1f0
// TESAudio::LockAcousticSpace   tesaudio.cpp:1378
namespace f4m_140c8d200 {
void BSSpinLock_Lock(void* lock, const char* id);

extern unsigned char DAT_145a6b061;
extern int DAT_145a6b110;
extern long DAT_145a6b114;

void TESAudio_LockAcousticSpace(uint8_t value)
{
    BSSpinLock_Lock(&DAT_145a6b110, 0);
    DAT_145a6b061 = value;
    int count = DAT_145a6b114;
    int remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a6b110 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a6b114, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_145a6b114);
    }
}
}   // namespace f4m_140c8d200

// @f4 0x140c8d250
// TESAudio::SetAcousticSpace   tesaudio.cpp:1386
namespace f4m_140c8d260 {
extern "C" {
    void BSSoundHandle_Stop(void* p);
    void BSSoundHandle_Release(void* p, bool b);
    uint16_t BSAudioUtil_ClampFadeTimeSeconds(float f);
    void BSSoundHandle_FadeOutAndRelease(void* p, uint16_t v);
    void* BSAudioManager_QInstance();
    void BSAudioManager_ApplyReverbType(void* a, int b, void* c, uint32_t d);
    void BSAudioManager_GetSoundHandle(void* a, void* b, void* c, float d, int e, uint64_t f);
    void BSSoundHandle_FadeInPlay(void* p, uint16_t v);
    char* BGSAudio_QWeatherSoundCategory();
    void BSSoundCategoryHandle_ctor(void* dst, void* src);
    void BSSoundCategoryHandle_FadeTo(void* a, int b, uint16_t c, uint16_t d);

    extern BSSpinLock DAT_145a6b110;
    extern void* DAT_145a6b0b0;
    extern uint8_t DAT_143787e58[];
    extern float DAT_143787d58;
    extern float DAT_143787de8;
    extern float DAT_143787d40;
    extern void* DAT_145a6b0c0;
    extern uint16_t DAT_145a6b0a0;
    extern uint16_t DAT_145a6b0a4;
    struct Mgr898 {
        uint64_t unk[0x3c]; // 0x1e0
        uint32_t val_1e0;
    };
    extern Mgr898* DAT_1458d0898;
}

struct Obj {
    uint64_t unk00[13]; // 0x68
    uint8_t* ptr_68;    // +0x68
    uint64_t unk70;
    uint8_t* ptr_78;    // +0x78
    uint16_t val_80;    // +0x80
};

void fn_140c8d260(Obj* self) {
    BSAutoLock<BSSpinLock> guard(DAT_145a6b110);
    if (DAT_145a6b0b0 == self) {
        return;
    }
    if (DAT_1458d0898->val_1e0 > 0) {
        BSSoundHandle_Stop(DAT_143787e58);
        BSSoundHandle_Release(DAT_143787e58, true);
    } else {
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(DAT_143787d58);
        BSSoundHandle_FadeOutAndRelease(DAT_143787e58, v);
    }
    uint8_t* ptr78 = self->ptr_78;
    if (ptr78 && !DAT_145a6b0c0) {
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(DAT_143787de8);
        BSAudioManager_ApplyReverbType(BSAudioManager_QInstance(), 0, ptr78 + 0x20, v);
    }
    if (self->ptr_68) {
        BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), DAT_143787e58, self->ptr_68 + 0x20, 0.0f, 0x82, 0);
        uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(DAT_143787d40);
        BSSoundHandle_FadeInPlay(DAT_143787e58, v);
    }
    char* p = BGSAudio_QWeatherSoundCategory();
    if (p) {
        uint64_t tmp;
        BSSoundCategoryHandle_ctor(&tmp, p + 0x30);
        uint16_t a = self->val_80;
        uint16_t b = (a == 0) ? DAT_145a6b0a4 : DAT_145a6b0a0;
        BSSoundCategoryHandle_FadeTo(&tmp, 0, a, b);
    }
    DAT_145a6b0b0 = self;
}
}   // namespace f4m_140c8d260

// @f4 0x140c8d3e0
// TESAudio::ClearAcousticSpace   tesaudio.cpp:1421
namespace f4m_140c8d3f0 {
class BSIReverbType {};
class BSISoundCategory {};
struct BSSoundHandle {
    uint8_t opaque;
};
struct BGSReverbParameters { uint8_t pad00[0x20]; BSIReverbType reverbType; };
struct UIPanel { uint8_t unk00[0x1e0]; uint32_t itemCount; };

extern void BSSoundHandle_Stop(void*);
extern bool BSSoundHandle_Release(void*, bool);
extern bool BSSoundHandle_FadeOutAndRelease(void*, unsigned short);
extern unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);
extern void BSAudioManager_ApplyReverbType(void*, uint32_t, const BSIReverbType*, uint32_t);
extern void BSSoundCategoryHandle_ctor(void*, void*);
extern void BSSoundCategoryHandle_FadeTo(void*, uint32_t, uint32_t, uint32_t);

extern BSSpinLock DAT_145a6b110;
extern bool DAT_145a6b061;
extern void* DAT_145a6b0b0;
extern unsigned short DAT_145a6b0a4;
extern uint32_t DAT_145a6b10c;
extern uint32_t BSUntypedPointerHandle_hNull;
extern const float DAT_143787d58;
extern const float DAT_143787de8;
extern BSSoundHandle DAT_143787e58;
extern UIPanel* DAT_1458d0898;
extern BGSReverbParameters* DAT_145a6b0c0;
extern "C" void* BGSAudio_QDefaultReverb();
extern "C" void* BSAudioManager_QInstance();
extern "C" void* BGSAudio_QWeatherSoundCategory();
extern "C" void UpdateAcousticChildMarkers(uint32_t*, bool);

// src: PC_PDB_2019 0x140c8d3f0
void TESAudio_ClearAcousticSpace(void* apSpace)
{
    unsigned int zero = 0;
    DAT_145a6b110.Lock();
    if (!DAT_145a6b061) {
        void* current = DAT_145a6b0b0;
        if (current && (!apSpace || apSpace == current)) {
            UIPanel* panel = DAT_1458d0898;
            if (panel && panel->itemCount > zero) {
                BSSoundHandle_Stop(&DAT_143787e58);
                BSSoundHandle_Release(&DAT_143787e58, true);
            } else {
                unsigned short fade = BSAudioUtil_ClampFadeTimeSeconds(DAT_143787d58);
                BSSoundHandle_FadeOutAndRelease(&DAT_143787e58, fade);
            }
            BGSReverbParameters* reverb = DAT_145a6b0c0;
            if (!reverb) reverb = (BGSReverbParameters*)BGSAudio_QDefaultReverb();
            if (reverb) {
                const BSIReverbType* type = reverb ? &reverb->reverbType : 0;
                unsigned short fade = BSAudioUtil_ClampFadeTimeSeconds(DAT_143787de8);
                void* manager = BSAudioManager_QInstance();
                BSAudioManager_ApplyReverbType(manager, 0, type, fade);
            }
            void* category = BGSAudio_QWeatherSoundCategory();
            if (category) {
                uint64_t handle;
                BSSoundCategoryHandle_ctor(&handle, (char*)category + 0x30);
                BSSoundCategoryHandle_FadeTo(&handle, false, 0, DAT_145a6b0a4);
            }
            uint32_t local = DAT_145a6b10c;
            DAT_145a6b0b0 = (void*)zero;
            UpdateAcousticChildMarkers(&local, false);
            DAT_145a6b10c = BSUntypedPointerHandle_hNull;
        }
    }
    DAT_145a6b110.Unlock();
}
}   // namespace f4m_140c8d3f0

// @f4 0x140c8d560
// TESAudio::QCurrentAcousticSpace   tesaudio.cpp:1456
namespace f4m_140c8d570 {
extern long DAT_145a6b110;
extern long DAT_145a6b114;
extern void* DAT_145a6b0b0;

void BSSpinLock_Lock(long*, int);

void* TESAudio_QCurrentAcousticSpace()
{
    BSSpinLock_Lock(&DAT_145a6b110, 0);
    long count = DAT_145a6b114;
    void* object = DAT_145a6b0b0;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a6b110 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a6b114, remaining, count);
        return object;
    }
    else
    {
        _InterlockedDecrement(&DAT_145a6b114);
        return object;
    }
}
}   // namespace f4m_140c8d570

// @f4 0x140c8d5c0
// TESAudio::QCurrentSpaceIsExterior   tesaudio.cpp:1464
namespace f4m_140c8d5d0 {
extern BSSpinLock DAT_145a6b110;
extern uint32_t DAT_145a6b114;
extern uint8_t* DAT_145a6b0b0;

void BSSpinLock_Lock(BSSpinLock* lock, int flags);

bool TESAudio_QCurrentSpaceIsExterior()
{
    BSSpinLock_Lock(&DAT_145a6b110, 0);

    bool result;
    if (DAT_145a6b0b0 != nullptr && DAT_145a6b0b0[0x82] != 0)
        result = false;
    else
        result = true;

    uint32_t count = DAT_145a6b114;
    uint32_t next = count - 1;
    if (next == 0)
    {
        DAT_145a6b110.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a6b114, next, count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a6b114);
    }

    return result;
}
}   // namespace f4m_140c8d5d0

// @f4 0x140c8d630
// TESAudio::EnterAcousticSpaceBound   tesaudio.cpp:1473
namespace f4m_140c8d640 {
struct Struct140c8d640 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint64_t m_o38;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint64_t m_o60;
    uint64_t m_o68;
    uint64_t m_o70;
    uint64_t m_o78;
    uint64_t m_o80;
    uint64_t m_o88;
    uint64_t m_o90;
    uint64_t m_o98;
    uint64_t m_oa0;
    uint64_t m_oa8;
    uint64_t m_ob0;
    uint64_t m_ob8;
    uint64_t m_oc0;
    uint64_t m_oc8;
    uint64_t m_od0;
    uint64_t m_od8;
    void* m_oe0;
};

extern BSSpinLock DAT_145a6b110;
extern uint32_t DAT_145a6b10c;

void TESObjectREFR_GetHandle(void*, uint32_t*);
void TESAudio_SetAcousticSpace(void*);
void UpdateAcousticChildMarkers(uint32_t*, uint8_t);

void TESAudio_EnterAcousticSpaceBound(Struct140c8d640* arg1) {
    DAT_145a6b110.Lock(0);
    uint32_t val;
    TESObjectREFR_GetHandle(arg1, &val);
    if (DAT_145a6b10c != val && arg1->m_oe0) {
        TESAudio_SetAcousticSpace(arg1->m_oe0);
        DAT_145a6b10c = val;
        uint32_t copy = val;
        UpdateAcousticChildMarkers(&copy, 1);
    }
    DAT_145a6b110.Unlock();
}
}   // namespace f4m_140c8d640

// @f4 0x140c8d6d0
// TESAudio::ExitAcousticSpaceBound   tesaudio.cpp:1489
namespace f4m_140c8d6e0 {
extern BSSpinLock DAT_145a6b110;
extern uint32_t DAT_145a6b10c;
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint32_t DAT_145a6b114;

void TESObjectREFR_GetHandle(void* object, uint32_t* out);
void TESAudio_ClearAcousticSpace(void* ptr);

struct Owner_140c8d6e0
{
    uint8_t unk000[0xe0];
    void* target;
};

void TESAudio_ExitAcousticSpaceBound(Owner_140c8d6e0* owner)
{
    uint32_t out;
    TESObjectREFR_GetHandle(owner, &out);

    DAT_145a6b110.Lock();

    if (DAT_145a6b10c == out)
    {
        void* target = owner->target;
        if (target != 0)
        {
            TESAudio_ClearAcousticSpace(target);
            DAT_145a6b10c = BSUntypedPointerHandle_hNull;
        }
    }

    uint32_t count = DAT_145a6b114;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a6b110.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a6b114, (long)remaining, (long)count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a6b114);
    }
}
}   // namespace f4m_140c8d6e0

// @f4 0x140c8d760
// TESAudio::SetReverbOverride   tesaudio.cpp:1504
namespace f4m_140c8d770 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flag);
extern "C" uint16_t BSAudioUtil_ClampFadeTimeSeconds(float value);
extern "C" void* BSAudioManager_QInstance();
extern "C" void BSAudioManager_ApplyReverbType(void* self, uint32_t a, void* b, uint32_t c);

extern "C" BSSpinLock DAT_145a6b110;
extern "C" void* DAT_145a6b0c0;
extern "C" volatile long DAT_145a6b114;
extern "C" float DAT_143787de8;

extern "C" void TESAudio_SetReverbOverride(void* self)
{
    if (self == nullptr) {
        return;
    }
    BSSpinLock_Lock(&DAT_145a6b110, 0);
    DAT_145a6b0c0 = self;
    uint16_t v = BSAudioUtil_ClampFadeTimeSeconds(DAT_143787de8);
    void* obj = BSAudioManager_QInstance();
    BSAudioManager_ApplyReverbType(obj, 0, reinterpret_cast<uint8_t*>(self) + 0x20, v);
    long old = DAT_145a6b114;
    long val = old - 1;
    if (val == 0) {
        DAT_145a6b110.owningThread = static_cast<uint32_t>(val);
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a6b114, val, old);
    } else {
        _InterlockedDecrement(&DAT_145a6b114);
    }
}
}   // namespace f4m_140c8d770

// @f4 0x140c8d7f0
// TESAudio::ClearReverbOverride   tesaudio.cpp:1515
namespace f4m_140c8d800 {
class TESForm {
public:
    virtual ~TESForm();
    uint64_t formData08;
    uint64_t formData10;
    uint64_t formData18;
};

class BSIReverbType {
public:
    virtual ~BSIReverbType();
};

class BGSReverbParameters : public TESForm, public BSIReverbType {
};

class BGSAcousticSpace {
public:
    uint64_t formHeader00;
    uint64_t formHeader08;
    uint64_t formHeader10;
    uint64_t formHeader18;
    uint64_t formHeader20;
    uint64_t formHeader28;
    uint64_t formHeader30;
    uint64_t formHeader38;
    uint64_t formHeader40;
    uint64_t formHeader48;
    uint64_t formHeader50;
    uint64_t formHeader58;
    uint64_t formHeader60;
    uint64_t formHeader68;
    uint64_t formHeader70;
    BGSReverbParameters* reverbParameters;
};

class BSAudioManager {
public:
    void ApplyReverbType(uint8_t slot, const BSIReverbType* reverbType, uint64_t fadeTimeMs);
};

namespace BSAudioUtil {
uint16_t ClampFadeTimeSeconds(float seconds);
}

extern BSSpinLock DAT_145a6b110;
extern BGSAcousticSpace* DAT_145a6b0b0;
extern BGSReverbParameters* DAT_145a6b0c0;
extern float DAT_143787de8;

BGSReverbParameters* BGSAudio_QDefaultReverb();
BSAudioManager* BSAudioManager_QInstance();

namespace TESAudio {

// src: PC_PDB_2019 0x140c8d800
void ClearReverbOverride() {
    DAT_145a6b110.Lock();
    BGSAcousticSpace* currentSpace = DAT_145a6b0b0;
    DAT_145a6b0c0 = 0;

    BGSReverbParameters* reverb = currentSpace ? currentSpace->reverbParameters : 0;
    if (!reverb) {
        reverb = BGSAudio_QDefaultReverb();
    }
    if (reverb) {
        const BSIReverbType* reverbType = reverb;
        uint16_t fadeTimeMs = BSAudioUtil::ClampFadeTimeSeconds(DAT_143787de8);
        BSAudioManager* audioManager = BSAudioManager_QInstance();
        audioManager->ApplyReverbType(0, reverbType, fadeTimeMs);
    }

    DAT_145a6b110.Unlock();
}

}  // namespace TESAudio
}   // namespace f4m_140c8d800

// @f4 0x140c8d8a0
// TESAudio::QCurrentReverbClass   tesaudio.cpp:1526
namespace f4m_140c8d8b0 {
struct Node {
    uint8_t unk0[0x38];
    uint32_t m_38;
};

struct Holder {
    uint8_t unk0[0x78];
    Node* m_78;
};

extern "C" {
    Node* __fastcall BGSAudio_QDefaultReverb();
    extern BSSpinLock DAT_145a6b110;
    extern Node* DAT_145a6b0c0;
    extern Holder* DAT_145a6b0b0;
}

uint32_t __fastcall TESAudio_QCurrentReverbClass() {
    DAT_145a6b110.Lock();
    Node* p = DAT_145a6b0c0;
    if (!p) {
        Holder* h = DAT_145a6b0b0;
        if (!h || (p = h->m_78) == nullptr) {
            p = BGSAudio_QDefaultReverb();
        }
    }
    uint32_t ret = p ? p->m_38 : 0;
    DAT_145a6b110.Unlock();
    return ret;
}
}   // namespace f4m_140c8d8b0

// @f4 0x140c8d980
// TESAudio::GetReverbDescriptor   tesaudio.cpp:1554
namespace f4m_140c8d990 {
extern "C" uint32_t TESAudio_QCurrentReverbClass(void* self);
extern "C" void* BGSSoundKeywordMapping_GetReverbDescriptor(void* self, uint32_t id);
extern "C" bool TESAudio_QCurrentSpaceIsExterior();

struct Cls_140c8d990 {
    uint8_t unk00[0x88];
    void* unk88;
};

extern "C" bool TESAudio_GetReverbDescriptor(Cls_140c8d990* self, void** out, bool* flag)
{
    bool dil = false;
    uint32_t id = TESAudio_QCurrentReverbClass(self);
    void* rbx = BGSSoundKeywordMapping_GetReverbDescriptor(self, id);
    if (rbx == nullptr) {
        if (TESAudio_QCurrentSpaceIsExterior()) {
            rbx = self->unk88;
            dil = (rbx != nullptr);
        }
    }
    *out = rbx;
    *flag = dil;
    return rbx != nullptr;
}
}   // namespace f4m_140c8d990

// @f4 0x140c8dbb0
// TESAudio::PushCategorySnapshot   tesaudio.cpp:1863
namespace f4m_140c8dbc0 {
// The smallest value accepted for the weight.  src: reasoned name
extern "C" const float DAT_143788000;

// The derived and base vtables of the allocator functor.
// src: RTTI (BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>)
extern "C" char DAT_142c4a948[];
extern "C" char DAT_142c496c8[];

// The global lock's acquire side.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);

// Runs the post-append step for the new element.  src: traced callee
extern "C" void BSTBinaryHeap_MoveUp(BSTArrayHeapAllocator* allocator, uint32_t index);

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor {
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// One stored element: the owner pointer and its weight.  src: reasoned name
struct WeightedEntry {
    void* owner;    // 0x00
    float value;    // 0x08
    uint32_t pad;   // 0x0c
};

// The lock-guarded global array of weighted entries.  src: reasoned name
struct WeightedList {
    BSSpinLock lock;                  // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08
    BSTArrayBase base;                // 0x18
};

extern "C" WeightedList DAT_145a6b3c0;

// Appends the owner with its clamped weight under the global lock.
// src: reasoned name
void WeightedList_Add(void* owner, float value)
{
    float clamped = value > DAT_143788000 ? value : DAT_143788000;

    BSSpinLock_Lock(&DAT_145a6b3c0.lock, 0);

    uint32_t capacity = DAT_145a6b3c0.allocator.capacity;

    WeightedEntry entry;
    entry.owner = owner;
    entry.value = clamped;

    StackFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &DAT_145a6b3c0.allocator;

    uint32_t index = DAT_145a6b3c0.base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(WeightedEntry));
    functor.vtable = DAT_142c496c8;

    if (index != 0xFFFFFFFF) {
        WeightedEntry* element = (WeightedEntry*)
            ((char*)DAT_145a6b3c0.allocator.data + (uint64_t)index * sizeof(WeightedEntry));
        if (element != NULL)
            *element = entry;

        BSTBinaryHeap_MoveUp(&DAT_145a6b3c0.allocator, index);
    }

    DAT_145a6b3c0.lock.Unlock();
}
}   // namespace f4m_140c8dbc0

// @f4 0x140c8dda0
// TESAudio::QActiveCategorySnapshot   tesaudio.cpp:1979
namespace f4m_140c8ddb0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
extern "C" BSSpinLock DAT_145a6b3c0;
extern "C" volatile long DAT_145a6b3c4;
extern "C" void* DAT_145a6b080;

extern "C" void* TESAudio_QActiveCategorySnapshot()
{
    BSSpinLock_Lock(&DAT_145a6b3c0, 0);
    long count = DAT_145a6b3c4;
    void* result = DAT_145a6b080;
    long next = count - 1;
    if (next == 0) {
        DAT_145a6b3c0.owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145a6b3c4, next, count);
    } else {
        _InterlockedDecrement(&DAT_145a6b3c4);
    }
    return result;
}
}   // namespace f4m_140c8ddb0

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

// @f4 0x140c8def0
// TESAudio::UpdateCategoryDucking   tesaudio.cpp:2719
namespace f4m_140c8df00 {
// src: PC_PDB_2019 0x140c8df00 — TESAudio::UpdateCategoryDucking

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int length, unsigned int seed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BGSScene {
    char m_pad[0x28];
public:
    uint32_t m_flags;
};

class PlayerCharacter {
public:
    const BGSScene* QHoloTapeScene() const;
};

namespace TESAudio {
    enum CategoryDuckingType { kDucking = 1 };
    namespace DuckingMgmt {
        void AddRemoveCategoryDucking(CategoryDuckingType type, bool add);
    }
}

extern "C" {
    __declspec(dllimport) uint64_t GetTickCount64(void);

    extern uint64_t uiLastUpdate_f;                       // uiLastUpdate
    extern BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;                // audio read/write lock
    extern BSSimpleList<uint32_t>* DAT_1437881b8;        // bucket array
    extern uint32_t DAT_14378819c;                       // bucket count
    extern BSSimpleList<uint32_t>* DAT_1437881a8;        // chain terminator
    extern PlayerCharacter* pPlayer_f;               // player character
}

namespace TESAudio {

void UpdateCategoryDucking() // src: PC_PDB_2019 0x140c8df00
{
    const uint64_t now = GetTickCount64();
    if (now - uiLastUpdate_f <= 500)
        return;
    uiLastUpdate_f = now;

    TESAudio_DuckingMgmt_DuckingLock.LockForRead();

    bool bDuckingOn;
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, 1, 0);

        BSSimpleList<uint32_t>* found = nullptr;
        BSSimpleList<uint32_t>* buckets = DAT_1437881b8;
        if (buckets) {
            BSSimpleList<uint32_t>* node = buckets + (crc & (DAT_14378819c - 1));
            if (node && node->m_pkNext) {
                BSSimpleList<uint32_t>* end = DAT_1437881a8;
                do {
                    if (node->m_item == 1) {
                        found = node;
                        break;
                    }
                    node = node->m_pkNext;
                } while (node && node != end);
            }
        }
        bDuckingOn = found != nullptr;
    }

    TESAudio_DuckingMgmt_DuckingLock.UnlockRead();

    PlayerCharacter* player = pPlayer_f;
    bool holo = false;
    if (player) {
        const BGSScene* scene = player->QHoloTapeScene();
        if (scene && (uint8_t)(scene->m_flags & 1) && !(uint8_t)((scene->m_flags >> 2) & 1))
            holo = true;
    }

    if (holo) {
        if (!bDuckingOn)
            DuckingMgmt::AddRemoveCategoryDucking(kDucking, true);
    } else if (bDuckingOn) {
        DuckingMgmt::AddRemoveCategoryDucking(kDucking, false);
    }
}

} // namespace TESAudio
}   // namespace f4m_140c8df00

// @f4 0x140c8e000
// TESAudio::GetActiveDuckingTypes   tesaudio.cpp:2745
namespace f4m_140c8e010 {
struct SoundDebugString {
    char* text;
    unsigned short length;
    unsigned short capacity;

    const char* c_str() const { return text ? text : ""; }
};

struct SoundDebugLine {
    char storage[128];
    SoundDebugString string;
};

struct VoiceStateEntry {
    unsigned key;
    VoiceStateEntry* next;
};

extern unsigned DAT_14378819c;
extern VoiceStateEntry* DAT_1437881a8;
extern VoiceStateEntry* DAT_1437881b8;
extern BSSpinLock TESAudio_DuckingMgmt_DuckingLock;
extern unsigned short DAT_143787e96;
extern unsigned short DAT_143787e76;

extern void BSCRC32_GenerateCRC(unsigned*, unsigned, unsigned);
extern void BSReadWriteLock_LockForRead(BSSpinLock*);
extern void BSReadWriteLock_UnlockRead(BSSpinLock*);
extern void BSStringT_Set(SoundDebugString*, const char*, unsigned);
extern void BSStringT_op_add(SoundDebugString*, const char*);
extern void BSStringT_SPrintF(SoundDebugLine*, const char*, ...);

struct AudioCategoryInterface {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual unsigned short getAttenuation(unsigned);
};

struct AudioCategory {
    unsigned char form[0x30];
    AudioCategoryInterface category;
};

extern AudioCategory* BGSAudio_QFadeFXDuringDialogueSoundCategory();
extern AudioCategory* BGSAudio_QHolotapeSoundCategory();

template<unsigned key>
static bool hasVoiceState()
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    if (DAT_1437881b8) {
        VoiceStateEntry* entry = &DAT_1437881b8[hash & (DAT_14378819c - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key)
                    return true;
                entry = entry->next;
            } while (entry && entry != DAT_1437881a8);
        }
    }
    return false;
}

SoundDebugString TESAudio_GetActiveDuckingTypes()
{
    SoundDebugString result;
    result.text = 0;
    result.length = result.capacity = 0;
    BSStringT_Set(&result, "", 0);

    bool dialogue = false;
    bool interrupt = false;
    bool highlighted = false;
    bool holotape = false;
    BSReadWriteLock_LockForRead(&TESAudio_DuckingMgmt_DuckingLock);
    if (hasVoiceState<2>() || hasVoiceState<3>() || hasVoiceState<4>())
        dialogue = true;
    if (hasVoiceState<5>())
        interrupt = true;
    if (hasVoiceState<6>())
        highlighted = true;
    if (hasVoiceState<0>() || hasVoiceState<1>())
        holotape = true;
    BSReadWriteLock_UnlockRead(&TESAudio_DuckingMgmt_DuckingLock);

    BSStringT_op_add(&result, dialogue ? "Dia " : "--- ");
    BSStringT_op_add(&result, interrupt ? "Int " : "--- ");
    BSStringT_op_add(&result, highlighted ? "HiLi " : "--- ");
    BSStringT_op_add(&result, holotape ? "Holo " : "--- ");
    BSStringT_op_add(&result, "\n");

    AudioCategory* music = BGSAudio_QFadeFXDuringDialogueSoundCategory();
    int musicLevel = music ? music->category.getAttenuation(3) : 0;
    AudioCategory* tape = BGSAudio_QHolotapeSoundCategory();
    int tapeLevel = tape ? tape->category.getAttenuation(3) : 0;
    unsigned normalLevel = DAT_143787e96;
    unsigned highlightedLevel = DAT_143787e76;
    if (normalLevel > 10000u)
        normalLevel = 10000;
    if (highlightedLevel > 10000u)
        highlightedLevel = 10000;

    SoundDebugLine line;
    line.string.text = 0;
    line.string.length = line.string.capacity = 0;
    BSStringT_SPrintF(&line, "BGFX/Mus\t-%0.1f\n", musicLevel * 0.01f);
    BSStringT_op_add(&result, line.string.c_str());
    BSStringT_SPrintF(&line, "Holotape\t\t-%0.1f\n", tapeLevel * 0.01f);
    BSStringT_op_add(&result, line.string.c_str());
    BSStringT_SPrintF(&line, "NHLVoices\t-%0.1f\n", static_cast<unsigned short>(normalLevel) * 0.01f);
    BSStringT_op_add(&result, line.string.c_str());
    BSStringT_SPrintF(&line, "HLVoices\t\t-%0.1f\n", static_cast<unsigned short>(highlightedLevel) * 0.01f);
    BSStringT_op_add(&result, line.string.c_str());
    return result;
}
}   // namespace f4m_140c8e010

// @f4 0x140c8e720
// TESAudio::UnregisterRepeaterRef   tesaudio.cpp:2871
namespace f4m_140c8e730 {
class TESBoundObject {
public:
    enum FormType { kSoundMarker = 0x12 };

    uint8_t formData[0x1a];
    uint8_t formType;
};

struct OBJ_REFR {
    float angle[3];
    float position[3];
    void* parent;
    TESBoundObject* objectReference;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    uint8_t referenceData[0xc0];
    OBJ_REFR data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

namespace TESAudio {
namespace {
class RepeaterData;
}
}

struct RepeaterEntry {
    ObjectRefHandle key;
    TESAudio::RepeaterData* value;
    RepeaterEntry* next;
};

extern "C" unsigned DAT_1437881cc;
extern "C" unsigned DAT_1437881d0;
extern "C" RepeaterEntry* DAT_1437881d8;
extern "C" RepeaterEntry* DAT_1437881e8;
extern "C" void BSTScatterTableEntry_dtor(RepeaterEntry* entry);

namespace TESAudio {
// src: PC_PDB_2019 0x140c8e730
void UnregisterRepeaterRef(TESObjectREFR& arMarkerRef)
{
    if (arMarkerRef.data.objectReference && arMarkerRef.data.objectReference->formType == TESBoundObject::kSoundMarker) {
        const ObjectRefHandle markerHndl = arMarkerRef.GetHandle();
        unsigned hash;
        BSCRC32::GenerateCRC(hash, markerHndl.value, 0);
        RepeaterEntry* table = DAT_1437881e8;
        if (table) {
            RepeaterEntry* entry = table + (hash & (DAT_1437881cc - 1));
            if (entry->next) {
                RepeaterEntry* previous = nullptr;
                do {
                    if (entry->key.value == markerHndl.value) {
                        RepeaterEntry* next = entry->next;
                        if (next == DAT_1437881d8) {
                            if (previous)
                                previous->next = DAT_1437881d8;
                            BSTScatterTableEntry_dtor(entry);
                        } else {
                            BSTScatterTableEntry_dtor(entry);
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                        }
                        ++DAT_1437881d0;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_1437881d8);
            }
        }
    }
}
}
}   // namespace f4m_140c8e730

// @f4 0x140c8e820
// TESAudio::UpdateRepeaterRefs   tesaudio.cpp:2882
namespace f4m_140c8e830 {
struct Player_140c8e830
{
    char pad00[0x2a];
    bool flag2a;                      // 0x2a
    char pad2b[0x1d0 - 0x2b];
    bool flag1d0;                     // 0x1d0
};

struct Manager_140c8e830;

extern Player_140c8e830* appMain;
extern Manager_140c8e830* DAT_1458d0898;
extern float DAT_145b5b6d0;
extern char DAT_1437881c8;

void* InterfaceStrings_QPipboyMenu();
bool UI_GetMenuOpen(Manager_140c8e830* self, void* arg);

struct FloatRef_140c8e830
{
    float* value;
};

void BSTScatterTableBase_ConditionalRemoveImpl(void* target, FloatRef_140c8e830* ref);

static bool IsAvailable()
{
    Manager_140c8e830* manager = DAT_1458d0898;
    return UI_GetMenuOpen(manager, InterfaceStrings_QPipboyMenu());
}
static bool IsActive()
{
    Player_140c8e830* player = appMain;
    if (!player->flag2a && (!player->flag1d0 || IsAvailable()))
        return true;
    return false;
}
void TESAudio_UpdateRepeaterRefs()
{
    bool active = IsActive();
    float amount = DAT_145b5b6d0;
    if (active && amount > 0.0f)
    {
        FloatRef_140c8e830 ref;
        ref.value = &amount;
        BSTScatterTableBase_ConditionalRemoveImpl(&DAT_1437881c8, &ref);
    }
}
}   // namespace f4m_140c8e830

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

// @f4 0x140c8e900
// TESAudio::GetNoActivationSound   tesaudio.cpp:1610
namespace f4m_140c8e910 {
// Returns the cached object (DAT_145a6b0c8), fetching it on first use from +0x5c0 of the object BSTSingletonImplicit_QInstance
// returns and registering its member at +0x20 with the manager from BSAudioManager_QInstance (BSAudioManager_PrecacheDescriptor). Real names
// unknown.

struct Cached140c8e910
{
    char unk00[0x20];
    char registered[0x10];   // 20
};

struct Source140c8e910
{
    char unk000[0x5c0];
    Cached140c8e910* cached;   // 5c0
};

struct Manager140c8e910;

extern Cached140c8e910* DAT_145a6b0c8;
Source140c8e910* BSTSingletonImplicit_QInstance();
Manager140c8e910* BSAudioManager_QInstance();
void BSAudioManager_PrecacheDescriptor(Manager140c8e910* manager, void* entry, float delay, uint32_t flags, void* context);

Cached140c8e910* GetCached140c8e910()
{
    if (!DAT_145a6b0c8) {
        DAT_145a6b0c8 = BSTSingletonImplicit_QInstance()->cached;
        if (DAT_145a6b0c8)
            BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), DAT_145a6b0c8->registered, 0.0f, 0x10, 0);
    }
    return DAT_145a6b0c8;
}
}   // namespace f4m_140c8e910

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

// @f4 0x140c8ea20
// TESAudio::LoadGame   tesaudio.cpp:1654
namespace f4m_140c8ea30 {
extern "C" {
    extern uint8_t DAT_143787ea0;
    extern uint8_t DAT_1436e0428;
    extern uint8_t DAT_1436cb140;
    extern void* DAT_1459da110;
    extern void* DAT_145a6b0c8;

    void BSSoundHandle_Stop(void* allocator);
    void BSSoundHandle_Release(void* allocator, bool flag);
    void BGSLoadGameBuffer_LoadFormID(void* reader, uint32_t* value);
    void* TESForm_GetFormByNumericID(uint32_t formID);
    void* RTDynamicCast(void* object, int add, void* sourceType, void* targetType, int flags);
    void TESAudio_ScriptedMusicState_LoadGame(void* target, void* reader);
    void* BSTSingletonImplicit_QInstance_2();
    void BGSPlayerMusicChanger_LoadGame(void* value, void* reader);
    void TESAudio_SnapshotLoadGame(void* reader);
    int BGSAcousticSpaceListener_LoadGame(void* reader);
}

inline void* ReadForm_140c8ea30(void* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

extern "C" int TESAudio_LoadGame(void* reader)
{
    BSSoundHandle_Stop(&DAT_143787ea0);
    BSSoundHandle_Release(&DAT_143787ea0, true);

    void* form = ReadForm_140c8ea30(reader);
    void* castResult = RTDynamicCast(form, 0, &DAT_1436cb140, &DAT_1436e0428, 0);

    void* target = DAT_1459da110;
    DAT_145a6b0c8 = castResult;
    TESAudio_ScriptedMusicState_LoadGame(target, reader);

    void* value = BSTSingletonImplicit_QInstance_2();
    BGSPlayerMusicChanger_LoadGame(value, reader);

    TESAudio_SnapshotLoadGame(reader);
    return BGSAcousticSpaceListener_LoadGame(reader);
}
}   // namespace f4m_140c8ea30

// @f4 0x140c8ead0
// TESAudio::Revert   tesaudio.cpp:1668
namespace f4m_140c8eae0 {
struct EntryC8EAE0 {
    uint64_t m00;
    void* ptr;
    uint64_t flag;
};

struct Obj5A6B3C8 {
    void* ptr;
    uint64_t m08;
    uint32_t m10;
};

extern "C" {
    void BSSoundHandle_FadeOutAndRelease(void* p, uint32_t a2);
    void MemoryManager_UpdateInitState(void* a1, uint32_t* a2);
    void MemoryManager_Deallocate(void* a1, void* p, uint64_t a3);
    void TESAudio_ScriptedMusicState_Revert(void* p);
    void* BSTSingletonImplicit_QInstance_2();
    void BGSPlayerMusicChanger_Revert(void* p);
    void BSTArrayHeapAllocator_Deallocate(Obj5A6B3C8* p);
    void RevertAcousticChildMarkers_f();
    void BGSAcousticSpaceListener_ClearStack();
    void TESAudio_ClearAcousticSpace(uint32_t a1);
    void RefrAudioUtils_RevertRefrLoopingSounds();
    void BGSAnimSoundStateManager_Revert();
    void BGSAddonNodeSoundHandleExtra_RevertLoopingSounds();
    extern EntryC8EAE0* DAT_143787cb8;
    extern uint32_t DAT_143787c9c;
    extern uint32_t DAT_143787ca0;
    extern uint32_t DAT_143787ca4;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_1459da110;
    extern BSSpinLock DAT_145a6b3c0;
    extern Obj5A6B3C8 DAT_145a6b3c8;
    extern uint32_t BSUntypedPointerHandle_hNull;
    extern uint32_t DAT_145a6b10c;
}

void Match_140c8eae0() {
    EntryC8EAE0* arr = DAT_143787cb8;
    if (arr) {
        uint32_t n = DAT_143787c9c;
        if (n != 0) {
            EntryC8EAE0* e = arr;
            do {
                --n;
                if (e->flag != 0) {
                    void* p = e->ptr;
                    if (p) {
                        BSSoundHandle_FadeOutAndRelease(p, 300);
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(DAT_1438cc980, p, 0);
                    }
                    e->flag = 0;
                }
                ++e;
            } while (n != 0);
        }
    } else {
        DAT_143787c9c = 0;
    }
    DAT_143787ca0 = DAT_143787c9c;
    DAT_143787ca4 = DAT_143787c9c;
    TESAudio_ScriptedMusicState_Revert(DAT_1459da110);
    BGSPlayerMusicChanger_Revert(BSTSingletonImplicit_QInstance_2());
    DAT_145a6b3c0.Lock();
    if (DAT_145a6b3c8.ptr != 0) {
        BSTArrayHeapAllocator_Deallocate(&DAT_145a6b3c8);
        DAT_145a6b3c8.m10 = 0;
    }
    DAT_145a6b3c0.Unlock();
    RevertAcousticChildMarkers_f();
    BGSAcousticSpaceListener_ClearStack();
    DAT_145a6b10c = BSUntypedPointerHandle_hNull;
    TESAudio_ClearAcousticSpace(0);
    RefrAudioUtils_RevertRefrLoopingSounds();
    BGSAnimSoundStateManager_Revert();
    BGSAddonNodeSoundHandleExtra_RevertLoopingSounds();
}
}   // namespace f4m_140c8eae0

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

// @f4 0x140c8ec40
// TESAudio::ApplyAllCategoryPrefSettings   tesaudio.cpp:1007
namespace f4m_140c8ec50 {
class BGSSoundCategory;

struct FormArrayIterator
{
    BGSSoundCategory** pCurrent;

    FormArrayIterator() : pCurrent(0) {}
    FormArrayIterator(BGSSoundCategory** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FormArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    FormArrayIterator& operator++() { ++pCurrent; return *this; }
    BGSSoundCategory*& operator*() const { return *pCurrent; }
};

struct FormPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    FormArrayIterator begin()
    {
        return FormArrayIterator(size == 0 ? 0 : static_cast<BGSSoundCategory**>(data));
    }

    FormArrayIterator end()
    {
        return FormArrayIterator(size == 0 ? 0 : static_cast<BGSSoundCategory**>(data) + size);
    }
};

struct TESDataHandler
{
    uint64_t uiHandlerState[12];
    void* pObjectList;
    FormPointerArray pFormArrayA[159];
};

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual bool Matches(const BSISoundCategory* apOther, bool abRecursive) const;
    virtual float GetCategoryVolume() const;
    virtual void SetCategoryVolume(float afVolume);
};

class TESFullName : public BaseFormComponent
{
public:
    void* pFullName;
};

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    void LoadVolumeFromSettings(float afVolume);

    bool IsInMenu() const { return ((uiAppFlags >> 1) & 1) != 0; }
    bool IsDeletedForm() const { return ((iFormFlags >> 5) & 1) != 0; }
    float GetDefaultMenuVolume() const { return static_cast<float>(usDefaultMenuValue) * (1.0f / 65535.0f); }

    BGSSoundCategory* pParentCategory;
    BGSSoundCategory* pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    uint32_t uiAppFlags;
    uint16_t usAttenuation[6];
    uint16_t usStateFlags;
    uint16_t usStaticMult;
    uint16_t usDefaultMenuValue;
};

struct AudioPrefSetting
{
    SettingT<INIPrefSettingCollection> uIDSetting;
    SettingT<INIPrefSettingCollection> fValueSetting;
};

extern TESDataHandler* DAT_1458cf080;

bool GetSliderSettingFor_f(uint32_t auiFormID, AudioPrefSetting*& arpSetting);

namespace TESAudio
{
    // src: PC_PDB_2019 0x140c8ec50
    void ApplyAllCategoryPrefSettings()
    {
        TESDataHandler* pHandler = DAT_1458cf080;
        if (!pHandler)
        {
            return;
        }

        FormPointerArray& rCategories = pHandler->pFormArrayA[134];
        for (BGSSoundCategory* pCategory : rCategories)
        {
            if (pCategory && !pCategory->IsDeletedForm() && pCategory->IsInMenu())
            {
                AudioPrefSetting* pSetting = 0;
                if (!GetSliderSettingFor_f(pCategory->iFormID, pSetting))
                {
                    pCategory->SetCategoryVolume(pCategory->GetDefaultMenuVolume());
                }
                else if (pSetting)
                {
                    pCategory->LoadVolumeFromSettings(pSetting->fValueSetting.uValue.f);
                }
            }
        }
    }
}
}   // namespace f4m_140c8ec50

// @f4 0x140c8ed40
// TESAudio::QRadioCategoryPaused   tesaudio.cpp:976
namespace f4m_140c8ed50 {
extern uint32_t DAT_145a6b070;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TESAudio_QRadioCategoryPaused()
{
    uint32_t value1 = DAT_145a6b070;
    bool value2 = value1 > 0;
    return value2;
}
}   // namespace f4m_140c8ed50

// @f4 0x140c8ee60
// TESAudio::ScriptedMusicState::ScriptedMusicState   tesaudio.cpp:1686
namespace f4m_140c8ee70 {
extern void* DAT_1459da110;
extern const void* const DAT_142d33eb8[];

extern "C" void BSTArrayBase_ctor(void* a_array);

namespace TESAudio
{
class ScriptedMusicState
{
public:
	ScriptedMusicState();

	void* m_vtable;
	unsigned int m_header;
	unsigned int m_pad14;
	unsigned int m_pad18;
	unsigned int m_pad1c;
	void* m_array0;
	void* m_array1;
	unsigned int m_arraySize;
	unsigned int m_pad2c;
};
}

// src: PC_PDB_2019 0x140c8ee70
TESAudio::ScriptedMusicState::ScriptedMusicState()
{
	char* self = (char*)this;
	char* instance = self + 8;
	if (instance) {
		DAT_1459da110 = instance - 8;
	} else {
		DAT_1459da110 = 0;
	}
	((void**)self)[0] = (void*)DAT_142d33eb8;
	char* base = self + 0x28;
	*(unsigned int*)(base - 0x18) = 0x80000000;
	BSTArrayBase_ctor(base);
}
}   // namespace f4m_140c8ee70

// @f4 0x140c8ef60
// TESAudio::ScriptedMusicState::ProcessEvent   tesaudio.cpp:1736
namespace f4m_140c8ef70 {
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

struct TESLoadGameEvent { };

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apEventSource);
};

class BGSMusicType
{
public:
    char pad00[0x20];
    char musicEvent[1];     // 0x20
};

struct BSMusicEvent
{
    const void* pMusicType;     // 0x00
    int iFlags;                 // 0x08
    const char* pName;          // 0x10

    BSMusicEvent(const void* apType, int aiFlags, const char* apName) : pMusicType(apType), iFlags(aiFlags), pName(apName) {}
    static void ProcessEvent(const BSMusicEvent& arEvent);
};

extern const char DAT_142c4bb83[];

class TESAudio
{
public:
    class ScriptedMusicState : public BSTEventSink<TESLoadGameEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*);

        char pad08[8];                  // BSTSingletonSDM
        unsigned int uiCapacity;        // 0x10 (bit 31: local storage)
        unsigned int pad14;
        union
        {
            BGSMusicType* local[2];
            BGSMusicType** pData;
        };                              // 0x18
        unsigned int uiSize;            // 0x28

        BGSMusicType** begin()
        {
            if (!uiSize)
                return 0;
            return (uiCapacity & 0x80000000) ? local : pData;
        }
        BGSMusicType** end()
        {
            if (!uiSize)
                return 0;
            BGSMusicType** base = (uiCapacity & 0x80000000) ? local : pData;
            return base + uiSize;
        }
    };
};

// src: PC_PDB_2019 0x140c8ef70
BSEventNotifyControl TESAudio::ScriptedMusicState::ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*)
{
    BGSMusicType** it = begin();
    BGSMusicType** last = end();
    for (; it != last; ++it)
    {
        BGSMusicType* pType = *it;
        BSMusicEvent ev(pType ? pType->musicEvent : 0, 0, DAT_142c4bb83);
        BSMusicEvent::ProcessEvent(ev);
    }
    return kContinue;
}
}   // namespace f4m_140c8ef70

// @f4 0x140c8f010
// TESAudio::ScriptedMusicState::Add   tesaudio.cpp:1697
namespace f4m_140c8f020 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;      // top bit: elements are stored locally
    union
    {
        void* heap;
        char local[N];
    };

    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
};

class TESForm
{
public:
    virtual void FormVfunc();
    char pad[0x18];
};

class BSIMusicType
{
public:
    virtual void MusicVfunc();
    char pad[0x18];
};

class BGSMusicType : public TESForm, public BSIMusicType
{
public:
};

struct BSMusicEvent
{
    BSMusicEvent(BSIMusicType* apType, uint32_t aeType, const char* acName) : pMusicType(apType), eType(aeType), cName(acName) {}
    static void ProcessEvent(const BSMusicEvent& arEvent);

    BSIMusicType* pMusicType;
    uint32_t eType;
    const char* cName;
};

extern const char DAT_142c4bb83[];

class BSTEventSink_TESLoadGameEvent
{
public:
    virtual void ProcessEvent();
};

struct SmallArray : public BSTSmallArrayHeapAllocator<16>
{
    BSTArrayBase base;          // 0x18 (0x28 in the owner)

    void push_back(BGSMusicType* const& item)
    {
        uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(this),
                                               capacity & 0x7fffffff, 8);
        if (index != 0xffffffff)
        {
            BGSMusicType** slot = (BGSMusicType**)GetData() + index;
            if (slot)
                *slot = item;
        }
    }
};

namespace TESAudio
{
class ScriptedMusicState : public BSTEventSink_TESLoadGameEvent
{
public:
    void Add(BGSMusicType* apToAdd);

    uint64_t singletonBase;     // 0x08
    SmallArray CurrentTypesA;   // 0x10
};

// src: PC_PDB_2019 0x140c8f020
void ScriptedMusicState::Add(BGSMusicType* apToAdd)
{
    CurrentTypesA.push_back(apToAdd);
    BSMusicEvent::ProcessEvent(BSMusicEvent(apToAdd, 0, DAT_142c4bb83));
}
}
}   // namespace f4m_140c8f020

// @f4 0x140c8f0c0
// TESAudio::ScriptedMusicState::Remove   tesaudio.cpp:1705
namespace f4m_140c8f0d0 {
struct InlineArray_140c8f0d0 {
    uint32_t flags;          
    uint32_t unk04;          
    void* heap;              
    uint64_t unk10;          
    uint32_t count;          
    uint32_t unk1c;          
};

struct Container_140c8f0d0 {
    uint64_t unk00;          
    uint64_t unk08;          
    InlineArray_140c8f0d0 array;  
};

struct RefCounted_140c8f0d0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    BSSpinLock lock;         
};

struct Holder_140c8f0d0 {
    RefCounted_140c8f0d0* ptr;  
    uint32_t count;             
    uint32_t unk0c;             
    void* vtable;               
};

extern "C" uint8_t DAT_142c4bb83;

void EraseOrderedInlineRangeOfItemSize8(uint8_t* data, uint32_t index, uint32_t count);
void BSMusicEvent_ProcessEvent(Holder_140c8f0d0* holder);

void TESAudio_ScriptedMusicState_Remove(Container_140c8f0d0* container, void* item)
{
    InlineArray_140c8f0d0* array = &container->array;
    uint32_t found = UINT32_MAX;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
    {
        void** items;
        if (array->flags & 0x80000000)
            items = reinterpret_cast<void**>(&array->heap);
        else
            items = static_cast<void**>(array->heap);
        if (items[i] == item)
            found = i;
    }

    if (found != UINT32_MAX)
        EraseOrderedInlineRangeOfItemSize8(reinterpret_cast<uint8_t*>(array), found, 1);

    RefCounted_140c8f0d0* ref = 0;
    if (item != 0)
        ref = reinterpret_cast<RefCounted_140c8f0d0*>(static_cast<uint8_t*>(item) + 0x20);

    Holder_140c8f0d0 holder;
    holder.ptr = ref;
    holder.count = 1;
    holder.vtable = &DAT_142c4bb83;
    BSMusicEvent_ProcessEvent(&holder);
}
}   // namespace f4m_140c8f0d0

// @f4 0x140c8f160
// TESAudio::ScriptedMusicState::SaveGame   tesaudio.cpp:1713
namespace f4m_140c8f170 {
// addr: 0x140c8f170
// src: reasoned name, PC_PDB_2019 0x140c8f170, scripted music state save

class TESForm;
class BGSMusicType;

class BGSSaveGameBuffer_140c8f170;

// BGSSaveGameBuffer::SaveVariableSizedValue
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer_140c8f170* apBuffer, unsigned int auiValue);
// BGSSaveGameBuffer::SaveFormID
extern "C" void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer_140c8f170* apBuffer, const TESForm* apForm, unsigned int auiFlags);

template <class T, unsigned int N>
struct BSTSmallArray_140c8f170
{
    unsigned int uiCapacity;    // +0x00, high bit set when using local storage
    union
    {
        T* pHeap;
        T aLocal[N];
    };                          // +0x08
    unsigned int uiSize;        // +0x18

    T* GetData() { return (uiCapacity & 0x80000000) ? aLocal : pHeap; }
    T& operator[](unsigned int i) { return GetData()[i]; }
};

template <class ARRAY>
__forceinline void SaveFormArray(BGSSaveGameBuffer_140c8f170* apBuffer, ARRAY* apArray, unsigned int uiCount)
{
    BGSSaveGameBuffer_SaveVariableSizedValue(apBuffer, uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
        BGSSaveGameBuffer_SaveFormID(apBuffer, (const TESForm*)(*apArray)[i], 0);
}

struct ScriptedMusicState_140c8f170
{
    char pad00[0x10];
    BSTSmallArray_140c8f170<BGSMusicType*, 2> Curr;   // +0x10

    void TESAudio_ScriptedMusicState_SaveGame(BGSSaveGameBuffer_140c8f170* apSaveGameBuffer);
};

// Writes the count of current music types, then each form id.
void ScriptedMusicState_140c8f170::TESAudio_ScriptedMusicState_SaveGame(BGSSaveGameBuffer_140c8f170* apSaveGameBuffer)
{
    SaveFormArray(apSaveGameBuffer, &Curr, &Curr ? Curr.uiSize : 0);
}
}   // namespace f4m_140c8f170

// @f4 0x140c8f1f0
// TESAudio::ScriptedMusicState::LoadGame   tesaudio.cpp:1722
namespace f4m_140c8f200 {
// src: PC_PDB_2019 0x140c8f200

class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
};

class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSMusicType : public TESForm
{
public:
    uint8_t pad08[0x20];
    uint8_t ucFlags; // +0x28
};

class BGSMusicTypePtrArraySmall16
{
public:
    uint32_t uiAlloc;    // +0x00 (bit 31 = local storage)
    uint32_t pad04;
    union
    {
        BGSMusicType** pHeap;
        BGSMusicType* pLocal[2];
    };                   // +0x08
    BSTArrayBase base;   // +0x18

    bool SetSize(uint32_t auiSize);

    BGSMusicType** Data()
    {
        return (uiAlloc & 0x80000000) ? pLocal : pHeap;
    }

    void Remove(uint32_t auiIndex)
    {
        if (base.size == 1)
        {
            if (Data())
            {
                base.size = 0;
            }
        }
        else
        {
            uint32_t uiMoveCount = base.size - auiIndex - 1;
            base.MoveItems(Data(), auiIndex, auiIndex + 1, uiMoveCount, sizeof(BGSMusicType*));
            --base.size;
        }
    }
};

namespace TESAudio
{
    class ScriptedMusicState
    {
    public:
        uint8_t pad00[0x10];
        BGSMusicTypePtrArraySmall16 CurrentTypesA; // +0x10

        // src: PC_PDB_2019 0x140c8f200
        void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    };
}

// src: PC_PDB_2019 0x140c8f200
void TESAudio::ScriptedMusicState::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    CurrentTypesA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        BGSMusicType*& pSlot = CurrentTypesA.Data()[i];
        uint32_t uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        pSlot = dynamic_cast<BGSMusicType*>(TESForm::GetFormByNumericID(uiFormID));
        if (!pSlot || (pSlot->ucFlags & 1))
        {
            CurrentTypesA.Remove(i);
            --uiCount;
            --i;
        }
    }
}
}   // namespace f4m_140c8f200

// @f4 0x140c8f320
// TESAudio::ScriptedMusicState::Revert   tesaudio.cpp:1746
namespace f4m_140c8f330 {
// src: PC_PDB_2019 0x140c8f330 (TESAudio::ScriptedMusicState::Revert, Game/Audio/TESAudio.cpp)

class BSIMusicType;

class BGSMusicType
{
public:
    unsigned char unk00[0x20];
    BSIMusicType* AsMusicType() { return reinterpret_cast<BSIMusicType*>(unk00 + 0x20); }
};

extern const char DAT_142c4bb83[];

struct BSMusicEvent
{
    enum MUSIC_MESSAGE_TYPE
    {
        MUSIC_TYPE_ADD = 0,
        MUSIC_TYPE_START = 1,
        MUSIC_TYPE_REMOVE = 2
    };

    BSMusicEvent(BSIMusicType* pType, MUSIC_MESSAGE_TYPE eType) : pMusicType(pType), eMsgType(eType), pName(DAT_142c4bb83) {}

    static void ProcessEvent(const BSMusicEvent& kEvent);

    BSIMusicType* pMusicType;
    MUSIC_MESSAGE_TYPE eMsgType;
    const char* pName;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <class T, unsigned N>
class BSTSmallArray
{
public:
    T* GetBuffer() { return kCore.bLocal ? Local : pHeap; }
    T* begin() { return kBase.size == 0 ? 0 : GetBuffer(); }
    T* end() { return kBase.size == 0 ? 0 : GetBuffer() + kBase.size; }
    void clear()
    {
        if (GetBuffer())
        {
            kCore.Deallocate();
            kBase.size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore kCore;
    union
    {
        T* pHeap;
        T Local[N];
    };
    BSTArrayBase kBase;
};

namespace TESAudio
{
    class ScriptedMusicState
    {
    public:
        void Revert();

        void* pSinkVtable;
        unsigned char unk08[0x8];
        BSTSmallArray<BGSMusicType*, 2> CurrentTypesA;
    };

    void ScriptedMusicState::Revert()
    {
        for (BGSMusicType** ppType = CurrentTypesA.begin(), **ppEnd = CurrentTypesA.end(); ppType != ppEnd; ++ppType)
        {
            if (*ppType)
                BSMusicEvent::ProcessEvent(BSMusicEvent((*ppType)->AsMusicType(), BSMusicEvent::MUSIC_TYPE_REMOVE));
        }
        CurrentTypesA.clear();
    }
}
}   // namespace f4m_140c8f330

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

// @f4 0x140c8fd70
// <lambda_7d06f4ab7f818c49a45a9da5801d320c>::operator()   tesaudio.cpp:527
namespace f4m_140c8fd80 {
struct _140c8fd80_Form {
    uint8_t pad00[0x10];
    uint32_t flags10;
    uint8_t pad14[0x4c];
    uint32_t flags60;
};

struct _140c8fd80_Entry {
    _140c8fd80_Form* key;
    _140c8fd80_Entry* next;
    __forceinline _140c8fd80_Entry(_140c8fd80_Form* k, _140c8fd80_Entry* n) : key(k), next(n) {}
};

extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void BSTScatterTableBase_Rehash(void* pBase);
extern uint32_t DAT_143787f48;
extern uint32_t DAT_143787f4c;
extern uint32_t DAT_143787f50;
extern uint32_t DAT_143787f54;
extern _140c8fd80_Entry* DAT_143787f58;
extern _140c8fd80_Entry* DAT_143787f68;
}

static __forceinline uint32_t Hash_140c8fd80(_140c8fd80_Form* k) {
    uint32_t uiHash;
    BSCRC32_GenerateCRC_2(&uiHash, (uint64_t)k, 0);
    return uiHash;
}

static __forceinline _140c8fd80_Entry* GetFreeEntry_140c8fd80(_140c8fd80_Entry* pEntries) {
    _140c8fd80_Entry* pSpare = 0;
    if (DAT_143787f50) {
        uint32_t uiMask = DAT_143787f4c - 1;
        do {
            DAT_143787f54 = (DAT_143787f54 - 1) & uiMask;
            _140c8fd80_Entry* pCand = &pEntries[DAT_143787f54];
            if (!pCand->next) {
                pSpare = pCand;
            }
        } while (!pSpare);
        --DAT_143787f50;
    }
    return pSpare;
}

static __forceinline int SetAtIfNotPresent_140c8fd80(_140c8fd80_Entry* pEntries, uint32_t uiHash, _140c8fd80_Form* k) {
    int result = 0;
    if (pEntries) {
        _140c8fd80_Entry* pSlot = &pEntries[(DAT_143787f4c - 1) & uiHash];
        if (!pSlot->next) {
            new (pSlot) _140c8fd80_Entry(k, DAT_143787f58);
            --DAT_143787f50;
            result = 1;
        } else {
            _140c8fd80_Entry* pCur = pSlot;
            bool bFound = false;
            do {
                if (pCur->key == k) {
                    bFound = true;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != DAT_143787f58);
            if (bFound) {
                result = -1;
            } else {
                _140c8fd80_Entry* pSpare = GetFreeEntry_140c8fd80(pEntries);
                if (pSpare) {
                    uint32_t uiHomeHash = Hash_140c8fd80(pSlot->key);
                    _140c8fd80_Entry* pHome = &pEntries[(DAT_143787f4c - 1) & uiHomeHash];
                    if (pSlot == pHome) {
                        new (pSpare) _140c8fd80_Entry(k, pSlot->next);
                        pSlot->next = pSpare;
                    } else {
                        _140c8fd80_Entry* pPrev = pHome;
                        while (pPrev->next != pSlot) {
                            pPrev = pPrev->next;
                        }
                        memcpy_s(pSpare, sizeof(_140c8fd80_Entry), pSlot, sizeof(_140c8fd80_Entry));
                        pPrev->next = pSpare;
                        new (pSlot) _140c8fd80_Entry(k, DAT_143787f58);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}

// Filters a form by flags and inserts matching entries into the global scatter set.
// src: PC_PDB_2019 0x140c8fd80
uint32_t CollectForm_140c8fd80(void* pSelf, _140c8fd80_Form* pForm) {
    (void)pSelf;
    if (!((uint8_t)(pForm->flags10 >> 5) & 1) && ((uint8_t)(pForm->flags60 >> 6) & 1)) {
        uint32_t uiHash = Hash_140c8fd80(pForm);
        while (!SetAtIfNotPresent_140c8fd80(DAT_143787f68, uiHash, pForm)) {
            BSTScatterTableBase_Rehash(&DAT_143787f48);
        }
    }
    return 1;
}
}   // namespace f4m_140c8fd80

// @f4 0x140c8ff30
// <lambda_ea1aad2f5433508492e31ba7e026bcfd>::operator()   tesaudio.cpp:543
namespace f4m_140c8ff40 {
class BSFixedString;

void BSFixedString_ctor(void* string, const BSFixedString& other); // copy constructor
void BSFixedString_dtor(void* string);                             // destructor

struct Manager_140c8ff40;
extern Manager_140c8ff40* DAT_1458d0898;

bool UI_GetMenuOpen(Manager_140c8ff40* manager);

struct Event_140c8ff40
{
    void* name; // 0x00, a BSFixedString
    bool  flag; // 0x08
};

struct Source_140c8ff40;
extern Source_140c8ff40 DAT_143787ea8;

void MenuModeHandler_MenuModeCounterListener_ProcessEvent(Source_140c8ff40* source, Event_140c8ff40* event, void* unk);

struct Sink_140c8ff40
{
    uint32_t lambda_ea1aad2f_op_call(const BSFixedString& name);
};

// Sends a named event with its flag set while the manager allows it; always asks to continue.
uint32_t Sink_140c8ff40::lambda_ea1aad2f_op_call(const BSFixedString& name)
{
    if (UI_GetMenuOpen(DAT_1458d0898))
    {
        Event_140c8ff40 event;
        BSFixedString_ctor(&event.name, name);
        event.flag = true;
        MenuModeHandler_MenuModeCounterListener_ProcessEvent(&DAT_143787ea8, &event, NULL);
        BSFixedString_dtor(&event.name);
    }
    return 1;
}
}   // namespace f4m_140c8ff40

// @f4 0x140c8ff90
// <lambda_ea1aad2f5433508492e31ba7e026bcfd>::<helper_func_cdecl>   tesaudio.cpp:550
namespace f4m_140c8ffa0 {
uint8_t UI_GetMenuOpen(char*, char*);
void BSFixedString_ctor(void*, char*);
void MenuModeHandler_MenuModeCounterListener_ProcessEvent(char*, void*, uint32_t);
void BSFixedString_dtor(void*);
extern char DAT_143787ea8[];
extern char* DAT_1458d0898;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ea1aad2f(char* arg0)
{
    struct Local20 {
        uint64_t f0;
        uint8_t f8;
    };
    Local20 out1;
    char* value1 = DAT_1458d0898;
    uint8_t result2 = UI_GetMenuOpen(value1, arg0);
    if (result2 != 0) {
        BSFixedString_ctor(&out1, arg0);
        out1.f8 = 0x1;
        MenuModeHandler_MenuModeCounterListener_ProcessEvent(DAT_143787ea8, &out1, 0);
        BSFixedString_dtor(&out1);
    }
    return 1;
}
}   // namespace f4m_140c8ffa0

// @f4 0x140c90040
// `anonymous namespace'::MenuModeHandler::IsSFXCategory   tesaudio.cpp:579
namespace f4m_140c90050 {
// src: RTTI (class key)
class BGSSoundCategory;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_2(uint32_t& crc, uint64_t value, uint32_t start);
};

namespace BGSAudio {
// BGSAudio::QPlayerVoiceSoundCategory: the category of the player's voice.  src: modding community (Buffout 4 PDB)
BGSSoundCategory* BGSAudio_QPlayerVoiceSoundCategory();
}

// One slot of the set of sound categories that menus leave alone.  src: reasoned (key, next: 16 bytes)
struct SoundCategoryEntry {
    const BGSSoundCategory* key;
    SoundCategoryEntry* next;
};

// A set of sound categories.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end marker at +0x18,
// the entries at +0x28)
struct SoundCategorySet {
    SoundCategoryEntry* Find(const BGSSoundCategory* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_2(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        SoundCategoryEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                return entry;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }

    bool Contains(const BGSSoundCategory* const& key) const { return Find(key) != 0; }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    SoundCategoryEntry* sentinel;
    uint64_t pad20;
    SoundCategoryEntry* entries;
};

// The sound categories that are not sound effects for the menu mode.  src: reasoned (read below)
extern SoundCategorySet DAT_143787f40;

// `anonymous namespace'::MenuModeHandler::IsSFXCategory: whether a sound category counts as sound effects while a
// menu is open (not the player's voice and not in the excluded set).  src: modding community (Buffout 4 PDB); the
// placeholder name, because a name in an anonymous namespace cannot be written in another file
bool MenuModeHandler_IsSFXCategory(BGSSoundCategory* category)
{
    return category != BGSAudio::BGSAudio_QPlayerVoiceSoundCategory() && !DAT_143787f40.Contains(category);
}
}   // namespace f4m_140c90050

// @f4 0x140c900c0
// `anonymous namespace'::MenuModeHandler::PauseUnpauseSFXCategories   tesaudio.cpp:588
namespace f4m_140c900d0 {
class BSISoundCategory;

extern void* DAT_1458cf080;
extern BSISoundCategory DAT_143787e60;
extern BSISoundCategory DAT_143787e80;

struct SoundCategoryConfig {
    uint64_t unk00[12];
    uint32_t uiFlags;

    bool IsBit3() const { return ((uiFlags >> 3) & 1) != 0; }
    bool IsBit4() const { return ((uiFlags >> 4) & 1) != 0; }
};

struct BSSoundCategoryHandle {
    void* pCategory;

    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeMS);
    void Unpause(bool abUnpause, unsigned short ausFadeMS);
};

struct PauseSFXFunctor {
    unsigned short* pFadeMS;
    bool* pPause;
};

void TESDataHandler_ForEachFormOfType(void* apDataHandler, uint32_t auiFormType, PauseSFXFunctor* apFunctor);
SoundCategoryConfig* BGSAudio_QNonDialogVoiceSoundCategory();

static inline void PauseOrUnpauseCategory(BSISoundCategory* apCategory, bool aPause, unsigned short aFadeMS)
{
    BSSoundCategoryHandle kHandle(apCategory);
    if (aPause) {
        kHandle.Pause(true, aFadeMS);
    } else {
        kHandle.Unpause(true, aFadeMS);
    }
}

namespace {

namespace MenuModeHandler {

// src: PC_PDB_2019 0x140c900d0
void PauseUnpauseSFXCategories(bool aPause, unsigned short aFadeMS)
{
    PauseSFXFunctor kFunctor;
    kFunctor.pFadeMS = &aFadeMS;
    kFunctor.pPause = &aPause;
    TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0x86, &kFunctor);

    SoundCategoryConfig* pConfig = BGSAudio_QNonDialogVoiceSoundCategory();
    if (pConfig) {
        if (pConfig->IsBit3() || pConfig->IsBit4()) {
            unsigned short usFadeMS = pConfig->IsBit3() ? 0 : aFadeMS;
            PauseOrUnpauseCategory(&DAT_143787e60, aPause, usFadeMS);
            PauseOrUnpauseCategory(&DAT_143787e80, aPause, usFadeMS);
        }
    }
}

}
}
}   // namespace f4m_140c900d0

// @f4 0x140c901e0
// <lambda_4fc26ab7d95545bebfcdf7fe2144d538>::operator()   tesaudio.cpp:591
namespace f4m_140c901f0 {
uint8_t PauseUnpauseCategory_f(uint8_t, int64_t, uint8_t, uint16_t);
char MenuModeHandler_IsSFXCategory(int64_t);
inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }
inline bool bit_4(uint32_t f) { return (f >> 4) & 1; }

uint64_t lambda_4fc26ab7_op_call(uint64_t *a1,int64_t a2)
{
    char v1;
    uint8_t v2;
    uint16_t v3;

    if (!bit_5(*(uint32_t *)(a2 + 0x10))) {
        v1 = MenuModeHandler_IsSFXCategory(a2);
        if (v1 != '\0') {
            v2 = *(uint32_t *)(a2 + 0x60) >> 3;
            if (((v2 & 1) != 0) || (bit_4(*(uint32_t *)(a2 + 0x60)))) {
                if ((v2 & 1) != 0) {
                    v3 = 0;
                }
                else {
                    v3 = *(uint16_t *)*a1;
                }
                PauseUnpauseCategory_f(*(uint8_t *)a1[1],a2 + 0x30,1,v3);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c901f0

// @f4 0x140c90270
// <lambda_2eb0e3dc3435dd6334a2dd162ad492b7>::operator()   tesaudio.cpp:631
namespace f4m_140c90280 {
struct SceneOperationHandle {
  uintptr_t value;
};
extern void BSSoundCategoryHandle_ctor(SceneOperationHandle *handle, void *component);
extern void BSSoundCategoryHandle_Pause(SceneOperationHandle *handle, bool enabled,
                          void *context);
extern void BSSoundCategoryHandle_Unpause(SceneOperationHandle *handle, bool enabled,
                          void *context);
// src: reasoned — chooses one of two scene operations from a captured boolean.
uint32_t ApplyCapturedSceneOperation(const bool *enabled, void *object) {
  void *component = object ? static_cast<uint8_t *>(object) + 0x30 : 0;
  bool state = *enabled;
  if (component) {
    SceneOperationHandle handle;
    BSSoundCategoryHandle_ctor(&handle, component);
    if (state)
      BSSoundCategoryHandle_Pause(&handle, true, 0);
    else
      BSSoundCategoryHandle_Unpause(&handle, true, 0);
  }
  return 1;
}
}   // namespace f4m_140c90280

// @f4 0x140c902d0
// `anonymous namespace'::PlayerOPMMgr::InitOPMArray   tesaudio.cpp:679
namespace f4m_140c902e0 {
extern unsigned char DAT_1458cf080[];
extern unsigned char DAT_145a6b118[];
extern unsigned char DAT_145a6b128[];
void TESDataHandler_ForEachFormOfType_2(__int64, int, __int64);
void BSTArrayHeapAllocator_Deallocate(__int64);

void PlayerOPMMgr_InitOPMArray()
{
    if (*(__int64*)DAT_145a6b118 != 0)
    {
        __int64 arrayPtr = (__int64)DAT_145a6b118;
        BSTArrayHeapAllocator_Deallocate(arrayPtr);
        *(int*)DAT_145a6b128 = 0;
    }
    __int64 manager = *(__int64*)DAT_1458cf080;
    __int64 cellAddr;
    {
        __int64 cell;
        cellAddr = (__int64)&cell;
    }
    return TESDataHandler_ForEachFormOfType_2(manager, 135, cellAddr);
}
}   // namespace f4m_140c902e0

// @f4 0x140c90320
// <lambda_4d88665955b24f4419cc9141728c4f9c>::operator()   tesaudio.cpp:682
namespace f4m_140c90330 {
uint64_t BSTArray_Add(uint64_t);

extern unsigned char DAT_145a6b118[];

uint32_t lambda_4d886659_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    if ((static_cast<uint8_t>((value2 >> 4)) & 1) == 0) {
        return 1;
    }
    BSTArray_Add(reinterpret_cast<uintptr_t>(DAT_145a6b118));
    return 1;
}
}   // namespace f4m_140c90330

// @f4 0x140c90360
// <lambda_4d88665955b24f4419cc9141728c4f9c>::<helper_func_cdecl>   tesaudio.cpp:689
namespace f4m_140c90370 {
uint64_t BSTArray_Add(uint64_t, uint64_t);

extern unsigned char DAT_145a6b118[];

uint32_t lambda_4d886659(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if ((static_cast<uint8_t>((value2 >> 4)) & 1) == 0) {
        return 1;
    }
    BSTArray_Add(reinterpret_cast<uintptr_t>(DAT_145a6b118), arg1);
    return 1;
}
}   // namespace f4m_140c90370

// @f4 0x140c903b0
// `anonymous namespace'::PlayerOPMMgr::SetSoundFrequencyMult   tesaudio.cpp:695
namespace f4m_140c903c0 {
struct AudioManager;
struct AudioSource;
struct AudioSourceList
{
    AudioSource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct AudioSourceIterator
{
    AudioSource** cursor;

    explicit AudioSourceIterator(AudioSource** cursor) : cursor(cursor) {}
    AudioSource* Get() const { return *cursor; }
    void Advance() { ++cursor; }
    bool operator!=(const AudioSourceIterator& other) const { return cursor != other.cursor; }
};

extern AudioSourceList DAT_145a6b118;

AudioManager* BSAudioManager_QInstance();
void BSAudioManager_SetOPMFrequencyOverride(AudioManager* manager, AudioSource* source, float value);

void PlayerOPMMgr_SetSoundFrequencyMult(float value)
{
    AudioSource** entries = DAT_145a6b118.entries;
    const uint32_t count = DAT_145a6b118.count;
    AudioSource** end = 0;
    AudioSourceIterator current(count == 0 ? end : entries);
    if (count)
        end = entries + count;
    const AudioSourceIterator finish(end);
    for (; current != finish; current.Advance())
    {
        AudioSource* source = current.Get();
        BSAudioManager_SetOPMFrequencyOverride(BSAudioManager_QInstance(), source, value);
    }
}
}   // namespace f4m_140c903c0

// @f4 0x140c90430
// `anonymous namespace'::GetSliderSettingFor   tesaudio.cpp:787
namespace f4m_140c90440 {
// One entry of the fixed eight-slot table; the id sits at +0x08.
// src: reasoned name
struct TableEntry {
    uint32_t m_hash;     // +0x00
    uint32_t m_pad04;
    uint32_t m_id;       // +0x08
    uint8_t m_pad0c[0x44];
};

// The engine's fixed table.  src: reasoned name
extern "C" TableEntry DAT_145a6b130[];

// Finds the entry for a key, or claims an empty slot for it.  src: reasoned name
bool InsertEntry(int32_t key, TableEntry** out)
{
    bool found = false;
    int32_t result = -1;
    *out = NULL;

    for (uint32_t i = 0; i < 8 && *out == NULL; ++i) {
        uint32_t id = DAT_145a6b130[i].m_id;
        if (result < 0 && id == 0) {
            result = i;
        } else if (id == key) {
            found = true;
            *out = &DAT_145a6b130[i];
        }
    }

    if (*out == NULL && result >= 0) {
        *out = &DAT_145a6b130[result];
        DAT_145a6b130[result].m_id = key;
    }

    return found;
}
}   // namespace f4m_140c90440

// @f4 0x140c904f0
// `anonymous namespace'::ScrubSettings   tesaudio.cpp:819
namespace f4m_140c90500 {
// Validates the eight global slots: any slot whose form is missing, not of type 0x86 or lacks flag bit 1 is reset to
// no form with a scale of 1.0.

struct SlotForm
{
	bool IsFlag1Set() const { return ((flags60 >> 1) & 1) != 0; }

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint16_t unk18;     // 18
	uint8_t formType;   // 1A
	uint8_t unk1B;      // 1B
	uint32_t unk1C;     // 1C
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint32_t flags60;   // 60
};

SlotForm* TESForm_GetFormByNumericID(uint32_t a_formID);  // looks up a form by id

struct GlobalSlot
{
	uint32_t formID;  // 00
	uint32_t unk04;   // 04
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	float scale;      // 18
	uint32_t unk1C;   // 1C
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint64_t unk38;   // 38
	uint64_t unk40;   // 40
	uint64_t unk48;   // 48
};

extern GlobalSlot DAT_145a6b138[8];

void ScrubSettings_f()
{
	GlobalSlot* slot = DAT_145a6b138;
	for (int64_t i = 8; i != 0; --i) {
		SlotForm* form = TESForm_GetFormByNumericID(slot->formID);
		if (!form || form->formType != 0x86 || !form->IsFlag1Set()) {
			slot->formID = 0;
			slot->scale = 1.0f;
		}
		++slot;
	}
}
}   // namespace f4m_140c90500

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

// @f4 0x140c905c0
// <lambda_cb8c165de37f168e5f6f94de515227dd>::operator()   tesaudio.cpp:1011
namespace f4m_140c905d0 {
struct TableEntry
{
    char pad[0x20];
    float weight;           // 0x20
};

struct Notifier_140c905d0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetValue(float value);     // 0x18
};

struct Object_140c905d0
{
    char pad00[0x10];
    uint32_t flags10;                       // 0x10
    int tableKey;                           // 0x14
    char pad18[0x30 - 0x18];
    Notifier_140c905d0 notifier;            // 0x30
    char pad38[0x60 - 0x38];
    uint32_t flags60;                       // 0x60
    char pad64[0x74 - 0x64];
    uint16_t count;                         // 0x74

    bool IsX() const { return ((flags10 >> 5) & 1) == 1; }
    bool IsY() const { return ((flags60 >> 1) & 1) == 1; }
};

extern float DAT_142c92198;

bool InsertEntry(int key, TableEntry** out);
void BGSSoundCategory_LoadVolumeFromSettings(Object_140c905d0* obj, float weight);

int lambda_cb8c165d_op_call(void* unused, Object_140c905d0* obj)
{
    if (obj && !obj->IsX() && obj->IsY())
    {
        TableEntry* entry = 0;
        if (!InsertEntry(obj->tableKey, &entry))
        {
            obj->notifier.SetValue((float)obj->count * DAT_142c92198);
            return 1;
        }
        if (entry)
            BGSSoundCategory_LoadVolumeFromSettings(obj, entry->weight);
    }
    return 1;
}
}   // namespace f4m_140c905d0

// @f4 0x140c90670
// TESAudio::SnapshotSaveGame   tesaudio.cpp:1885
namespace f4m_140c90680 {
// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiCapacity)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&pData[uiPosition]) = kValue;
        uiPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

namespace TESAudio
{
    namespace
    {
        struct SnapshotEntry;   // one active sound snapshot
    }
}

// The lambda that saves each snapshot to the buffer it captures.
struct SaveSnapshotFunctor
{
    explicit SaveSnapshotFunctor(BGSSaveGameBuffer*& arpSaveGameBuffer) : ppBuffer(&arpSaveGameBuffer) {}

    BGSSaveGameBuffer** ppBuffer;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void BSTArray_ForEach(const SaveSnapshotFunctor& arFunctor) throw();   // BSTArray<...>::ForEach<lambda>: saves each snapshot
};

extern BSSpinLock DAT_145a6b3c0;                        // the snapshot list's lock
extern BSTArray<TESAudio::SnapshotEntry> DAT_145a6b3c8;       // the active sound snapshots

// src: PC_PDB_2019 (TESAudio)
namespace TESAudio
{
    void SnapshotSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
}

// Saves the active sound snapshots: their count, then each one.
// src: PC_PDB_2019 0x140c90680
void TESAudio::SnapshotSaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BSAutoLock<BSSpinLock> kLock(DAT_145a6b3c0);
    const unsigned int uiCount = DAT_145a6b3c8.size;
    apSaveGameBuffer->SaveData(uiCount);
    DAT_145a6b3c8.BSTArray_ForEach(SaveSnapshotFunctor(apSaveGameBuffer));
}
}   // namespace f4m_140c90680

// @f4 0x140c90720
// TESAudio::SnapshotLoadGame   tesaudio.cpp:1900
namespace f4m_140c90730 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// A sound category snapshot form.  src: RTTI
class BGSSoundCategorySnapshot : public TESForm {
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// A save game buffer being read.
class Unknown140c90730Stream;

void BGSLoadGameBuffer_LoadDataEndian(Unknown140c90730Stream* stream, void* data, uint32_t size, uint32_t count);
void BGSLoadGameBuffer_LoadFormID(Unknown140c90730Stream* stream, uint32_t* formID);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c90730Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An active snapshot and its value.
struct Unknown140c90730Entry {
    BGSSoundCategorySnapshot* snapshot;
    float value;
};

static const uint32_t kUnknown140c90730EntrySize = sizeof(Unknown140c90730Entry);

// The active snapshots, kept in order by BSTBinaryHeap_MoveUp.
struct Unknown140c90730Queue {
    void BSTBinaryHeap_MoveUp(uint32_t index);

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(const Unknown140c90730Entry& entry)
    {
        Unknown140c90730Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown140c90730EntrySize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140c90730Entry*>(allocator.data) + index) Unknown140c90730Entry(entry);
            BSTBinaryHeap_MoveUp(index);
        }
    }

    bool Top(Unknown140c90730Entry& entry) const
    {
        if (base.size == 0) {
            return false;
        }
        entry = *static_cast<Unknown140c90730Entry*>(allocator.data);
        return true;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BSSpinLock DAT_145a6b3c0;
extern Unknown140c90730Queue DAT_145a6b3c8;
extern float DAT_143788000;

void TESAudio_TransitionActiveSnapshot(BGSSoundCategorySnapshot* snapshot, float fade);

// Reads the active sound category snapshots from the save and applies the first one.
void TESAudio_SnapshotLoadGame(Unknown140c90730Stream* stream)
{
    BSSpinLock_Lock(&DAT_145a6b3c0, nullptr);
    DAT_145a6b3c8.Clear();
    uint32_t count = 0;
    BGSLoadGameBuffer_LoadDataEndian(stream, &count, 4, 4);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(stream, &formID);
        Unknown140c90730Entry entry;
        entry.snapshot = dynamic_cast<BGSSoundCategorySnapshot*>(TESForm_GetFormByNumericID(formID));
        BGSLoadGameBuffer_LoadDataEndian(stream, &entry.value, 4, 4);
        DAT_145a6b3c8.Push(entry);
    }
    Unknown140c90730Entry top;
    TESAudio_TransitionActiveSnapshot(!DAT_145a6b3c8.Top(top) ? nullptr : top.snapshot, DAT_143788000);
    uint32_t lockCount = DAT_145a6b3c0.lockCount;
    if (lockCount - 1 == 0) {
        DAT_145a6b3c0.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a6b3c0.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&DAT_145a6b3c0.lockCount);
    }
}
}   // namespace f4m_140c90730

// @f4 0x140c90910
// TESAudio::SnapshotRevert   tesaudio.cpp:1923
namespace f4m_140c90920 {
extern BSSpinLock DAT_145a6b3c0;
extern BSTArrayHeapAllocator DAT_145a6b3c8;
extern uint32_t DAT_145a6b3d8;

void BSSpinLock_Lock(BSSpinLock* lock, int flags);

void TESAudio_SnapshotRevert()
{
    BSSpinLock_Lock(&DAT_145a6b3c0, 0);

    if (DAT_145a6b3c8.data != nullptr)
    {
        DAT_145a6b3c8.Deallocate();
        DAT_145a6b3d8 = 0;
    }

    uint32_t count = DAT_145a6b3c0.lockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        DAT_145a6b3c0.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a6b3c0.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a6b3c0.lockCount);
    }
}
}   // namespace f4m_140c90920

// @f4 0x140c91130
// <lambda_34daa4db3283e1a428d497f9946a37f5>::operator()   tesaudio.cpp:1315
namespace f4m_140c91140 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" void RefrAudioUtils_ControlParentedMarkers(void* self, uint8_t a, uint32_t b);

struct Cls_140c91140 {
    uint8_t* unk00;
};

struct RefCounted_140c91140 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_34daa4db_op_call(Cls_140c91140* self, void* a)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        uint8_t* rax = self->unk00;
        RefrAudioUtils_ControlParentedMarkers(ptr, *rax, 0);
        RefCounted_140c91140* rc = reinterpret_cast<RefCounted_140c91140*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140c91140

// @f4 0x140c911b0
// `anonymous namespace'::RevertAcousticChildMarkers   tesaudio.cpp:1328
namespace f4m_140c911c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct Member10_140c911c0
{
    uint64_t unk00;
};
void BSTScatterTableBase_dtor(Member10_140c911c0* a_member);

// Operation applied to each item of the member's walk.
struct Operation_140c911c0
{
    bool unk00;
};

// Visitor handed to the member's walk; it refers to the operation to apply.
struct Visitor_140c911c0
{
    Visitor_140c911c0(const Operation_140c911c0& a_operation) : operation(&a_operation) {}

    const Operation_140c911c0* operation;
};
void BSTScatterTableBase_ForEachImpl(Member10_140c911c0* a_member, const Visitor_140c911c0& a_visitor);

struct RefCountedData_140c911c0
{
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    Member10_140c911c0 unk10;
};

// Reference-counted pointer to the stored data.
struct DataPtr_140c911c0
{
    RefCountedData_140c911c0* ptr;

    ~DataPtr_140c911c0()
    {
        RefCountedData_140c911c0* data = ptr;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            BSTScatterTableBase_dtor(&data->unk10);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(data, false);
        }
    }
};

// One slot of the hash table: key, value and the chain link (null when the slot is empty).
struct Entry_140c911c0
{
    uint64_t key;
    DataPtr_140c911c0 value;
    Entry_140c911c0* next;
};

struct Table_140c911c0
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry_140c911c0* sentinel;
    uint64_t unk20;
    Entry_140c911c0* entries;
};

extern BSSpinLock DAT_145a6b3b8;
extern Table_140c911c0 DAT_143787fb0;

// Empties the table under its lock, releasing every stored value.
void RevertAcousticChildMarkers_f()
{
    DAT_145a6b3b8.Lock();
    Entry_140c911c0* entry = DAT_143787fb0.entries;
    if (entry) {
        uint32_t i = DAT_143787fb0.capacity;
        while (i) {
            --i;
            if (entry->next) {
                BSTScatterTableBase_ForEachImpl(&entry->value.ptr->unk10, Visitor_140c911c0(Operation_140c911c0()));
                DataPtr_140c911c0 value;
                value.ptr = entry->value.ptr;
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        DAT_143787fb0.capacity = 0;
    }
    DAT_143787fb0.freeCount = DAT_143787fb0.capacity;
    DAT_143787fb0.lastFree = DAT_143787fb0.capacity;
    DAT_145a6b3b8.Unlock();
}
}   // namespace f4m_140c911c0

// @f4 0x140c912e0
// <lambda_f0a1b28677f5641178413bf829e475a7>::operator()   tesaudio.cpp:1331
namespace f4m_140c912f0 {
struct Target
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Flag
{
    uint8_t unknown000;
};

void BSTScatterTableBase_ForEachImpl(void* object, Flag** flagPtr);

uint32_t lambda_f0a1b286_op_call(void* context, void* source, Target* const& target)
{
    Flag flag = {};
    Flag* flagPtr = &flag;
    BSTScatterTableBase_ForEachImpl(&target->unknown010, &flagPtr);
    return 1;
}
}   // namespace f4m_140c912f0

// @f4 0x140c91320
// <lambda_f0a1b28677f5641178413bf829e475a7>::<helper_func_cdecl>   tesaudio.cpp:1342
namespace f4m_140c91330 {
struct Argument
{
    uint8_t unknown000;
    uint8_t unknown001[7];
};

struct Target
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Holder
{
    Target* value;
};

void BSTScatterTableBase_ForEachImpl(void* object, Argument** context);

int lambda_f0a1b286(Argument argument, Holder* holder)
{
    Argument* context;
    memset(&argument.unknown000, 0, 1);
    context = &argument;
    BSTScatterTableBase_ForEachImpl(&holder->value->unknown010, &context);
    return 1;
}
}   // namespace f4m_140c91330

// @f4 0x140c91370
// <lambda_5856d30944ce5ed56364eae61e30fa48>::operator()   tesaudio.cpp:1333
namespace f4m_140c91380 {
void* BSPointerHandleManagerInterface_GetSmartPointer(void* handle, void** out);
void RefrAudioUtils_ControlParentedMarkers(void* ref, int edx, bool flag);

// Refcounted game object: the count lives 8 bytes past a sub-object whose first word is a vtable.
struct MarkerObject {
    char pad[0x20];
    void** vtbl;
    long refs;
};

// src: PC_PDB_2019 0x140c91380
int lambda_5856d309_op_call(void* self, void* aMarkerRef) {
    void* out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(aMarkerRef, &out);
    MarkerObject* m = (MarkerObject*)out;
    if (m) {
        RefrAudioUtils_ControlParentedMarkers(m, 0, true);
        void** sub = (void**)&m->vtbl;
        if (((_InterlockedExchangeAdd((long*)(sub + 1), -1) - 1) & 0x3ff) == 0) {
            typedef void (*VFn)(void*);
            ((VFn*)(*sub))[1](sub);
        }
    }
    return 1;
}
}   // namespace f4m_140c91380

// @f4 0x140c913d0
// <lambda_5856d30944ce5ed56364eae61e30fa48>::<helper_func_cdecl>   tesaudio.cpp:1333
namespace f4m_140c913e0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* a, void* b);
extern "C" void RefrAudioUtils_ControlParentedMarkers(void* self, int a, bool b);

struct Cls_140c913e0 {
    uint32_t unk00;
};

struct RefCounted_140c913e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_5856d309(Cls_140c913e0* self)
{
    uint32_t val = self->unk00;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&val, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RefrAudioUtils_ControlParentedMarkers(ptr, 0, true);
        RefCounted_140c913e0* rc = reinterpret_cast<RefCounted_140c913e0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long v = old - 1;
        if ((v & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140c913e0

// @f4 0x140c91450
// TESAudio::`anonymous namespace'::TransitionActiveSnapshot   tesaudio.cpp:1829
namespace f4m_140c91460 {
// TESAudio TransitionActiveSnapshot (0x140c91460): starts a timed transition to a new sound category snapshot
// (or to the default one): clears the instanced ducking INIs and applies the snapshot to each sound category.
class TESForm;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


class Setting;
namespace TESAudio
{
    namespace DuckingMgmt
    {
        class InstancedIni;
    }
}

class BGSSoundCategorySnapshot;

namespace BGSAudio
{
    BGSSoundCategorySnapshot* QDefaultCategorySnapshot();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

// src: PC_PDB_2019 (TESDataHandler, reduced: the sound category form array)
class TESDataHandler
{
public:
    char cPad000[0xcf8];
    BSTArray<TESForm*> SoundCategoryA;   // cf8
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

// The instanced ducking INIs, per setting.
extern BSTHashMap<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTDefaultScatterTable> DAT_143788010;

// The active snapshot transition.
extern const BGSSoundCategorySnapshot* DAT_145a6b080;   // the new snapshot
extern unsigned __int64 DAT_145a6b088;                  // the start time
extern unsigned __int64 DAT_145a6b090;                  // the end time

// The lambda of TransitionActiveSnapshot: applies the snapshot to one sound category.
class lambda_b8533e123c19b201f44378bca55b9501
{
public:
    lambda_b8533e123c19b201f44378bca55b9501(const BGSSoundCategorySnapshot*& arpSnap, float& arfMSecs) : rpsnapForCalcs(arpSnap), rftransitionMSecs(arfMSecs) {}
    BSContainer::ForEachResult operator()(TESForm* apForm) const;

    const BGSSoundCategorySnapshot*& rpsnapForCalcs;
    float& rftransitionMSecs;
};

namespace TESAudio
{
namespace
{

void TransitionActiveSnapshot(const BGSSoundCategorySnapshot* apNewSnap, float afTransitionSecs);

}
}

void* FUN_140c91460_ref = (void*)&TESAudio::TransitionActiveSnapshot;

namespace TESAudio
{
namespace
{

// src: PC_PDB_2019 0x140c91460
void TransitionActiveSnapshot(const BGSSoundCategorySnapshot* apNewSnap, float afTransitionSecs)
{
    const unsigned __int64 uiStart = GetTickCount64();
    float ftransitionMSecs = afTransitionSecs * 1000.0f;
    const unsigned __int64 uiDuration = (unsigned __int64)ftransitionMSecs;
    const BGSSoundCategorySnapshot* psnapForCalcs = apNewSnap ? apNewSnap : BGSAudio::QDefaultCategorySnapshot();
    DAT_143788010.Clear();
    lambda_b8533e123c19b201f44378bca55b9501 kFunc(psnapForCalcs, ftransitionMSecs);
    DAT_1458cf080->SoundCategoryA.ForEach(kFunc);
    DAT_145a6b088 = uiStart;
    DAT_145a6b080 = apNewSnap;
    DAT_145a6b090 = uiStart + uiDuration;
}

}
}
}   // namespace f4m_140c91460

// @f4 0x140c91720
// <lambda_c2931b7d9cd6b005f039645f83f1dff6>::operator()   tesaudio.cpp:1890
namespace f4m_140c91730 {
struct ByteBuffer {
    char pad0[8];
    char* data;
    unsigned int capacity;
    unsigned int used;
};
struct Writer { ByteBuffer* buf; };
struct WriterRef { Writer* w; };
struct FloatField {
    void* key;
    float value;
};

void BGSSaveGameBuffer_SaveFormID(ByteBuffer* a, void* b, int c);
void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* b, unsigned int n);

int lambda_c2931b7d_op_call(WriterRef* ctx, FloatField* src)
{
    WriterRef* c = ctx;
    FloatField* f = src;
    BGSSaveGameBuffer_SaveFormID(c->w->buf, f->key, 0);
    ByteBuffer* buf = c->w->buf;
    float value = f->value;
    unsigned int newUsed = buf->used + 4;
    if (newUsed > buf->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buf, newUsed);
    *(float*)(buf->data + buf->used) = value;
    buf->used = newUsed;
    return 1;
}
}   // namespace f4m_140c91730

// @f4 0x140c91820
// TESAudio::VoiceCategoryMgmt::IsInterestingScene   tesaudio.cpp:1995
namespace f4m_140c91830 {
// src: RTTI
struct Other;

struct Thing
{
    char unknown00[0xB0];
    Other* m_pOther;
    unsigned int m_flags;
};

bool BGSScene_QPlayerDialogueScene(Other* other);

// Flag 5 of the partner object, or of our own flags when there is no partner.
static bool HasFlag5(Thing* self, Other* other)
{
    if (other)
        return BGSScene_QPlayerDialogueScene(other);
    return (self->m_flags >> 5) & 1;
}

bool TESAudio_VoiceCategoryMgmt_IsInterestingScene(Thing* self)
{
    if (!self)
        goto fail;

    {
        Other* other = self->m_pOther;
        if (HasFlag5(self, other))
            goto pass;

        // Bit 11 of our flags, inverted when flag 5 is set.
        unsigned int bit = HasFlag5(self, other) ? ((unsigned char)(~(unsigned char)(self->m_flags >> 11)) & 1) : ((unsigned char)(self->m_flags >> 11) & 1);
        if ((unsigned char)bit == 0)
            goto fail;
    }

pass:
    return true;

fail:
    return false;
}
}   // namespace f4m_140c91830

// @f4 0x140c91910
// TESAudio::VoiceCategoryMgmt::TopicIsNotInteresting   tesaudio.cpp:2026
namespace f4m_140c91920 {
// The tested object: a flags byte and a form-type word.
// src: reasoned name
struct TypedObject {
    uint8_t pad00[0x30];
    uint8_t flags30;  // 0x30
    uint8_t pad31;    // 0x31
    uint16_t type32;  // 0x32
};

// Tells whether the object is usable: it has no flags, no type word and one of
// the accepted form types.
// src: reasoned name
bool TypedObject_IsUsable(TypedObject* self)
{
    bool excluded;
    if (self == NULL) {
        excluded = false;
    } else if ((self->flags30 & 6) == 2) {
        excluded = false;
    } else {
        int32_t type = self->type32;
        if ((uint32_t)(type - 0x19) <= 0x14) {
            excluded = false;
        } else {
            excluded = true;
            if (type >= 0x69 && (type <= 0x6b || (uint32_t)(type - 0x6e) <= 2))
                excluded = false;
        }
    }
    return !excluded;
}
}   // namespace f4m_140c91920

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

// @f4 0x140c91970
// TESAudio::VoiceCategoryMgmt::HandleDialogueCtrlrINI   tesaudio.cpp:2184
namespace f4m_140c91980 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
};

extern unsigned int DAT_1437880d8;
extern unsigned int DAT_143788120;
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);

void TESAudio_VoiceCategoryMgmt_HandleDialogueCtrlrINI(Object* apThis)
{
	unsigned short r0 = BSAudioUtil_ClampFadeTimeSeconds(apThis->f8);
	DAT_1437880d8 = (unsigned short)r0;
	unsigned int v0 = (unsigned short)r0;
	float v1 = apThis->f8;
	unsigned short r1 = BSAudioUtil_ClampFadeTimeSeconds(v1);
	unsigned int v2 = (unsigned short)r1;
	DAT_143788120 = v2;
}
}   // namespace f4m_140c91980

// @f4 0x140c919b0
// TESAudio::VoiceCategoryMgmt::HandleInterestingCtrlrINI   tesaudio.cpp:2186
namespace f4m_140c919c0 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
};

extern unsigned int DAT_1437880f0;
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);

void TESAudio_VoiceCategoryMgmt_HandleInterestingCtrlrINI(Object* apThis)
{
	float v0 = apThis->f8;
	unsigned short r0 = BSAudioUtil_ClampFadeTimeSeconds(v0);
	unsigned int v1 = (unsigned short)r0;
	DAT_1437880f0 = v1;
}
}   // namespace f4m_140c919c0

// @f4 0x140c919e0
// TESAudio::VoiceCategoryMgmt::HandleHighlightCtrlrINI   tesaudio.cpp:2187
namespace f4m_140c919f0 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
};

extern unsigned int DAT_143788108;
unsigned short BSAudioUtil_ClampFadeTimeSeconds(float);

void TESAudio_VoiceCategoryMgmt_HandleHighlightCtrlrINI(Object* apThis)
{
	float v0 = apThis->f8;
	unsigned short r0 = BSAudioUtil_ClampFadeTimeSeconds(v0);
	unsigned int v1 = (unsigned short)r0;
	DAT_143788108 = v1;
}
}   // namespace f4m_140c919f0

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

// @f4 0x140c91a70
// <lambda_804b1305ec1d678d7ab0e2f96e613f61>::operator()   tesaudio.cpp:2260
namespace f4m_140c91a80 {
// lambda_804b1305_op_call: the closest-actor distance of a scene, through a per-scene cache.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class BGSScene
{
public:
    float CalcClosestActorDistSq() const;
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

// Caches each scene's closest-actor distance for one pass.
class SceneDistanceCache
{
public:
    float lambda_804b1305_op_call(const BGSScene* apScene);

    BSTScrapHashMap<const BGSScene*, float>* pDistances;
};

float SceneDistanceCache::lambda_804b1305_op_call(const BGSScene* apScene)
{
    float fDistSq;
    if (pDistances->GetValue(apScene, fDistSq))
        return fDistSq;
    fDistSq = apScene->CalcClosestActorDistSq();
    pDistances->SetAt(apScene, fDistSq);
    return fDistSq;
}
}   // namespace f4m_140c91a80

// @f4 0x140c91cc0
// <lambda_26f296d4447897fe0edbd042418c4ea5>::operator()   tesaudio.cpp:2279
namespace f4m_140c91cd0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BSISoundCategory {};
class BGSSoundCategory {
public:
  char formHeader[0x30];
  BSISoundCategory category;
};
class BSSoundHandle {
  unsigned soundID;
  unsigned state;
};
class Foo;
class Bar;

struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  volatile long refs;
  void Release() {
    if (!(_InterlockedDecrement(&refs) & 1023))
      DeleteThis();
  }
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  virtual void vfunc01();
  virtual void vfunc02();
  virtual void vfunc03();
  virtual void vfunc04();
  virtual void vfunc05();
  virtual void vfunc06();
  virtual void vfunc07();
  virtual void vfunc08();
  virtual void vfunc09();
  virtual void vfunc10();
  virtual void vfunc11();
  virtual void vfunc12();
  virtual void vfunc13();
  virtual void vfunc14();
  virtual void vfunc15();
  virtual void vfunc16();
  virtual void vfunc17();
  virtual void vfunc18();
  virtual void vfunc19();
  virtual void vfunc20();
  virtual void vfunc21();
  virtual void vfunc22();
  virtual void vfunc23();
  virtual void vfunc24();
  virtual void vfunc25();
  virtual void vfunc26();
  virtual void vfunc27();
  virtual void vfunc28();
  virtual void vfunc29();
  virtual void vfunc30();
  virtual void vfunc31();
  virtual void vfunc32();
  virtual void vfunc33();
  virtual void vfunc34();
  virtual void vfunc35();
  virtual void vfunc36();
  virtual void vfunc37();
  virtual void vfunc38();
  virtual void vfunc39();
  virtual void vfunc40();
  virtual void vfunc41();
  virtual void vfunc42();
  virtual void vfunc43();
  virtual void vfunc44();
  virtual void vfunc45();
  virtual void vfunc46();
  virtual void vfunc47();
  virtual void vfunc48();
  virtual void vfunc49();
  virtual void vfunc50();
  virtual void vfunc51();
  virtual void vfunc52();
  virtual void vfunc53();
  virtual void vfunc54();
  virtual void vfunc55();
  virtual void vfunc56();
  virtual void vfunc57();
  virtual void vfunc58();
  virtual void vfunc59();
  virtual void vfunc60();
  virtual void vfunc61();
  virtual void vfunc62();
  virtual void vfunc63();
  virtual void vfunc64();
  virtual void vfunc65();
  virtual void vfunc66();
  virtual void vfunc67();
  virtual void vfunc68();
  virtual void vfunc69();
  virtual void vfunc70();
  virtual void vfunc71();
  virtual void vfunc72();
  virtual void vfunc73();
  virtual void vfunc74();
  virtual void vfunc75();
  virtual void vfunc76();
  virtual void vfunc77();
  virtual void vfunc78();
  virtual void vfunc79();
  virtual void vfunc80();
  virtual void vfunc81();
  virtual void vfunc82();
  virtual void vfunc83();
  virtual void vfunc84();
  virtual void vfunc85();
  virtual void vfunc86();
  virtual void vfunc87();
  virtual void vfunc88();
  virtual void vfunc89();
  virtual void vfunc90();
  virtual void vfunc91();
  virtual void *vfunc92();
  char pad1[0x1a - 8];
  unsigned char formType;
  char pad2[0x20 - 0x1b];
  HandleBase handle;
  char pad3[0xd0 - 0x30];
  float x, y, z;
};

class Actor : public TESObjectREFR {
public:
  char pad4[0x440 - 0xdc - 4];
  unsigned flags;
  bool IsFlagged() const { return (flags >> 3) & 1; }
};

struct SpeechEntry {
  unsigned refCount;
  unsigned hSpeaker;
  BSSoundHandle sound;
  unsigned __int64 tick;
  bool b18, b19, b1a, b1b, b1c;
};
struct SpeechPtr {
  SpeechEntry *ptr;
  SpeechEntry *operator->() const { return ptr; }
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &, TESObjectREFR *&);
extern bool BSSoundHandle_IsValid(BSSoundHandle const *self);
extern bool BSSoundHandle_IsPaused(BSSoundHandle const *self);
extern BGSSoundCategory *BGSAudio_QDialogVoiceSoundCategory();
extern bool ActorUtils_IsDogmeat(TESObjectREFR const &arActor);
extern void BSSoundHandle_SetSoundCategory(BSSoundHandle *self, BSISoundCategory const *apCategory, unsigned short ausTransitionOver);
extern void BSSoundHandle_SetFollowsListener(BSSoundHandle *self, bool abFollowsListener);
extern bool lambda_b8ce1088_op_call(Foo *, TESObjectREFR *);
extern float lambda_804b1305_op_call(Bar *, void *);

extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern Actor *pPlayer_f;
extern BSISoundCategory DAT_143787e60, DAT_143787e80;
extern unsigned short TESAudio_VoiceCategoryMgmt_VoiceCategoryChangeFadeMS;

struct __declspec(align(16)) PackedPoint {
  float x, y, z, w;
  PackedPoint() {}
  __m128 packed() const { return _mm_load_ps(&x); }
};

static __forceinline float SqrDistance(PackedPoint &d, const NiPoint3 &a, const TESObjectREFR *b) {
  d.x = a.x - b->x;
  d.y = a.y - b->y;
  d.z = a.z - b->z;
  __m128 squares = _mm_mul_ps(d.packed(), d.packed());
  __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
  squares = _mm_add_ss(squares, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  squares = _mm_add_ss(squares, yz);
  return _mm_cvtss_f32(_mm_shuffle_ps(squares, squares, 0));
}

struct SpeakerPtr {
  TESObjectREFR *ptr;
  SpeakerPtr(TESObjectREFR *p) : ptr(p) {}
  TESObjectREFR *operator->() const { return ptr; }
  operator TESObjectREFR *() const { return ptr; }
};

static __forceinline bool IsFlaggedActor(TESObjectREFR *ref) {
  Actor *actor = ref->formType == 0x41 ? static_cast<Actor *>(ref) : 0;
  return actor && actor->IsFlagged();
}

class lambda_26f296d4447897fe0edbd042418c4ea5 {
public:
  int &nPlayer;
  int &nB;
  NiPoint3 &listenerPos;
  float &sqrRange;
  int &nC;
  Foo &foo;
  int &nE;
  Bar &bar;
  bool &followsListener;
  int operator()(SpeechPtr &arEntry, bool *arbShouldRemove) const;
};

// src: PC_PDB_2019 0x140c91cd0
int lambda_26f296d4447897fe0edbd042418c4ea5::operator()(SpeechPtr &arEntry, bool *arbShouldRemove) const {
  TESObjectREFR *resolved = 0;
  BSPointerHandleManagerInterface_GetSmartPointer(arEntry.ptr->hSpeaker, resolved);
  SpeakerPtr spspeaker = resolved;
  PackedPoint delta1, delta2;
  if (spspeaker) {
    SpeechEntry *entry = arEntry.ptr;
    __int64 elapsed = GetTickCount64() - entry->tick;
    if (!BSSoundHandle_IsValid(&entry->sound) && elapsed >= 0) {
      goto remove;
    } else if (!BSSoundHandle_IsPaused(&arEntry->sound)) {
      bool voice = false;
      BSISoundCategory *category = 0;
      bool setCategory = false;
      if (spspeaker == TESObjectREFR_pPlayerRefr) {
        nPlayer += !arEntry->b1a;
        voice = true;
      } else {
        if (arEntry->b18 || IsFlaggedActor(spspeaker)) {
          voice = true;
          if (arEntry->b18) {
            ++nB;
          } else if (!(SqrDistance(delta2, listenerPos, spspeaker) > sqrRange)) {
            ++nC;
          }
          BGSSoundCategory *c = BGSAudio_QDialogVoiceSoundCategory();
          if (c) {
            category = &c->category;
            setCategory = true;
          }
        } else if (arEntry->b19 && lambda_b8ce1088_op_call(&foo, spspeaker)) {
          ++nE;
          voice = true;
          if (pPlayer_f->IsFlagged()) {
            category = &DAT_143787e60;
            setCategory = true;
          } else {
            BGSSoundCategory *c = BGSAudio_QDialogVoiceSoundCategory();
            if (c) {
              category = &c->category;
              setCategory = true;
            }
          }
        } else if (arEntry->b1b) {
          BGSSoundCategory *c = BGSAudio_QDialogVoiceSoundCategory();
          if (c) {
            category = &c->category;
            setCategory = true;
          }
        } else {
          void *p = spspeaker->vfunc92();
          float d2 = p ? lambda_804b1305_op_call(&bar, p) : SqrDistance(delta1, listenerPos, spspeaker);
          if (d2 > sqrRange || arEntry->b1a || ActorUtils_IsDogmeat(*spspeaker)) {
            category = &DAT_143787e80;
          } else {
            ++nC;
            category = &DAT_143787e60;
          }
          setCategory = true;
        }
        if (setCategory && category)
          BSSoundHandle_SetSoundCategory(&arEntry->sound, category, TESAudio_VoiceCategoryMgmt_VoiceCategoryChangeFadeMS);
      }
      if (voice && followsListener != arEntry->b1c) {
        BSSoundHandle_SetFollowsListener(&arEntry->sound, followsListener);
        arEntry->b1c = followsListener;
      }
    }
  } else {
  remove:
    *arbShouldRemove = true;
  }
  if (spspeaker)
    spspeaker->handle.Release();
  return 1;
}
}   // namespace f4m_140c91cd0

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

// @f4 0x140c92070
// TESAudio::DuckingMgmt::AddRemoveCategoryDucking   tesaudio.cpp:2576
namespace f4m_140c92080 {
namespace TESAudio {
enum CategoryDuckingType : int;
}
using TESAudio::CategoryDuckingType;
class BSReadWriteLock;
extern "C" BSReadWriteLock TESAudio_DuckingMgmt_DuckingLock;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned, unsigned);
struct DuckingEntry {
  CategoryDuckingType key;
  DuckingEntry *next;
};
inline bool IsEmpty(DuckingEntry *cur, DuckingEntry *end) {
  return cur < end && !cur->next;
}
struct ActiveRange {
  DuckingEntry *cur;
  DuckingEntry *end;
  ActiveRange() : cur(0), end(0) {}
};
struct DuckingSet {
  unsigned reserved, size, freeCount, lastFree;
  DuckingEntry *sentinel;
  void *allocator;
  DuckingEntry *entries;
  void insert(CategoryDuckingType &key, CategoryDuckingType value);
};
extern "C" DuckingSet DAT_143788198;
extern bool BSTScatterTableKernel_SetAt(DuckingSet *, DuckingEntry *, unsigned,
                          const CategoryDuckingType &,
                          const CategoryDuckingType &, void *);
extern void BSTScatterTableBase_Rehash_2(DuckingSet *);
inline void DuckingSet::insert(CategoryDuckingType &key,
                               CategoryDuckingType value) {
  unsigned crc;
  BSCRC32_GenerateCRC(crc, value, 0);
  unsigned hash = crc;
  struct NoOp {
  } previous;
  while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, key, &previous))
    BSTScatterTableBase_Rehash_2(this);
}
class BSISoundCategory {};
class BGSSoundCategory {
public:
  char formHeader[0x30];
  BSISoundCategory category;
};
extern BGSSoundCategory *BGSAudio_QHolotapeSoundCategory();
class BSSoundCategoryHandle {
  BSISoundCategory *pCategory;

public:
  BSSoundCategoryHandle(BSISoundCategory *);
  void FadeTo(bool, unsigned short, unsigned short);
};
extern "C" BSISoundCategory DAT_143787e80, DAT_143787e60;
extern "C" BSISoundCategory *DAT_145a6b0d8;
extern "C" unsigned short TESAudio_DuckingMgmt_BGFXAttenMgr, TESAudio_DuckingMgmt_HolotapeAttenMgr, TESAudio_DuckingMgmt_NHLVAttenMgr,
    TESAudio_DuckingMgmt_HLVAttenMgr, TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS, TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern "C" unsigned short DAT_145a6b440;
extern "C" unsigned short DAT_145a6b4a8;
extern "C" unsigned short DAT_145a6b510;
extern "C" unsigned short DAT_145a6b578;
extern "C" unsigned short DAT_145a6b5e0;
extern "C" unsigned short DAT_145a6b648;
extern "C" unsigned short DAT_145a6b6b0;
extern "C" unsigned short DAT_145a6b718;
extern "C" unsigned short DAT_145a6b920;
extern "C" unsigned short DAT_145a6b988;
extern "C" unsigned short DAT_145a6b9f0;
extern "C" unsigned short DAT_145a6ba58;
extern "C" unsigned short DAT_145a6b780;
extern "C" unsigned short DAT_145a6b7e8;
extern "C" unsigned short DAT_145a6b850;
extern "C" unsigned short DAT_145a6b8b8;
struct FadeVoices {};
extern void lambda_1b69ba95_op_call(const FadeVoices &, unsigned short, unsigned short);
// The captures of the lambda in AddRemoveCategoryDucking: the four attenuations it raises.
struct LevelsClosure {
  unsigned short *pHLVoices, *pHolo, *pNHLVoices, *pBGFX;
};
// That lambda's body, which the game compiled as its own function: raises each attenuation to the level
// the ducking type sets for it.
static int lambda_1472f570_op_call(const LevelsClosure *apLevels, CategoryDuckingType type) {
    switch (type) {
    case 2:
    case 3:
    case 4:
      (*apLevels->pHLVoices) =
          DAT_145a6b440 > (*apLevels->pHLVoices) ? DAT_145a6b440 : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = DAT_145a6b4a8 > (*apLevels->pHolo) ? DAT_145a6b4a8 : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          DAT_145a6b510 > (*apLevels->pNHLVoices) ? DAT_145a6b510 : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = DAT_145a6b578 > (*apLevels->pBGFX) ? DAT_145a6b578 : (*apLevels->pBGFX);
      break;
    case 5:
      (*apLevels->pHLVoices) =
          DAT_145a6b5e0 > (*apLevels->pHLVoices) ? DAT_145a6b5e0 : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = DAT_145a6b648 > (*apLevels->pHolo) ? DAT_145a6b648 : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          DAT_145a6b6b0 > (*apLevels->pNHLVoices) ? DAT_145a6b6b0 : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = DAT_145a6b718 > (*apLevels->pBGFX) ? DAT_145a6b718 : (*apLevels->pBGFX);
      break;
    case 0:
    case 1:
      (*apLevels->pHLVoices) =
          DAT_145a6b920 > (*apLevels->pHLVoices) ? DAT_145a6b920 : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = DAT_145a6b988 > (*apLevels->pHolo) ? DAT_145a6b988 : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          DAT_145a6b9f0 > (*apLevels->pNHLVoices) ? DAT_145a6b9f0 : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = DAT_145a6ba58 > (*apLevels->pBGFX) ? DAT_145a6ba58 : (*apLevels->pBGFX);
      break;
    case 6:
      (*apLevels->pHLVoices) =
          DAT_145a6b780 > (*apLevels->pHLVoices) ? DAT_145a6b780 : (*apLevels->pHLVoices);
      (*apLevels->pHolo) = DAT_145a6b7e8 > (*apLevels->pHolo) ? DAT_145a6b7e8 : (*apLevels->pHolo);
      (*apLevels->pNHLVoices) =
          DAT_145a6b850 > (*apLevels->pNHLVoices) ? DAT_145a6b850 : (*apLevels->pNHLVoices);
      (*apLevels->pBGFX) = DAT_145a6b8b8 > (*apLevels->pBGFX) ? DAT_145a6b8b8 : (*apLevels->pBGFX);
      break;
    }
    return 1;
  }
namespace TESAudio {
namespace DuckingMgmt {
// src: PC_PDB_2019 0x140c92080
void AddRemoveCategoryDucking(CategoryDuckingType aParamType, bool aAdd) {
  CategoryDuckingType value = aParamType;
  BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
  if (aAdd)
    DAT_143788198.insert(aParamType, value);
  else {
    unsigned crc;
    const CategoryDuckingType key = value;
    BSCRC32_GenerateCRC(crc, key, 0);
    if (!DAT_143788198.entries)
      goto erased;
    DuckingEntry *entry = DAT_143788198.entries +
                          (static_cast<size_t>(crc) & (DAT_143788198.size - 1));
    if (!entry->next)
      goto erased;
    DuckingEntry *prev = 0;
    do {
      if (entry->key == key) {
        DuckingEntry *next = entry->next;
        if (next == DAT_143788198.sentinel) {
          if (prev)
            prev->next = DAT_143788198.sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++DAT_143788198.freeCount;
        goto erased;
      }
      prev = entry;
      entry = entry->next;
    } while (entry != DAT_143788198.sentinel);
  }
erased:
  unsigned short attenHLVoices = 0, attenHolo = 0, attenNHLVoices = 0,
                 attenBGFX = 0;
  LevelsClosure levels = {&attenHLVoices, &attenHolo, &attenNHLVoices,
                          &attenBGFX};

  DuckingEntry *first = DAT_143788198.entries;
  ActiveRange range;
  if (first) {
    range.end = first + DAT_143788198.size;
    range.cur = first;
    while (IsEmpty(range.cur, range.end))
      ++range.cur;
  }
  DuckingEntry *last =
      DAT_143788198.entries ? DAT_143788198.entries + DAT_143788198.size : 0;
  int result = 1;
  while (range.cur != last && result == 1) {
    result = lambda_1472f570_op_call(&levels, range.cur->key);
    do {
      ++range.cur;
    } while (range.cur < range.end && !range.cur->next);
  }
  {
    unsigned short level = attenHLVoices;
    if (TESAudio_DuckingMgmt_BGFXAttenMgr != level) {
      FadeVoices fade;
      lambda_1b69ba95_op_call(fade, level,
                    level > TESAudio_DuckingMgmt_BGFXAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS);
      TESAudio_DuckingMgmt_BGFXAttenMgr = level;
    }
  }
  {
    unsigned short level = attenHolo;
    if (TESAudio_DuckingMgmt_HolotapeAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_HolotapeAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      BGSSoundCategory *holo = BGSAudio_QHolotapeSoundCategory();
      BSISoundCategory *category = holo ? &holo->category : 0;
      if (category) {
        BSSoundCategoryHandle handle(category);
        handle.FadeTo(false, level, time);
      }
      TESAudio_DuckingMgmt_HolotapeAttenMgr = level;
    }
  }
  {
    unsigned short level = attenNHLVoices;
    if (TESAudio_DuckingMgmt_NHLVAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_NHLVAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      {
        BSSoundCategoryHandle handle(&DAT_143787e80);
        handle.FadeTo(false, level, time);
      }
      if (DAT_145a6b0d8) {
        BSSoundCategoryHandle handle(DAT_145a6b0d8);
        handle.FadeTo(true, level, time);
      }
      TESAudio_DuckingMgmt_NHLVAttenMgr = level;
    }
  }
  {
    unsigned short level = attenBGFX;
    if (TESAudio_DuckingMgmt_HLVAttenMgr != level) {
      unsigned short time =
          level > TESAudio_DuckingMgmt_HLVAttenMgr ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
      {
        BSSoundCategoryHandle handle(&DAT_143787e60);
        handle.FadeTo(false, level, time);
      }
      TESAudio_DuckingMgmt_HLVAttenMgr = level;
    }
  }
  BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
}
} // namespace DuckingMgmt
} // namespace TESAudio
}   // namespace f4m_140c92080

// @f4 0x140c92400
// <lambda_1472f57086da9b5e630dcfdd184065ca>::operator()   tesaudio.cpp:2592
namespace f4m_140c92410 {
extern uint16_t DAT_145a6b440;
extern uint16_t DAT_145a6b4a8;
extern uint16_t DAT_145a6b510;
extern uint16_t DAT_145a6b578;
extern uint16_t DAT_145a6b5e0;
extern uint16_t DAT_145a6b648;
extern uint16_t DAT_145a6b6b0;
extern uint16_t DAT_145a6b718;
extern uint16_t DAT_145a6b780;
extern uint16_t DAT_145a6b7e8;
extern uint16_t DAT_145a6b850;
extern uint16_t DAT_145a6b8b8;
extern uint16_t DAT_145a6b920;
extern uint16_t DAT_145a6b988;
extern uint16_t DAT_145a6b9f0;
extern uint16_t DAT_145a6ba58;

// Four values that are raised to per-mode minimums.
struct UnkMinimumTargets
{
    uint16_t* first;
    uint16_t* second;
    uint16_t* third;
    uint16_t* fourth;
};

inline void RaiseTo(uint16_t* value, uint16_t minimum)
{
    *value = minimum > *value ? minimum : *value;
}

int lambda_1472f570_op_call(UnkMinimumTargets* targets, int mode)
{
    switch (mode)
    {
    case 2:
    case 3:
    case 4:
        RaiseTo(targets->first, DAT_145a6b440);
        RaiseTo(targets->second, DAT_145a6b4a8);
        RaiseTo(targets->third, DAT_145a6b510);
        RaiseTo(targets->fourth, DAT_145a6b578);
        return 1;
    case 5:
        RaiseTo(targets->first, DAT_145a6b5e0);
        RaiseTo(targets->second, DAT_145a6b648);
        RaiseTo(targets->third, DAT_145a6b6b0);
        RaiseTo(targets->fourth, DAT_145a6b718);
        return 1;
    case 0:
    case 1:
        RaiseTo(targets->first, DAT_145a6b920);
        RaiseTo(targets->second, DAT_145a6b988);
        RaiseTo(targets->third, DAT_145a6b9f0);
        RaiseTo(targets->fourth, DAT_145a6ba58);
        return 1;
    case 6:
        RaiseTo(targets->first, DAT_145a6b780);
        RaiseTo(targets->second, DAT_145a6b7e8);
        RaiseTo(targets->third, DAT_145a6b850);
        RaiseTo(targets->fourth, DAT_145a6b8b8);
        break;
    }
    return 1;
}
}   // namespace f4m_140c92410

// @f4 0x140c925f0
// <lambda_1b69ba9569319f3df2c25097e19a456b>::operator()   tesaudio.cpp:2633
namespace f4m_140c92600 {
struct Notifier_140c92600
{
    void* handle;

    void BSSoundCategoryHandle_ctor(void* source);                                                  // binds to the source
    void BSSoundCategoryHandle_FadeTo(void* unused, uint32_t a, uint32_t b);                          // sends the change
};

char* BGSAudio_QFadeFXDuringDialogueSoundCategory();
char* BGSAudio_QPipboyRadioSoundCategory();
char* BGSAudio_QMusicCategory();

static void Notify_140c92600(char* object, uint16_t a, uint16_t b)
{
    if (object)
    {
        char* source = object + 0x30;
        if (source)
        {
            Notifier_140c92600 notifier;
            notifier.BSSoundCategoryHandle_ctor(source);
            notifier.BSSoundCategoryHandle_FadeTo(0, a, b);
        }
    }
}

void lambda_1b69ba95_op_call(void* unused, uint16_t a, uint16_t b)
{
    Notify_140c92600(BGSAudio_QFadeFXDuringDialogueSoundCategory(), a, b);
    Notify_140c92600(BGSAudio_QPipboyRadioSoundCategory(), a, b);
    Notify_140c92600(BGSAudio_QMusicCategory(), a, b);
}
}   // namespace f4m_140c92600

// @f4 0x140c926e0
// <lambda_71af75516822bbcbe069433377a4b461>::operator()   tesaudio.cpp:2640
namespace f4m_140c926f0 {
struct Result0;
struct Local20;

struct Member30_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x30];
	Member30_Result0 k30;
};

struct Local20
{
	char pad00[0x8];
};

Result0* BGSAudio_QHolotapeSoundCategory();
void BSSoundCategoryHandle_ctor(void*, void*);
void BSSoundCategoryHandle_FadeTo(void*, unsigned int, unsigned int, unsigned int);

void lambda_71af7551_op_call(void*, unsigned short auiArg1, unsigned short auiArg2)
{
	Local20 kLocal20;
	Result0* r0 = BGSAudio_QHolotapeSoundCategory();
	if (r0)
	{
	if (&r0->k30)
	{
	BSSoundCategoryHandle_ctor(&kLocal20, &r0->k30);
	BSSoundCategoryHandle_FadeTo(&kLocal20, 0, (unsigned short)((unsigned short)auiArg1), (unsigned short)((unsigned short)auiArg2));
	}
	}
}
}   // namespace f4m_140c926f0

// @f4 0x140c92740
// <lambda_71af75516822bbcbe069433377a4b461>::<helper_func_cdecl>   tesaudio.cpp:2642
namespace f4m_140c92750 {
// The provider returned by the thread-local lookup: a fixed header followed by the item block.  src: reasoned name
struct Provider {
    char pad00[0x30];
    char items[0x10];  // 0x30
};

// A one-word token that names the item block a queued operation applies to.  src: reasoned name
struct QueueToken {
    void* items;  // 0x00
};

extern "C" Provider* BGSAudio_QHolotapeSoundCategory();
extern "C" void BSSoundCategoryHandle_ctor(QueueToken* token, void* items);
extern "C" void BSSoundCategoryHandle_FadeTo(QueueToken* token, bool reversed, uint16_t first, uint16_t second);

// Queues the pair of values against the current provider's item block.  src: reasoned name
void Provider_AddPair(uint16_t first, uint16_t second)
{
    Provider* provider = BGSAudio_QHolotapeSoundCategory();
    if (provider != NULL && provider->items != NULL) {
        QueueToken token;
        BSSoundCategoryHandle_ctor(&token, provider->items);
        BSSoundCategoryHandle_FadeTo(&token, false, first, second);
    }
}
}   // namespace f4m_140c92750

// @f4 0x140c927b0
// <lambda_32a83c724b88de3d59cecd1adc3f7e61>::operator()   tesaudio.cpp:2645
namespace f4m_140c927c0 {
struct Packet_140c927c0
{
    uint64_t data;
};

extern char DAT_143787e80;
extern void* DAT_145a6b0d8;

void BSSoundCategoryHandle_ctor(Packet_140c927c0* packet, const void* source);
void BSSoundCategoryHandle_FadeTo(Packet_140c927c0* packet, bool flag, uint16_t a, uint16_t b);

void lambda_32a83c72_op_call(void* unused, uint16_t a, uint16_t b)
{
    Packet_140c927c0 packet;
    BSSoundCategoryHandle_ctor(&packet, &DAT_143787e80);
    BSSoundCategoryHandle_FadeTo(&packet, false, a, b);
    if (DAT_145a6b0d8)
    {
        BSSoundCategoryHandle_ctor(&packet, DAT_145a6b0d8);
        BSSoundCategoryHandle_FadeTo(&packet, true, a, b);
    }
}
}   // namespace f4m_140c927c0

// @f4 0x140c92830
// <lambda_32a83c724b88de3d59cecd1adc3f7e61>::<helper_func_cdecl>   tesaudio.cpp:2648
namespace f4m_140c92840 {
// Sends the two 16-bit values to the default target (DAT_143787e80) and, when the optional second target
// (DAT_145a6b0d8) exists, to that one too with the flag set. Real names unknown.

struct Target140c92840;
extern Target140c92840 DAT_143787e80;
extern Target140c92840* DAT_145a6b0d8;

struct Sender140c92840
{
    void* target;
};

void BSSoundCategoryHandle_ctor(Sender140c92840* sender, Target140c92840* target);
void BSSoundCategoryHandle_FadeTo(Sender140c92840* sender, bool secondary, uint16_t first, uint16_t second);

void lambda_32a83c72(uint16_t first, uint16_t second)
{
    Sender140c92840 sender;
    BSSoundCategoryHandle_ctor(&sender, &DAT_143787e80);
    BSSoundCategoryHandle_FadeTo(&sender, false, first, second);
    if (DAT_145a6b0d8) {
        BSSoundCategoryHandle_ctor(&sender, DAT_145a6b0d8);
        BSSoundCategoryHandle_FadeTo(&sender, true, first, second);
    }
}
}   // namespace f4m_140c92840

// @f4 0x140c928b0
// <lambda_51baddc5ef87cbb50ad1cc970d7e622f>::operator()   tesaudio.cpp:2651
namespace f4m_140c928c0 {
extern unsigned char DAT_143787e60[];

// src: PDB 1.10.155
void BSSoundCategoryHandle_ctor(void* handle, const void* category);
// src: PDB 1.10.155
void BSSoundCategoryHandle_FadeTo(void* handle, bool immediate, unsigned short fadeMS, unsigned short targetVolume);

// src: PDB 1.10.155
struct BSSoundCategoryHandle {
    void* data;
};

void lambda_51baddc5_op_call(void*, unsigned short aFadeMS, unsigned short a3)
{
    BSSoundCategoryHandle category;
    BSSoundCategoryHandle_ctor(&category, &DAT_143787e60);
    BSSoundCategoryHandle_FadeTo(&category, false, aFadeMS, a3);
}
}   // namespace f4m_140c928c0

// @f4 0x140c92900
// <lambda_51baddc5ef87cbb50ad1cc970d7e622f>::<helper_func_cdecl>   tesaudio.cpp:2653
namespace f4m_140c92910 {
struct ResourceSet;
extern ResourceSet DAT_143787e60;

struct ResourceAccess {
    void BSSoundCategoryHandle_ctor(ResourceSet* resources);
    void BSSoundCategoryHandle_FadeTo(uint32_t flags, uint16_t first, uint16_t second);

    void* resources;
};

// Links two resource ids.
void lambda_51baddc5(uint16_t first, uint16_t second) {
    ResourceAccess access;
    access.BSSoundCategoryHandle_ctor(&DAT_143787e60);
    access.BSSoundCategoryHandle_FadeTo(0, first, second);
}
}   // namespace f4m_140c92910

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

// @f4 0x140c92c00
// <lambda_9f9cf601d890a6339f91d26db34f67e2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c92c10 {
struct Resource;
struct ResourceCache {};

struct ResourceManager
{
    std::aligned_storage<0x200, 8>::type registry;
    ResourceCache cache;
};

struct RequestPriority
{
    uint32_t value;
};

extern ResourceManager* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(ResourceCache* cache, Resource* resource, uint32_t priority);

bool lambda_9f9cf601_op_call(const RequestPriority& priority, Resource* const& reference)
{
    Resource* resource = reference;
    if (resource)
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->cache, resource, priority.value);
    return false;
}
}   // namespace f4m_140c92c10

// @f4 0x140c92c80
// <lambda_a0d07c4f00f771d5101fd9f85ee4b672>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c92c90 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_a0d07c4f_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_3((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c92c90

// @f4 0x140c92d10
// <lambda_8861b397b26dff5f2fc2c5caaec7867c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c92d20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8861b397_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c92d20

// @f4 0x140c92d30
// <lambda_8861b397b26dff5f2fc2c5caaec7867c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c92d40 {
struct EventSource;

extern EventSource* DAT_1438ccfd8;

void BSResource_EntryDB_Force(EventSource* source, void* sink);

// Registers the sink with the global event source; always succeeds.
bool lambda_8861b397(void* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c92d40

// @f4 0x140c92d80
// <lambda_9ded3bbf5bec471c80544df107273887>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c92d90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c92d90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c92d90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c92d90* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c92d90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_9ded3bbf_op_call(void* context, Entry140c92d90** item)
{
    EntryManager140c92d90* manager = DAT_1438ccfd0;
    Entry140c92d90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c92d90

// @f4 0x140c92dd0
// <lambda_9ded3bbf5bec471c80544df107273887>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c92de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9ded3bbf(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c92de0

// @f4 0x140c92eb0
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::Add<BGSSoundOutput *>   bstarray.inl:629
namespace f4m_140c92ec0 {
// The base of every game form: a vtable and 24 bytes of form data.  src: PC_PDB_2019 0x140c92ec0
class TESForm {
public:
	virtual ~TESForm();

	char formData[24];
};

// The interface a sound output model offers to the audio system.  src: PC_PDB_2019 0x140c92ec0
class BSISoundOutputModel {
public:
	virtual ~BSISoundOutputModel();
};

// A sound output model form: TESForm at 0, BSISoundOutputModel at 32.  src: PC_PDB_2019 0x140c92ec0
class BGSAudioEffectChain;

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
	struct DynamicAttenuationCharacteristics;
	struct SpeakerArrays;
	enum SPEAKER_OUTPUT_MODE {};

	DynamicAttenuationCharacteristics* pAttenuation;
	SpeakerArrays* pSpeakerOutputArrays;
	BGSAudioEffectChain* pEffectChain;
	unsigned int uiFlags;
	SPEAKER_OUTPUT_MODE eMode;
	unsigned short uiStaticAttenuation;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	uint32_t Add(P0 aP0);

	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			new (item) T(aP0);
		}
	}
};

// Appends one element converted from aP0 and returns its index, or 0xFFFFFFFF when the array
// cannot grow.  src: PC_PDB_2019 0x140c92ec0
template <class T, class Allocator>
template <class P0>
uint32_t BSTArray<T, Allocator>::Add(P0 aP0)
{
	BSTArrayAllocatorFunctor<Allocator> functor(this);

	const uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
	if (index != static_cast<uint32_t>(-1)) {
		ConstructItems(index, 1, aP0);
	}
	return index;
}

template uint32_t BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>::Add<BGSSoundOutput*>(BGSSoundOutput*);
}   // namespace f4m_140c92ec0

// @f4 0x140c92f30
// BSCRC32::CRC<Setting const *>   bscrc32.h:107
namespace f4m_140c92f40 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, const char* key, uint32_t seed);

// src: reasoned name (hashes a string key with a seed)
uint32_t HashCStringKey(const char* const& key, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, seed);
    return hash;
}
}   // namespace f4m_140c92f40

// @f4 0x140c92f50
// BSCRC32::CRC<Setting const *>   bscrc32.h:96
namespace f4m_140c92f60 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t BSCRC32_CRC(uint64_t* source, uint32_t seed, uint32_t count)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *source, seed);
    return hash;
}
}   // namespace f4m_140c92f60

// @f4 0x140c92f70
// BSCRC32::CRC<enum TESAudio::CategoryDuckingType>   bscrc32.h:107
namespace f4m_140c92f80 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_2(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140c92f80

// @f4 0x140c92f90
// BSCRC32::CRC<enum TESAudio::CategoryDuckingType>   bscrc32.h:88
namespace f4m_140c92fa0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_3(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140c92fa0

// @f4 0x140c93200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:606
namespace f4m_140c93210 {
struct ScatterTableEntry140c93210
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c93210* next;
};

struct ScatterTable140c93210
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c93210* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140c93210(ScatterTable140c93210* table, ScatterTableEntry140c93210* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c93210* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c93210* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c93210* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c93210

// @f4 0x140c932d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:606
namespace f4m_140c932e0 {
struct ScatterTableEntry140c932e0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c932e0* next;
};

struct ScatterTable140c932e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c932e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c932e0(ScatterTable140c932e0* table, ScatterTableEntry140c932e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c932e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c932e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c932e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c932e0

// @f4 0x140c933a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:606
namespace f4m_140c933b0 {
struct ScatterTableEntry140c933b0
{
    uint32_t key;
    ScatterTableEntry140c933b0* next;
};

struct ScatterTable140c933b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c933b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c933b0(ScatterTable140c933b0* table, ScatterTableEntry140c933b0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c933b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c933b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c933b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c933b0

// @f4 0x140c93460
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:606
namespace f4m_140c93470 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_destructor(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_140c93470(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_destructor(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c93470

// @f4 0x140c93550
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:606
namespace f4m_140c93560 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry_140c93560(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor(entry);
                    } else {
                        BSTScatterTableEntry_dtor(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c93560

// @f4 0x140c93640
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:606
namespace f4m_140c93650 {
struct ScatterTableEntry140c93650
{
    uint32_t key;
    ScatterTableEntry140c93650* next;
};

struct ScatterTable140c93650
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c93650* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c93650(ScatterTable140c93650* table, ScatterTableEntry140c93650* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c93650* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c93650* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c93650* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c93650

// @f4 0x140c93700
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:1181
namespace f4m_140c93710 {
class TESObjectREFR;
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 0x140c98f90
namespace TESAudio
{
namespace
{
class RepeaterData
{
public:
    long refCount; // src: reasoned from the intrusive reference increment
};
}
}

template <>
class BSTSmartPointer<TESAudio::RepeaterData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    BSTSmartPointer(TESAudio::RepeaterData* repeater) : pPtr(repeater)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    TESAudio::RepeaterData* Get() const { return pPtr; }

    ~BSTSmartPointer();
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    TESAudio::RepeaterData* pPtr; // src: shared smart pointer layout
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RepeaterHandle;
typedef BSTSmartPointer<TESAudio::RepeaterData, BSTSmartPointerIntrusiveRefCount> RepeaterPtr;

struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 0x140c98790
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry();

    Key GetKey() const { return key; }

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

typedef BSTScatterTableEntry<RepeaterHandle, RepeaterPtr, BSTScatterTableDefaultKVStorage> RepeaterEntry;

// src: reasoned from the callback's loop continuation test
enum ConditionalRemoveResult
{
    kStop = 0,
    kContinue = 1
};

struct RepeaterPredicate // src: reasoned name for the removal predicate
{
    ConditionalRemoveResult lambda_cfc6498f_op_call(const RepeaterHandle& handle,
        RepeaterPtr repeater, bool& shouldDelete) const;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: reasoned from the iterator's current position and table boundary
struct RepeaterIterator
{
    RepeaterEntry* entry;
    const RepeaterEntry* const end;

    // Q14: Share the occupancy test between the initial scan and the scan after removal.
    static bool IsUnoccupied(RepeaterEntry* entry, const RepeaterEntry* end)
    {
        return entry < end && !entry->next;
    }

    static RepeaterEntry* FindOccupied(RepeaterEntry* entry, const RepeaterEntry* end)
    {
        while (IsUnoccupied(entry, end))
            ++entry;
        return entry;
    }

    void SkipEmpty()
    {
        entry = FindOccupied(entry, end);
    }

    void Advance()
    {
        do
            ++entry;
        while (entry < end && !entry->next);
    }

    RepeaterEntry& operator*() const { return *entry; }
};

// src: PC_PDB_2019 0x140c93710, with field names reasoned from their uses
class RepeaterTable
{
public:
    void BSTScatterTableBase_ConditionalRemoveImpl(const RepeaterPredicate& aFunctor);

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeSearchPosition;
    RepeaterEntry* sentinel;
    size_t allocatorData;
    RepeaterEntry* pTable;
};

// src: PC_PDB_2019 0x140c93710
void RepeaterTable::BSTScatterTableBase_ConditionalRemoveImpl(const RepeaterPredicate& aFunctor)
{
    RepeaterEntry* first = 0;
    RepeaterEntry* tableEnd = 0;
    if (pTable)
    {
        first = pTable;
        tableEnd = pTable + capacity;
        first = RepeaterIterator::FindOccupied(first, tableEnd);
    }
    RepeaterIterator curr = { first, tableEnd };

    RepeaterEntry* end = pTable ? pTable + capacity : 0;
    ConditionalRemoveResult result = kContinue;
    while (curr.entry != end && result == kContinue)
    {
        TESAudio::RepeaterData* repeater = curr.entry->value.Get();
        RepeaterPtr& currentValue = curr.entry->value;
        bool bshouldDelete = false;
        result = aFunctor.lambda_cfc6498f_op_call(curr.entry->GetKey(), repeater, bshouldDelete);
        if (bshouldDelete)
        {
            RepeaterEntry*& entry = curr.entry;
            RepeaterEntry* next = entry->next;
            if (next)
            {
                if (next == sentinel)
                {
                    unsigned int hash;
                    BSCRC32::GenerateCRC(hash, entry->key.iBits, 0);
                    RepeaterEntry* head = pTable + (hash & (capacity - 1));
                    if (head != entry)
                    {
                        while (head->next != entry)
                            head = head->next;
                        head->next = sentinel;
                    }
                    next = entry;
                    ++entry;
                }
                else
                {
                    entry->key = next->key;
                    currentValue = next->value;
                    entry->next = next->next;
                    if (next < entry)
                        ++entry;
                }
                next->~BSTScatterTableEntry();
                ++freeCount;
            }
            curr.SkipEmpty();
        }
        else
        {
            curr.Advance();
        }
    }
}
}   // namespace f4m_140c93710

// @f4 0x140c939f0
// Find<TESRegionSound *,`anonymous namespace'::RegionSoundIDMatch,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140c93a00 {
struct Node
{
    uint8_t unknown000[0x14];
    uint32_t value;
};

struct Entry
{
    Node* node;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

int Find_f(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = array->entries[index];
        if (entry->node->value == target->value)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_140c93a00

// @f4 0x140c93a50
// Find<BSTEventSink<MenuModeCounterChangedEvent> *,ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent> *,BSTEventSink<MenuModeCounterChangedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MenuModeC   bstarrayalg.h:197
namespace f4m_140c93a60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c93a60

// @f4 0x140c93aa0
// Find<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<MenuModeCounterChangedEvent> *>   bstarrayalg.h:220
namespace f4m_140c93ab0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c93ab0

// @f4 0x140c93af0
// Find<BGSMusicType *,ArrayEqualFunctor<BGSMusicType *,BGSMusicType *>,BSTSmallArrayHeapAllocator<16>,BGSMusicType *>   bstarrayalg.h:197
namespace f4m_140c93b00 {
uint32_t Find_4(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140c93b00

// @f4 0x140c93b60
// BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_1472f57086da9b5e630dcfdd184065ca> >   bstset.h:102
namespace f4m_140c93b70 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace TESAudio
{
    // src: PC_PDB_2019 (TESAudio::CategoryDuckingType; values not needed here)
    enum CategoryDuckingType
    {
    };
}

// src: PC_PDB_2019 (BSTScatterTable<CategoryDuckingType, CategoryDuckingType, BSTSetKeyValuePolicy, ...>: the capacity at
// 0x04, the free count at 0x08, the entries at 0x20; entry = key, next)
class DuckingTypeScatterTable
{
public:
    struct Entry
    {
        TESAudio::CategoryDuckingType eKey;   // 0x00
        Entry* pNext;          // 0x08
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}

        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Calls the functor on every key until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(const Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->eKey);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
// BSTScatterTableHeapAllocator>>, 48 bytes: the traits base at 0x00, the scatter table at 0x08)
struct DuckingTypeSet
{
    char cTraits00[0x8];
    DuckingTypeScatterTable kTable;   // 0x08
};

extern unsigned short DAT_145a6b440;
extern unsigned short DAT_145a6b4a8;
extern unsigned short DAT_145a6b510;
extern unsigned short DAT_145a6b578;
extern unsigned short DAT_145a6b5e0;
extern unsigned short DAT_145a6b648;
extern unsigned short DAT_145a6b6b0;
extern unsigned short DAT_145a6b718;
extern unsigned short DAT_145a6b780;
extern unsigned short DAT_145a6b7e8;
extern unsigned short DAT_145a6b850;
extern unsigned short DAT_145a6b8b8;
extern unsigned short DAT_145a6b920;
extern unsigned short DAT_145a6b988;
extern unsigned short DAT_145a6b9f0;
extern unsigned short DAT_145a6ba58;

// The ForEach lambda: raises four counts to the minimums set for each ducking type (the settings are unnamed in the
// symbols).
struct RaiseToMinimums
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const;

    unsigned short* pCountA;   // 0x00
    unsigned short* pCountB;   // 0x08
    unsigned short* pCountC;   // 0x10
    unsigned short* pCountD;   // 0x18
};

static void RaiseTo(unsigned short* apCount, unsigned short ausMinimum)
{
    *apCount = ausMinimum > *apCount ? ausMinimum : *apCount;
}

// The lambda's body, compiled on its own.
static BSContainer::ForEachResult lambda_1472f570_op_call(const RaiseToMinimums* apClosure, TESAudio::CategoryDuckingType aeType)
{
    switch (aeType)
    {
    case 0:
        RaiseTo(apClosure->pCountA, DAT_145a6b440);
        RaiseTo(apClosure->pCountB, DAT_145a6b4a8);
        RaiseTo(apClosure->pCountC, DAT_145a6b510);
        RaiseTo(apClosure->pCountD, DAT_145a6b578);
        return BSContainer::kContinue;
    case 1:
        RaiseTo(apClosure->pCountA, DAT_145a6b5e0);
        RaiseTo(apClosure->pCountB, DAT_145a6b648);
        RaiseTo(apClosure->pCountC, DAT_145a6b6b0);
        RaiseTo(apClosure->pCountD, DAT_145a6b718);
        return BSContainer::kContinue;
    case 2:
    case 4:
        RaiseTo(apClosure->pCountA, DAT_145a6b920);
        RaiseTo(apClosure->pCountB, DAT_145a6b988);
        RaiseTo(apClosure->pCountC, DAT_145a6b9f0);
        RaiseTo(apClosure->pCountD, DAT_145a6ba58);
        return BSContainer::kContinue;
    case 3:
    case 5:
    case 6:
        RaiseTo(apClosure->pCountA, DAT_145a6b780);
        RaiseTo(apClosure->pCountB, DAT_145a6b7e8);
        RaiseTo(apClosure->pCountC, DAT_145a6b850);
        RaiseTo(apClosure->pCountD, DAT_145a6b8b8);
        return BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}

BSContainer::ForEachResult RaiseToMinimums::operator()(TESAudio::CategoryDuckingType aeType) const
{
    return lambda_1472f570_op_call(this, aeType);
}

// BSTSetBase<...CategoryDuckingType...>::ForEach<lambda>: calls the lambda on every ducking type in the set (the
// lambda's type name cannot be spelled, so the function keeps its placeholder name).
// src: PC_PDB_2019 0x140c93b70
void BSTSetBase_ForEach(const DuckingTypeSet* apSet, const RaiseToMinimums& arFunctor)
{
    apSet->kTable.ForEach(arFunctor);
}
}   // namespace f4m_140c93b70

// @f4 0x140c93bf0
// BSTSetBase<BSTSetTraits<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_2eb0e3dc3435dd6334a2dd162ad492b7> >   bstset.h:102
namespace f4m_140c93c00 {
void BSTScatterTableBase_ForEachImpl_2(void* self, void** value);

void BSTSetBase_ForEach_2(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140c93c00

// @f4 0x140c940f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1520
namespace f4m_140c94100 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int NotInRegionFinder_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_3(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = NotInRegionFinder_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140c94100

// @f4 0x140c94190
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BS   bstscattertable.h:1505
namespace f4m_140c941a0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// src: reasoned names (only the field at +0x4c is used here)
class BGSSoundCategory
{
public:
    char cFormData[0x4c];
    float fCurrentVolume;
};
namespace TESAudio
{
    namespace
    {
        // src: reasoned names
        struct SnapTransitionData
        {
            float fStartVolume;
            float fTargetVolume;
        };

        // The lambda passed to ForEach: snap each category to its target volume.
        struct SnapToTargetFunctor
        {
            BSContainer::ForEachResult operator()(BGSSoundCategory* const& arpCategory, const SnapTransitionData& arData) const
            {
                arpCategory->fCurrentVolume = arData.fTargetVolume;
                return BSContainer::kContinue;
            }
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<TESAudio::SnapToTargetFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x140c941a0
void BSTScatterTableBase_ForEachImpl_4(const TargetTable* apTable, const TESAudio::SnapToTargetFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_140c941a0

// @f4 0x140c94210
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::ForEachImpl<<lambda_c2931b7d9cd6b005f039645f83f1dff6> >   bstbinaryheap.inl:253
namespace f4m_140c94220 {
void BSTArray_ForEach();

void BSTBinaryHeap_ForEachImpl(void)
{
    BSTArray_ForEach();
    return;
}
}   // namespace f4m_140c94220

// @f4 0x140c94220
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BS   bstscattertable.h:1505
namespace f4m_140c94230 {
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{

};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        bool operator==(const const_iterator& rhs) const { return pEntry == rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

// src: reasoned names (only the field at +0x4c is used here)
class BGSSoundCategory
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint32_t unk48;
    float fCurrentVolume;
};
namespace TESAudio
{
    namespace
    {
        // src: reasoned names
        struct SnapTransitionData
        {
            float fVolumeRate;
            float fTargetVolume;
        };

        // The lambda passed to ForEach (captures the elapsed time by reference): step each category's volume.
        struct StepTransitionFunctor
        {
            const float& rfTimeDelta;
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// src: PC_PDB_2019 0x140c94230
void BSTScatterTableBase_ForEachImpl_5(const TargetTable* apTable, const TESAudio::StepTransitionFunctor& aFunctor)
{
    TargetTable::const_iterator it = apTable->begin();
    TargetTable::const_iterator itEnd = apTable->end();
    if (it == itEnd) return;
    const float& delta = aFunctor.rfTimeDelta;
    do {
        BGSSoundCategory* category = it->kKey;
        category->fCurrentVolume += it->kValue.fVolumeRate * delta;
        ++it;
    } while (it != itEnd);
}
}   // namespace f4m_140c94230

// @f4 0x140c942a0
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1505
namespace f4m_140c942b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace TESAudio
{
    // src: PC_PDB_2019 (TESAudio::CategoryDuckingType; values not needed here)
    enum CategoryDuckingType
    {
    };
}

// src: PC_PDB_2019 (BSTScatterTable<CategoryDuckingType, CategoryDuckingType, BSTSetKeyValuePolicy, ...>: the capacity at
// 0x04, the free count at 0x08, the entries at 0x20; entry = key, next)
class DuckingTypeScatterTable
{
public:
    struct Entry
    {
        TESAudio::CategoryDuckingType eKey;   // 0x00
        Entry* pNext;          // 0x08
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}

        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pTable)
        {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pTable ? pTable + uiCapacity : 0;
        return it;
    }

    // Calls the functor on every key until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(const Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->eKey);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pTable;           // 0x20
};

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
// BSTScatterTableHeapAllocator>>, 48 bytes: the traits base at 0x00, the scatter table at 0x08)
struct DuckingTypeSet
{
    char cTraits00[0x8];
    DuckingTypeScatterTable kTable;   // 0x08
};

extern unsigned short DAT_145a6b440;
extern unsigned short DAT_145a6b4a8;
extern unsigned short DAT_145a6b510;
extern unsigned short DAT_145a6b578;
extern unsigned short DAT_145a6b5e0;
extern unsigned short DAT_145a6b648;
extern unsigned short DAT_145a6b6b0;
extern unsigned short DAT_145a6b718;
extern unsigned short DAT_145a6b780;
extern unsigned short DAT_145a6b7e8;
extern unsigned short DAT_145a6b850;
extern unsigned short DAT_145a6b8b8;
extern unsigned short DAT_145a6b920;
extern unsigned short DAT_145a6b988;
extern unsigned short DAT_145a6b9f0;
extern unsigned short DAT_145a6ba58;

// The ForEach lambda: raises four counts to the minimums set for each ducking type (the settings are unnamed in the
// symbols).
struct RaiseToMinimums
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const;

    unsigned short* pCountA;   // 0x00
    unsigned short* pCountB;   // 0x08
    unsigned short* pCountC;   // 0x10
    unsigned short* pCountD;   // 0x18
};

static void RaiseTo(unsigned short* apCount, unsigned short ausMinimum)
{
    *apCount = ausMinimum > *apCount ? ausMinimum : *apCount;
}

// The lambda's body, compiled on its own.
static BSContainer::ForEachResult lambda_1472f570_op_call(const RaiseToMinimums* apClosure, TESAudio::CategoryDuckingType aeType)
{
    switch (aeType)
    {
    case 0:
        RaiseTo(apClosure->pCountA, DAT_145a6b440);
        RaiseTo(apClosure->pCountB, DAT_145a6b4a8);
        RaiseTo(apClosure->pCountC, DAT_145a6b510);
        RaiseTo(apClosure->pCountD, DAT_145a6b578);
        return BSContainer::kContinue;
    case 1:
        RaiseTo(apClosure->pCountA, DAT_145a6b5e0);
        RaiseTo(apClosure->pCountB, DAT_145a6b648);
        RaiseTo(apClosure->pCountC, DAT_145a6b6b0);
        RaiseTo(apClosure->pCountD, DAT_145a6b718);
        return BSContainer::kContinue;
    case 2:
    case 4:
        RaiseTo(apClosure->pCountA, DAT_145a6b920);
        RaiseTo(apClosure->pCountB, DAT_145a6b988);
        RaiseTo(apClosure->pCountC, DAT_145a6b9f0);
        RaiseTo(apClosure->pCountD, DAT_145a6ba58);
        return BSContainer::kContinue;
    case 3:
    case 5:
    case 6:
        RaiseTo(apClosure->pCountA, DAT_145a6b780);
        RaiseTo(apClosure->pCountB, DAT_145a6b7e8);
        RaiseTo(apClosure->pCountC, DAT_145a6b850);
        RaiseTo(apClosure->pCountD, DAT_145a6b8b8);
        return BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}

BSContainer::ForEachResult RaiseToMinimums::operator()(TESAudio::CategoryDuckingType aeType) const
{
    return lambda_1472f570_op_call(this, aeType);
}

// src: PC_PDB_2019 (BSTSetBase<...CategoryDuckingType...>::SetForEachConstShimFunctor<lambda>: passes each key on to
// the lambda it points at)
struct DuckingTypeSetForEachConstShim
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const { return (*pFunctor)(aeType); }

    const RaiseToMinimums* pFunctor;
};

// BSTScatterTableBase<...CategoryDuckingType...>::ForEachImpl<SetForEachConstShimFunctor<lambda>>: calls the shim on
// every ducking type in the table (the lambda's type name cannot be spelled, so the function keeps its placeholder
// name).
// src: PC_PDB_2019 0x140c942b0
void BSTScatterTableBase_ForEachImpl_6(const DuckingTypeScatterTable* apTable, const DuckingTypeSetForEachConstShim& aFunctor)
{
    apTable->ForEach(aFunctor);
}
}   // namespace f4m_140c942b0

// @f4 0x140c94690
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:342
namespace f4m_140c946a0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c946a0

// @f4 0x140c94700
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:342
namespace f4m_140c94710 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c94710

// @f4 0x140c94770
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:342
namespace f4m_140c94780 {
extern "C" void BSTSmartPointer_op_assign(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_3(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_140c94780

// @f4 0x140c947e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:342
namespace f4m_140c947f0 {
extern "C" void BSTSmartPointer_op_assign_2(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_4(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_op_assign_2(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_140c947f0

// @f4 0x140c948b0
// IsInArray<TESRegionSound *,`anonymous namespace'::RegionSoundIDMatch,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:305
namespace f4m_140c948c0 {
struct Found_140c948c0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t key;      
};

struct Wrapper_140c948c0 {
    Found_140c948c0* inner;
};

struct Table_140c948c0 {
    Wrapper_140c948c0** entries;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

bool IsInArray_f(Table_140c948c0* table, uint32_t* key)
{
    int found = -1;
    uint32_t i = 0;
    while (i < table->count) {
        if (found != -1)
            break;
        Found_140c948c0* item = table->entries[i]->inner;
        if (item->key == *key)
            found = (int)i;
        ++i;
    }
    return found != -1;
}
}   // namespace f4m_140c948c0

// @f4 0x140c94920
// IsInArray<BSTEventSink<MenuModeCounterChangedEvent> *,ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent> *,BSTEventSink<MenuModeCounterChangedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Menu   bstarrayalg.h:305
namespace f4m_140c94930 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent>*, BSTEventSink<MenuModeCounterChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkMenuModeCounterChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkMenuModeCounterChangedEvent* a, const BSTEventSinkMenuModeCounterChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& array, BSTEventSinkMenuModeCounterChangedEvent*& key, BSTEventSinkMenuModeCounterChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c94930

// @f4 0x140c94980
// IsInArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<MenuModeCounterChangedEvent> *>   bstarrayalg.h:310
namespace f4m_140c94990 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& array, BSTEventSinkMenuModeCounterChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c94990

// @f4 0x140c949e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_140c949f0 {
struct FUN_140c949f0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_140c949f0_Entry* next;
};

struct FUN_140c949f0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeCount;
    uint8_t pad[0x10];
    FUN_140c949f0_Entry* entries;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Runs the callback on every used entry, empties the table and optionally releases its storage.
void BSTScatterTableBase_KillTable(FUN_140c949f0_Table* table, void (*callback)(FUN_140c949f0_Entry*, uint64_t*), bool release)
{
    FUN_140c949f0_Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                if (entry->next) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining);
        }
        if (release) {
            FUN_140c949f0_Entry* storage = table->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->count = table->capacity;
    table->freeCount = table->capacity;
}
}   // namespace f4m_140c949f0

// @f4 0x140c94aa0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:962
namespace f4m_140c94ab0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c94ab0

// @f4 0x140c94b60
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BS   bstscattertable.h:962
namespace f4m_140c94b70 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_3(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c94b70

// @f4 0x140c94c20
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:962
namespace f4m_140c94c30 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_4(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_140c94c30

// @f4 0x140c94cc0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:962
namespace f4m_140c94cd0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_5(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c94cd0

// @f4 0x140c94d80
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:962
namespace f4m_140c94d90 {
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,
//     BSTSmartPointer<ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>, ...>, 8>::KillTable
// src: PDB 1.10.155

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,...>, BSTSmartPointer<ChildMarkerSet,...>,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    uint32_t     key;      // +0: BSPointerHandle stores as 32-bit handle
    void        *value;    // +8: BSTSmartPointer pPtr
    KillTableEntry *pNext; // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char                   pad_0;    // +0
    unsigned int           uiSize;   // +4
    unsigned int           uiFree;   // +8
    unsigned int           uiLastFree; // +0xC
    char                   pad_10[0x10]; // +0x10
    KillTableEntry        *pTable;  // +0x20
};

typedef void (__fastcall *KillTableFunctor)(uint32_t *key, void *const *value);

// MemoryManager globals // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[]; // MemoryManager::Instance
extern unsigned      DAT_1438cce00;   // MemoryManager::Instance::uiinitFence

void __fastcall BSTScatterTableBase_dtor(void *pObj); // ChildMarkerSet destructor // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(unsigned char *pInstance, void *pMemory, bool aFree); // MemoryManager::Deallocate // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(unsigned char *pInstance, void *pInitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_6(KillTableScatterTable *pThis, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = pThis->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = pThis->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                uint32_t key = pTable->key;
                functor(&key, &pTable->value);
                void *pPtr = pTable->value;
                pTable->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement((long *)pPtr) == 0)
                {
                    BSTScatterTableBase_dtor((char *)pPtr + 0x10);
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(DAT_1438cc980, (char *)&DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(DAT_1438cc980, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            KillTableEntry *pOldTable = pThis->pTable;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, (char *)&DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, pOldTable, false);
            pThis->uiSize = 0;
            pThis->pTable = nullptr;
        }
    }
    else
    {
        pThis->uiSize = 0;
    }
    unsigned int uiSize = pThis->uiSize;
    pThis->uiFree = uiSize;
    pThis->uiLastFree = uiSize;
}
}   // namespace f4m_140c94d90

// @f4 0x140c94e90
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:962
namespace f4m_140c94ea0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void BSSoundHandle_FadeOutAndRelease(int* handle, uint16_t timeout);

struct Counted {
    int refCount;
    int handle;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Counted* value;
    uint64_t used;
};

typedef void (*EntryCallback)(uint32_t* key, Counted** value);

struct Table {
    uint32_t pad00;
    uint32_t count;
    uint32_t savedCount;
    uint32_t savedCount2;
    uint8_t pad10[0x10];
    Entry* entries;
};

uint32_t BSTScatterTableBase_KillTable_7(Table* t, EntryCallback callback, bool freeStorage)
{
    Entry* e = t->entries;
    if (e) {
        uint32_t n = t->count;
        if (n) {
            do {
                --n;
                if (e->used) {
                    uint32_t key = e->key;
                    callback(&key, &e->value);
                    Counted* obj = e->value;
                    e->used = 0;
                    if (obj) {
                        if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
                            if (obj->handle != -1)
                                BSSoundHandle_FadeOutAndRelease(&obj->handle, 500);
                            if (DAT_1438cce00 != 2)
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            DAT_1438cc980.Deallocate(obj, false);
                        }
                    }
                }
                ++e;
            } while (n);
        }
        if (freeStorage) {
            Entry* block = t->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
            t->count = 0;
            t->entries = 0;
        }
    } else {
        t->count = 0;
    }
    uint32_t c = t->count;
    t->savedCount = c;
    t->savedCount2 = c;
    return c;
}
}   // namespace f4m_140c94ea0

// @f4 0x140c94fb0
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:962
namespace f4m_140c94fc0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_8(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c94fc0

// @f4 0x140c95070
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:962
namespace f4m_140c95080 {
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, int value);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_140c95080 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" void BSTScatterTableBase_KillTable_9(Cls_140c95080* self, uint8_t* flag, uint8_t freeAll)
{
    void* block = self->unk20;
    if (block != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            uint8_t* p = static_cast<uint8_t*>(block) + 0x10;
            do {
                --count;
                if (*reinterpret_cast<void**>(p) != nullptr) {
                    void* item = *reinterpret_cast<void**>(p - 8);
                    if (item != nullptr) {
                        if (*flag != 0) {
                            BSSoundHandle_FadeOutAndRelease(item, 0x12c);
                        }
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, item, false);
                    }
                    *reinterpret_cast<void**>(p) = nullptr;
                }
                p += 0x18;
            } while (count != 0);
        }
        if (freeAll != 0) {
            void* blk = self->unk20;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, blk, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_140c95080

// @f4 0x140c95180
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:962
namespace f4m_140c95190 {
struct RefCountedObject_140c95190
{
    long refCount;
    uint64_t unk08;
    uint64_t unk10;
};

struct RefTableEntry_140c95190
{
    uint64_t unk00;
    RefCountedObject_140c95190* object;
    int64_t unk10;
};

struct RefTable_140c95190
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    RefTableEntry_140c95190* entries;
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableBase_ForEachImpl(void*, void**);
void BSTScatterTableBase_dtor(void*);
void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);



int BSTScatterTableBase_KillTable_10(RefTable_140c95190* self, void* unused, bool freeAll)
{
    RefTableEntry_140c95190* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                RefCountedObject_140c95190* object = entry->object;
                struct FlagBox { uint8_t f; };
                FlagBox box = {};
                void* holder = &box.f;
                BSTScatterTableBase_ForEachImpl(&object->unk10, &holder);
                entry->unk10 = 0;
                object = entry->object;
                if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
                {
                    BSTScatterTableBase_dtor(&object->unk10);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            RefTableEntry_140c95190* released = self->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140c95190

// @f4 0x140c95290
// BGSLoadGameBuffer::LoadFormID<BGSSoundCategorySnapshot const >   bgsloadgamebuffer.h:123
namespace f4m_140c952a0 {
// src: RTTI
class BGSSoundCategorySnapshot : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSSoundCategorySnapshot; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSSoundCategorySnapshot** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSSoundCategorySnapshot*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140c952a0

// @f4 0x140c952f0
// BGSLoadGameBuffer::LoadFormID<BGSMusicType>   bgsloadgamebuffer.h:123
namespace f4m_140c95300 {
// src: RTTI
class BGSMusicType : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMusicType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_3(Reader* reader, BGSMusicType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSMusicType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140c95300

// @f4 0x140c95360
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::RemoveAtImpl<<lambda_5d2497015c9f76902f95a38c6d5872fe> >   bstbinaryheap.inl:172
namespace f4m_140c95370 {
namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, unsigned int auiSize);
}

namespace TESAudio
{
    namespace
    {
        struct SnapshotEntry
        {
            const void* pSnapshot;
            float fPriority;
            uint32_t uiOrder;
        };

        struct SnapshotCompareFunctor
        {
        };

        // Matches the entry that refers to the captured snapshot.
        struct SnapshotMatch
        {
            bool operator()(const SnapshotEntry& arEntry) const { return arEntry.pSnapshot == *ppSnapshot; }

            const void* const* ppSnapshot;
        };
    }
}

class SnapshotEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESAudio::SnapshotEntry& operator[](uint32_t auiIndex) { return static_cast<TESAudio::SnapshotEntry*>(data)[auiIndex]; }
};

class SnapshotHeap : public TESAudio::SnapshotCompareFunctor
{
public:
    bool BSTBinaryHeap_RemoveAtImpl(const TESAudio::SnapshotMatch& arFunctor);
    void BSTBinaryHeap_MoveDown(uint32_t auiIndex);

    SnapshotEntryArray HeapArray;
};

// Removes the first entry the functor matches, keeping the heap ordered.
bool SnapshotHeap::BSTBinaryHeap_RemoveAtImpl(const TESAudio::SnapshotMatch& arFunctor)
{
    bool removed = false;
    uint32_t count = HeapArray.size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (arFunctor(HeapArray[i]))
        {
            uint32_t last = count - 1;
            if (i == last)
            {
                HeapArray.size = last;
            }
            else
            {
                char temp[sizeof(TESAudio::SnapshotEntry)];
                BSTArrayInternal::SwapElements(&HeapArray[i], &HeapArray[last], temp, sizeof(TESAudio::SnapshotEntry));
                --HeapArray.size;
                BSTBinaryHeap_MoveDown(i);
            }
            removed = true;
            count = HeapArray.size;
            i = count;
        }
    }

    return removed;
}
}   // namespace f4m_140c95370

// @f4 0x140c95410
// RemoveFirstEqual<BGSMusicType *,ArrayEqualFunctor<BGSMusicType *,BGSMusicType *>,BSTSmallArrayHeapAllocator<16>,BGSMusicType *>   bstarrayalg.h:409
namespace f4m_140c95420 {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr_140c95420 {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool target_140c95420(InlineArr_140c95420* self, const uint64_t& val) {
    int32_t found = -1;
    for (uint32_t i = 0; i < self->size && found == -1; ++i) {
        uint64_t* p = (self->flags & 0x80000000u) ? self->inlineBuf : self->ptr;
        if (p[i] == val) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)self, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace f4m_140c95420

// @f4 0x140c95480
// RemoveFirstEqual<BGSMusicType *,BSTSmallArrayHeapAllocator<16>,BGSMusicType *>   bstarrayalg.h:417
namespace f4m_140c95490 {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr_140c95420 {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool RemoveFirstEqual_f(InlineArr_140c95420* self, const uint64_t& val) {
    int32_t found = -1;
    for (uint32_t i = 0; i < self->size && found == -1; ++i) {
        uint64_t* p = (self->flags & 0x80000000u) ? self->inlineBuf : self->ptr;
        if (p[i] == val) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)self, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace f4m_140c95490

// @f4 0x140c954f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:438
namespace f4m_140c95500 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c95500

// @f4 0x140c95660
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:438
namespace f4m_140c95670 {
struct ScatterEntry_140c95670 {
    uint64_t key;
    ScatterEntry_140c95670* next;

    ScatterEntry_140c95670(const uint64_t& newKey, ScatterEntry_140c95670* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c95670;
extern ScatterEntry_140c95670* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140c95670* table, ScatterEntry_140c95670* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140c95670 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c95670* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140c95670* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140c95670::InsertEntry(ScatterEntry_140c95670* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c95670* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c95670(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c95670* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c95670* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140c95670* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c95670(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c95670), entry, sizeof(ScatterEntry_140c95670));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c95670(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95670

// @f4 0x140c95790
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,   bstscattertable.h:438
namespace f4m_140c957a0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_3(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_3(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_3(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c957a0

// @f4 0x140c95900
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_140c95910 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c95910

// @f4 0x140c95a70
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:438
namespace f4m_140c95a80 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_5(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_5(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95a80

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

// @f4 0x140c95dc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:438
namespace f4m_140c95dd0 {
struct RefCounted_140c95dd0 {
    volatile long refCount;
};

struct SmartPtr_140c95dd0 {
    RefCounted_140c95dd0* ptr;

    SmartPtr_140c95dd0(const SmartPtr_140c95dd0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_140c95dd0 value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_140c95dd0& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(SmartPtr_140c95dd0* dst, const SmartPtr_140c95dd0* src);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95dd0* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95dd0* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95dd0

// @f4 0x140c95f50
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:438
namespace f4m_140c95f60 {
struct ScatterEntry_140c95f60 {
    uint32_t key;
    ScatterEntry_140c95f60* next;
    ScatterEntry_140c95f60(const uint32_t& newKey, ScatterEntry_140c95f60* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c95f60;
extern ScatterEntry_140c95f60* BSTScatterTableKernel_GetNewEntry_7(ScatterTable_140c95f60* table, ScatterEntry_140c95f60* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c95f60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c95f60* sentinel;
    bool SetAt(ScatterEntry_140c95f60* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140c95f60
bool ScatterTable_140c95f60::SetAt(ScatterEntry_140c95f60* entries, uint32_t hash, const uint32_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c95f60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c95f60(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c95f60* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c95f60* freeEntry = BSTScatterTableKernel_GetNewEntry_7(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140c95f60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c95f60(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c95f60), entry, sizeof(ScatterEntry_140c95f60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c95f60(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95f60

// @f4 0x140c96080
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1058
namespace f4m_140c96090 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140c96090

// @f4 0x140c96110
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1058
namespace f4m_140c96120 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140c96120

// @f4 0x140c961a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BS   bstscattertable.h:1058
namespace f4m_140c961b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_140c961b0

// @f4 0x140c96230
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1058
namespace f4m_140c96240 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_140c96240

// @f4 0x140c962c0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:1058
namespace f4m_140c962d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_140c962d0

// @f4 0x140c96350
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:1058
namespace f4m_140c96360 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_7(object);
}
}   // namespace f4m_140c96360

// @f4 0x140c963e0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:1058
namespace f4m_140c963f0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_8(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_8(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_7(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_8(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_8(object);
}
}   // namespace f4m_140c963f0

// @f4 0x140c96470
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1058
namespace f4m_140c96480 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140c96480

// @f4 0x140c96500
// TESAudio::DuckingMgmt::DuckingAttenManager::Update<<lambda_1b69ba9569319f3df2c25097e19a456b> >   tesaudio.cpp:2493
namespace f4m_140c96510 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
void lambda_1b69ba95_op_call(void* target, uint16_t value, uint16_t extra);

void DuckingMgmt_DuckingAttenManager_Update(uint16_t* current, uint16_t value, void* target)
{
    if (*current != value)
    {
        uint16_t extra = value > *current ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
        lambda_1b69ba95_op_call(target, value, extra);
        *current = value;
    }
}
}   // namespace f4m_140c96510

// @f4 0x140c96550
// TESAudio::DuckingMgmt::DuckingAttenManager::Update<<lambda_32a83c724b88de3d59cecd1adc3f7e61> >   tesaudio.cpp:2493
namespace f4m_140c96560 {
extern "C" uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern "C" uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
extern "C" void lambda_32a83c72_op_call(void* self, uint16_t value, uint16_t limit);

extern "C" void DuckingMgmt_DuckingAttenManager_Update_2(uint16_t* self, uint16_t value, void* arg)
{
    uint16_t current = *self;
    if (current != value) {
        uint16_t limit = TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
        if (value > current) {
            limit = TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
        }
        lambda_32a83c72_op_call(arg, value, limit);
        *self = value;
    }
}
}   // namespace f4m_140c96560

// @f4 0x140c965a0
// TESAudio::DuckingMgmt::DuckingAttenManager::Update<<lambda_51baddc5ef87cbb50ad1cc970d7e622f> >   tesaudio.cpp:2493
namespace f4m_140c965b0 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;   // id used when the value rises
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;   // id used when the value falls
extern char DAT_143787e60;

struct Notifier_140c965b0
{
    void* handle;

    void BSSoundCategoryHandle_ctor(void* source);                                 // binds to the source
    void BSSoundCategoryHandle_FadeTo(void* unused, uint32_t value, uint32_t id);    // sends the change
};

// Sets the 16-bit value; a change is reported with the rising or falling id.
void DuckingMgmt_DuckingAttenManager_Update_3(uint16_t* current, uint16_t value)
{
    if (*current == value)
        return;
    uint16_t id = value > *current ? TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS : TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
    Notifier_140c965b0 notifier;
    notifier.BSSoundCategoryHandle_ctor(&DAT_143787e60);
    notifier.BSSoundCategoryHandle_FadeTo(0, value, id);
    *current = value;
}
}   // namespace f4m_140c965b0

// @f4 0x140c96610
// TESAudio::DuckingMgmt::DuckingAttenManager::Update<<lambda_71af75516822bbcbe069433377a4b461> >   tesaudio.cpp:2493
namespace f4m_140c96620 {
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
extern uint16_t TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
uint64_t BGSAudio_QHolotapeSoundCategory(void);
void BSSoundCategoryHandle_ctor(uint64_t, uint64_t);
void BSSoundCategoryHandle_FadeTo(uint64_t, uint64_t, uint64_t, uint64_t);

void DuckingMgmt_DuckingAttenManager_Update_4(uint16_t *arg1,uint16_t arg2)
{
  int64_t value1;
  uint16_t value2;
  uint8_t value3 [8];
  
  if (*arg1 != arg2) {
    value2 = TESAudio_DuckingMgmt_usDialogDuckingFadeUpMS;
    if (arg2 > *arg1) {
      value2 = TESAudio_DuckingMgmt_usDialogDuckingFadeDownMS;
    }
    value1 = BGSAudio_QHolotapeSoundCategory();
    if ((value1 != 0) && (value1 + 0x30 != 0)) {
      BSSoundCategoryHandle_ctor((uint64_t)(value3), (uint64_t)(value1 + 0x30));
      BSSoundCategoryHandle_FadeTo((uint64_t)(value3), (uint64_t)(0), (uint64_t)(arg2), (uint64_t)(value2));
    }
    *arg1 = arg2;
  }
  return;
}
}   // namespace f4m_140c96620

// @f4 0x140c96710
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:43
namespace f4m_140c96720 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140c96720

// @f4 0x140c96740
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c96750 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c96750

// @f4 0x140c96760
// BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>::BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140c96770 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140c96770(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140c96770

// @f4 0x140c967c0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPo   bstarray.inl:56
namespace f4m_140c967d0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_3(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140c967d0

// @f4 0x140c968b0
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio   bstbinaryheap.inl:42
namespace f4m_140c968c0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140c968c0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140c968c0

// @f4 0x140c96910
// BSTDefaultBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor>::BSTDefaultBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636   bstbinaryheap.h:143
namespace f4m_140c96920 {
// Internal helpers of the array/allocator pair, called by placeholder address.
extern "C" {
void BSTArrayHeapAllocator_ctor(void* base);
void BSTArrayBase_ctor(void* allocator);
bool BSTArrayBase_InitialReserve(void* allocator, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t count, uint32_t itemSize);
}

// Layout of the array object: the base fields precede the embedded allocator.
struct HeapArrayObject {
    uint32_t size;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    BSTArrayHeapAllocator allocator;
};

// src: unknown; the name is a placeholder for 0x140c96920.
void* BSTDefaultBinaryHeap_ctor(void* array, uint32_t count)
{
    HeapArrayObject* self = (HeapArrayObject*)array;
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->allocator);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(
        (BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(&self->allocator, functor, count, sizeof(BSTArrayHeapAllocator));
    return self;
}
}   // namespace f4m_140c96920

// @f4 0x140c96a10
// BSTDefaultScrapScatterTable<BGSScene const *,float>::BSTDefaultScrapScatterTable<BGSScene const *,float>   bstscraphashmap.h:63
namespace f4m_140c96a20 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140c96a20

// @f4 0x140c96b60
// BSTHashMapBase<BSTHashMapTraits<BGSScene const *,float,BSTDefaultScrapScatterTable<BGSScene const *,float> > >::BSTHashMapBase<BSTHashMapTraits<BGSScene const *,float,BSTDefaultScrapScatterTable<BGSSc   bsthashmap.h:153
namespace f4m_140c96b70 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140c96b70

// @f4 0x140c96be0
// BSTPriorityQueue<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTDefaultBinaryHeap>::BSTPriorityQueue<TESAudio::`anonymous namespace'::SnapshotEntry,TES   bstpriorityqueue.h:91
namespace f4m_140c96bf0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140c96bf0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140c96bf0

// @f4 0x140c96d80
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1012
namespace f4m_140c96d90 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1437881fc;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_140c96d90 {
    uint64_t payload[2];
    ScrapEntry_140c96d90* next;
};

struct ScrapStorage_140c96d90 {
    ScrapHeap* heap;
    ScrapEntry_140c96d90* entries;

    ScrapStorage_140c96d90() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_140c96d90 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_140c96d90 storage;

    void ClearEntries() {
        ScrapEntry_140c96d90* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_140c96d90(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_140c96d90(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_140c96d90::ScrapTable_140c96d90(uint32_t initialSize)
    : capacity(CalcPow2Cap_140c96d90(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1437881fc),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_140c96d90*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_140c96d90), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_140c96d90

// @f4 0x140c97230
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSScene const *,float,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSScene const *,float,BSTScatterTableD   bstscraphashmap.h:32
namespace f4m_140c97240 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140c97240

// @f4 0x140c97270
// BSTScrapHashMap<BGSScene const *,float>::BSTScrapHashMap<BGSScene const *,float>   bstscraphashmap.h:83
namespace f4m_140c97280 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140c97280

// @f4 0x140c973b0
// BSTSmallArray<BGSMusicType *,2>::BSTSmallArray<BGSMusicType *,2>   bstsmallarray.inl:129
namespace f4m_140c973c0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140c973c0

// @f4 0x140c974d0
// TESAudio::DuckingMgmt::AttenInstancedIni::AttenInstancedIni   tesaudio.cpp:2458
namespace f4m_140c974e0 {
uint64_t DuckingMgmt_InstancedIni_BuildSettingName(uint64_t);
uint64_t SettingT_ctor(uint64_t, uint64_t, float);

extern unsigned char DAT_142d34478[];
extern unsigned char DAT_142d34488[];

uint64_t DuckingMgmt_AttenInstancedIni_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x22) - 0x22) = reinterpret_cast<uintptr_t>(DAT_142d34478);
    const uint64_t callResult1 = DuckingMgmt_InstancedIni_BuildSettingName((arg1 + 0x22));
    SettingT_ctor(arg1 + 0x8, callResult1, arg5);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d34488);
    return arg1;
}
}   // namespace f4m_140c974e0

// @f4 0x140c97520
// `anonymous namespace'::AudioPrefSetting::AudioPrefSetting   tesaudio.cpp:764
namespace f4m_140c97530 {
// One INI preference setting (src: RTTI: SettingT<INIPrefSettingCollection>).
struct UnkSettingInner_140c97530
{
    void* vtable;      // 0x00
    float value;       // 0x08
    char* name;        // 0x10
};

struct UnkSetting_140c97530
{
    void* vtable;                            // 0x00
    float value;                             // 0x08
    char* name;                              // 0x10
    UnkSettingInner_140c97530 innerSetting;  // 0x18
    char firstName[0x0F];                    // 0x30
    char secondName[0x10];                   // 0x3F
};

// The collection every INI preference setting registers itself with (src: RTTI).
struct UnkSettingCollection_140c97530
{
    virtual void Unknown00();
    virtual void Register(UnkSetting_140c97530* setting);
};

extern char DAT_142c556f0;            // vtable of the setting type (src: RTTI)
extern UnkSettingCollection_140c97530* SettingT_pCollection;
extern char* DAT_143787c30;           // first name prefix
extern char* DAT_143787c38;           // second name prefix
extern char* DAT_143787c40;           // name suffix
extern uint32_t DAT_145a6b07c;        // number woven into the generated names
extern float DAT_142c48d60;           // default value of the inner setting
extern __declspec(thread) int32_t etMemContextS;  // this thread's allocation context

int BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void SettingT_InitCollection();
void SettingT_ctor_2(UnkSettingInner_140c97530* setting, const char* name, float value);

// Builds a pref setting and the sub-setting that shares its generated name.
UnkSetting_140c97530* AudioPrefSetting_ctor(UnkSetting_140c97530* setting)
{
    char* generatedName = setting->firstName;
    BSsprintf(generatedName, 0x0F, "%s%u%s", DAT_143787c30, DAT_145a6b07c, DAT_143787c40);
    setting->name = generatedName;
    setting->value = 0.0f;
    setting->vtable = &DAT_142c556f0;

    int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(setting);
    etMemContextS = previousContext;

    BSsprintf(setting->secondName, 0x10, "%s%u%s", DAT_143787c38, DAT_145a6b07c, DAT_143787c40);
    SettingT_ctor_2(&setting->innerSetting, setting->secondName, DAT_142c48d60);
    ++DAT_145a6b07c;
    return setting;
}
}   // namespace f4m_140c97530

// @f4 0x140c97730
// TESAudio::DuckingMgmt::DuckingAttenSettings::DuckingAttenSettings   tesaudio.cpp:2529
namespace f4m_140c97740 {
extern int BSsprintf(char* buffer, size_t capacity, const char* format, ...);

struct FloatIniSetting {
    void* dispatch;
    union {
        float number;
        const char* text;
    } value;
    const char* key;

    void SettingT_ctor(const char* name, float initial);
};

namespace TESAudio {
namespace DuckingMgmt {

class InstancedIni {
public:
    virtual void Apply(const FloatIniSetting& setting) = 0;

    InstancedIni(const char* prefix, const char* suffix, const char* section, float initial)
    {
        char* key = name;
        if (prefix && strlen(prefix) + strlen(suffix) + strlen(section) < sizeof(name))
            BSsprintf(key, sizeof(name), "%s%s%s", prefix, suffix, section);
        setting.SettingT_ctor(key, initial);
        state = 0;
    }

private:
    FloatIniSetting setting;
    unsigned short state;
    char name[64];
};

class AttenInstancedIni : public InstancedIni {
public:
    virtual void Apply(const FloatIniSetting& setting);
    AttenInstancedIni(const char* prefix, const char* suffix, const char* section, float initial)
        : InstancedIni(prefix, suffix, section, initial) {}
};

struct AttenuationSettings {
    AttenInstancedIni background, holotape, normalVoice, highVoice;
};

}
}

using TESAudio::DuckingMgmt::AttenuationSettings;

AttenuationSettings DuckingMgmt_DuckingAttenSettings_ctor(const char* prefix, float background, float holotape,
                                 float normalVoice, float highVoice)
{
    using TESAudio::DuckingMgmt::AttenInstancedIni;
    AttenuationSettings settings = {
        AttenInstancedIni(prefix, "BGFXAtten", ":Audio", background),
        AttenInstancedIni(prefix, "HoloAtten", ":Audio", holotape),
        AttenInstancedIni(prefix, "NHLVAtten", ":Audio", normalVoice),
        AttenInstancedIni(prefix, "HLVAtten", ":Audio", highVoice)
    };
    return settings;
}
}   // namespace f4m_140c97740

// @f4 0x140c979a0
// TESAudio::DuckingMgmt::InstancedIni::InstancedIni   tesaudio.cpp:2432
namespace f4m_140c979b0 {
uint64_t DuckingMgmt_InstancedIni_BuildSettingName(uint64_t);
uint64_t SettingT_ctor(uint64_t, uint64_t, float);

extern unsigned char DAT_142d34478[];

uint64_t DuckingMgmt_InstancedIni_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x22) - 0x22) = reinterpret_cast<uintptr_t>(DAT_142d34478);
    const uint64_t callResult1 = DuckingMgmt_InstancedIni_BuildSettingName((arg1 + 0x22));
    SettingT_ctor(arg1 + 0x8, callResult1, arg5);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(0);
    return arg1;
}
}   // namespace f4m_140c979b0

// @f4 0x140c97a00
// MenuModeCounterChangedEvent::MenuModeCounterChangedEvent   ui.h:131
namespace f4m_140c97a10 {
extern "C" {
    void BSFixedString_ctor(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* MenuModeCounterChangedEvent_ctor(BSFixedString* self, void* arg_rdx, uint8_t arg_r8b) {
    BSFixedString_ctor(self);
    self->unk_field_8 = arg_r8b;
    return self;
}
}   // namespace f4m_140c97a10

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

// @f4 0x140c97ad0
// TESAudio::VoiceCategoryMgmt::SpeechEntry::SpeechEntry   tesaudio.cpp:2083
namespace f4m_140c97ae0 {
template<int, int> class BSUntypedPointerHandle;
template<class Object, class Handle> class BSPointerHandle { unsigned handle; };
class TESObjectREFR {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > Handle;
    Handle GetHandle();
};
class BSSoundHandle { unsigned iSoundID; bool bAssumeSuccess; unsigned char eState; };
class BGSScene;
class TESTopic {
public:
    char formAndFullName[48];
    unsigned char dialogueFlags, category;
    unsigned short subtype;
    static bool PlayerTopicInteresting(TESTopic* topic) {
        if (!topic || (topic->dialogueFlags & 6) == 2) return false;
        int type = topic->subtype;
        if (type >= 25 && type <= 45) return false;
        bool interesting = true;
        if (type >= 105 && (type <= 107 || unsigned(type - 110) <= 2)) interesting = false;
        return interesting;
    }
};
class BGSSoundOutput {
public:
    char formAndInterface[40];
    void *pAttenuation, *pSpeakerOutputArrays, *pEffectChain;
    unsigned uiFlags, eMode;
    bool AvoidsDucking() const { return static_cast<bool>((uiFlags >> 7) & 1); }
    bool Dialogue() const { return static_cast<bool>((uiFlags >> 6) & 1); }
};
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
namespace TESAudio { namespace VoiceCategoryMgmt {
bool IsInterestingScene(BGSScene*);
bool TopicIsNotInteresting(const TESTopic*);
class SpeechEntry {
    unsigned refs;
    TESObjectREFR::Handle SpeakerRef;
    BSSoundHandle VoiceSound;
    unsigned __int64 GraceEndTime;
    bool TreatAsDialogue, SceneInteresting, DoNotHighlight, AvoidsDucking, AtListener;
public:
    SpeechEntry(TESObjectREFR&, BSSoundHandle, BGSScene*, TESTopic*, const BGSSoundOutput*);
};
// src: PC_PDB_2019 0x140c97ae0
SpeechEntry::SpeechEntry(TESObjectREFR& arSpeakerRef, BSSoundHandle aVoiceSound, BGSScene* apVoiceScene, TESTopic* apTopic, const BGSSoundOutput* apOutputModel)
    : refs(0), SpeakerRef(arSpeakerRef.GetHandle()), VoiceSound(aVoiceSound), GraceEndTime(GetTickCount64() + 1000),
      TreatAsDialogue(false), SceneInteresting(false), DoNotHighlight(false), AvoidsDucking(apOutputModel && apOutputModel->AvoidsDucking()), AtListener(false) {
    if (&arSpeakerRef == TESObjectREFR_pPlayerRefr) DoNotHighlight = !TESTopic::PlayerTopicInteresting(apTopic);
    else if ((apOutputModel && ((apOutputModel->eMode == 1 && !(apOutputModel->uiFlags & 1)) || apOutputModel->Dialogue())) || (apTopic && (apTopic->dialogueFlags & 6) == 4)) TreatAsDialogue = true;
    else if (IsInterestingScene(apVoiceScene) || (apTopic && (apTopic->dialogueFlags & 6) == 6)) SceneInteresting = true;
    else DoNotHighlight = TopicIsNotInteresting(apTopic);
}
}}
}   // namespace f4m_140c97ae0

// @f4 0x140c97c20
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount> >::~AsKeyStorage<BSPoint   handletypes.h:126
namespace f4m_140c97c30 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTScatterTableBase_dtor(void* self) throw();

struct Shared_140c97c30
{
    volatile long refCount;
    long pad[3];
    char body[8];
};

struct Holder_140c97c30
{
    void* pad;
    Shared_140c97c30* shared;

    void HandleDetail_AsKeyStorage_dtor();
};

void Holder_140c97c30::HandleDetail_AsKeyStorage_dtor()
{
        Shared_140c97c30* p = shared;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            BSTScatterTableBase_dtor(p->body);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
}
}   // namespace f4m_140c97c30

// @f4 0x140c97c80
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount> >::~AsKeyStorage   handletypes.h:126
namespace f4m_140c97c90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HandleDetail_AsKeyStorage_dtor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((value1 + 0x4), 0x1F4);
            }
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140c97c90

// @f4 0x140c97cf0
// BSStaticStringT<128>::~BSStaticStringT<128>
namespace f4m_140c97d00 {
struct FUN_140c97d00_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void BSStaticStringT_dtor(FUN_140c97d00_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace f4m_140c97d00

// @f4 0x140c97d10
// BSStringT<char,128,FixedLengthMemoryManagementPol>::~BSStringT<char,128,FixedLengthMemoryManagementPol>   bsstring.h:670
namespace f4m_140c97d20 {
struct FUN_140c97d00_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void BSStringT_dtor(FUN_140c97d00_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace f4m_140c97d20

// @f4 0x140c97d30
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::~BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:155
namespace f4m_140c97d40 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c97d40 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140c97d40 {
    void BSTArray_dtor();

    SmallArrayAllocator_140c97d40 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140c97d40::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140c97d40

// @f4 0x140c97d70
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::~BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c97d80 {
struct BSISoundOutputModel;  // BSISoundOutputModel
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSISoundOutputModelPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c97d80

// @f4 0x140c97db0
// BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>::~BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c97dc0 {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESAudio_Anonymous_namespace_SnapshotEntryArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140c97dc0

// @f4 0x140c97df0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartP   bstarray.inl:155
namespace f4m_140c97e00 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_4(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140c97e00

// @f4 0x140c97e90
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::~BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudi   bstbinaryheap.inl:48
namespace f4m_140c97ea0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTBinaryHeap_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140c97ea0

// @f4 0x140c97ed0
// BSTDefaultBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor>::~BSTDefaultBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x63
namespace f4m_140c97ee0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTDefaultBinaryHeap_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140c97ee0

// @f4 0x140c980b0
// BSTPriorityQueue<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTDefaultBinaryHeap>::~BSTPriorityQueue<TESAudio::`anonymous namespace'::SnapshotEntry,TE
namespace f4m_140c980c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTPriorityQueue_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140c980c0

// @f4 0x140c98160
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1024
namespace f4m_140c98170 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c98170

// @f4 0x140c98220
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1024
namespace f4m_140c98230 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_3(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c98230

// @f4 0x140c982e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BS   bstscattertable.h:1024
namespace f4m_140c982f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c982f0

// @f4 0x140c983a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1024
namespace f4m_140c983b0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_5(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140c983b0

// @f4 0x140c98440
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:1024
namespace f4m_140c98450 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c98450

// @f4 0x140c98520
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1024
namespace f4m_140c98530 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_6(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_7(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_6(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c98530

// @f4 0x140c98600
// BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTable   handletypes.h:144
namespace f4m_140c98610 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Holder_140c98610 {
    uint64_t unk00;
    void* ptr;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor(Holder_140c98610* self)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(p)) == 0) {
            BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(p) + 0x10);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
    }
}
}   // namespace f4m_140c98610

// @f4 0x140c98660
// BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount> >::~BSTScat   handletypes.h:144
namespace f4m_140c98670 {
// src: reasoned (refcounted block: count at 0x00, handle at 0x04)
struct SharedBlock_140c98670
{
    volatile long refCount; // 0x00
    int32_t       handle;   // 0x04, -1 when unset
};

extern uint8_t DAT_1438cc980[];   // the block allocator
extern int32_t DAT_1438cce00;     // its init state, 2 once ready

void BSSoundHandle_FadeOutAndRelease(int32_t* handle, uint32_t timeoutMs);
void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);

// src: reasoned
struct Holder_140c98670
{
    void BSTScatterTableDefaultKVStorage_dtor_2();

    void*                  unk00;
    SharedBlock_140c98670* block; // 0x08
};

// Drops the holder's reference; the last reference closes the handle and frees the block.
void Holder_140c98670::BSTScatterTableDefaultKVStorage_dtor_2()
{
    SharedBlock_140c98670* b = block;
    if (b && _InterlockedDecrement(&b->refCount) == 0)
    {
        if (b->handle != -1)
        {
            BSSoundHandle_FadeOutAndRelease(&b->handle, 500);
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, b, 0);
    }
}
}   // namespace f4m_140c98670

// @f4 0x140c98720
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorag   bstscattertable.h:73
namespace f4m_140c98730 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_140c98730_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_140c98730_Ref
{
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableEntry_dtor_2(FUN_140c98730_Struct* self)
{
    FUN_140c98730_Ref* p = reinterpret_cast<FUN_140c98730_Ref*>(self->unk08);
    self->unk10 = 0;
    if (p != nullptr)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
        {
            BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(p) + 0x10);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
    }
}
}   // namespace f4m_140c98730

// @f4 0x140c98780
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefault   bstscattertable.h:73
namespace f4m_140c98790 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((value1 + 0x4), 0x1F4);
            }
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140c98790

// @f4 0x140c988c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:753
namespace f4m_140c988d0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor()
{
}
}   // namespace f4m_140c988d0

// @f4 0x140c988d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:753
namespace f4m_140c988e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_2()
{
}
}   // namespace f4m_140c988e0

// @f4 0x140c988e0
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:753
namespace f4m_140c988f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_3()
{
}
}   // namespace f4m_140c988f0

// @f4 0x140c988f0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSScene const *,float,BSTScatterTableDefaultKVStorage> >::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSScene const *,float,BSTScatterTable   bstscraphashmap.h:33
namespace f4m_140c98900 {
// Does nothing (an empty override or callback).
void BSTScatterTableScrapAllocator_dtor()
{
}
}   // namespace f4m_140c98900

// @f4 0x140c98900
// BSTScrapHashMap<BGSScene const *,float>::~BSTScrapHashMap<BGSScene const *,float>   bstscraphashmap.h:88
namespace f4m_140c98910 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_5(void*);

void BSTScrapHashMap_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_5(&apArg1->m8);
}
}   // namespace f4m_140c98910

// @f4 0x140c98910
// BSTSet<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy>::~BSTSet<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy>
namespace f4m_140c98920 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_3(void*);

void BSTSet_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_3(&apArg1->m8);
}
}   // namespace f4m_140c98920

// @f4 0x140c98920
// BSTSet<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy>::~BSTSet<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy>
namespace f4m_140c98930 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_7(void*);

void BSTSet_dtor_2(Object* apArg1)
{
    BSTScatterTableBase_dtor_7(&apArg1->m8);
}
}   // namespace f4m_140c98930

// @f4 0x140c98930
// BSTSetBase<BSTSetTraits<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::~BSTSetBase<BSTSetTraits<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy,BSTScatterTabl   bstset.h:62
namespace f4m_140c98940 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_3(void*);

void BSTSetBase_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_3(&apArg1->m8);
}
}   // namespace f4m_140c98940

// @f4 0x140c98940
// BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::~BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTable   bstset.h:62
namespace f4m_140c98950 {
// src: PC_PDB_2019 0x140c98950
namespace TESAudio
{
    enum CategoryDuckingType : int;
}

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Policy> struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    // src: reasoned from heap-backed entry storage
    size_t allocationSize;
    Entry* entries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits
{
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
};

template <class Traits>
class BSTScatterTableBase : public Traits
{
protected:
    ~BSTScatterTableBase();

    // src: reasoned from scatter table storage and free slot tracking
    typename Traits::HashPolicy hash;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    typename Traits::Entry* sentinel;
    typename Traits::AllocatorType allocator;
};

template <class Key, class Value, class Policy, template <class> class Hash,
          template <class> class Allocator, unsigned Alignment>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Policy, Hash<Key>,
          Allocator<BSTScatterTableEntry<Key, Value, Policy> >, Alignment> >
{};

template <class Key, template <class> class Hash, template <class> class Allocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<Key, Key, BSTSetKeyValuePolicy, Hash, Allocator, 8> Table;
};

template <class Traits>
class BSTSetBase : public Traits, public Traits::Table
{
public:
    ~BSTSetBase();
};

typedef BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
                     BSTScatterTableHeapAllocator> DuckingTraits;

static_assert(sizeof(BSTSetBase<DuckingTraits>) == 48, "Unexpected ducking set size");

// src: PC_PDB_2019 0x140c98950
template <>
BSTSetBase<DuckingTraits>::~BSTSetBase()
{
}
}   // namespace f4m_140c98950

// @f4 0x140c98950
// BSTSetKeyValuePolicy<BGSSoundCategory *,BGSSoundCategory *>::~BSTSetKeyValuePolicy<BGSSoundCategory *,BGSSoundCategory *>   bstset.h:31
namespace f4m_140c98960 {
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_dtor()
{
}
}   // namespace f4m_140c98960

// @f4 0x140c98960
// BSTSetKeyValuePolicy<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType>::~BSTSetKeyValuePolicy<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType>   bstset.h:31
namespace f4m_140c98970 {
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_dtor_2()
{
}
}   // namespace f4m_140c98970

// @f4 0x140c98970
// BSTSingletonImplicit<BGSPlayerMusicChanger>::~BSTSingletonImplicit<BGSPlayerMusicChanger>   bstsingleton.h:406
namespace f4m_140c98980 {
// Does nothing (an empty override or callback).
void BSTSingletonImplicit_dtor()
{
}
}   // namespace f4m_140c98980

// @f4 0x140c98980
// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:179
namespace f4m_140c98990 {
extern void* DAT_1459da110;

void BSTSingletonSDM_dtor()
{
    DAT_1459da110 = 0;
}
}   // namespace f4m_140c98990

// @f4 0x140c98990
// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState> > >::~BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSinglet   bstsingleton.h:92
namespace f4m_140c989a0 {
extern void* DAT_1459da110;

void BSTSingletonSDMBase_dtor()
{
    DAT_1459da110 = 0;
}
}   // namespace f4m_140c989a0

// @f4 0x140c989a0
// BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>::~BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>   bstsingleton.h:210
namespace f4m_140c989b0 {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_dtor()
{
}
}   // namespace f4m_140c989b0

// @f4 0x140c989b0
// BSTSmallArray<BGSMusicType *,2>::~BSTSmallArray<BGSMusicType *,2>
namespace f4m_140c989c0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c989c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140c989c0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_140c989c0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140c989c0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140c989c0

// @f4 0x140c989f0
// BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_140c98a00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTScatterTableBase_dtor((value1 + 0x10));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140c98a00

// @f4 0x140c98a50
// BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_140c98a60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((value1 + 0x4), 0x1F4);
            }
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140c98a60

// @f4 0x140c98ab0
// BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_140c98ac0 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTSmartPointer_dtor_3(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_140c98ac0

// @f4 0x140c98b10
// TESAudio::DuckingMgmt::AttenInstancedIni::~AttenInstancedIni
namespace f4m_140c98b20 {
void SettingT_InitCollection_2(char*);
void Setting_dtor(char*);
extern char DAT_142c4a930[];
extern char* SettingT_pCollection_2;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DuckingMgmt_AttenInstancedIni_dtor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142c4a930;
    SettingT_InitCollection_2(arg0);
    char* value2 = SettingT_pCollection_2;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, (arg0 + 0x8));
    Setting_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c98b20

// @f4 0x140c98b50
// `anonymous namespace'::AudioPrefSetting::~AudioPrefSetting
namespace f4m_140c98b60 {
uint64_t SettingT_InitCollection();
class DispatchInterface140c98b60_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t Setting_dtor(uint64_t);
class DispatchInterface140c98b60_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142c556f0[];
extern uint64_t SettingT_pCollection;

uint64_t AudioPrefSetting_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142c556f0);
    SettingT_InitCollection();
    const uint64_t value3 = SettingT_pCollection;
    reinterpret_cast<DispatchInterface140c98b60_30*>(value3)->Invoke(arg1 + 0x18);
    Setting_dtor(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c556f0);
    SettingT_InitCollection();
    const uint64_t value9 = SettingT_pCollection;
    reinterpret_cast<DispatchInterface140c98b60_51*>(value9)->Invoke(arg1);
    return Setting_dtor(arg1);
}
}   // namespace f4m_140c98b60

// @f4 0x140c98c70
// TESAudio::DuckingMgmt::DuckingAttenSettings::~DuckingAttenSettings
namespace f4m_140c98c80 {
// An INI setting entry.  src: RTTI (SettingT<INISettingCollection>)
struct IniSetting_140c98c80 {
    void* vtable;          // 0x00
    uint8_t unk08[0x60];
};

// The collection that settings register with.  src: RTTI
struct IniSettingCollection_140c98c80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(IniSetting_140c98c80* setting);   // 0x10
};

struct IniSettingGroup_140c98c80 {
    uint8_t unk00[8];
    IniSetting_140c98c80 settings[4];   // 0x08, stride 0x68
};

extern void* DAT_142c4a930[];
extern IniSettingCollection_140c98c80* SettingT_pCollection_2;

void SettingT_InitCollection_2();
void Setting_dtor(IniSetting_140c98c80* setting);

static inline void Destroy_140c98c80(IniSetting_140c98c80* setting)
{
    setting->vtable = DAT_142c4a930;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->unk10(setting);
    Setting_dtor(setting);
}

void DuckingMgmt_DuckingAttenSettings_dtor(IniSettingGroup_140c98c80* group)
{
    Destroy_140c98c80(&group->settings[3]);
    Destroy_140c98c80(&group->settings[2]);
    Destroy_140c98c80(&group->settings[1]);
    Destroy_140c98c80(&group->settings[0]);
}
}   // namespace f4m_140c98c80

// @f4 0x140c98d50
// TESAudio::DuckingMgmt::InstancedIni::~InstancedIni
namespace f4m_140c98d60 {
void SettingT_InitCollection_2(char*);
void Setting_dtor(char*);
extern char DAT_142c4a930[];
extern char* SettingT_pCollection_2;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DuckingMgmt_InstancedIni_dtor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142c4a930;
    SettingT_InitCollection_2(arg0);
    char* value2 = SettingT_pCollection_2;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, (arg0 + 0x8));
    Setting_dtor((arg0 + 0x8));
}
}   // namespace f4m_140c98d60

// @f4 0x140c98dd0
// `anonymous namespace'::NotInRegionFinder::~NotInRegionFinder
namespace f4m_140c98de0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void NotInRegionFinder_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::NotInRegionFinder_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140c98de0

// @f4 0x140c98e20
// TESAudio::VoiceCategoryMgmt::SpeechEntry::~SpeechEntry
namespace f4m_140c98e30 {
// Does nothing (an empty override or callback).
void VoiceCategoryMgmt_SpeechEntry_dtor()
{
}
}   // namespace f4m_140c98e30

// @f4 0x140c98e30
// `anonymous namespace'::TESAudioInitialLoadListener::~TESAudioInitialLoadListener
namespace f4m_140c98e40 {
// Object whose vtable is installed here (src: RTTI BSTEventSink<MainStatus::StageEvent>).
struct BSTEventSink_MainStatus_StageEvent {
    const void* const* vtable;
};

// vtable of BSTEventSink<MainStatus::StageEvent> (src: RTTI .?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
extern const void* const DAT_142c4df38[];

// src: RTTI (constructor of BSTEventSink<MainStatus::StageEvent> with nothing to do but install its vtable)
void ConstructBSTEventSink_MainStatus_StageEvent(BSTEventSink_MainStatus_StageEvent* object)
{
    object->vtable = DAT_142c4df38;
}
}   // namespace f4m_140c98e40

// @f4 0x140c98e40
// BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount> >::operator=   bstarray.inl:1690
namespace f4m_140c98e50 {
struct Object_140c98e50
{
    Object_140c98e50& BSTArrayIterator_op_assign(const Object_140c98e50& other);

    void* value; // 0x00
};

// Assignment.
Object_140c98e50& Object_140c98e50::BSTArrayIterator_op_assign(const Object_140c98e50& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140c98e50

// @f4 0x140c98e50
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefault   bstscattertable.h:75
namespace f4m_140c98e60 {
void BSTSmartPointer_op_assign_2(uint32_t*, uint32_t*);

void* BSTScatterTableEntry_op_assign(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    BSTSmartPointer_op_assign_2((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace f4m_140c98e60

// @f4 0x140c98e90
// BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140c98ea0 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140c98ea0 {
    volatile long refCount;
};

struct Cls_140c98ea0 {
    RefCounted_140c98ea0* ptr;
};

extern "C" Cls_140c98ea0* BSTSmartPointer_op_assign(Cls_140c98ea0* self, RefCounted_140c98ea0** src)
{
    RefCounted_140c98ea0* rax = *src;
    RefCounted_140c98ea0* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(rdi) + 0x10);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_140c98ea0

// @f4 0x140c98f10
// BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140c98f20 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140c98f20 {
    volatile long refCount;
};

struct Cls_140c98f20 {
    RefCounted_140c98f20* ptr;
};

extern "C" Cls_140c98f20* BSTSmartPointer_op_assign_3(Cls_140c98f20* self, RefCounted_140c98f20* value)
{
    RefCounted_140c98f20* old = self->ptr;
    if (value != old) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->ptr = value;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(old) + 0x10);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_140c98f20

// @f4 0x140c98f80
// BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140c98f90 {
extern "C" {
    void BSSoundHandle_FadeOutAndRelease(void* a, uint32_t size);
    void MemoryManager_Deallocate(void* a, void* b, void* c);
    void MemoryManager_UpdateInitState(void* a, void* b);
}

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;

struct RefObj {
    volatile long refCount;
    int32_t unk04;
};

struct RefPtr {
    RefObj* ptr;
};

RefPtr& BSTSmartPointer_op_assign_2(RefPtr* self, const RefPtr& other) {
    RefObj* newPtr = other.ptr;
    RefObj* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        self->ptr = newPtr;
        if (oldPtr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                if (oldPtr->unk04 != -1)
                    BSSoundHandle_FadeOutAndRelease(&oldPtr->unk04, 0x1F4);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, oldPtr, 0);
            }
        }
    }
    return *self;
}
}   // namespace f4m_140c98f90

// @f4 0x140c99000
// BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140c99010 {
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, uint32_t value);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140c99010 {
    void* ptr;
};

struct RefCounted_140c99010 {
    volatile long refCount;
    uint32_t unk04;
};

extern "C" Cls_140c99010* BSTSmartPointer_op_assign_4(Cls_140c99010* self, RefCounted_140c99010* value)
{
    RefCounted_140c99010* old = static_cast<RefCounted_140c99010*>(self->ptr);
    if (value != old) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->ptr = value;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (old->unk04 != 0xFFFFFFFFU) {
                    BSSoundHandle_FadeOutAndRelease(&old->unk04, 0x1f4);
                }
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_140c99010

// @f4 0x140c995b0
// `anonymous namespace'::KillEmAll::operator()   tesaudio.cpp:159
namespace f4m_140c995c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void KillEmAll_op_call(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        uint8_t value1 = *reinterpret_cast<uint8_t*>(arg0);
        if (value1 != 0) {
            BSSoundHandle_FadeOutAndRelease(arg2, 0x12C);
        }
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg2, false);
    }
}
}   // namespace f4m_140c995c0

// @f4 0x140c99610
// `anonymous namespace'::NotInRegionFinder::operator()   tesaudio.cpp:193
namespace f4m_140c99620 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSSoundHandle
{
public:
    bool FadeOutAndRelease(unsigned short ausFadeTime);

    unsigned int iSoundID;      // 0x00
    bool bAssumeSuccess;        // 0x04
    unsigned char eState;       // 0x05
};

namespace BSAudioUtil
{
unsigned short ClampFadeTimeSeconds(float afSeconds);
}

class TESForm
{
public:
    char pad00[0x14];
    uint32_t formID;            // 0x14
};

// region sound entry: first member is the sound form
struct RegionSoundEntry_140c99620
{
    TESForm* pSound;            // 0x00
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) const { return ((T*)data)[i]; }
};

class BSScrapArrayAllocator
{
public:
    void* pHeap;                // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

struct NotInRegionFinder_140c99620
{
    BSTArray<unsigned int, BSScrapArrayAllocator> NotFoundA;               // 0x00
    BSTArray<RegionSoundEntry_140c99620*, BSTArrayHeapAllocator>* pSounds; // 0x20

    BSContainer::ForEachResult NotInRegionFinder_op_call(unsigned int auiID, BSSoundHandle* apValue);
};

// `anonymous namespace'::NotInRegionFinder::operator() (Game/Audio/TESAudio.cpp); anonymous namespace type, so
// the target keeps its placeholder name.
// src: PC_PDB_2019 0x140c99620
BSContainer::ForEachResult NotInRegionFinder_140c99620::NotInRegionFinder_op_call(unsigned int auiID, BSSoundHandle* apValue)
{
    if (pSounds) {
        uint32_t uiFound = 0xffffffff;
        for (uint32_t i = 0; i < pSounds->size && uiFound == 0xffffffff; ++i) {
            if ((*pSounds)[i]->pSound->formID == auiID)
                uiFound = i;
        }
        if (uiFound == 0xffffffff) {
            apValue->FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(8.0f));
            uint32_t uiCapacity = NotFoundA.capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&NotFoundA);
            uint32_t uiIndex = NotFoundA.AddUninitialized(functor, uiCapacity, sizeof(unsigned int));
            if (uiIndex != 0xffffffff)
                new ((unsigned int*)NotFoundA.data + uiIndex) unsigned int(auiID);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c99620

// @f4 0x140c99740
// BSTEventSink<BGSActorDeathEvent>::`scalar deleting destructor'
namespace f4m_140c99750 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSActorDeathEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorDeathEvent@@@@)
template <>
class BSTEventSink<BGSActorDeathEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSActorDeathEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSActorDeathEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSActorDeathEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99750

// @f4 0x140c99790
// BSTEventSink<BGSHotloadCompletedEvent>::`scalar deleting destructor'
namespace f4m_140c997a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSHotloadCompletedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSHotloadCompletedEvent@@@@)
template <>
class BSTEventSink<BGSHotloadCompletedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSHotloadCompletedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSHotloadCompletedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSHotloadCompletedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c997a0

// @f4 0x140c997e0
// BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::`scalar deleting destructor'
namespace f4m_140c997f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BGSSoundCategoryUtils {
    struct MenuCategoryVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMenuCategoryVolumeChangedEvent@BGSSoundCategoryUtils@@@@)
template <>
class BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c997f0

// @f4 0x140c99830
// BSTEventSink<TESLoadGameEvent>::`scalar deleting destructor'
namespace f4m_140c99840 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TESLoadGameEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESLoadGameEvent@@@@)
template <>
class BSTEventSink<TESLoadGameEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESLoadGameEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESLoadGameEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESLoadGameEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99840

// @f4 0x140c99880
// BSTEventSink<MenuModeCounterChangedEvent>::`scalar deleting destructor'
namespace f4m_140c99890 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MenuModeCounterChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VMenuModeCounterChangedEvent@@@@)
template <>
class BSTEventSink<MenuModeCounterChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MenuModeCounterChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MenuModeCounterChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<MenuModeCounterChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99890

// @f4 0x140c998d0
// BSTScatterTableEntry<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c998e0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140c998e0

// @f4 0x140c99920
// BSTScatterTableEntry<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140c99930 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c99930

// @f4 0x140c99970
// BSTScatterTableEntry<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c99980 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object140c99980 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140c99980* BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140c99980* Object140c99980::BSTScatterTableEntry_scalar_deleting_destructor_4(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140c99980

// @f4 0x140c999c0
// BSTScatterTableEntry<BGSScene const *,float,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c999d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c999d0

// @f4 0x140c99a10
// BSTScatterTableEntry<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140c99a20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c99a20

// @f4 0x140c99a60
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorag
namespace f4m_140c99a70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            BSTScatterTableBase_dtor(&value->m10, apArg2);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c99a70

// @f4 0x140c99b10
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefault
namespace f4m_140c99b20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableEntry_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c99b20

// @f4 0x140c99b70
// BSTScatterTableEntry<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140c99b80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_8(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c99b80

// @f4 0x140c99bc0
// BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140c99bd0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSTSmartPointer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c99bd0

// @f4 0x140c99c60
// BGSPlayerMusicChanger::`scalar deleting destructor'
namespace f4m_140c99c70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2a2a8[];
extern uint8_t DAT_142d33ed0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BGSPlayerMusicChanger_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = DAT_142d33ed0;
    self[0] = DAT_142d2a2a8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c99c70

// @f4 0x140c99cc0
// `anonymous namespace'::CategoryPrefSettingApplier::`scalar deleting destructor'
namespace f4m_140c99cd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BGSSoundCategoryUtils {
    struct MenuCategoryVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMenuCategoryVolumeChangedEvent@BGSSoundCategoryUtils@@@@)
template <>
class BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVCategoryPrefSettingApplier@?A0x001ea148@@; in an anonymous namespace in the original)
class CategoryPrefSettingApplier : public BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~CategoryPrefSettingApplier() {}
};

// src: RTTI (slot 0 of CategoryPrefSettingApplier's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CategoryPrefSettingApplier* object, unsigned int flags)
{
    object->CategoryPrefSettingApplier::~CategoryPrefSettingApplier();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99cd0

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

// @f4 0x140c99d60
// `anonymous namespace'::ChildMarkerSet::`scalar deleting destructor'
namespace f4m_140c99d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor(void*);

void* ChildMarkerSet_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c99d70

// @f4 0x140c99dc0
// `anonymous namespace'::PlayerOPMMgr::HotloadRefresher::`scalar deleting destructor'
namespace f4m_140c99dd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSHotloadCompletedEvent;

// src: RTTI (BSTEventSink<BGSHotloadCompletedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* PlayerOPMMgr_HotloadRefresher_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSHotloadCompletedEvent>::PlayerOPMMgr_HotloadRefresher_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140c99dd0

// @f4 0x140c99e10
// `anonymous namespace'::MenuModeHandler::MenuModeCounterListener::`scalar deleting destructor'
namespace f4m_140c99e20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MenuModeCounterChangedEvent;

// src: RTTI (BSTEventSink<MenuModeCounterChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* MenuModeHandler_MenuModeCounterListener_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<MenuModeCounterChangedEvent>::MenuModeHandler_MenuModeCounterListener_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140c99e20

// @f4 0x140c99e60
// `anonymous namespace'::NonDialogSubCategory::`scalar deleting destructor'
namespace f4m_140c99e70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSISoundCategory@@)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory() {}
};

// src: RTTI (.?AUNonDialogSubCategory@?A0x001ea148@@; in an anonymous namespace in the original)
struct NonDialogSubCategory : public BSISoundCategory {
public:
    virtual ~NonDialogSubCategory() {}
};

// src: RTTI (slot 0 of NonDialogSubCategory's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NonDialogSubCategory* object, unsigned int flags)
{
    object->NonDialogSubCategory::~NonDialogSubCategory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99e70

// @f4 0x140c99eb0
// TESAudio::`anonymous namespace'::RepeaterData::`scalar deleting destructor'
namespace f4m_140c99ec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

struct Object2
{
    int m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSoundHandle_FadeOutAndRelease(Object2*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESAudio_RepeaterData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)&apArg1->m4;
    if (sub->m0 != -1)
    {
        BSSoundHandle_FadeOutAndRelease(sub, 0x1f4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c99ec0

// @f4 0x140c99f20
// TESAudio::ScriptedMusicState::`scalar deleting destructor'
namespace f4m_140c99f30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TESAudio {
    class ScriptedMusicState;
}

void TESAudio_ScriptedMusicState_dtor(TESAudio::ScriptedMusicState* object);  // TESAudio::ScriptedMusicState's destructor

// src: RTTI (slot 0 of TESAudio::ScriptedMusicState's vtable, .?AVScriptedMusicState@TESAudio@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TESAudio::ScriptedMusicState* object, unsigned int flags)
{
    TESAudio_ScriptedMusicState_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99f30

// @f4 0x140c99f80
// TESAudio::VoiceCategoryMgmt::SpeechEntry::`scalar deleting destructor'
namespace f4m_140c99f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VoiceCategoryMgmt_SpeechEntry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c99f90

// @f4 0x140c99fd0
// `anonymous namespace'::TESAudioInitialLoadListener::`scalar deleting destructor'
namespace f4m_140c99fe0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MainStatus {
    struct StageEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
template <>
class BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVTESAudioInitialLoadListener@?A0x001ea148@@; in an anonymous namespace in the original)
class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~TESAudioInitialLoadListener() {}
};

// src: RTTI (slot 0 of TESAudioInitialLoadListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TESAudioInitialLoadListener* object, unsigned int flags)
{
    object->TESAudioInitialLoadListener::~TESAudioInitialLoadListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99fe0

// @f4 0x140c9a050
// BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c9a060 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c9a060

// @f4 0x140c9a0b0
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::Add   bstarray.inl:584
namespace f4m_140c9a0c0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage_140c9a0c0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140c9a0c0> SmallPointerAllocator_140c9a0c0;

// An array of up to 2 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140c9a0c0 : public SmallPointerStorage_140c9a0c0
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(SmallPointerArray_140c9a0c0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140c9a0c0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140c9a0c0

// @f4 0x140c9a130
// BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c9a140 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_4(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_140c9a140

// @f4 0x140c9a1a0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c9a1b0 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace TESAudio {
namespace VoiceCategoryMgmt {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class SpeechEntry : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> TESAudio_VoiceCategoryMgmt_SpeechEntryPtr;

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t TESAudio_VoiceCategoryMgmt_SpeechEntryPtrArray::Add(const TESAudio_VoiceCategoryMgmt_SpeechEntryPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESAudio_VoiceCategoryMgmt_SpeechEntryPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESAudio_VoiceCategoryMgmt_SpeechEntryPtr*>(data)[index]) TESAudio_VoiceCategoryMgmt_SpeechEntryPtr(item);
    }
    return index;
}
}   // namespace f4m_140c9a1b0

// @f4 0x140c9a230
// BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a240 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuModeCounterChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace f4m_140c9a240

// @f4 0x140c9a270
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a280 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140c9a280

// @f4 0x140c9a2b0
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a2c0 {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSISoundOutputModelPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSISoundOutputModel*));
}
}   // namespace f4m_140c9a2c0

// @f4 0x140c9a2f0
// BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a300 {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESAudio_Anonymous_namespace_SnapshotEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TESAudio::`anonymous_namespace'::SnapshotEntry) */);
}
}   // namespace f4m_140c9a300

// @f4 0x140c9a330
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c9a340 {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c9a340

// @f4 0x140c9a370
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a380 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a380

// @f4 0x140c9a3c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a3d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a3d0

// @f4 0x140c9a410
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a420 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a420

// @f4 0x140c9a460
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a470 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a470

// @f4 0x140c9a4b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:1665
namespace f4m_140c9a4c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a4c0

// @f4 0x140c9a500
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRef   bstscattertable.h:1665
namespace f4m_140c9a510 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a510

// @f4 0x140c9a550
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140c9a560 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c9a560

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

// @f4 0x140c9a790
// TESAudio::DuckingMgmt::InstancedIni::BuildSettingName   tesaudio.cpp:2392
namespace f4m_140c9a7a0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

char* DuckingMgmt_InstancedIni_BuildSettingName(char* buffer, const char* a, const char* b, const char* c)
{
    if (a && b && c)
    {
        size_t la = strlen(a);
        size_t lb = strlen(b);
        size_t lc = strlen(c);
        if (la + lb + lc < 0x40)
            FormatTextBuffer(buffer, 0x40, "%s%s%s", a, b, c);
    }
    return buffer;
}
}   // namespace f4m_140c9a7a0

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

// @f4 0x140c9a890
// TESAudio::VoiceCategoryMgmt::SpeechEntry::CheckExpired   tesaudio.cpp:2105
namespace f4m_140c9a8a0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u10;
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
unsigned char BSSoundHandle_IsValid(void*);

unsigned char VoiceCategoryMgmt_SpeechEntry_CheckExpired(Object* apThis)
{
	unsigned __int64 r0 = GetTickCount64();
	unsigned __int64 v0 = r0 - apThis->u10;
	unsigned char r1 = BSSoundHandle_IsValid(&apThis->k8);
	if (!(unsigned char)r1)
	{
	if ((__int64)v0 >= 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140c9a8a0

// @f4 0x140c9a8e0
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::Clear   bstarray.inl:1188
namespace f4m_140c9a8f0 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c9a8f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_140c9a8f0 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_140c9a8f0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140c9a8f0::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140c9a8f0

// @f4 0x140c9a920
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c9a930 {
struct BSISoundOutputModel;  // BSISoundOutputModel

// BSTArray<BSISoundOutputModel*, BSTArrayHeapAllocator>
struct BSISoundOutputModelPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSISoundOutputModelPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c9a930

// @f4 0x140c9a950
// BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c9a960 {
struct TESAudio_Anonymous_namespace_SnapshotEntry;  // TESAudio::`anonymous_namespace'::SnapshotEntry

// BSTArray<TESAudio::`anonymous_namespace'::SnapshotEntry, BSTArrayHeapAllocator>
struct TESAudio_Anonymous_namespace_SnapshotEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESAudio_Anonymous_namespace_SnapshotEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c9a960

// @f4 0x140c9a980
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c9a990 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_Clear(Object* apArg1, unsigned char apArg2)
{
    Object2* value8 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value7 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value6;
            do
            {
                value6 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                    }
                    value6 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_140c9a990

// @f4 0x140c9aa50
// BSTPriorityQueue<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTDefaultBinaryHeap>::Clear   bstpriorityqueue.h:177
namespace f4m_140c9aa60 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTPriorityQueue_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140c9aa60

// @f4 0x140c9aaa0
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::ClearImpl   bstbinaryheap.inl:304
namespace f4m_140c9aab0 {
// src: REASONED; Clears the array and optionally frees its storage.
void BSTBinaryHeap_ClearImpl(void* array, bool releaseStorage) {
    if (static_cast<BSTArrayHeapAllocator*>(array)->data) {
        if (releaseStorage) {
            static_cast<BSTArrayHeapAllocator*>(array)->Deallocate();
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_140c9aab0

// @f4 0x140c9ac60
// BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>::Create   bstsingleton.h:217
namespace f4m_140c9ac70 {
// src: PC_PDB_2019 0x140c9ac70 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_145a6bb10;
extern uint64_t DAT_1459da110;
extern uint8_t DAT_142d33eb8[];
extern uint8_t DAT_145a6bb00[];
extern uint8_t DAT_145a6bb28[];
void BSTArrayBase_ctor(uint8_t*);

uint8_t* BSTSingletonSDMOpStaticBuffer_Create()
{
    DAT_145a6bb10 = 0x80000000u;
    DAT_1459da110 = (uint64_t)DAT_145a6bb00;
    *(uint64_t*)DAT_145a6bb00 = (uint64_t)DAT_142d33eb8;
    BSTArrayBase_ctor(DAT_145a6bb28);
    return DAT_145a6bb00;
}
}   // namespace f4m_140c9ac70

// @f4 0x140c9acb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9acc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9acc0

// @f4 0x140c9acf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9ad00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ad00

// @f4 0x140c9ad30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9ad40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ad40

// @f4 0x140c9ad70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9ad80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ad80

// @f4 0x140c9adb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:1666
namespace f4m_140c9adc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9adc0

// @f4 0x140c9adf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRef   bstscattertable.h:1666
namespace f4m_140c9ae00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ae00

// @f4 0x140c9ae30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140c9ae40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c9ae40

// @f4 0x140c9af40
// BSTArray<BSISoundOutputModel *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140c9af50 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140c9af50

// @f4 0x140c9af50
// BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140c9af60 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140c9af60

// @f4 0x140c9af60
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140c9af70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

template<>
// src: PC_PDB_2019 0x140c9af70
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SpeechPtr* next = static_cast<SpeechPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SpeechPtr();
}
}   // namespace f4m_140c9af70

// @f4 0x140c9b160
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:301
namespace f4m_140c9b170 {
// One entry of the hash map: key, value, chain link.
struct Entry140c9b170 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140c9b170* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140c9b170 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140c9b170* sentinel;   // 10 (end of chain)

    Entry140c9b170* BSTScatterTableKernel_GetAt_5(Entry140c9b170* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140c9b170* ScatterTable140c9b170::BSTScatterTableKernel_GetAt_5(Entry140c9b170* entries, uint32_t hash, const uint32_t& key)
{
    Entry140c9b170* result = NULL;
    if (entries != NULL)
    {
        Entry140c9b170* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140c9b170

// @f4 0x140c9b210
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_140c9b220 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c9b220

// @f4 0x140c9b270
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:301
namespace f4m_140c9b280 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_7(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c9b280

// @f4 0x140c9b2d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:301
namespace f4m_140c9b2e0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c9b2e0

// @f4 0x140c9b330
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:301
namespace f4m_140c9b340 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_9(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c9b340

// @f4 0x140c9b3e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1133
namespace f4m_140c9b3f0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140c9b3f0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140c9b3f0* next;
};

struct HashMap_140c9b3f0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140c9b3f0* sentinel;
    uint64_t unk18;
    HashMapEntry_140c9b3f0* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140c9b3f0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140c9b3f0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140c9b3f0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140c9b3f0

// @f4 0x140c9b470
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1133
namespace f4m_140c9b480 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140c9b480_Entry {
    uint64_t val;
    _140c9b480_Entry* next;
};

struct _140c9b480_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140c9b480_Entry* sentinel;
    uint64_t f18;
    _140c9b480_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140c9b480(const uint64_t* key, uint64_t* out);
};

bool _140c9b480_Table::Find_140c9b480(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC_2(&h, *key, 0);
    _140c9b480_Entry* found = 0;
    if (entries) {
        _140c9b480_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140c9b480

// @f4 0x140c9b500
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1133
namespace f4m_140c9b510 {
struct BGSScene;

struct SceneScatterEntry {
    const BGSScene* key;
    float value;
    SceneScatterEntry* next;
};

struct SceneScatterTable {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    SceneScatterEntry* sentinel;
    uint8_t pad18[0x8];
    SceneScatterEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(unsigned int* hash, uint64_t key, unsigned int seed);

struct SceneScatterTableBase {
    bool GetAtImpl(BGSScene const* const& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x140c9b510
bool SceneScatterTableBase::GetAtImpl(BGSScene const* const& aKey, float& aValue) const
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, (uint64_t)aKey, 0);
    SceneScatterEntry* result = 0;
    SceneScatterEntry* entries = ((const SceneScatterTable*)this)->entries;
    if (entries) {
        SceneScatterEntry* entry = &entries[hash & (((const SceneScatterTable*)this)->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ((const SceneScatterTable*)this)->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_140c9b510

// @f4 0x140c9b5a0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:1133
namespace f4m_140c9b5b0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c9b5b0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c9b5b0* next;
};

struct HashMap_140c9b5b0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c9b5b0* sentinel;
    uint64_t unk18;
    HashEntry_140c9b5b0* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_140c9b5b0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_140c9b5b0* found = nullptr;
    if (map->entries) {
        HashEntry_140c9b5b0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c9b5b0

// @f4 0x140c9b640
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:1133
namespace f4m_140c9b650 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_3(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_140c9b650

// @f4 0x140c9b6e0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:1133
namespace f4m_140c9b6f0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_op_assign_2(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_4(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_op_assign_2(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_140c9b6f0

// @f4 0x140c9b780
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1133
namespace f4m_140c9b790 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_5(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_140c9b790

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

// @f4 0x140c9b830
// `anonymous namespace'::NonDialogSubCategory::GetCategoryAttenuation   tesaudio.cpp:285
namespace f4m_140c9b840 {
namespace BSISoundCategoryUtils { enum FadeType { kFadeCount = 6 }; }

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;   // slot 6
};

class SoundCategoryFormBase
{
public:
    virtual ~SoundCategoryFormBase();
    char pad08[0x28];
};

// A set of flag bits stored in an integer of type U.
template <class E, class U>
class BSTEnumSet
{
public:
    bool IsSet(E aeFlag) const { return (uiBits & aeFlag) != 0; }

    U uiBits;
};

namespace BSISoundCategoryFlags
{
enum Flag { kMuted = 1, kMutedINI = 2, kPaused = 4, kPausedINI = 8 };
}

class BGSSoundCategory : public SoundCategoryFormBase, public BSISoundCategory
{
public:
    BGSSoundCategory* pNext;   // 0x38
    char pad40[0x30];
    BSTEnumSet<BSISoundCategoryFlags::Flag, unsigned short> kFlags;   // 0x70
};

extern BSISoundCategory* DAT_145a6b0d8;

namespace
{
class NonDialogSubCategory : public BSISoundCategory
{
public:
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;

    char pad08[8];
    unsigned short usAttenuation[6];   // 0x10
    bool bFade0;
    bool bFade1;
    bool bFade2;
    bool bFade3;
};
}

// src: PC_PDB_2019 0x140c9b840
unsigned short NonDialogSubCategory::GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const
{
    unsigned int uiTotal = 0;
    if (aeType < BSISoundCategoryUtils::kFadeCount)
    {
        uiTotal = usAttenuation[static_cast<unsigned int>(aeType)];
    }
    else if (aeType == BSISoundCategoryUtils::kFadeCount)
    {
        if (bFade0 || bFade2 || bFade1 || bFade3)
        {
            uiTotal = 4000;
        }
        else
        {
            const unsigned short* pIter = usAttenuation;
            const unsigned short* pEnd = pIter + 6;
            for (; pIter != pEnd; ++pIter)
                uiTotal += *pIter;
            for (BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(DAT_145a6b0d8); uiTotal < 4000 && pCategory; pCategory = pCategory->pNext)
            {
                if (pCategory->kFlags.IsSet(BSISoundCategoryFlags::kPaused) || pCategory->kFlags.IsSet(BSISoundCategoryFlags::kMuted))
                {
                    uiTotal = 4000;
                    break;
                }
                for (unsigned int i = 0; i < 6; ++i)
                {
                    if (i > 2)
                        uiTotal += pCategory->GetCategoryAttenuation(static_cast<BSISoundCategoryUtils::FadeType>(i));
                }
            }
        }
    }
    if (uiTotal > 10000)
        return 10000;
    return static_cast<unsigned short>(uiTotal);
}
}   // namespace f4m_140c9b840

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

// @f4 0x140c9b980
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140c9b990 {
int64_t BSTArray_GetIndex(const uint64_t *const *left,
                      const uint64_t *const *right) {
  return *right - *left;
}
}   // namespace f4m_140c9b990

// @f4 0x140c9b990
// BSTSetBase<BSTSetTraits<BGSSoundCategory *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140c9b9a0 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c9b9a0 { uint64_t key; ScatterEntry_140c9b9a0* next; };

struct ScatterTable_140c9b9a0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c9b9a0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c9b9a0* entries;

    __forceinline ScatterEntry_140c9b9a0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_140c9b9a0* result = 0;
        if (entries) {
            ScatterEntry_140c9b9a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c9b9a0 {
    uint8_t pad0[0x8];
    ScatterTable_140c9b9a0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140c9b9a0(Owner_140c9b9a0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140c9b9a0

// @f4 0x140c9ba20
// BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140c9ba30 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140c9ba30 { uint32_t key; Entry_140c9ba30* next; };

struct Table_140c9ba30 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140c9ba30* sentinel;
    uint8_t pad18[0x8];
    Entry_140c9ba30* entries;

    __forceinline Entry_140c9ba30* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140c9ba30* result = 0;
        if (entries) {
            Entry_140c9ba30* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c9ba30 {
    uint8_t pad0[0x8];
    Table_140c9ba30 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140c9ba30(Owner_140c9ba30* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_140c9ba30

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

// @f4 0x140c9bae0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:236
namespace f4m_140c9baf0 {
// BSTScatterTableEntry<uint, BSSoundHandle*>: one slot of the hash table.
struct UintBSSoundHandleEntry {
    uint32_t key;
    void* value;
    UintBSSoundHandleEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSoundHandle*: the counts of a hash table.
struct UintBSSoundHandleEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSoundHandleEntry* GetNewEntry(UintBSSoundHandleEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSoundHandleEntry* UintBSSoundHandleEntryKernel::GetNewEntry(UintBSSoundHandleEntry* entries)
{
    UintBSSoundHandleEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c9baf0

// @f4 0x140c9bb40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:236
namespace f4m_140c9bb50 {
struct HashEntry_140c9bb50
{
    uint64_t value;     // 00
    HashEntry_140c9bb50* next;    // 08
};

struct HashTable_140c9bb50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c9bb50* BSTScatterTableKernel_GetNewEntry_2(HashTable_140c9bb50* table, HashEntry_140c9bb50* entries)
{
    HashEntry_140c9bb50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c9bb50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c9bb50

// @f4 0x140c9bb90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,   bstscattertable.h:236
namespace f4m_140c9bba0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_3(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_3(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c9bba0

// @f4 0x140c9bbf0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_140c9bc00 {
// BSTScatterTableEntry<BGSScene*, float>: one slot of the hash table.
struct BGSSceneFloatEntry {
    void* key;
    float value;
    BGSSceneFloatEntry* next;
};

// BSTScatterTableKernel for keys BGSScene* and values float: the counts of a hash table.
struct BGSSceneFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSceneFloatEntry* GetNewEntry(BGSSceneFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSceneFloatEntry* BGSSceneFloatEntryKernel::GetNewEntry(BGSSceneFloatEntry* entries)
{
    BGSSceneFloatEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c9bc00

// @f4 0x140c9bc50
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:236
namespace f4m_140c9bc60 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_5(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_140c9bc60

// @f4 0x140c9bcb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:236
namespace f4m_140c9bcc0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<`anonymous_namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c9bcc0

// @f4 0x140c9bd10
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:236
namespace f4m_140c9bd20 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<TESAudio::`anonymous_namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<TESAudio::`anonymous_namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c9bd20

// @f4 0x140c9bd70
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:236
namespace f4m_140c9bd80 {
struct HashEntry_140c9bd80
{
    uint64_t value;     // 00
    HashEntry_140c9bd80* next;    // 08
};

struct HashTable_140c9bd80
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c9bd80* BSTScatterTableKernel_GetNewEntry_7(HashTable_140c9bd80* table, HashEntry_140c9bd80* entries)
{
    HashEntry_140c9bd80* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c9bd80* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c9bd80

// @f4 0x140c9bdc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:171
namespace f4m_140c9bdd0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c9bdd0

// @f4 0x140c9bde0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:171
namespace f4m_140c9bdf0 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9bdf0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9bdf0(const Entry_140c9bdf0* a_it, const Entry_140c9bdf0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9bdf0* BSTScatterTableKernel_GetOccupied_2(Entry_140c9bdf0* a_begin, Entry_140c9bdf0* a_end)
{
    while (IsEmpty_140c9bdf0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9bdf0

// @f4 0x140c9be00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,   bstscattertable.h:171
namespace f4m_140c9be10 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_3(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c9be10

// @f4 0x140c9be20
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:171
namespace f4m_140c9be30 {
// BSTScatterTableKernel_GetOccupied_4: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9be30 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9be30(const Entry_140c9be30* a_it, const Entry_140c9be30* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9be30* BSTScatterTableKernel_GetOccupied_4(Entry_140c9be30* a_begin, Entry_140c9be30* a_end)
{
    while (IsEmpty_140c9be30(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9be30

// @f4 0x140c9be40
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:171
namespace f4m_140c9be50 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_5(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c9be50

// @f4 0x140c9be60
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:171
namespace f4m_140c9be70 {
// BSTScatterTableKernel_GetOccupied_6: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9be70 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9be70(const Entry_140c9be70* a_it, const Entry_140c9be70* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9be70* BSTScatterTableKernel_GetOccupied_6(Entry_140c9be70* a_begin, Entry_140c9be70* a_end)
{
    while (IsEmpty_140c9be70(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9be70

// @f4 0x140c9be80
// BGSAcousticSpace::GetRegion   bgsacousticspace.h:38
namespace f4m_140c9be90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* BGSAcousticSpace_GetRegion(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_140c9be90

// @f4 0x140c9be90
// BGSAcousticSpace::GetReverbType   bgsacousticspace.h:35
namespace f4m_140c9bea0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* BGSAcousticSpace_GetReverbType(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_140c9bea0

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

// @f4 0x140c9bfa0
// BSTScatterTableDefaultHashPolicy<Setting const *>::Hash   bstscattertable.h:1634
namespace f4m_140c9bfb0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140c9bfb0

// @f4 0x140c9bfc0
// BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType>::Hash   bstscattertable.h:1634
namespace f4m_140c9bfd0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash_2(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140c9bfd0

// @f4 0x140c9c2b0
// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140c9c2c0 {
extern "C" void* DAT_142d33eb8;
extern "C" void* DAT_1459da110;
extern "C" void* DAT_145a6bb00;
extern "C" uint32_t DAT_145a6bb10;
extern "C" char DAT_145a6bb28;
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" void BSTSingletonSDM_InitSDM()
{
    if (DAT_1459da110 != nullptr) {
        return;
    }
    void* vtable = &DAT_142d33eb8;
    void* obj = &DAT_145a6bb00;
    DAT_145a6bb10 = 0x80000000U;
    DAT_1459da110 = obj;
    DAT_145a6bb00 = vtable;
    BSTArrayBase_ctor(&DAT_145a6bb28);
    DAT_1459da110 = obj;
}
}   // namespace f4m_140c9c2c0

// @f4 0x140c9c310
// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState> > >::InitSDM   bstsingleton.h:101
namespace f4m_140c9c320 {
extern "C" void* DAT_142d33eb8;
extern "C" void* DAT_1459da110;
extern "C" void* DAT_145a6bb00;
extern "C" uint32_t DAT_145a6bb10;
extern "C" char DAT_145a6bb28;
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1459da110 != nullptr) {
        return;
    }
    void* vtable = &DAT_142d33eb8;
    void* obj = &DAT_145a6bb00;
    DAT_145a6bb10 = 0x80000000U;
    DAT_1459da110 = obj;
    DAT_145a6bb00 = vtable;
    BSTArrayBase_ctor(&DAT_145a6bb28);
    DAT_1459da110 = obj;
}
}   // namespace f4m_140c9c320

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

// @f4 0x140c9c3a0
// BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140c9c3b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140c9c3b0

// @f4 0x140c9c3e0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140c9c3f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_140c9c3f0

// @f4 0x140c9c520
// TESAudio::DuckingMgmt::DuckingAttenSettings::InstallSettingHandlers   tesaudio.cpp:2538
namespace f4m_140c9c530 {
extern void DuckingMgmt_InstancedIni_HandleINIChange_2(void* target);
extern void DuckingMgmt_InstancedIni_RegisterII(void* target, void* owner);
extern void SettingHandlerMap_InstallSettingHandler(void* target, void (*callback)(void*));

struct AudioCallbackEntry {
    void Register() {
        DuckingMgmt_InstancedIni_RegisterII(&unk08, this);
        SettingHandlerMap_InstallSettingHandler(&unk08, DuckingMgmt_InstancedIni_HandleINIChange_2);
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

// src: reasoned
void RegisterAudioCallbackEntries(AudioCallbackEntry* entries) {
    entries[0].Register();
    entries[1].Register();
    entries[2].Register();
    entries[3].Register();
}
}   // namespace f4m_140c9c530

// @f4 0x140c9c5d0
// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140c9c5e0 {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class TESAudio_ScriptedMusicState {
public:
    virtual ~TESAudio_ScriptedMusicState();
};

extern TESAudio_ScriptedMusicState* g_1459da110;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer>
struct TESAudio_ScriptedMusicStateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDM::KillSDM()
{
    if (g_1459da110) {
        g_1459da110->~TESAudio_ScriptedMusicState();
        g_1459da110 = nullptr;
    }
}
}   // namespace f4m_140c9c5e0

// @f4 0x140c9c600
// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState> > >::KillSDM   bstsingleton.h:128
namespace f4m_140c9c610 {
// TESAudio::ScriptedMusicState: the singleton object (destroyed through its virtual destructor).
class TESAudio_ScriptedMusicState {
public:
    virtual ~TESAudio_ScriptedMusicState();
};

extern TESAudio_ScriptedMusicState* g_1459da110;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<TESAudio::ScriptedMusicState,BSTSingletonSDMOpStaticBuffer<TESAudio::ScriptedMusicState>>>
struct TESAudio_ScriptedMusicStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void TESAudio_ScriptedMusicStateSDMBase::KillSDM()
{
    if (g_1459da110) {
        g_1459da110->~TESAudio_ScriptedMusicState();
        g_1459da110 = nullptr;
    }
}
}   // namespace f4m_140c9c610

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

// @f4 0x140c9c670
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::MoveDown   bstbinaryheap.inl:353
namespace f4m_140c9c680 {
// BSTBinaryHeap::MoveDown  // src: PDB 1.10.155

namespace TESAudio {

struct Snapshot;

// One heap element: the snapshot it orders and one opaque word.
struct SnapshotEntry {
    Snapshot* snapshot;
    uint64_t unk08;
};

struct Snapshot {
    uint8_t unk00[0x50];
    uint8_t priority;
};

struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry& left, const SnapshotEntry& right) const {
        return left.snapshot->priority > right.snapshot->priority;
    }
};

} // namespace TESAudio

struct Heap {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    TESAudio::SnapshotCompareFunctor compare;
};

uint32_t BSTBinaryHeap_MoveDown(Heap* heap, uint32_t index) {
    if (index >= heap->base.size / 2)
        return index;

    TESAudio::SnapshotEntry temp;
    memcpy_s(&temp, sizeof(temp),
        &static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index],
        sizeof(temp));

    uint32_t original = index;
    while (index < heap->base.size / 2) {
        uint32_t child = index * 2 + 1;
        if (child < heap->base.size - 1
            && heap->compare(static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child],
                static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child + 1]))
            ++child;
        if (heap->compare(static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child], temp))
            break;
        memcpy_s(&static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index], sizeof(temp),
            &static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[child], sizeof(temp));
        index = child;
    }

    if (index != original)
        memcpy_s(&static_cast<TESAudio::SnapshotEntry*>(heap->allocator.data)[index], sizeof(temp),
            &temp, sizeof(temp));
    return index;
}
}   // namespace f4m_140c9c680

// @f4 0x140c9c780
// BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c9c790 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMenuModeCounterChangedEvent*));
}
}   // namespace f4m_140c9c790

// @f4 0x140c9c7b0
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::MoveItems   bstarray.inl:1478
namespace f4m_140c9c7c0 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140c9c7c0

// @f4 0x140c9c7f0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c9c800 {
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerTESAudio_VoiceCategoryMgmt_SpeechEntryBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c9c800

// @f4 0x140c9c820
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::MoveUp   bstbinaryheap.inl:313
namespace f4m_140c9c830 {
extern "C" __declspec(dllimport) errno_t __cdecl memcpy_s(
    void* destination, size_t destinationSize, const void* source, size_t count);

// src: RTTI
class BGSSoundCategorySnapshot {
    std::aligned_storage<0x50, 8>::type formData;

public:
    uint8_t priority;  // src: reasoned from the snapshot heap comparison
};

namespace TESAudio {
namespace {

// src: PC_PDB_2019 0x140c9c830
struct SnapshotEntry {
    const BGSSoundCategorySnapshot* snapshot;  // src: TESAudio::PushCategorySnapshot
    float transitionSeconds;                   // src: TESAudio::PushCategorySnapshot
};

// src: PC_PDB_2019 0x140c9c830
struct SnapshotCompareFunctor {
    bool operator()(const SnapshotEntry& parent, const SnapshotEntry& entry) const
    {
        return parent.snapshot->priority > entry.snapshot->priority;
    }
};

}  // namespace
}  // namespace TESAudio

// src: PC_PDB_2019 0x140c9c830
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 0x140c9c830
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : private Compare {
protected:
    uint32_t MoveUp(uint32_t aiIndex);

private:
    BSTArray<T, Allocator> HeapArray;
};

// src: PC_PDB_2019 0x140c9c830
template <>
uint32_t BSTBinaryHeap<TESAudio::SnapshotEntry, TESAudio::SnapshotCompareFunctor,
                       BSTArrayHeapAllocator>::MoveUp(uint32_t aiIndex)
{
    if (aiIndex == 0)
        return 0;

    TESAudio::SnapshotEntry tempBuffer;
    memcpy_s(&tempBuffer, sizeof tempBuffer, &HeapArray[aiIndex], sizeof tempBuffer);

    const uint32_t originalIndex = aiIndex;
    while (aiIndex > 0) {
        const uint32_t parentIndex = (aiIndex - 1) / 2;
        if (!(*this)(HeapArray[parentIndex], tempBuffer))
            break;

        memcpy_s(&HeapArray[aiIndex], sizeof tempBuffer, &HeapArray[parentIndex],
                 sizeof tempBuffer);
        aiIndex = parentIndex;
    }

    if (aiIndex != originalIndex)
        memcpy_s(&HeapArray[aiIndex], sizeof tempBuffer, &tempBuffer, sizeof tempBuffer);

    return aiIndex;
}
}   // namespace f4m_140c9c830

// @f4 0x140c9c8f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:148
namespace f4m_140c9c900 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140c9c900

// @f4 0x140c9c900
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:148
namespace f4m_140c9c910 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140c9c910

// @f4 0x140c9c910
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,   bstscattertable.h:148
namespace f4m_140c9c920 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140c9c920

// @f4 0x140c9c920
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_140c9c930 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_140c9c930

// @f4 0x140c9c930
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:148
namespace f4m_140c9c940 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_140c9c940

// @f4 0x140c9c940
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:148
namespace f4m_140c9c950 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_140c9c950

// @f4 0x140c9c950
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:148
namespace f4m_140c9c960 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_8()
{
}
}   // namespace f4m_140c9c960

// @f4 0x140c9c960
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:148
namespace f4m_140c9c970 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_140c9c970

// @f4 0x140c9c970
// BSTPriorityQueue<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTDefaultBinaryHeap>::Peek   bstpriorityqueue.h:105
namespace f4m_140c9c980 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool BSTPriorityQueue_Peek(TargetStruct* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        return false;
    }

    TargetStruct* ptr = (TargetStruct*)self->unk00;
    dest[0] = ptr->unk00;
    dest[1] = ptr->unk08;

    return true;
}
}   // namespace f4m_140c9c980

// @f4 0x140c9c990
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::PeekImpl   bstbinaryheap.inl:132
namespace f4m_140c9c9a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" bool BSTBinaryHeap_PeekImpl(TargetStruct* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        return false;
    }

    TargetStruct* ptr = (TargetStruct*)self->unk00;
    dest[0] = ptr->unk00;
    dest[1] = ptr->unk08;

    return true;
}
}   // namespace f4m_140c9c9a0

// @f4 0x140c9c9b0
// `anonymous namespace'::CategoryPrefSettingApplier::ProcessEvent   tesaudio.cpp:845
namespace f4m_140c9c9c0 {
// Resolves the object described by an id into an out parameter.
// src: reasoned name
extern "C" bool GetSliderSettingFor_f(int32_t id, void** result);

// The lookup request: the object to resolve and a caller word.
// src: reasoned name
struct Request {
    void* object;      // 0x00
    uint32_t word08;   // 0x08
};

// The resolved object: its lookup id and the field written here.
// src: reasoned name
struct Resolved {
    uint8_t pad00[0x14];
    int32_t id;        // 0x14
    uint8_t pad18[0x08];
    uint32_t field20;  // 0x20
};

// Copies the request word onto the resolved object.
// src: reasoned name
int32_t Request_Resolve(void* self, Request* request)
{
    void* result = NULL;
    if (request->object != NULL
        && GetSliderSettingFor_f(((Resolved*)request->object)->id, &result)
        && result != NULL) {
        ((Resolved*)result)->field20 = request->word08;
    }
    return 0;
}
}   // namespace f4m_140c9c9c0

// @f4 0x140c9ca00
// `anonymous namespace'::CellAcousticSpaceListener::ProcessEvent   tesaudio.cpp:406
namespace f4m_140c9ca10 {
struct Arg_c9ca10 {
    uint32_t unk00;
    uint32_t id;
    uint32_t unk08;
};

struct Form_c9ca10 {
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x40 - 0x1b];
    uint8_t flags;
};

struct Obj_c9ca10 {
    uint8_t unk00[8];
    uint32_t state;
};

extern BSSpinLock DAT_145a6b110;
extern void* DAT_145a6b0b8;
extern uint32_t DAT_145a6b10c;
extern uint32_t BSUntypedPointerHandle_hNull;

extern "C" Form_c9ca10* __fastcall TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* __fastcall TESObjectCELL_GetAcousticSpace(Form_c9ca10* form);
extern "C" void __fastcall TESAudio_ClearAcousticSpace(void* p);
extern "C" void __fastcall BGSAcousticSpaceListener_ClearStack();
extern "C" void __fastcall BGSAcousticSpaceListener_EnableDelayedRemoval(uint8_t flag);

uint64_t __fastcall target_140c9ca10(Obj_c9ca10* self, Arg_c9ca10* arg) {
    Form_c9ca10* raw = TESForm_GetFormByNumericID(arg->id);
    Form_c9ca10* obj = (raw->type == 0x3f) ? raw : 0;
    if (!obj) {
        return 0;
    }
    void* r = TESObjectCELL_GetAcousticSpace(obj);
    DAT_145a6b110.Lock();
    if (arg->unk08 == 0) {
        if (self->state == 1 || (self->state == 2 && (obj->flags & 1))) {
            TESAudio_ClearAcousticSpace(0);
            BGSAcousticSpaceListener_ClearStack();
        }
        self->state = 0;
        DAT_145a6b0b8 = r;
        BGSAcousticSpaceListener_EnableDelayedRemoval(1);
    } else {
        DAT_145a6b0b8 = 0;
        if (r && DAT_145a6b10c == BSUntypedPointerHandle_hNull) {
            TESAudio_ClearAcousticSpace(r);
        }
        self->state = (obj->flags & 1) ? 1 : 2;
        BGSAcousticSpaceListener_EnableDelayedRemoval(0);
        if (obj->flags & 1) {
            BGSAcousticSpaceListener_ClearStack();
        }
    }
    DAT_145a6b110.Unlock();
    return 0;
}
}   // namespace f4m_140c9ca10

// @f4 0x140c9cb20
// `anonymous namespace'::PlayerOPMMgr::HotloadRefresher::ProcessEvent   tesaudio.cpp:708
namespace f4m_140c9cb30 {
// The global array's allocator.  src: reasoned name
extern "C" BSTArrayHeapAllocator DAT_145a6b118;

// The global array's element count.  src: reasoned name
extern "C" unsigned int DAT_145a6b128;

// The table of event listeners.  src: reasoned name
extern "C" void* DAT_1458cf080;

// Notifies the listeners for one event.  src: reasoned name
extern "C" void TESDataHandler_ForEachFormOfType_2(void* aTable, int aEvent, void* aContext);

// Releases the global array and reports the event.
// src: reasoned name
int PlayerOPMMgr_HotloadRefresher_ProcessEvent(void* a1, void* a2, void* a3)
{
    if (DAT_145a6b118.data)
    {
        DAT_145a6b118.Deallocate();
        DAT_145a6b128 = 0;
    }

    void* context;
    TESDataHandler_ForEachFormOfType_2(DAT_1458cf080, 0x87, &context);
    return 0;
}
}   // namespace f4m_140c9cb30

// @f4 0x140c9cd20
// BSTBinaryHeap<TESAudio::`anonymous namespace'::SnapshotEntry,TESAudio::A0x636e0dc5::SnapshotCompareFunctor,BSTArrayHeapAllocator>::PushImpl   bstbinaryheap.inl:144
namespace f4m_140c9cd30 {
struct PairEntry_140c9cd30
{
    void* first;
    void* second;
};

struct PairEntryArray_140c9cd30 : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTBinaryHeap_MoveUp(PairEntryArray_140c9cd30* array, uint32_t index);

bool BSTBinaryHeap_PushImpl(PairEntryArray_140c9cd30* array, const PairEntry_140c9cd30& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry_140c9cd30*>(array->data) + index) PairEntry_140c9cd30(value);
    bool added = index != uint32_t(-1);
    if (added)
        BSTBinaryHeap_MoveUp(array, index);
    return added;
}
}   // namespace f4m_140c9cd30

// @f4 0x140c9ce50
// BSTSingletonImplicit<BGSPlayerMusicChanger>::QInstance   bstsingleton.h:412
namespace f4m_140c9ce60 {
// What an event sink decides after it has handled an event.
enum BSEventNotifyControl : int;

// A sink for one kind of game event; an event source hands the events to its sinks.
template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual BSEventNotifyControl ProcessEvent(const Event& a_event, BSTEventSource<Event>* a_source) = 0;
};

struct BGSActorCellEvent;
struct BGSActorDeathEvent;

class Actor;
class BGSMusicType;

// Something only one of exists: the first caller constructs it, other threads wait for it.
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Changes the music that follows the player.
class BGSPlayerMusicChanger : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSActorDeathEvent>, public BSTSingletonImplicit<BGSPlayerMusicChanger>
{
public:
    BGSPlayerMusicChanger()
        : pPlayer(0), pLastCellMusic(0)
    {
    }

    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& a_event, BSTEventSource<BGSActorCellEvent>* a_source) override;
    virtual BSEventNotifyControl ProcessEvent(const BGSActorDeathEvent& a_event, BSTEventSource<BGSActorDeathEvent>* a_source) override;

private:
    Actor* pPlayer;                 // 0x10
    BGSMusicType* pLastCellMusic;   // 0x18
};

extern long DAT_145a6bac8;                         // initBarrier: 0 not built, 1 being built, 2 built
extern BGSPlayerMusicChanger DAT_145a6bad0;        // instance
extern unsigned int DAT_145a6baf0;                 // instance's constructed flag
extern void QInstance_10_destroy_instance();                       // destroys the instance at exit

// src: PC_PDB_2019 0x140c9ce60
template <class T>
T& BSTSingletonImplicit<T>::QInstance()
{
    long state = DAT_145a6bac8;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_145a6bac8, 1, 0);
        if (state == 1)
        {
            // Another thread is still constructing the instance: let it run.
            unsigned int spin = 0;
            for (;;)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
                const long newState = DAT_145a6bac8;
                state = newState;
                if (newState != 1)
                    break;
            }
        }
    }

    unsigned int flags = DAT_145a6baf0;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a6baf0 = flags;
        new (&DAT_145a6bad0) BGSPlayerMusicChanger();
        atexit(QInstance_10_destroy_instance);
    }

    if (state == 0)
    {
        _mm_mfence();
        DAT_145a6bac8 = 2;
    }
    return DAT_145a6bad0;
}

template class BSTSingletonImplicit<BGSPlayerMusicChanger>;
}   // namespace f4m_140c9ce60

// @f4 0x140c9d480
// BSTEventSource<BGSHotloadCompletedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c9d490 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140c9d490

// @f4 0x140c9d630
// BSTEventSource<MenuModeCounterChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140c9d640 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140c9d640

// @f4 0x140c9d7e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:916
namespace f4m_140c9d7f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_9(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_9(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c9d7f0

// @f4 0x140c9d8f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:916
namespace f4m_140c9d900 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140c9d900
{
    unsigned __int64 key;
    Entry_FUN_140c9d900* next;
};

struct Table_FUN_140c9d900
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c9d900* entries;
};

void BSTScatterTableKernel_SetAt_10(Table_FUN_140c9d900* table, Entry_FUN_140c9d900* entries, unsigned int hash, Entry_FUN_140c9d900* source);

void BSTScatterTableBase_Rehash(Table_FUN_140c9d900* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c9d900* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c9d900* entries = (Entry_FUN_140c9d900*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c9d900), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c9d900* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_10(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c9d900

// @f4 0x140c9da00
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BS   bstscattertable.h:916
namespace f4m_140c9da10 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_11(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_4();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_4() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_11(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c9da10

// @f4 0x140c9db10
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:916
namespace f4m_140c9db20 {
// Element of the hashed array (0x18 bytes).
struct Node140c9db20 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140c9db20 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140c9db20* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_5();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_2(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_12(Cls140c9db20*, Node140c9db20*, int, Node140c9db20*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls140c9db20::BSTScatterTableBase_Rehash_5()
{
    uint32_t count = f04;
    Node140c9db20* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140c9db20* data = (Node140c9db20*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node140c9db20), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140c9db20* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140c9db20* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_2(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_12(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_140c9db20

// @f4 0x140c9dbe0
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:916
namespace f4m_140c9dbf0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_13(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_6() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c9dbf0

// @f4 0x140c9dcf0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:916
namespace f4m_140c9dd00 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_14(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_7();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_7() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_14(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c9dd00

// @f4 0x140c9de00
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:916
namespace f4m_140c9de10 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_15(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_8();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_8() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c9de10

// @f4 0x140c9df10
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:916
namespace f4m_140c9df20 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c9df20
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140c9df20* next;
};

struct Table_FUN_140c9df20
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c9df20* entries;
};

void BSTScatterTableKernel_SetAt_16(Table_FUN_140c9df20* table, Entry_FUN_140c9df20* entries, unsigned int hash, Entry_FUN_140c9df20* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_140c9df20* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c9df20* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c9df20* entries = (Entry_FUN_140c9df20*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c9df20), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c9df20* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_16(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c9df20

// @f4 0x140c9e020
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::ChildMarkerSet>::Release   bstsmartpointer.h:428
namespace f4m_140c9e030 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct RefCounted_140c9e030 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(RefCounted_140c9e030* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140c9e030

// @f4 0x140c9e070
// BSTSmartPointerIntrusiveRefCount<TESAudio::`anonymous namespace'::RepeaterData>::Release   bstsmartpointer.h:428
namespace f4m_140c9e080 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_2(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x4));
            if (value2 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((arg0 + 0x4), 0x1F4);
            }
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_140c9e080

// @f4 0x140c9e0d0
// BSTSmartPointerIntrusiveRefCount<TESAudio::VoiceCategoryMgmt::SpeechEntry>::Release   bstsmartpointer.h:428
namespace f4m_140c9e0e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_3(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_140c9e0e0

// @f4 0x140c9e130
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::Remove   bstarray.inl:1040
namespace f4m_140c9e140 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140c9e140

// @f4 0x140c9e1b0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140c9e1c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

extern void BSTArray_DestructItems_3(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140c9e1c0
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        SpeechPtr* next = static_cast<SpeechPtr*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~SpeechPtr();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_3(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(SpeechPtr));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140c9e1c0

// @f4 0x140c9e280
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSoundHandle *,BSTDefaultScatterTable<unsigned int,BSSoundHandle *> > >::Remove   bsthashmap.h:238
namespace f4m_140c9e290 {
struct UnkMap_140c9e290
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e290
{
    uint64_t unk00;
    UnkMap_140c9e290 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140c9e290* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_140c9e290* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e290* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e290

// @f4 0x140c9e2d0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTa   bsthashmap.h:238
namespace f4m_140c9e2e0 {
struct UnkMap_140c9e2e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e2e0
{
    uint64_t unk00;
    UnkMap_140c9e2e0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_140c9e2e0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_140c9e2e0* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e2e0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e2e0

// @f4 0x140c9e320
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultS   bsthashmap.h:238
namespace f4m_140c9e330 {
struct UnkMap_140c9e330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e330
{
    uint64_t unk00;
    UnkMap_140c9e330 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_140c9e330* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_3(UnkOwner_140c9e330* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e330* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e330

// @f4 0x140c9e370
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:691
namespace f4m_140c9e380 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e380

// @f4 0x140c9e390
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTab   bstscattertable.h:691
namespace f4m_140c9e3a0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e3a0

// @f4 0x140c9e3b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:691
namespace f4m_140c9e3c0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e3c0

// @f4 0x140c9e3d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:691
namespace f4m_140c9e3e0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e3e0

// @f4 0x140c9e3f0
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:691
namespace f4m_140c9e400 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_5(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e400

// @f4 0x140c9e410
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140c9e420 {
namespace TESAudio {
namespace VoiceCategoryMgmt {
class SpeechEntry;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140c9e420
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_140c9e420

// @f4 0x140c9e480
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSoundHandle *,BSTDefaultScatterTable<unsigned int,BSSoundHandle *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140c9e490 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140c9e490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_6(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140c9e490
{
	void*           vtbl;   // 00
	Table_140c9e490 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140c9e490::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140c9e490* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_6(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c9e490

// @f4 0x140c9e4e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:681
namespace f4m_140c9e4f0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_6(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_6(a, b, c, d, &value);
}
}   // namespace f4m_140c9e4f0

// @f4 0x140c9e510
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1150
namespace f4m_140c9e520 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140c9e520
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_6(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140c9e520::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140c9e520* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_6(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c9e520

// @f4 0x140c9e570
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:1442
namespace f4m_140c9e580 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefAnimSounds>, ...>
struct ScatterEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    ScatterEntry* pNext;   // +0x10
};

// BSTScatterTableBase for animation-sound references
struct ScatterTable
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    ScatterEntry* pTerminator;         // +0x10
    unsigned char gap18;
    ScatterEntry* pTable;              // +0x20
};

// Iterator of the same table
struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

static bool IsEmpty(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void BSCRC32_GenerateCRC(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void BSTSmartPointer_op_assign_2(void* destination, const void* source);
extern "C" void BSTScatterTableEntry_dtor(ScatterEntry* entry);

// BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x140170950
ScatterIterator* BSTScatterTableBase_RemoveAtImpl_2(ScatterTable* table, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr != nullptr)
    {
        ScatterEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                BSCRC32_GenerateCRC(&aiCRC, pCurr->Key, 0);
                ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    ScatterEntry* predecessor = bucket;
                    ScatterEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;

                BSTSmartPointer_op_assign_2(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            BSTScatterTableEntry_dtor(pNext);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, where->pEnd))
            ++pCurr;
    }
    ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace f4m_140c9e580

// @f4 0x140c9e660
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_140c9e670 {
struct UnkMap_140c9e670
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e670
{
    uint64_t unk00;
    UnkMap_140c9e670 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_140c9e670* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement(UnkOwner_140c9e670* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e670* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e670

// @f4 0x140c9e6b0
// BSTSetBase<BSTSetTraits<enum TESAudio::CategoryDuckingType,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_140c9e6c0 {
struct UnkMap_140c9e6c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e6c0
{
    uint64_t unk00;
    UnkMap_140c9e6c0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_5(UnkMap_140c9e6c0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_2(UnkOwner_140c9e6c0* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e6c0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_5(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e6c0

// @f4 0x140c9e700
// BSTArray<BSTEventSink<MenuModeCounterChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c9e710 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140c9e710

// @f4 0x140c9e760
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140c9e770 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast_2(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_3(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_3(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_2(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140c9e770

// @f4 0x140c9e7d0
// BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c9e7e0 {
extern void BSTArray_DestructItems_3(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems_3(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_140c9e7e0

// @f4 0x140c9e850
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1159
namespace f4m_140c9e860 {
struct UnkMap_140c9e860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_140c9e860* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_140c9e860* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e860

// @f4 0x140c9e8a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSetKeyValuePolicy,BSTScatterTable   bstscattertable.h:1159
namespace f4m_140c9e8b0 {
struct UnkMap_140c9e8b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_4(UnkMap_140c9e8b0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_2(UnkMap_140c9e8b0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_4(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e8b0

// @f4 0x140c9e8f0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:1159
namespace f4m_140c9e900 {
struct UnkMap_140c9e900
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_140c9e900* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_3(UnkMap_140c9e900* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e900

// @f4 0x140c9e940
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:1159
namespace f4m_140c9e950 {
struct UnkMap_140c9e950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_140c9e950* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_4(UnkMap_140c9e950* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e950

// @f4 0x140c9e990
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1159
namespace f4m_140c9e9a0 {
struct UnkMap_140c9e9a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_5(UnkMap_140c9e9a0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_5(UnkMap_140c9e9a0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_5(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e9a0

// @f4 0x140c9ea20
// BSStringT<char,128,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140c9ea30 {
// BSStringT_SPrintF: variadic wrapper that forwards its arguments as a va_list.
void BSStringT_VSPrintF(void* target, const char* format, va_list args);

void BSStringT_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_VSPrintF(target, format, args);
}
}   // namespace f4m_140c9ea30

// @f4 0x140c9ea70
// BSStringT<char,128,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140c9ea80 {
struct _140c9ea80_StaticString {
    char buf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140c9ea80(const char* src, size_t maxLen);
};


bool _140c9ea80_StaticString::Set_140c9ea80(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x80;
        if (maxLen > 0x80) {
            maxLen = 0x80;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140c9ea80

// @f4 0x140c9ebf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:370
namespace f4m_140c9ec00 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c9ec00

// @f4 0x140c9ed40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:370
namespace f4m_140c9ed50 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140c9ed50

// @f4 0x140c9eee0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,   bstscattertable.h:370
namespace f4m_140c9eef0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_11(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_3(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_11(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_3(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c9eef0

// @f4 0x140c9f030
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_140c9f040 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_12(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_4(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_12(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_4(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c9f040

// @f4 0x140c9f180
// BSTScatterTableKernel<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapA   bstscattertable.h:370
namespace f4m_140c9f190 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_13(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_13(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_5(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c9f190

// @f4 0x140c9f2d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScat   bstscattertable.h:370
namespace f4m_140c9f2e0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_14(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c9f2e0

// @f4 0x140c9f420
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>   bstscattertable.h:370
namespace f4m_140c9f430 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_8(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_8(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c9f430

// @f4 0x140c9f570
// BSTScatterTableKernel<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingTy   bstscattertable.h:370
namespace f4m_140c9f580 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_16(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140c9f580

// @f4 0x140c9f700
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundHandle *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:1077
namespace f4m_140c9f710 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9f710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140c9f710* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_140c9f710* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_9(HashMap_140c9f710* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_140c9f710

// @f4 0x140c9f790
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,BGSSoundCategory *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1077
namespace f4m_140c9f7a0 {
struct HashMap_140c9f7a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_140c9f7a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140c9f7a0* map);

void BSTScatterTableBase_SetAtImpl_10(HashMap_140c9f7a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140c9f7a0

// @f4 0x140c9f820
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,TESAudio::`anonymous namespace'::SnapTransitionData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BS   bstscattertable.h:1077
namespace f4m_140c9f830 {
struct HashMap_140c9f830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140c9f830* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_140c9f830* map);

void BSTScatterTableBase_SetAtImpl_11(HashMap_140c9f830* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_140c9f830

// @f4 0x140c9f8b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene const *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1077
namespace f4m_140c9f8c0 {
struct HashMap_140c9f8c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_140c9f8c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_5(HashMap_140c9f8c0* map);

void BSTScatterTableBase_SetAtImpl_12(HashMap_140c9f8c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_5(map);
}
}   // namespace f4m_140c9f8c0

// @f4 0x140c9f940
// BSTScatterTableBase<BSTScatterTableTraits<Setting const *,TESAudio::DuckingMgmt::InstancedIni *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Setting const *>,BSTScatterTableHeapAll   bstscattertable.h:1077
namespace f4m_140c9f950 {
struct HashMap_140c9f950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_140c9f950* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_140c9f950* map);

void BSTScatterTableBase_SetAtImpl_13(HashMap_140c9f950* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_140c9f950

// @f4 0x140c9f9d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:1077
namespace f4m_140c9f9e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9f9e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_7(HashMap_140c9f9e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_7(HashMap_140c9f9e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_14(HashMap_140c9f9e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_7(map);
    }
}
}   // namespace f4m_140c9f9e0

// @f4 0x140c9fa60
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<TESAudio::`anonymous namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>,B   bstscattertable.h:1077
namespace f4m_140c9fa70 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9fa70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_8(HashMap_140c9fa70* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_8(HashMap_140c9fa70* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_15(HashMap_140c9fa70* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_8(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_8(map);
    }
}
}   // namespace f4m_140c9fa70

// @f4 0x140c9faf0
// BSTScatterTableBase<BSTScatterTableTraits<enum TESAudio::CategoryDuckingType,enum TESAudio::CategoryDuckingType,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<enum TESAudio::CategoryDuckingType   bstscattertable.h:1077
namespace f4m_140c9fb00 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9fb00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c9fb00* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_140c9fb00* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_16(HashMap_140c9fb00* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140c9fb00

// @f4 0x140c9fb80
// `anonymous namespace'::NonDialogSubCategory::SetCategoryAttenuation   tesaudio.cpp:279
namespace f4m_140c9fb90 {
// Reasoned: six 16-bit slots at 0x10; sets one when the index is in range.
struct FUN_140c9fb90_Object
{
    void NonDialogSubCategory_SetCategoryAttenuation(int32_t index, uint16_t value);

    uint8_t  unk00[0x10];
    uint16_t slots[6]; // 0x10
};

void FUN_140c9fb90_Object::NonDialogSubCategory_SetCategoryAttenuation(int32_t index, uint16_t value)
{
    if (index < 6)
        slots[(uint32_t)index] = value;
}
}   // namespace f4m_140c9fb90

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

// @f4 0x140c9fbe0
// BSStringT<char,128,FixedLengthMemoryManagementPol>::SetLength   bsstring.h:597
namespace f4m_140c9fbf0 {
struct Object_141d306b0 {
    char unk00[0x88];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the width, capped at 0xffff. Name unknown.
void BSStringT_SetLength(Object_141d306b0* object, unsigned long long width)
{
    object->width = (unsigned short)(width <= 0xffff ? width : 0xffff);
}
}   // namespace f4m_140c9fbf0

// @f4 0x140c9fc00
// BSStringT<char,128,FixedLengthMemoryManagementPol>::SetMaxLength   bsstring.h:600
namespace f4m_140c9fc10 {
// Reasoned: a 16-bit count at 0x8a, clamped.
struct FUN_140c9fc10_Object
{
    void BSStringT_SetMaxLength(uint64_t count);

    uint8_t  unk00[0x8a];
    uint16_t count; // 0x8a
};

void FUN_140c9fc10_Object::BSStringT_SetMaxLength(uint64_t value)
{
    count = (uint16_t)(value <= 0xFFFF ? value : 0xFFFF);
}
}   // namespace f4m_140c9fc10

// @f4 0x140c9fc20
// BSTArray<BGSMusicType *,BSTSmallArrayHeapAllocator<16> >::SetSize   bstarray.inl:380
namespace f4m_140c9fc30 {
struct BGSMusicType;  // BGSMusicType

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>
struct BGSMusicTypePtrArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSMusicTypePtrArraySmall16::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, sizeof(BGSMusicType*));
            } else {
                result = Reallocate(newSize, size, 0, 0, sizeof(BGSMusicType*));
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140c9fc30

// @f4 0x140c9fe60
// BSTArray<TESAudio::`anonymous namespace'::SnapshotEntry,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140c9fe70 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140c9fe70

// @f4 0x140c9fea0
// BSTArrayInternal::SwapItems<TESAudio::`anonymous namespace'::SnapshotEntry,16>::Swap   bstarray.inl:1231
namespace f4m_140c9feb0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_140c9feb0

// @f4 0x140c9fec0
// BSTEventSource<BGSHotloadCompletedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140c9fed0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c9fed0

// @f4 0x140ca0060
// BSTEventSource<MenuModeCounterChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140ca0070 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ca0070

// @f4 0x140ca0200
// TESAudio::VoiceCategoryMgmt::DuckingModeManager::Update   tesaudio.cpp:2138
namespace f4m_140ca0210 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64(void);

extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;

extern BSSpinLock TESAudio_DuckingMgmt_DuckingLock;

struct BSActiveTimeState
{
    uint64_t startTime;   // 00
    uint32_t timeout;     // 08
    uint32_t mode;        // 0C
    bool active;          // 10
};

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(uint32_t mode, bool active);

void VoiceCategoryMgmt_DuckingModeManager_Update(BSActiveTimeState* state, int32_t force)
{
    bool active = force != 0;
    if (active) {
        if (state->startTime != 0)
            state->startTime = 0;
    } else {
        if (state->startTime == 0) {
            state->startTime = GetTickCount64();
            active = true;
        } else if (state->active) {
            uint64_t elapsed = GetTickCount64() - state->startTime;
            if (elapsed < state->timeout)
                active = true;
        }
    }

    if (state->active == active)
        return;

    if (active) {
        if (state->mode == 2) {
            BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = true;
            BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
        } else {
            TESAudio_DuckingMgmt_AddRemoveCategoryDucking(state->mode, true);
        }
    } else {
        uint32_t mode = state->mode;
        if (mode == 2) {
            BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = false;
            BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
        }
        TESAudio_DuckingMgmt_AddRemoveCategoryDucking(mode, false);
    }
    state->active = active;
}
}   // namespace f4m_140ca0210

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

// @f4 0x140ca0330
// `anonymous namespace'::UpdateHeartbeatSound   tesaudio.cpp:360
namespace f4m_140ca0340 {
// src: PC_PDB_2019 layout and sound handle methods
class BSSoundHandle {
public:
    bool IsPlaying() const;
    bool FadeOutAndRelease(unsigned short fadeTimeMS);
    bool Release(bool stopPlayback);
    bool Play();

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

bool BSSoundHandle_Stop(BSSoundHandle* handle); // src: PC_PDB_2019 BSSoundHandle::Stop

// src: RTTI and the sound descriptor form's two virtual tables
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

class BGSDefaultObjectManager;

// src: PC_PDB_2019 singleton accessor
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm,
                               public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    // src: reasoned names for the default objects selected by the two health bands
    enum DefaultObject {
        kHeartbeatFast = 176,
        kHeartbeatSlow = 177
    };

    // src: reasoned name for the default form table
    TESForm* objects[kHeartbeatSlow + 1];
};

// src: PC_PDB_2019 sound handle lookup
class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor,
                        float frequencyShift, unsigned int flags,
                        BSISoundDescriptor::ExtraResolutionData* resolution);
};

BSAudioManager* BSAudioManager_QInstance(); // src: PC_PDB_2019 BSAudioManager::QPlatformInstance

namespace BSAudioUtil {
    unsigned short ClampFadeTimeMS(unsigned int fadeTimeMS); // src: PC_PDB_2019
}

// src: PC_PDB_2019 setting symbols
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast;
extern SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS;

extern float DAT_143787c48; // src: PC_PDB_2019 flastHealthRatio

namespace {

// src: PC_PDB_2019 0x140ca0340
void UpdateHeartbeatSound(float afHealthRatio, BSSoundHandle& arHandle)
{
    if (!(afHealthRatio > 0.0f && !(afHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f)) &&
        arHandle.IsPlaying()) {
        arHandle.FadeOutAndRelease(
            BSAudioUtil::ClampFadeTimeMS(static_cast<unsigned int>(iPlayerHealthHeartbeatFadeMS.uValue.i)));
    } else {
        BGSSoundDescriptorForm* sound = nullptr;
        if (afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f &&
            !(afHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f) &&
            (!(DAT_143787c48 > fPlayerHealthHeartbeatFast.uValue.f &&
               !(DAT_143787c48 > fPlayerHealthHeartbeatSlow.uValue.f)) || !arHandle.IsPlaying())) {
            sound = static_cast<BGSSoundDescriptorForm*>(
                BGSDefaultObjectManager::QInstance().objects[BGSDefaultObjectManager::kHeartbeatSlow]);
        } else if (afHealthRatio > 0.0f && !(afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f) &&
                   (!(DAT_143787c48 > 0.0f && !(DAT_143787c48 > fPlayerHealthHeartbeatFast.uValue.f)) ||
                    !arHandle.IsPlaying())) {
            sound = static_cast<BGSSoundDescriptorForm*>(
                BGSDefaultObjectManager::QInstance().objects[BGSDefaultObjectManager::kHeartbeatFast]);
        }

        if (sound) {
            BSSoundHandle_Stop(&arHandle);
            arHandle.Release(true);
            BSAudioManager_QInstance()->GetSoundHandle(arHandle, *sound, 0.0f, 0, nullptr);
            arHandle.bAssumeSuccess = true;
            arHandle.Play();
        }
    }

    DAT_143787c48 = afHealthRatio;
}

} // namespace
}   // namespace f4m_140ca0340

// @f4 0x140ca0480
// BSStringT<char,128,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_140ca0490 {
struct _140ca0490_BSString {
    uint8_t inlineBuf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_140ca0490(char* fmt, va_list args);
};

int _140ca0490_BSString::Format_140ca0490(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x80;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_140ca0490

// @f4 0x142a99630
// `dynamic initializer for 'TESAudio::DuckingMgmt::InstancedIni::IILookupLock''   tesaudio.cpp:2449
namespace f4m_142a99640 {
extern int DAT_145a6b404;

void init_IILookupLock()
{
    DAT_145a6b404 = 0;
}
}   // namespace f4m_142a99640

// @f4 0x142a99640
// `dynamic initializer for 'TESAudio::DuckingMgmt::InstancedIni::IILookupMap''   tesaudio.cpp:2450
namespace f4m_142a99650 {
void destroy_IILookupMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_IILookupMap()
{
    atexit_f(destroy_IILookupMap);
}
}   // namespace f4m_142a99650

// @f4 0x142a99650
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a99660 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a99660()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a99660

// @f4 0x142a996a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a996b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a996b0

// @f4 0x142a996b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a996c0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a996c0

// @f4 0x142a996c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a996d0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a996d0

// @f4 0x142a996d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a996e0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a996e0

// @f4 0x142a996e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a996f0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a996f0

// @f4 0x142a996f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a99700 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a99700

// @f4 0x142a99700
// `anonymous namespace'::`dynamic initializer for 'AcousticChildLock''   tesaudio.cpp:1267
namespace f4m_142a99710 {
extern int DAT_145a6b3bc;

void init_AcousticChildLock()
{
    DAT_145a6b3bc = 0;
}
}   // namespace f4m_142a99710

// @f4 0x142a99710
// `anonymous namespace'::`dynamic initializer for 'AcousticChildMarkerMap''   tesaudio.cpp:1268
namespace f4m_142a99720 {
void destroy_AcousticChildMarkerMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AcousticChildMarkerMap()
{
    atexit_f(destroy_AcousticChildMarkerMap);
}
}   // namespace f4m_142a99720

// @f4 0x142a99720
// TESAudio::DuckingMgmt::`dynamic initializer for 'ActiveDuckingTypes''   tesaudio.cpp:2548
namespace f4m_142a99730 {
void TESAudio_DuckingMgmt_destroy_ActiveDuckingTypes();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void TESAudio_DuckingMgmt_init_ActiveDuckingTypes()
{
    atexit_f(TESAudio_DuckingMgmt_destroy_ActiveDuckingTypes);
}
}   // namespace f4m_142a99730

// @f4 0x142a99730
// `anonymous namespace'::`dynamic initializer for 'AllAudioPauseLock''   tesaudio.cpp:857
namespace f4m_142a99740 {
extern int DAT_145a6b3b4;

void init_AllAudioPauseLock()
{
    DAT_145a6b3b4 = 0;
}
}   // namespace f4m_142a99740

// @f4 0x142a99740
// `anonymous namespace'::MenuModeHandler::`dynamic initializer for 'AudioIgnoresMenu''   tesaudio.cpp:484
namespace f4m_142a99750 {
void MenuModeHandler_destroy_AudioIgnoresMenu();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void MenuModeHandler_init_AudioIgnoresMenu()
{
    atexit_f(MenuModeHandler_destroy_AudioIgnoresMenu);
}
}   // namespace f4m_142a99750

// @f4 0x142a99750
// `anonymous namespace'::`dynamic initializer for 'AudioVolumeSettings''   tesaudio.cpp:779
namespace f4m_142a99760 {
extern unsigned char DAT_145a6b130[];
void AudioPrefSetting_ctor(void*);
void atexit_f(void (*)());
void destroy_AudioVolumeSettings();

void init_AudioVolumeSettings()
{
    void* cur = DAT_145a6b130;
    int cur2 = 7;
    do
    {
        AudioPrefSetting_ctor(cur);
        cur = (uint8_t*)cur + 0x50;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_f(destroy_AudioVolumeSettings);
}
}   // namespace f4m_142a99760

// @f4 0x142a99790
// `anonymous namespace'::`dynamic initializer for 'CatPrefApplier''   tesaudio.cpp:854
namespace f4m_142a997a0 {
void destroy_CatPrefApplier();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143787f88 is statically initialised with the `anonymous namespace'::CategoryPrefSettingApplier vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CategoryPrefSettingApplier object.
int RegisterExitDestructor_CategoryPrefSettingApplier()
{
    return atexit_f(destroy_CatPrefApplier);
}
}   // namespace f4m_142a997a0

// @f4 0x142a997a0
// `anonymous namespace'::`dynamic initializer for 'CellSpaceListener''   tesaudio.cpp:717
namespace f4m_142a997b0 {
void destroy_CellSpaceListener();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143787f78 is statically initialised with the `anonymous namespace'::CellAcousticSpaceListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CellAcousticSpaceListener object.
int RegisterExitDestructor_CellAcousticSpaceListener()
{
    return atexit_f(destroy_CellSpaceListener);
}
}   // namespace f4m_142a997b0

// @f4 0x142a997b0
// `anonymous namespace'::`dynamic initializer for 'CurrentRegionSounds''   tesaudio.cpp:64
namespace f4m_142a997c0 {
void destroy_CurrentRegionSounds();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CurrentRegionSounds()
{
    atexit_f(destroy_CurrentRegionSounds);
}
}   // namespace f4m_142a997c0

// @f4 0x142a997c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a997d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a997d0

// @f4 0x142a997e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a997f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a997f0

// @f4 0x142a99800
// TESAudio::DuckingMgmt::`dynamic initializer for 'DialogueAttenSettings''   tesaudio.cpp:2553
namespace f4m_142a99810 {
extern unsigned char TESAudio_DuckingMgmt_DialogueAttenSettings[];
void DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_f(void (*)());
void TESAudio_DuckingMgmt_destroy_DialogueAttenSettings();

void TESAudio_DuckingMgmt_init_DialogueAttenSettings()
{
    DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_DialogueAttenSettings, "fDialogue", -12.0f, -12.0f, -12.0f, -12.0f);
    atexit_f(TESAudio_DuckingMgmt_destroy_DialogueAttenSettings);
}
}   // namespace f4m_142a99810

// @f4 0x142a99840
// TESAudio::DuckingMgmt::`dynamic initializer for 'DuckingLock''   tesaudio.cpp:2547
namespace f4m_142a99850 {
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];
void BSReadWriteLock_ctor(void*);

void TESAudio_DuckingMgmt_init_DuckingLock()
{
    BSReadWriteLock_ctor(TESAudio_DuckingMgmt_DuckingLock);
}
}   // namespace f4m_142a99850

// @f4 0x142a99850
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a99860 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a99860

// @f4 0x142a99860
// TESAudio::DuckingMgmt::`dynamic initializer for 'HighlightAttenSettings''   tesaudio.cpp:2555
namespace f4m_142a99870 {
extern unsigned char TESAudio_DuckingMgmt_HighlightAttenSettings[];

void DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_f(void (*)());
void TESAudio_DuckingMgmt_destroy_HighlightAttenSettings();

void TESAudio_DuckingMgmt_init_HighlightAttenSettings()
{
    DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_HighlightAttenSettings, "fHighlight", -3.0f, 0.0f, -6.0f, 0.0f);
    atexit_f(TESAudio_DuckingMgmt_destroy_HighlightAttenSettings);
}
}   // namespace f4m_142a99870

// @f4 0x142a998b0
// `anonymous namespace'::`dynamic initializer for 'HighlightSpeech''   tesaudio.cpp:341
namespace f4m_142a998c0 {
extern int DAT_143787e78;
extern void* DAT_143787e70;
void atexit_f(void (*)());
void destroy_HighlightSpeech();

void init_HighlightSpeech()
{
    DAT_143787e70 = 0;
    DAT_143787e78 = 0;
    atexit_f(destroy_HighlightSpeech);
}
}   // namespace f4m_142a998c0

// @f4 0x142a998d0
// TESAudio::DuckingMgmt::`dynamic initializer for 'HolotapeAttenSettings''   tesaudio.cpp:2556
namespace f4m_142a998e0 {
extern unsigned char TESAudio_DuckingMgmt_HolotapeAttenSettings[];

void DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_f(void (*)());
void TESAudio_DuckingMgmt_destroy_HolotapeAttenSettings();

void TESAudio_DuckingMgmt_init_HolotapeAttenSettings()
{
    DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_HolotapeAttenSettings, "fHolotape", -12.0f, 0.0f, -12.0f, -12.0f);
    atexit_f(TESAudio_DuckingMgmt_destroy_HolotapeAttenSettings);
}
}   // namespace f4m_142a998e0

// @f4 0x142a99910
// `anonymous namespace'::`dynamic initializer for 'InitialLoadListener''   tesaudio.cpp:912
namespace f4m_142a99920 {
void destroy_InitialLoadListener();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143787f90 is statically initialised with the `anonymous namespace'::TESAudioInitialLoadListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TESAudioInitialLoadListener object.
int RegisterExitDestructor_TESAudioInitialLoadListener()
{
    return atexit_f(destroy_InitialLoadListener);
}
}   // namespace f4m_142a99920

// @f4 0x142a99920
// TESAudio::DuckingMgmt::`dynamic initializer for 'InterestingAttenSettings''   tesaudio.cpp:2554
namespace f4m_142a99930 {
extern unsigned char TESAudio_DuckingMgmt_InterestingAttenSettings[];

void DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_f(void (*)());
void TESAudio_DuckingMgmt_destroy_InterestingAttenSettings();

void TESAudio_DuckingMgmt_init_InterestingAttenSettings()
{
    DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_InterestingAttenSettings, "fInteresting", -6.0f, 0.0f, -6.0f, 0.0f);
    atexit_f(TESAudio_DuckingMgmt_destroy_InterestingAttenSettings);
}
}   // namespace f4m_142a99930

// @f4 0x142a99960
// `anonymous namespace'::MenuModeHandler::`dynamic initializer for 'MenuListener''   tesaudio.cpp:481
namespace f4m_142a99970 {
void MenuModeHandler_destroy_MenuListener();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int MenuModeHandler_init_MenuListener()
{
    return atexit_f(MenuModeHandler_destroy_MenuListener);
}
}   // namespace f4m_142a99970

// @f4 0x142a99970
// `anonymous namespace'::`dynamic initializer for 'NonHighlightSpeech''   tesaudio.cpp:342
namespace f4m_142a99980 {
extern int DAT_143787e98;
extern void* DAT_143787e90;
void atexit_f(void (*)());
void destroy_NonHighlightSpeech();

void init_NonHighlightSpeech()
{
    DAT_143787e90 = 0;
    DAT_143787e98 = 0;
    atexit_f(destroy_NonHighlightSpeech);
}
}   // namespace f4m_142a99980

// @f4 0x142a99990
// `anonymous namespace'::PlayerOPMMgr::`dynamic initializer for 'OPMArray''   tesaudio.cpp:675
namespace f4m_142a999a0 {
extern unsigned char DAT_145a6b118[];
extern unsigned char DAT_145a6b128[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void PlayerOPMMgr_destroy_OPMArray();

void PlayerOPMMgr_init_OPMArray()
{
    BSTArrayHeapAllocator_ctor(DAT_145a6b118);
    BSTArrayBase_ctor(DAT_145a6b128);
    atexit_f(PlayerOPMMgr_destroy_OPMArray);
}
}   // namespace f4m_142a999a0

// @f4 0x142a999c0
// `anonymous namespace'::MenuModeHandler::`dynamic initializer for 'PausableUICats''   tesaudio.cpp:485
namespace f4m_142a999d0 {
void MenuModeHandler_destroy_PausableUICats();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void MenuModeHandler_init_PausableUICats()
{
    atexit_f(MenuModeHandler_destroy_PausableUICats);
}
}   // namespace f4m_142a999d0

// @f4 0x142a999d0
// `anonymous namespace'::MenuModeHandler::`dynamic initializer for 'PausesRadio''   tesaudio.cpp:482
namespace f4m_142a999e0 {
void MenuModeHandler_destroy_PausesRadio();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void MenuModeHandler_init_PausesRadio()
{
    atexit_f(MenuModeHandler_destroy_PausesRadio);
}
}   // namespace f4m_142a999e0

// @f4 0x142a999e0
// `anonymous namespace'::MenuModeHandler::`dynamic initializer for 'PlayerIgnoresMenu''   tesaudio.cpp:483
namespace f4m_142a999f0 {
void MenuModeHandler_destroy_PlayerIgnoresMenu();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void MenuModeHandler_init_PlayerIgnoresMenu()
{
    atexit_f(MenuModeHandler_destroy_PlayerIgnoresMenu);
}
}   // namespace f4m_142a999f0

// @f4 0x142a999f0
// TESAudio::`anonymous namespace'::`dynamic initializer for 'RepeaterMap''   tesaudio.cpp:2841
namespace f4m_142a99a00 {
void TESAudio_destroy_RepeaterMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void TESAudio_init_RepeaterMap()
{
    atexit_f(TESAudio_destroy_RepeaterMap);
}
}   // namespace f4m_142a99a00

// @f4 0x142a99a00
// TESAudio::`anonymous namespace'::`dynamic initializer for 'SnapQueue''   tesaudio.cpp:1818
namespace f4m_142a99a10 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145a6b3c8[];
extern unsigned char DAT_145a6b3d8[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void TESAudio_destroy_SnapQueue();

void TESAudio_init_SnapQueue()
{
    BSTArrayHeapAllocator_ctor(DAT_145a6b3c8);
    BSTArrayBase_ctor(DAT_145a6b3d8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145a6b3c8;
        BSTArrayBase_InitialReserve(DAT_145a6b3d8, &tmp, 0, 0x10);
    }
    atexit_f(TESAudio_destroy_SnapQueue);
}
}   // namespace f4m_142a99a10

// @f4 0x142a99a60
// TESAudio::`anonymous namespace'::`dynamic initializer for 'SnapTransitionM''   tesaudio.cpp:1819
namespace f4m_142a99a70 {
void TESAudio_destroy_SnapTransitionM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void TESAudio_init_SnapTransitionM()
{
    atexit_f(TESAudio_destroy_SnapTransitionM);
}
}   // namespace f4m_142a99a70

// @f4 0x142a99a70
// TESAudio::`anonymous namespace'::`dynamic initializer for 'SnapshotLock''   tesaudio.cpp:1817
namespace f4m_142a99a80 {
extern int DAT_145a6b3c4;

void TESAudio_init_SnapshotLock()
{
    DAT_145a6b3c4 = 0;
}
}   // namespace f4m_142a99a80

// @f4 0x142a99a80
// `anonymous namespace'::`dynamic initializer for 'SpaceLock''   tesaudio.cpp:107
namespace f4m_142a99a90 {
extern int DAT_145a6b114;

void init_SpaceLock()
{
    DAT_145a6b114 = 0;
}
}   // namespace f4m_142a99a90

// @f4 0x142a99a90
// TESAudio::VoiceCategoryMgmt::`dynamic initializer for 'SpeakingA''   tesaudio.cpp:2176
namespace f4m_142a99aa0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char TESAudio_VoiceCategoryMgmt_SpeakingA[];
extern unsigned char DAT_145a6b3f8[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void TESAudio_VoiceCategoryMgmt_destroy_SpeakingA();

void TESAudio_VoiceCategoryMgmt_init_SpeakingA()
{
    BSTArrayHeapAllocator_ctor(TESAudio_VoiceCategoryMgmt_SpeakingA);
    BSTArrayBase_ctor(DAT_145a6b3f8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = TESAudio_VoiceCategoryMgmt_SpeakingA;
        BSTArrayBase_InitialReserve(DAT_145a6b3f8, &tmp, 8, 8);
    }
    atexit_f(TESAudio_VoiceCategoryMgmt_destroy_SpeakingA);
}
}   // namespace f4m_142a99aa0

// @f4 0x142a99af0
// TESAudio::VoiceCategoryMgmt::`dynamic initializer for 'SpeechLock''   tesaudio.cpp:2175
namespace f4m_142a99b00 {
extern int DAT_145a6b3e4;

void TESAudio_VoiceCategoryMgmt_init_SpeechLock()
{
    DAT_145a6b3e4 = 0;
}
}   // namespace f4m_142a99b00

// @f4 0x142a99b00
// `anonymous namespace'::PlayerOPMMgr::`dynamic initializer for 'TheHotloadRefresher''   tesaudio.cpp:712
namespace f4m_142a99b10 {
void PlayerOPMMgr_destroy_TheHotloadRefresher();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143787f70 is statically initialised with the `anonymous namespace'::PlayerOPMMgr::HotloadRefresher vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerOPMMgr::HotloadRefresher object.
int RegisterExitDestructor_PlayerOPMMgr_HotloadRefresher()
{
    return atexit_f(PlayerOPMMgr_destroy_TheHotloadRefresher);
}
}   // namespace f4m_142a99b10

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

// @f4 0x142a99da0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a99db0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a99db0

// @f4 0x142a99f10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a99f20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a99f20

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

// @f4 0x142a9a400
// `anonymous namespace'::`dynamic initializer for 'fRegionUpdateTimeSecC''   tesaudio.cpp:67
namespace f4m_142a9a410 {
extern float fSecondsPerMillisecondC;
extern float DAT_142c4b1d8;
extern float fRegionUpdateTimeSecC_f;

void init_fRegionUpdateTimeSecC()
{
	fRegionUpdateTimeSecC_f = DAT_142c4b1d8 * fSecondsPerMillisecondC;
}
}   // namespace f4m_142a9a410

// @f4 0x142a9a490
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9a4a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9a4a0

// @f4 0x142a9a4b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9a4c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9a4c0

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

// @f4 0x142a9a620
// `anonymous namespace'::`dynamic initializer for 'hCurrentSpaceRef''   tesaudio.cpp:111
namespace f4m_142a9a630 {
extern int BSUntypedPointerHandle_hNull;
extern int DAT_145a6b10c;

void init_hCurrentSpaceRef()
{
	DAT_145a6b10c = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_142a9a630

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

// @f4 0x142a9a7b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9a7c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6bab4;
extern float DAT_145a6bab8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6bab4 = fBS2HkScaleSC_f;
	DAT_145a6bab8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9a7c0

// @f4 0x142a9a7e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9a7f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6baa4;
extern float DAT_145a6baa8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6baa4 = fHk2BSScaleSC;
	DAT_145a6baa8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9a7f0

// @f4 0x142bd6510
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd6520 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd6520() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd6520

// @f4 0x142bd6570
// `dynamic atexit destructor for 'TESAudio::DuckingMgmt::InstancedIni::IILookupMap''
namespace f4m_142bd6580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143788168;
void BSTScatterTableBase_dtor_6(void *object);

void destroy_IILookupMap() { BSTScatterTableBase_dtor_6(&DAT_143788168); }
}   // namespace f4m_142bd6580

// @f4 0x142bd6580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd6590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd6590

// @f4 0x142bd6590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd65a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd65a0

// @f4 0x142bd65a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd65b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd65b0

// @f4 0x142bd65b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd65c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd65c0

// @f4 0x142bd65c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd65d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd65d0

// @f4 0x142bd65d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd65e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd65e0

// @f4 0x142bd65e0
// `anonymous namespace'::`dynamic atexit destructor for 'AcousticChildMarkerMap''
namespace f4m_142bd65f0 {
extern unsigned char DAT_143787fb8[];
void BSTScatterTableBase_KillTable_6(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor(void*);
void BSTScatterTableKernel_NoOpFunctor_7();

void destroy_AcousticChildMarkerMap()
{
    BSTScatterTableBase_KillTable_6(DAT_143787fb8, BSTScatterTableKernel_NoOpFunctor_7, 1);
    BSTScatterTableKernel_dtor(DAT_143787fb8);
}
}   // namespace f4m_142bd65f0

// @f4 0x142bd6610
// TESAudio::DuckingMgmt::`dynamic atexit destructor for 'ActiveDuckingTypes''
namespace f4m_142bd6620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143788198;
void BSTScatterTableBase_dtor_7(void *object);

void TESAudio_DuckingMgmt_destroy_ActiveDuckingTypes() { BSTScatterTableBase_dtor_7(&DAT_143788198); }
}   // namespace f4m_142bd6620

// @f4 0x142bd6620
// `anonymous namespace'::MenuModeHandler::`dynamic atexit destructor for 'AudioIgnoresMenu''
namespace f4m_142bd6630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787f18;
void BSTScatterTableBase_dtor_8(void *object);

void MenuModeHandler_destroy_AudioIgnoresMenu() { BSTScatterTableBase_dtor_8(&DAT_143787f18); }
}   // namespace f4m_142bd6630

// @f4 0x142bd6630
// `anonymous namespace'::`dynamic atexit destructor for 'AudioVolumeSettings''
namespace f4m_142bd6640 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c55698[];
extern unsigned char DAT_142c556f0[];
extern INIPrefSettingCollection* SettingT_pCollection;
extern unsigned char DAT_145a6b3b0[];

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void Setting_dtor(void*);

struct VTable
{
    void* entry0;
    void* entry8;
    void (*Remove)(void*, void*);
};

struct SettingObj
{
    VTable** vtbl;
};

static inline INIPrefSettingCollection* ConstructCollection(void* mem, void* collectionVtbl)
{
    (*(void**)((uint8_t*)mem + 0x110)) = nullptr;
    (*(uint8_t*)((uint8_t*)mem + 8)) = 0;
    (*(void**)((uint8_t*)mem + 0x118)) = nullptr;
    (*(void**)((uint8_t*)mem + 0x120)) = nullptr;
    (&((SettingObj*)mem)->vtbl)[0] = (VTable**)collectionVtbl;
    return (INIPrefSettingCollection*)mem;
}

static inline void InitCollection(void* collectionVtbl)
{
    if (!SettingT_pCollection)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x128, 0, 0);
        SettingT_pCollection = mem ? ConstructCollection(mem, collectionVtbl) : nullptr;
    }
}

void destroy_AudioVolumeSettings()
{
    SettingObj* setting = (SettingObj*)DAT_145a6b3b0;
    int i = 7;
    void* settingVtbl = DAT_142c556f0;
    void* collectionVtbl = DAT_142c55698;

    do
    {
        setting = (SettingObj*)((uint8_t*)setting - 0x50);
        (&((SettingObj*)((uint8_t*)setting + 0x18))->vtbl)[0] = (VTable**)settingVtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        InitCollection(collectionVtbl);
        VTable* vtbl = *(VTable**)SettingT_pCollection;
        vtbl->Remove(SettingT_pCollection, (uint8_t*)setting + 0x18);
        Setting_dtor((uint8_t*)setting + 0x18);

        (&setting->vtbl)[0] = (VTable**)settingVtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        InitCollection(collectionVtbl);
        VTable* vtbl2 = *(VTable**)SettingT_pCollection;
        vtbl2->Remove(SettingT_pCollection, setting);
        Setting_dtor(setting);
    } while (--i >= 0);
}
}   // namespace f4m_142bd6640

// @f4 0x142bd67b0
// `anonymous namespace'::`dynamic atexit destructor for 'CatPrefApplier''
namespace f4m_142bd67c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d34288;
extern void* DAT_143787f88;

void destroy_CatPrefApplier_2()
{
    DAT_143787f88 = &DAT_142d34288;
}
}   // namespace f4m_142bd67c0

// @f4 0x142bd67c0
// `anonymous namespace'::`dynamic atexit destructor for 'CellSpaceListener''
namespace f4m_142bd67d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a2a8;
extern void* DAT_143787f78;

void destroy_CellSpaceListener_2()
{
    DAT_143787f78 = &DAT_142d2a2a8;
}
}   // namespace f4m_142bd67d0

// @f4 0x142bd67d0
// `anonymous namespace'::`dynamic atexit destructor for 'CurrentRegionSounds''
namespace f4m_142bd67e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787c98;
void BSTScatterTableBase_dtor_2(void *object);

void destroy_CurrentRegionSounds() { BSTScatterTableBase_dtor_2(&DAT_143787c98); }
}   // namespace f4m_142bd67e0

// @f4 0x142bd67e0
// TESAudio::DuckingMgmt::`dynamic atexit destructor for 'DialogueAttenSettings''
namespace f4m_142bd67f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_DialogueAttenSettings;
void DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void TESAudio_DuckingMgmt_destroy_DialogueAttenSettings() { DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_DialogueAttenSettings); }
}   // namespace f4m_142bd67f0

// @f4 0x142bd67f0
// TESAudio::DuckingMgmt::`dynamic atexit destructor for 'HighlightAttenSettings''
namespace f4m_142bd6800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_HighlightAttenSettings;
void DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void TESAudio_DuckingMgmt_destroy_HighlightAttenSettings() { DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_HighlightAttenSettings); }
}   // namespace f4m_142bd6800

// @f4 0x142bd6800
// `anonymous namespace'::`dynamic atexit destructor for 'HighlightSpeech''
namespace f4m_142bd6810 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c91d28;
extern void* DAT_143787e60;

void destroy_HighlightSpeech()
{
    DAT_143787e60 = &DAT_142c91d28;
}
}   // namespace f4m_142bd6810

// @f4 0x142bd6810
// TESAudio::DuckingMgmt::`dynamic atexit destructor for 'HolotapeAttenSettings''
namespace f4m_142bd6820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_HolotapeAttenSettings;
void DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void TESAudio_DuckingMgmt_destroy_HolotapeAttenSettings() { DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_HolotapeAttenSettings); }
}   // namespace f4m_142bd6820

// @f4 0x142bd6820
// `anonymous namespace'::`dynamic atexit destructor for 'InitialLoadListener''
namespace f4m_142bd6830 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4df38;
extern void* DAT_143787f90;

void destroy_InitialLoadListener_2()
{
    DAT_143787f90 = &DAT_142c4df38;
}
}   // namespace f4m_142bd6830

// @f4 0x142bd6830
// TESAudio::DuckingMgmt::`dynamic atexit destructor for 'InterestingAttenSettings''
namespace f4m_142bd6840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_InterestingAttenSettings;
void DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void TESAudio_DuckingMgmt_destroy_InterestingAttenSettings() { DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_InterestingAttenSettings); }
}   // namespace f4m_142bd6840

// @f4 0x142bd6840
// `anonymous namespace'::MenuModeHandler::`dynamic atexit destructor for 'MenuListener''
namespace f4m_142bd6850 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d34240;
extern void* DAT_143787ea8;

void MenuModeHandler_destroy_MenuListener_2()
{
    DAT_143787ea8 = &DAT_142d34240;
}
}   // namespace f4m_142bd6850

// @f4 0x142bd6850
// `anonymous namespace'::`dynamic atexit destructor for 'NonHighlightSpeech''
namespace f4m_142bd6860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c91d28;
extern void* DAT_143787e80;

void destroy_NonHighlightSpeech()
{
    DAT_143787e80 = &DAT_142c91d28;
}
}   // namespace f4m_142bd6860

// @f4 0x142bd6860
// `anonymous namespace'::PlayerOPMMgr::`dynamic atexit destructor for 'OPMArray''
namespace f4m_142bd6870 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a6b118;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void PlayerOPMMgr_destroy_OPMArray()
{
    if (DAT_145a6b118.heap.data) {
        BSTArray_DestructItems(&DAT_145a6b118, 0, DAT_145a6b118.base.size);
        DAT_145a6b118.heap.Deallocate();
        DAT_145a6b118.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a6b118.base);
    BSTArrayHeapAllocator_dtor(&DAT_145a6b118.heap);
}
}   // namespace f4m_142bd6870

// @f4 0x142bd68c0
// `anonymous namespace'::MenuModeHandler::`dynamic atexit destructor for 'PausableUICats''
namespace f4m_142bd68d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787f48;
void BSTScatterTableBase_dtor_3(void *object);

void MenuModeHandler_destroy_PausableUICats() { BSTScatterTableBase_dtor_3(&DAT_143787f48); }
}   // namespace f4m_142bd68d0

// @f4 0x142bd68d0
// `anonymous namespace'::MenuModeHandler::`dynamic atexit destructor for 'PausesRadio''
namespace f4m_142bd68e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787eb8;
void BSTScatterTableBase_dtor_8(void *object);

void MenuModeHandler_destroy_PausesRadio() { BSTScatterTableBase_dtor_8(&DAT_143787eb8); }
}   // namespace f4m_142bd68e0

// @f4 0x142bd68e0
// `anonymous namespace'::MenuModeHandler::`dynamic atexit destructor for 'PlayerIgnoresMenu''
namespace f4m_142bd68f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787ee8;
void BSTScatterTableBase_dtor_8(void *object);

void MenuModeHandler_destroy_PlayerIgnoresMenu() { BSTScatterTableBase_dtor_8(&DAT_143787ee8); }
}   // namespace f4m_142bd68f0

// @f4 0x142bd68f0
// TESAudio::`anonymous namespace'::`dynamic atexit destructor for 'RepeaterMap''
namespace f4m_142bd6900 {
extern unsigned char DAT_1437881c8[];
void BSTScatterTableBase_KillTable_7(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_2(void*);
void BSTScatterTableKernel_NoOpFunctor_8();

void TESAudio_destroy_RepeaterMap()
{
    BSTScatterTableBase_KillTable_7(DAT_1437881c8, BSTScatterTableKernel_NoOpFunctor_8, 1);
    BSTScatterTableKernel_dtor_2(DAT_1437881c8);
}
}   // namespace f4m_142bd6900

// @f4 0x142bd6920
// TESAudio::`anonymous namespace'::`dynamic atexit destructor for 'SnapQueue''
namespace f4m_142bd6930 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a6b3c8;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void TESAudio_destroy_SnapQueue()
{
    if (DAT_145a6b3c8.heap.data) {
        BSTArray_DestructItems_2(&DAT_145a6b3c8, 0, DAT_145a6b3c8.base.size);
        DAT_145a6b3c8.heap.Deallocate();
        DAT_145a6b3c8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a6b3c8.base);
    BSTArrayHeapAllocator_dtor(&DAT_145a6b3c8.heap);
}
}   // namespace f4m_142bd6930

// @f4 0x142bd6980
// TESAudio::`anonymous namespace'::`dynamic atexit destructor for 'SnapTransitionM''
namespace f4m_142bd6990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143788018;
void BSTScatterTableBase_dtor_4(void *object);

void TESAudio_destroy_SnapTransitionM() { BSTScatterTableBase_dtor_4(&DAT_143788018); }
}   // namespace f4m_142bd6990

// @f4 0x142bd6990
// TESAudio::VoiceCategoryMgmt::`dynamic atexit destructor for 'SpeakingA''
namespace f4m_142bd69a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Shared state with an intrusive count in its first field; torn down by VoiceCategoryMgmt_SpeechEntry_dtor.
struct SharedState
{
    volatile long refCount;
};

void VoiceCategoryMgmt_SpeechEntry_dtor(SharedState* state);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Counted pointer to a shared state.
struct SharedStatePointer
{
    SharedState* state;

    ~SharedStatePointer()
    {
        SharedState* held = state;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
        {
            VoiceCategoryMgmt_SpeechEntry_dtor(held);
            GameHeapFree(held);
        }
    }
};

// BSTArray<SharedStatePointer>.
struct SharedStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SharedStatePointer* items() const { return static_cast<SharedStatePointer*>(data); }
};

extern SharedStateArray TESAudio_VoiceCategoryMgmt_SpeakingA;

// Exit-time destructor of the global array: releases every element, frees the block, then runs the base destructors.
void TESAudio_VoiceCategoryMgmt_destroy_SpeakingA()
{
    if (TESAudio_VoiceCategoryMgmt_SpeakingA.data)
    {
        SharedStatePointer* elements = TESAudio_VoiceCategoryMgmt_SpeakingA.items();
        uint32_t count = TESAudio_VoiceCategoryMgmt_SpeakingA.size;
        for (uint32_t index = 0; index < count; ++index)
            elements[index].~SharedStatePointer();
        TESAudio_VoiceCategoryMgmt_SpeakingA.Deallocate();
        TESAudio_VoiceCategoryMgmt_SpeakingA.size = 0;
    }
    BSTArrayBase_dtor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
    BSTArrayHeapAllocator_dtor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
}
}   // namespace f4m_142bd69a0

// @f4 0x142bd6a50
// `anonymous namespace'::PlayerOPMMgr::`dynamic atexit destructor for 'TheHotloadRefresher''
namespace f4m_142bd6a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d33f18;
extern void* DAT_143787f70;

void PlayerOPMMgr_destroy_TheHotloadRefresher_2()
{
    DAT_143787f70 = &DAT_142d33f18;
}
}   // namespace f4m_142bd6a60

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

// @f4 0x142bd7060
// `BSTSingletonImplicit<BGSPlayerMusicChanger>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bd7070 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d2a2a8[];
extern unsigned char DAT_142d33ed0[];
extern void* DAT_145a6bad0;
extern void* DAT_145a6bad8;

void* QInstance_10_destroy_instance()
{
    DAT_145a6bad8 = DAT_142d33ed0;
    DAT_145a6bad0 = DAT_142d2a2a8;
    return DAT_142d2a2a8;
}
}   // namespace f4m_142bd7070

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
