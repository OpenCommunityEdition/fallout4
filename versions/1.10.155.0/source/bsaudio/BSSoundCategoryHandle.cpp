#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141aee0d0
// BSSoundCategoryHandle::BSSoundCategoryHandle   bssoundcategoryhandle.cpp:22
namespace f4m_141aee0e0 {
void* BSSoundCategoryHandle_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141aee0e0

// @f4 0x141aee0e0
// BSSoundCategoryHandle::Pause   bssoundcategoryhandle.cpp:31
namespace f4m_141aee0f0 {
struct AudioManager;
struct PlayingSound;

enum SoundAction
{
    ResumeSound = 1,
    PauseSound = 4
};

AudioManager* BSAudioManager_QInstance();
void BSAudioManager_CategoryFade(AudioManager* manager, PlayingSound* sound, SoundAction action,
                   uint16_t timeout, uint16_t transitionTime);

inline void ChangePlayback(PlayingSound* sound, SoundAction action,
                           uint16_t timeout, uint16_t transitionTime)
{
    BSAudioManager_CategoryFade(BSAudioManager_QInstance(), sound, action, timeout, transitionTime);
}

struct SoundHandle
{
    PlayingSound* sound;

    void BSSoundCategoryHandle_Pause(bool resume, uint16_t transitionTime);
};

void SoundHandle::BSSoundCategoryHandle_Pause(bool resume, uint16_t transitionTime)
{
    PlayingSound* playing = sound;
    if (playing)
        ChangePlayback(playing, resume ? ResumeSound : PauseSound, 4000, transitionTime);
}
}   // namespace f4m_141aee0f0

// @f4 0x141aee150
// BSSoundCategoryHandle::Unpause   bssoundcategoryhandle.cpp:47
namespace f4m_141aee160 {
struct Holder {
    void* obj;
};

extern void* BSAudioManager_QInstance();
extern void BSAudioManager_CategoryFade(void* mgr, void* obj, uint32_t flag, uint16_t zero, uint16_t val);

void send_holder_14(Holder* h, bool a2, uint16_t a3) {
    void* obj = h->obj;
    if (obj) {
        uint32_t flag = a2 ? 1 : 4;
        BSAudioManager_CategoryFade(BSAudioManager_QInstance(), obj, flag, 0, a3);
    }
}
}   // namespace f4m_141aee160

// @f4 0x141aee1c0
// BSSoundCategoryHandle::Mute   bssoundcategoryhandle.cpp:63
namespace f4m_141aee1d0 {
struct SoundManager;
struct SoundSource;
SoundManager* BSAudioManager_QInstance();
void BSAudioManager_CategoryFade(SoundManager* manager, SoundSource* source, uint32_t priority, uint16_t fadeTime, uint16_t flags);

struct SoundHandle {
    void BSSoundCategoryHandle_Mute(bool important, uint16_t flags);

    SoundSource* source;
};

// Queues the source with a priority depending on importance.
void SoundHandle::BSSoundCategoryHandle_Mute(bool important, uint16_t flags) {
    SoundSource* current = source;
    if (current) {
        uint32_t priority = important ? 2 : 5;
        uint16_t fadeTime = 4000;
        BSAudioManager_CategoryFade(BSAudioManager_QInstance(), current, priority, fadeTime, flags);
    }
}
}   // namespace f4m_141aee1d0

// @f4 0x141aee230
// BSSoundCategoryHandle::Unmute   bssoundcategoryhandle.cpp:78
namespace f4m_141aee240 {
struct Holder {
    void* obj;
};

extern void* BSAudioManager_QInstance();
extern void BSAudioManager_CategoryFade(void* mgr, void* obj, uint32_t flag, uint16_t zero, uint16_t val);

void send_holder(Holder* h, bool a2, uint16_t a3) {
    void* obj = h->obj;
    if (obj) {
        uint32_t flag = a2 ? 2 : 5;
        BSAudioManager_CategoryFade(BSAudioManager_QInstance(), obj, flag, 0, a3);
    }
}
}   // namespace f4m_141aee240

// @f4 0x141aee2a0
// BSSoundCategoryHandle::FadeTo   bssoundcategoryhandle.cpp:94
namespace f4m_141aee2b0 {
// BSSoundCategoryHandle_FadeTo: asks the global manager to apply the held object with mode 0 (when a_flag is
// set) or 3, passing the two 16-bit parameters.

struct ManagedObject;

struct ObjectManager
{
    void BSAudioManager_CategoryFade(ManagedObject* a_object, unsigned int a_mode, unsigned short a_param1,
                       unsigned short a_param2);
};

ObjectManager* BSAudioManager_QInstance();

struct ManagedObjectRef
{
    void BSSoundCategoryHandle_FadeTo(bool a_flag, unsigned short a_param1, unsigned short a_param2);

    ManagedObject* object;
};

void ManagedObjectRef::BSSoundCategoryHandle_FadeTo(bool a_flag, unsigned short a_param1, unsigned short a_param2)
{
    ManagedObject* held = object;
    if (held) {
        unsigned int mode = a_flag ? 0 : 3;
        BSAudioManager_QInstance()->BSAudioManager_CategoryFade(held, mode, a_param1, a_param2);
    }
}
}   // namespace f4m_141aee2b0

// @f4 0x141aee310
// BSSoundCategoryHandle::SetVolume   bssoundcategoryhandle.cpp:108
namespace f4m_141aee320 {
class Target_141aee320
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Detach();      // 0x18
};

struct Holder_141aee320
{
    Target_141aee320* target;   // 0x00
};

extern char NiPoint3_ZERO;

void* BSAudioManager_QInstance();
void BSAudioManager_ComposeMessage(void* manager, uint32_t type, void* first, void* second, void* third, void* fourth, void* source);

// Detaches the held target and posts event 0x11 from NiPoint3_ZERO to the manager.
void BSSoundCategoryHandle_SetVolume(Holder_141aee320* holder)
{
    if (holder->target)
    {
        holder->target->Detach();
        BSAudioManager_ComposeMessage(BSAudioManager_QInstance(), 0x11, 0, 0, 0, 0, &NiPoint3_ZERO);
    }
}
}   // namespace f4m_141aee320

// @f4 0x141aee360
// BSSoundCategoryHandle::SetFrequency   bssoundcategoryhandle.cpp:122
namespace f4m_141aee370 {
// src: PC_PDB_2019 0x141aee370

extern int NiPoint3_ZERO;

class BSISoundCategory {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
};

void* BSAudioManager_QInstance();
void BSAudioManager_ComposeMessage(void* a, int b, int c, int d, BSISoundCategory* e, void* f, void* g);

class BSSoundCategoryHandle {
public:
    BSISoundCategory* pCategory;

    void SetFrequency(float afFrequencyCoeffecient);
};

void BSSoundCategoryHandle::SetFrequency(float afFrequencyCoeffecient)
{
    if (pCategory) {
        pCategory->Slot5();
        BSAudioManager_ComposeMessage(BSAudioManager_QInstance(), 0x2e, 4, 0, pCategory, nullptr, &NiPoint3_ZERO);
    }
}
}   // namespace f4m_141aee370
