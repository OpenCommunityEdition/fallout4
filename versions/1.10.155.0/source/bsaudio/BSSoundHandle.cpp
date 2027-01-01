#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141ac8030
// BSSoundHandle::Play   bssoundhandle.cpp:27
namespace f4m_141ac8040 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8040 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_Play(void* manager, int id);

// src: reasoned; marks the handle state 1 and tells the manager (BSAudioManager_Play); false for an empty handle. Name unknown.
bool BSSoundHandle_Play(Handle_141ac8040* handle)
{
    int id = handle->id;
    if (id != -1) {
        handle->state = 1;
        BSAudioManager_Play(BSAudioManager_QInstance(), id);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8040

// @f4 0x141ac8070
// BSSoundHandle::PlayAfter   bssoundhandle.cpp:40
namespace f4m_141ac8080 {
extern "C" void* BSAudioManager_QInstance(void* self);
extern "C" void BSAudioManager_PlayAfter(void* self, uint32_t id, void* ptr);

struct FUN_141ac8080_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

extern "C" bool BSSoundHandle_PlayAfter(FUN_141ac8080_Struct* self, void* ptr)
{
    uint32_t id = self->unk00;
    if (id != 0xFFFFFFFF) {
        self->unk05 = 1;
        void* obj = BSAudioManager_QInstance(self);
        BSAudioManager_PlayAfter(obj, id, ptr);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8080

// @f4 0x141ac80c0
// BSSoundHandle::Pause   bssoundhandle.cpp:52
namespace f4m_141ac80d0 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac80d0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_Pause(void* manager, int id);

// src: reasoned; marks the handle state 3 and tells the manager (BSAudioManager_Pause); false for an empty handle. Name unknown.
bool BSSoundHandle_Pause(Handle_141ac80d0* handle)
{
    int id = handle->id;
    if (id != -1) {
        handle->state = 3;
        BSAudioManager_Pause(BSAudioManager_QInstance(), id);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac80d0

// @f4 0x141ac8100
// BSSoundHandle::Stop   bssoundhandle.cpp:65
namespace f4m_141ac8110 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8110 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_Stop(void* manager, int id);

// src: reasoned; marks the handle state 2 and tells the manager (BSAudioManager_Stop); false for an empty handle. Name unknown.
bool BSSoundHandle_Stop(Handle_141ac8110* handle)
{
    int id = handle->id;
    if (id != -1) {
        handle->state = 2;
        BSAudioManager_Stop(BSAudioManager_QInstance(), id);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8110

// @f4 0x141ac8140
// BSSoundHandle::IsPlaying   bssoundhandle.cpp:78
namespace f4m_141ac8150 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
};

unsigned __int64 BSAudioManager_QInstance();
unsigned char BSAudioManager_IsPlaying(unsigned __int64, unsigned int);

unsigned char BSSoundHandle_IsPlaying(Object* apThis)
{
	if (apThis->u0 != 0xffffffff)
	{
	if (apThis->u4)
	{
	return apThis->u5 == 1;
	}
	unsigned int v0 = apThis->u0;
	unsigned __int64 r0 = BSAudioManager_QInstance();
	return BSAudioManager_IsPlaying(r0, v0);

	}
	return 0;
}
}   // namespace f4m_141ac8150

// @f4 0x141ac8190
// BSSoundHandle::IsPaused   bssoundhandle.cpp:91
namespace f4m_141ac81a0 {
struct HandleManager
{
    bool BSAudioManager_IsPaused(uint32_t id);
};

HandleManager* BSAudioManager_QInstance();

struct ManagedHandle
{
    uint32_t id;
    bool cached;
    uint8_t state;

    bool BSSoundHandle_IsPaused() const;
};

// True when the handle is valid and its state is 3: read from the cached copy when present, otherwise asked
// of the manager.
bool ManagedHandle::BSSoundHandle_IsPaused() const
{
    uint32_t handle = id;
    if (handle != 0xFFFFFFFF)
    {
        if (cached)
            return state == 3 ? true : false;
        return BSAudioManager_QInstance()->BSAudioManager_IsPaused(handle);
    }
    return false;
}
}   // namespace f4m_141ac81a0

// @f4 0x141ac81e0
// BSSoundHandle::IsValid   bssoundhandle.cpp:272
namespace f4m_141ac81f0 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac81f0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

bool BSAudioManager_IsValid(void* manager, int id);

// src: reasoned; the manager value for the handle (BSAudioManager_IsValid), or false for an empty handle. Name unknown.
bool BSSoundHandle_IsValid(const Handle_141ac81f0* handle)
{
    int id = handle->id;
    if (id != -1) {
        return BSAudioManager_IsValid(BSAudioManager_QInstance(), id);
    }
    return false;
}
}   // namespace f4m_141ac81f0

// @f4 0x141ac8210
// BSSoundHandle::GetSoundType   bssoundhandle.cpp:102
namespace f4m_141ac8220 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 BSAudioManager_QInstance();
unsigned int BSAudioManager_GetSoundType(unsigned __int64, unsigned int);

unsigned int BSSoundHandle_GetSoundType(Object* apThis)
{
	unsigned int v0 = apThis->u0;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 r0 = BSAudioManager_QInstance();
	unsigned __int64 v1 = r0;
	return BSAudioManager_GetSoundType(r0, v0);

	}
	return 0;
}
}   // namespace f4m_141ac8220

// @f4 0x141ac8240
// BSSoundHandle::GetLoopType   bssoundhandle.cpp:462
namespace f4m_141ac8250 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8250 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

unsigned int BSAudioManager_GetSoundType(void* manager, int id);

// src: reasoned; the handle kind from the manager flags (0x800: 1, 0x1000: 2, 0x2000: 3, otherwise 0). Name unknown.
int BSSoundHandle_GetLoopType(const Handle_141ac8250* handle)
{
    int id = handle->id;
    if (id != -1) {
        switch (BSAudioManager_GetSoundType(BSAudioManager_QInstance(), id) & 0x3800) {
        case 0x800:
            return 1;
        case 0x1000:
            return 2;
        case 0x2000:
            return 3;
        }
    }
    return 0;
}
}   // namespace f4m_141ac8250

// @f4 0x141ac82b0
// BSSoundHandle::IsEnvelopeLoop   bssoundhandle.cpp:491
namespace f4m_141ac82c0 {
struct Handle
{
    uint32_t id;
};

void* BSAudioManager_QInstance();
uint32_t BSAudioManager_GetSoundType(void* mgr, uint32_t id);

bool BSSoundHandle_IsEnvelopeLoop(Handle* handle)
{
    uint32_t id = handle->id;
    if (id != 0xffffffff)
    {
        uint32_t kind = BSAudioManager_GetSoundType(BSAudioManager_QInstance(), id) & 0x3800;
        if (kind == 0x1000 || kind == 0x2000)
            return true;
    }
    return false;
}
}   // namespace f4m_141ac82c0

// @f4 0x141ac8300
// BSSoundHandle::SetSoundCategory   bssoundhandle.cpp:110
namespace f4m_141ac8310 {
extern "C" void* BSAudioManager_QInstance(void* self);
extern "C" void BSAudioManager_SetSoundCategory(void* a, uint32_t b, void* c, uint16_t d);

extern "C" void BSSoundHandle_SetSoundCategory(void* self, void* arg2, uint16_t arg3)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(self);
    if (id == 0xFFFFFFFFU || arg2 == nullptr) {
        return;
    }
    void* p = BSAudioManager_QInstance(self);
    BSAudioManager_SetSoundCategory(p, id, arg2, arg3);
}
}   // namespace f4m_141ac8310

// @f4 0x141ac8350
// BSSoundHandle::SetOutputModel   bssoundhandle.cpp:120
namespace f4m_141ac8360 {
// src: PDB 1.10.155
struct BSSoundHandle
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned __int8 eState;
};

struct BSISoundOutputModel;
struct BSAudioManager;

// src: PDB 1.10.155  BSAudioManager::QInstance
extern BSAudioManager* BSAudioManager_QInstance(void);
// src: PDB 1.10.155  BSAudioManager::SetSoundOutputModel
extern void BSAudioManager_SetSoundOutputModel(BSAudioManager* instance, unsigned int soundID, const BSISoundOutputModel* model);

void BSSoundHandle_SetOutputModel(BSSoundHandle* handle, const BSISoundOutputModel* apOutputModel) // src: PDB 1.10.155 BSSoundHandle::SetOutputModel
{
    unsigned int iSoundID = handle->iSoundID;
    if (iSoundID != -1 && apOutputModel != nullptr)
    {
        BSAudioManager* manager = BSAudioManager_QInstance();
        BSAudioManager_SetSoundOutputModel(manager, iSoundID, apOutputModel);
    }
}
}   // namespace f4m_141ac8360

// @f4 0x141ac8390
// BSSoundHandle::SetEffectChain   bssoundhandle.cpp:130
namespace f4m_141ac83a0 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac83a0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_SetEffectChain(void* manager, int id, void* value);

// src: reasoned; passes the value to the manager for the handle (BSAudioManager_SetEffectChain). Name unknown.
void BSSoundHandle_SetEffectChain(const Handle_141ac83a0* handle, void* value)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_SetEffectChain(BSAudioManager_QInstance(), id, value);
    }
}
}   // namespace f4m_141ac83a0

