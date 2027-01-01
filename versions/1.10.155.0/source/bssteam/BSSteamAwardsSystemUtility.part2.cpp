#include "f4_common.h"
#include <windows.h>

// @f4 0x141482070
// BSSteamAwardsSystemUtility::BSSteamAwardsSystemUtility   bssteamawardssystemutility.cpp:23
namespace f4m_141482080 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSAwardsSystemUtility_ctor(ConstructedObject* object);

extern const char DAT_142db63a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSSteamAwardsSystemUtility_ctor(ConstructedObject* object)
{
    BSAwardsSystemUtility_ctor(object);
    object->vtable = &DAT_142db63a8;
    return object;
}
}   // namespace f4m_141482080

// @f4 0x1414820a0
// BSSteamAwardsSystemUtility::DoInitialize   bssteamawardssystemutility.cpp:30
namespace f4m_1414820b0 {
class BSSteamAwardsSystemUtility;

void BSSteamAwardsSystemUtility_DoInitialize(BSSteamAwardsSystemUtility*)
{
}
}   // namespace f4m_1414820b0

// @f4 0x1414820b0
// BSSteamAwardsSystemUtility::DoClearAward   bssteamawardssystemutility.cpp:45
namespace f4m_1414820c0 {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

// Steam's statistics and achievements interface.  src: Steamworks SDK (public header; order of the functions used)
class ISteamUserStats {
public:
    virtual bool RequestCurrentStats() = 0;
    virtual bool GetStat(const char* name, int32_t* data) = 0;
    virtual bool GetStat(const char* name, float* data) = 0;
    virtual bool SetStat(const char* name, int32_t data) = 0;
    virtual bool SetStat(const char* name, float data) = 0;
    virtual bool UpdateAvgRateStat(const char* name, float countThisSession, double sessionLength) = 0;
    virtual bool GetAchievement(const char* name, bool* achieved) = 0;
    virtual bool SetAchievement(const char* name) = 0;
    virtual bool ClearAchievement(const char* name) = 0;
    virtual bool GetAchievementAndUnlockTime(const char* name, bool* achieved, uint32_t* unlockTime) = 0;
    virtual bool StoreStats() = 0;
};

extern "C" __declspec(dllimport) ISteamUserStats* __cdecl SteamUserStats();

// The Steam side of the awards system.  src: RTTI (the class owning this virtual function)
class BSSteamAwardsSystemUtility {
public:
    void BSSteamAwardsSystemUtility_DoClearAward(uint32_t award);
};

// Clears the Steam achievement that belongs to the award number and, when that worked, stores the change.
void BSSteamAwardsSystemUtility::BSSteamAwardsSystemUtility_DoClearAward(uint32_t award)
{
    if (SteamUserStats()) {
        char name[32];
        FormatTextBuffer(name, sizeof(name), "NEW_ACHIEVEMENT_%d_0", award);
        if (SteamUserStats()->ClearAchievement(name)) {
            SteamUserStats()->StoreStats();
        }
    }
}
}   // namespace f4m_1414820c0

// @f4 0x141482110
// BSSteamAwardsSystemUtility::DoDestroy   bssteamawardssystemutility.cpp:38
namespace f4m_141482120 {
class BSSteamAwardsSystemUtility;

void BSSteamAwardsSystemUtility_DoDestroy(BSSteamAwardsSystemUtility*)
{
}
}   // namespace f4m_141482120

// @f4 0x141482120
// BSSteamAwardsSystemUtility::DoUnlockAward   bssteamawardssystemutility.cpp:70
namespace f4m_141482130 {
struct SteamUserStatsInterface_141482130 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38(const char* name);
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
};

typedef SteamUserStatsInterface_141482130* (__cdecl* SteamUserStatsFn_141482130)();

extern SteamUserStatsFn_141482130 imp_SteamUserStats;

int BSsprintf(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142db63e0[];

void BSSteamAwardsSystemUtility_DoUnlockAward(int unused, int achievementIndex)
{
    char name[0x20];

    if (imp_SteamUserStats() != 0) {
        BSsprintf(name, 0x20, DAT_142db63e0, achievementIndex);
        SteamUserStatsInterface_141482130* stats = imp_SteamUserStats();
        if (stats->unk38(name)) {
            imp_SteamUserStats()->unk50();
        }
    }
}
}   // namespace f4m_141482130

// @f4 0x141482180
// BSSteamAwardsSystemUtility::DoGetUltimateAwardEarned   bssteamawardssystemutility.cpp:94
namespace f4m_141482190 {
class BSSteamAwardsSystemUtility;

bool BSSteamAwardsSystemUtility_DoGetUltimateAwardEarned(const BSSteamAwardsSystemUtility*)
{
    return false;
}
}   // namespace f4m_141482190

// @f4 0x141482190
// BSSteamAwardsSystemUtility::`scalar deleting destructor'
namespace f4m_1414821a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAwardsSystemUtility_dtor(void*, int);

void* BSSteamAwardsSystemUtility_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSAwardsSystemUtility_dtor(apArg1, apArg2);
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
}   // namespace f4m_1414821a0
