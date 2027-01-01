#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x1404b88c0
// BGSMusicSilenceTrack::GetTrackTypeS   bgsmusicsilencetrack.cpp:39
namespace f4m_1404b88d0 {
extern int DAT_1459d9b70;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSMusicSilenceTrack_GetTrackTypeS()
{
    if (DAT_1459d9b70 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    return DAT_1459d9b70;
}
}   // namespace f4m_1404b88d0

// @f4 0x1404b8990
// BGSMusicSilenceTrack::DoUpdate   bgsmusicsilencetrack.cpp:49
namespace f4m_1404b89a0 {
extern unsigned long long (*imp_GetTickCount64)();


class BGSMusicSilenceTrack
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual int GetState();

    void BGSMusicSilenceTrack_DoUpdate();

    int state;          // 0x08
    char pad0c[0x18 - 0x0c];
    float duration;     // 0x18
    char pad1c[4];
    unsigned long long startTime;   // 0x20
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoUpdate()
{
    uint64_t limit = (uint64_t)(int64_t)(duration * 1000.0f);
    if (GetState() == 1)
    {
        if (imp_GetTickCount64() - startTime > (uint32_t)limit)
            state = 4;
    }
}
}   // namespace f4m_1404b89a0

// @f4 0x1404b89f0
// BGSMusicSilenceTrack::DoPlay   bgsmusicsilencetrack.cpp:59
namespace f4m_1404b8a00 {
// Plays the silent track: resumed from a pause, its play time moves on by the paused time; otherwise it starts now. Its status becomes playing (1).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSIMusicTrack); slots 00-08 and trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeTime);
    virtual float GetDurationImpl() const;
    virtual uint32_t GetType() const;
    virtual bool TestCanPlay() const;
    virtual int32_t GetMusicStatus() const;   // MUSIC_STATUS

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSilenceTrack); the tick count fields are named in our own words
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void BGSMusicSilenceTrack_DoPlay();   // BGSMusicSilenceTrack's DoPlay (src: CommonLibF4 FormComponents.h, slot 02)

    unsigned char unknown010[0x10];
    ULONGLONG playTickCount;    // 020
    ULONGLONG pauseTickCount;   // 028
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoPlay()
{
    ULONGLONG now = GetTickCount64();
    if (GetMusicStatus() == 2)
    {
        playTickCount += now - pauseTickCount;
        trackStatus = 1;
        return;
    }
    playTickCount = now;
    trackStatus = 1;
}
}   // namespace f4m_1404b8a00

// @f4 0x1404b8a50
// BGSMusicSilenceTrack::DoPause   bgsmusicsilencetrack.cpp:77
namespace f4m_1404b8a60 {
// Pauses the silent track: remembers the tick count at the pause and sets the status to paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSilenceTrack); the tick count field is named in our own words
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void BGSMusicSilenceTrack_DoPause();   // BGSMusicSilenceTrack's DoPause (src: CommonLibF4 FormComponents.h, slot 03)

    unsigned char unknown010[0x18];
    ULONGLONG pauseTickCount;   // 028
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoPause()
{
    pauseTickCount = GetTickCount64();
    trackStatus = 2;
}
}   // namespace f4m_1404b8a60

// @f4 0x1404b8da0
// BGSMusicSilenceTrack::GetType   bgsmusicsilencetrack.h:66
namespace f4m_1404b8db0 {
extern int DAT_1459d9b70;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSMusicSilenceTrack_GetType()
{
    if (DAT_1459d9b70 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    return DAT_1459d9b70;
}
}   // namespace f4m_1404b8db0

// @f4 0x1429d00c0
// `dynamic initializer for 'registerBGSMusicSilenceTrack''   bgsmusicsilencetrack.cpp:28
namespace f4m_1429d00d0 {
extern uint32_t DAT_1459d9b70;
extern void* registerBGSMusicSilenceTrack_f;
extern char DAT_142c90df8;
extern char DAT_142c90e18;
extern char destroy_registerBGSMusicSilenceTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash(Registry* registry);
int atexit_f(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicSilenceTrack() {
    if (DAT_1459d9b70 == 0) {
        BSCRC32_GenerateCRC(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9b70;
        registerBGSMusicSilenceTrack_f = &DAT_142c90df8;
        void* factory = &registerBGSMusicSilenceTrack_f;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash(registry);
        }
    }
    registerBGSMusicSilenceTrack_f = &DAT_142c90e18;
    return atexit_f(&destroy_registerBGSMusicSilenceTrack);
}
}   // namespace f4m_1429d00d0

// @f4 0x142b6bc60
// `dynamic atexit destructor for 'registerBGSMusicSilenceTrack''
namespace f4m_142b6bc70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c90cc8;
extern void* registerBGSMusicSilenceTrack_f;

void destroy_registerBGSMusicSilenceTrack_2()
{
    registerBGSMusicSilenceTrack_f = &DAT_142c90cc8;
}
}   // namespace f4m_142b6bc70