// @f4 0x141ac83d0
// BSSoundHandle::SetReverbIndex   bssoundhandle.cpp:140
namespace f4m_141ac83e0 {
void* BSAudioManager_QInstance();
void BSAudioManager_SetReverbIndex(void* manager, uint32_t id, bool enable);

// Passes the handle's id and the flag to the manager from BSAudioManager_QInstance, unless the id is invalid (-1).
void BSSoundHandle_SetReverbIndex(const uint32_t* handle, bool enable)
{
    uint32_t id = *handle;
    if (id != 0xffffffff)
        BSAudioManager_SetReverbIndex(BSAudioManager_QInstance(), id, enable);
}
}   // namespace f4m_141ac83e0

// @f4 0x141ac8410
// BSSoundHandle::GetVolume   bssoundhandle.cpp:192
namespace f4m_141ac8420 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8420 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

float BSAudioManager_GetVolume(void* manager, int id);

// src: reasoned; the manager value for the handle (BSAudioManager_GetVolume), or 0.0f for an empty handle. Name unknown.
float BSSoundHandle_GetVolume(const Handle_141ac8420* handle)
{
    int id = handle->id;
    if (id != -1) {
        return BSAudioManager_GetVolume(BSAudioManager_QInstance(), id);
    }
    return 0.0f;
}
}   // namespace f4m_141ac8420

