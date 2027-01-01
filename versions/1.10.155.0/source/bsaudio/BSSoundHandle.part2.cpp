#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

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