// @f4 0x141ac8440
// BSSoundHandle::SetVolume   bssoundhandle.cpp:161
namespace f4m_141ac8450 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8450 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_SetVolume(void* manager, int id, float value);

// src: reasoned; passes the float value to the manager for the handle (BSAudioManager_SetVolume); false for an empty handle. Name unknown.
bool BSSoundHandle_SetVolume(const Handle_141ac8450* handle, float value)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_SetVolume(BSAudioManager_QInstance(), id, value);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8450

// @f4 0x141ac8490
// BSSoundHandle::FadeVolume   bssoundhandle.cpp:180
namespace f4m_141ac84a0 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac84a0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_FadeVolume(void* manager, int id, float value, unsigned short a, unsigned short b, unsigned short c);

// src: reasoned; passes the value and three 16-bit parameters to the manager for the handle (BSAudioManager_FadeVolume). Name unknown.
bool BSSoundHandle_FadeVolume(const Handle_141ac84a0* handle, float value, unsigned short a, unsigned short b, unsigned short c)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_FadeVolume(BSAudioManager_QInstance(), id, value, a, b, c);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac84a0

// @f4 0x141ac8500
// BSSoundHandle::SetFrequency   bssoundhandle.cpp:198
namespace f4m_141ac8510 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8510 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_SetFrequency(void* manager, int id, float value);

// src: reasoned; passes the float value to the manager for the handle (BSAudioManager_SetFrequency); false for an empty handle. Name unknown.
bool BSSoundHandle_SetFrequency(const Handle_141ac8510* handle, float value)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_SetFrequency(BSAudioManager_QInstance(), id, value);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8510

// @f4 0x141ac8550
// BSSoundHandle::SetFrequencyVariance   bssoundhandle.cpp:211
namespace f4m_141ac8560 {
void* BSAudioManager_QInstance();
void BSAudioManager_SetFrequencyVariance(void* manager, uint32_t id, bool flag);

bool BSSoundHandle_SetFrequencyVariance(const uint32_t* handle, bool flag)
{
    uint32_t id = *handle;
    if (id != 0xffffffff)
    {
        BSAudioManager_SetFrequencyVariance(BSAudioManager_QInstance(), id, flag);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8560

// @f4 0x141ac85a0
// BSSoundHandle::SetStaticAttenuation   bssoundhandle.cpp:148
namespace f4m_141ac85b0 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac85b0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_SetStaticAttenuation(void* manager, int id, unsigned short value);

// src: reasoned; passes the 16-bit value to the manager for the handle (BSAudioManager_SetStaticAttenuation); false for an empty handle. Name unknown.
bool BSSoundHandle_SetStaticAttenuation(const Handle_141ac85b0* handle, unsigned short value)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_SetStaticAttenuation(BSAudioManager_QInstance(), id, value);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac85b0

// @f4 0x141ac85f0
// BSSoundHandle::GetDuration   bssoundhandle.cpp:228
namespace f4m_141ac8600 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8600 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

unsigned int BSAudioManager_GetDuration(void* manager, int id);

// src: reasoned; the manager value for the handle (BSAudioManager_GetDuration), or 0 for an empty handle. Name unknown.
unsigned int BSSoundHandle_GetDuration(const Handle_141ac8600* handle)
{
    int id = handle->id;
    if (id != -1) {
        return BSAudioManager_GetDuration(BSAudioManager_QInstance(), id);
    }
    return 0;
}
}   // namespace f4m_141ac8600

// @f4 0x141ac8620
// BSSoundHandle::IsReady   bssoundhandle.cpp:234
namespace f4m_141ac8630 {
struct BSSoundHandle  // src: PDB 1.10.155
{
    unsigned int iSoundID;      // 0x0
    bool bAssumeSuccess;        // 0x4
    unsigned char eState;       // 0x5

    bool IsReady() const;       // src: PC_PDB_2019 0x141ac8630
};

struct BSAudioManager  // src: PDB 1.10.155
{
    char pad00[0x20c];
    unsigned int uiStateFlags;  // 0x20c

    bool IsGlobalSoundReady() const  // src: reasoned
    {
        return ((uiStateFlags >> 5) & 1) != 0;
    }
};

extern "C" {
BSAudioManager* BSAudioManager_QInstance();
unsigned __int64 BSAudioManager_GetDuration(BSAudioManager* manager, unsigned int soundID);
}

bool BSSoundHandle::IsReady() const  // src: PC_PDB_2019 0x141ac8630
{
    unsigned int soundID = iSoundID;
    return (soundID != 0xffffffff && BSAudioManager_GetDuration(BSAudioManager_QInstance(), soundID) != 0)
        || BSAudioManager_QInstance()->IsGlobalSoundReady();
}
}   // namespace f4m_141ac8630

// @f4 0x141ac8670
// BSSoundHandle::SetPosition   bssoundhandle.cpp:243
namespace f4m_141ac8680 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8680 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_SetPosition(void* manager, int id, void* value);

// src: reasoned; passes the pointer value to the manager for the handle (BSAudioManager_SetPosition); false for an empty handle. Name unknown.
bool BSSoundHandle_SetPosition(const Handle_141ac8680* handle, void* value)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_SetPosition(BSAudioManager_QInstance(), id, value);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8680

// @f4 0x141ac86c0
// BSSoundHandle::SetBeamEnd   bssoundhandle.cpp:258
namespace f4m_141ac86d0 {
// HandleHolder::TryRegister: a handle holder registers a valid handle with the manager.
// src: reasoned name (handle validity check followed by manager registration)
extern "C" void* BSAudioManager_QInstance();
extern "C" void BSAudioManager_SetBeamEnd(void* manager, int handle, void* data);

struct HandleHolder {
    int handle;

    bool TryRegister(void* data);
};

bool HandleHolder::TryRegister(void* data)
{
    int handle = this->handle;
    if (handle != -1) {
        void* manager = BSAudioManager_QInstance();
        BSAudioManager_SetBeamEnd(manager, handle, data);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac86d0

// @f4 0x141ac8710
// BSSoundHandle::SetObjectToFollow   bssoundhandle.cpp:390
namespace f4m_141ac8720 {
struct Manager;

typedef void (*PrepareCallback)(void* data);

extern PrepareCallback BSSoundHandle_pfnAddMovingSoundCallback;

Manager* BSAudioManager_QInstance();
void BSAudioManager_SetObjectToFollow(Manager* manager, int32_t id, void* data);

struct Handle
{
    int32_t id;

    void BSSoundHandle_SetObjectToFollow(void* data);
};

// For a valid id and data: runs the optional prepare callback, then hands the data to the manager under this id.
void Handle::BSSoundHandle_SetObjectToFollow(void* data)
{
    if (id != -1 && data) {
        if (BSSoundHandle_pfnAddMovingSoundCallback)
            BSSoundHandle_pfnAddMovingSoundCallback(data);
        BSAudioManager_SetObjectToFollow(BSAudioManager_QInstance(), id, data);
    }
}
}   // namespace f4m_141ac8720

// @f4 0x141ac8760
// BSSoundHandle::ClearFollowedObject   bssoundhandle.cpp:403
namespace f4m_141ac8770 {
struct Manager{void BSAudioManager_ClearFollowedObject(unsigned);};Manager* BSAudioManager_QInstance();struct Handle{unsigned id;void BSSoundHandle_ClearFollowedObject();};void Handle::BSSoundHandle_ClearFollowedObject(){if(id!=0xffffffffu)BSAudioManager_QInstance()->BSAudioManager_ClearFollowedObject(id);}
}   // namespace f4m_141ac8770

// @f4 0x141ac8790
// BSSoundHandle::Seek   bssoundhandle.cpp:413
namespace f4m_141ac87a0 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac87a0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_Seek(void* manager, int id, void* value);

// src: reasoned; passes the value to the manager for the handle (BSAudioManager_Seek). Name unknown.
void BSSoundHandle_Seek(const Handle_141ac87a0* handle, void* value)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_Seek(BSAudioManager_QInstance(), id, value);
    }
}
}   // namespace f4m_141ac87a0

// @f4 0x141ac87d0
// BSSoundHandle::GetPlaybackPosition   bssoundhandle.cpp:423
namespace f4m_141ac87e0 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac87e0 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

unsigned int BSAudioManager_GetPlaybackPosition(void* manager, int id);

// src: reasoned; the manager value for the handle (BSAudioManager_GetPlaybackPosition), or 0 for an empty handle. Name unknown.
unsigned int BSSoundHandle_GetPlaybackPosition(const Handle_141ac87e0* handle)
{
    int id = handle->id;
    if (id != -1) {
        return BSAudioManager_GetPlaybackPosition(BSAudioManager_QInstance(), id);
    }
    return 0;
}
}   // namespace f4m_141ac87e0

// @f4 0x141ac8800
// BSSoundHandle::SetFollowsListener   bssoundhandle.cpp:435
namespace f4m_141ac8810 {
struct Manager_141ac8810
{
    void BSAudioManager_SetAtListener(uint32_t id, bool flag);
};

Manager_141ac8810* BSAudioManager_QInstance();

struct Handle_141ac8810
{
    uint32_t id;

    void BSSoundHandle_SetFollowsListener(bool flag);
};


void Handle_141ac8810::BSSoundHandle_SetFollowsListener(bool flag)
{
    if (id != 0xffffffff)
        BSAudioManager_QInstance()->BSAudioManager_SetAtListener(id, flag);
}
}   // namespace f4m_141ac8810

// @f4 0x141ac8840
// BSSoundHandle::SetCompletionCallback   bssoundhandle.cpp:372
namespace f4m_141ac8850 {
typedef void (*NotifyFunction)(void* context, uint32_t state);

// The manager that holds the registered callbacks.
struct CallbackManager {
    enum { Deferring = 1 };

    void BSAudioManager_SetCompletionCallback(uint32_t id, NotifyFunction function, void* context);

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint32_t unk208;
    uint8_t flags;
};

CallbackManager* BSAudioManager_QInstance();

// The number of something that callbacks can be attached to; -1 means none.
struct CallbackTarget {
    void BSSoundHandle_SetCompletionCallback(NotifyFunction function, void* context) const;

    uint32_t id;
};

// Calls the function at once unless the manager is deferring, then registers it for the target when there is one.
void CallbackTarget::BSSoundHandle_SetCompletionCallback(NotifyFunction function, void* context) const
{
    if (!(BSAudioManager_QInstance()->flags & CallbackManager::Deferring) && function) {
        function(context, 0);
    }
    uint32_t target = id;
    if (target != 0xFFFFFFFF) {
        BSAudioManager_QInstance()->BSAudioManager_SetCompletionCallback(target, function, context);
    }
}
}   // namespace f4m_141ac8850

// @f4 0x141ac88b0
// BSSoundHandle::Release   bssoundhandle.cpp:284
namespace f4m_141ac88c0 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 BSAudioManager_QInstance();
unsigned __int64 BSAudioManager_Release(unsigned __int64, unsigned int, unsigned int);

unsigned char BSSoundHandle_Release(Object* apThis, unsigned char auiArg1)
{
	unsigned int v0 = apThis->u0;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 r0 = BSAudioManager_QInstance();
	unsigned __int64 r1 = BSAudioManager_Release(r0, v0, (unsigned char)((unsigned char)auiArg1));
	unsigned __int64 v1 = r1;
	apThis->u0 = 0xffffffff;
	return 1;
	}
	return 0;
}
}   // namespace f4m_141ac88c0

// @f4 0x141ac8910
// BSSoundHandle::NonForwardingRelease   bssoundhandle.cpp:302
namespace f4m_141ac8920 {
struct Object;

struct Object
{
	unsigned int u0;
};

unsigned __int64 BSAudioManager_QInstance();
unsigned __int64 BSAudioManager_NonForwardingRelease(unsigned __int64, unsigned int, unsigned int);

unsigned char BSSoundHandle_NonForwardingRelease(Object* apThis, unsigned char auiArg1)
{
	unsigned int v0 = apThis->u0;
	if (v0 != 0xffffffff)
	{
	unsigned __int64 r0 = BSAudioManager_QInstance();
	unsigned __int64 r1 = BSAudioManager_NonForwardingRelease(r0, v0, (unsigned char)((unsigned char)auiArg1));
	unsigned __int64 v1 = r1;
	apThis->u0 = 0xffffffff;
	return 1;
	}
	return 0;
}
}   // namespace f4m_141ac8920

// @f4 0x141ac8970
// BSSoundHandle::FadeTo   bssoundhandle.cpp:320
namespace f4m_141ac8980 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8980 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_FadeTo(void* manager, int id, unsigned short a, unsigned short b, int extra);

// src: reasoned; passes two 16-bit parameters (and 0) to the manager for the handle (BSAudioManager_FadeTo). Name unknown.
bool BSSoundHandle_FadeTo(const Handle_141ac8980* handle, unsigned short a, unsigned short b)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_FadeTo(BSAudioManager_QInstance(), id, a, b, 0);
        return true;
    }
    return false;
}
}   // namespace f4m_141ac8980

// @f4 0x141ac89e0
// BSSoundHandle::FadeInPlay   bssoundhandle.cpp:334
namespace f4m_141ac89f0 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x1];
	unsigned char u5;
};

unsigned __int64 BSAudioManager_QInstance();
void BSAudioManager_Play(unsigned __int64, unsigned int);
void BSAudioManager_FadeInPlay(unsigned __int64, unsigned int, unsigned int);

unsigned char BSSoundHandle_FadeInPlay(Object* apThis, unsigned short auiArg1)
{
	unsigned int v0 = apThis->u0;
	if (v0 != 0xffffffff)
	{
	apThis->u5 = 1;
	unsigned __int64 r0 = BSAudioManager_QInstance();
	unsigned __int64 v1 = r0;
	if (!(unsigned short)((unsigned short)auiArg1))
	{
	BSAudioManager_Play(v1, v0);
	return 1;
	}
	BSAudioManager_FadeInPlay(v1, v0, (unsigned short)((unsigned short)auiArg1));
	return 1;
	}
	return 0;
}
}   // namespace f4m_141ac89f0

// @f4 0x141ac8a50
// BSSoundHandle::FadeOutAndRelease   bssoundhandle.cpp:355
namespace f4m_141ac8a60 {
// src: PC_PDB_2019 0x141ac8a60

class BSAudioManager
{
public:
	void FadeTo(
		unsigned int auiID,
		unsigned short ausTargetAttenuation,
		unsigned short ausMilliseconds,
		unsigned int auiFollowUpAction);
};

class BSSoundHandle
{
public:
	bool FadeOutAndRelease(unsigned short ausMilliseconds);

	unsigned int iSoundID;
	bool bAssumeSuccess;
	unsigned char eState;
};

BSAudioManager& BSAudioManager_QInstance();

bool BSSoundHandle::FadeOutAndRelease(unsigned short ausMilliseconds)
{
	if (iSoundID != 0xffffffff)
	{
		BSAudioManager_QInstance().FadeTo(iSoundID, 0xfa0, ausMilliseconds, 0x18);
		iSoundID = 0xffffffff;
		return true;
	}
	return false;
}
}   // namespace f4m_141ac8a60

// @f4 0x141ac8ad0
// BSSoundHandle::SetPriority   bssoundhandle.cpp:444
namespace f4m_141ac8ae0 {
struct Manager{void BSAudioManager_SetPriority(unsigned,unsigned char);};Manager* BSAudioManager_QInstance();struct Handle{unsigned id;void BSSoundHandle_SetPriority(unsigned char);};void Handle::BSSoundHandle_SetPriority(unsigned char value){if(id!=0xffffffffu)BSAudioManager_QInstance()->BSAudioManager_SetPriority(id,value);}
}   // namespace f4m_141ac8ae0

// @f4 0x141ac8b10
// BSSoundHandle::CloneState   bssoundhandle.cpp:452
namespace f4m_141ac8b20 {
void* BSAudioManager_QInstance();  // the audio manager

// src: reasoned; a sound handle (manager id, cached flag, state)
struct Handle_141ac8b20 {
    int id;              // 00
    bool cached;         // 04
    unsigned char state; // 05
};

void BSAudioManager_CloneSound(void* manager, unsigned int value, int id);

// src: reasoned; passes the value to the manager for the handle (BSAudioManager_CloneSound, value first). Name unknown.
void BSSoundHandle_CloneState(const Handle_141ac8b20* handle, unsigned int value)
{
    int id = handle->id;
    if (id != -1) {
        BSAudioManager_CloneSound(BSAudioManager_QInstance(), value, id);
    }
}
}   // namespace f4m_141ac8b20
