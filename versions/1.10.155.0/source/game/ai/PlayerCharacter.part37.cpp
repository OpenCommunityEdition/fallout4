#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <windows.h>
#include <time.h>
#include <float.h>
#include <type_traits>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "AIProcess.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <string.h>
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <stddef.h>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x140ebad90
// PlayerCharacter::UpdateLastKnownGoodNavmeshPosition   playercharacter.cpp:4043
namespace f4m_140ebada0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() {}
    virtual void DeleteThis() {}

    void IncRefCount()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }

    volatile long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0)
        : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiPoint3A
{
public:
    NiPoint3A& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
    float pad;
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 kLocation;
    uint8_t pad0C[0x1C];
    uint16_t usTriangleIndex;
    uint8_t pad2A[0x6];
};

class Actor;

class AIProcess
{
public:
    bool GetCachedPathingLocation(const Actor& arActor, BSPathingLocation& arLocation);
};

class Actor
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject refCountObj;
    uint8_t pad30[0x2D0];
    AIProcess* currentProcess;
    uint8_t pad308[0x408];
    NiPoint3A LastKnownGoodNavmeshPosition;

    void IncRefCount()
    {
        refCountObj.IncRefCount();
    }

    void DecRefCount()
    {
        refCountObj.DecRefCount();
    }

    bool GetMount(NiPointer<Actor>& arMount) const;
};

class PlayerCharacter : public Actor
{
public:
    void UpdateLastKnownGoodNavmeshPosition();
};

// src: PC_PDB_2019 0x140ebada0
void PlayerCharacter::UpdateLastKnownGoodNavmeshPosition()
{
    NiPointer<Actor> spactorToMove;
    if (!GetMount(spactorToMove))
    {
        spactorToMove = this;
    }

    BSPathingLocation pathingLoc;
    currentProcess->GetCachedPathingLocation(*this, pathingLoc);
    if (pathingLoc.usTriangleIndex != 0xFFFF)
    {
        LastKnownGoodNavmeshPosition = pathingLoc.kLocation;
    }
}
}   // namespace f4m_140ebada0

// @f4 0x142aa9e10
// `dynamic initializer for 'bAllowFlyMountedLiveFastTravel''   playercharacter.cpp:381
namespace f4m_142aa9e20 {
// src: PC_PDB_2019 0x142aa9e20: bAllowFlyMountedLiveFastTravel. One definition, two functions: its dynamic initializer 0x142aa9e20 and its atexit
// destructor 0x142be03c0.
SettingT<INISettingCollection> bAllowFlyMountedLiveFastTravel("bAllowFlyMountedLiveFastTravel:GamePlay", true);
}   // namespace f4m_142aa9e20

// @f4 0x142aa9e70
// `dynamic initializer for 'bAllowHavokGrabTheLiving''   playercharacter.cpp:345
namespace f4m_142aa9e80 {
// src: PC_PDB_2019 0x142aa9e80: bAllowHavokGrabTheLiving. One definition, two functions: its dynamic initializer 0x142aa9e80 and its atexit
// destructor 0x142be0400.
SettingT<INISettingCollection> bAllowHavokGrabTheLiving("bAllowHavokGrabTheLiving:GamePlay", false);
}   // namespace f4m_142aa9e80

// @f4 0x142aa9ed0
// `dynamic initializer for 'bDampenFirstPlayerControlsSC''   playercharacter.cpp:611
namespace f4m_142aa9ee0 {
// src: PC_PDB_2019 0x142aa9ee0: bDampenFirstPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9ee0 and its atexit
// destructor 0x142be0440.
SettingT<INISettingCollection> bDampenFirstPlayerControlsSC("bDampenFirstPlayerControls:Controls", true);
}   // namespace f4m_142aa9ee0

// @f4 0x142aa9f30
// `dynamic initializer for 'bDampenThirdPlayerControlsSC''   playercharacter.cpp:610
namespace f4m_142aa9f40 {
// src: PC_PDB_2019 0x142aa9f40: bDampenThirdPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9f40 and its atexit
// destructor 0x142be0480.
SettingT<INISettingCollection> bDampenThirdPlayerControlsSC("bDampenThirdPlayerControls:Controls", true);
}   // namespace f4m_142aa9f40

// @f4 0x142aa9ff0
// `dynamic initializer for 'bDialogueCameraEnable''   playercharacter.cpp:11696
namespace f4m_142aaa000 {
// src: PC_PDB_2019 0x142aaa000: bDialogueCameraEnable. One definition, two functions: its dynamic initializer 0x142aaa000 and its atexit
// destructor 0x142be0500.
SettingT<INIPrefSettingCollection> bDialogueCameraEnable("bDialogueCameraEnable:Interface", true);
}   // namespace f4m_142aaa000

// @f4 0x142aaa050
// `dynamic initializer for 'bDisablePlayerCollision''   playercharacter.cpp:486
namespace f4m_142aaa060 {
// src: PC_PDB_2019 0x142aaa060: bDisablePlayerCollision. One definition, two functions: its dynamic initializer 0x142aaa060 and its atexit
// destructor 0x142be0540.
SettingT<INISettingCollection> bDisablePlayerCollision("bDisablePlayerCollision:HAVOK", false);
}   // namespace f4m_142aaa060

// @f4 0x142aaa0b0
// `dynamic initializer for 'bDisplayAutoLockpickHackingOdds''   playercharacter.cpp:379
namespace f4m_142aaa0c0 {
// src: PC_PDB_2019 0x142aaa0c0: bDisplayAutoLockpickHackingOdds. One definition, two functions: its dynamic initializer 0x142aaa0c0 and its atexit
// destructor 0x142be0580.
SettingT<INISettingCollection> bDisplayAutoLockpickHackingOdds("bDisplayAutoLockpickHackingOdds:Debug", true);
}   // namespace f4m_142aaa0c0

// @f4 0x142aaa110
// `dynamic initializer for 'bEnableBorderRegion''   playercharacter.cpp:487
namespace f4m_142aaa120 {
// src: PC_PDB_2019 0x142aaa120: bEnableBorderRegion. One definition, two functions: its dynamic initializer 0x142aaa120 and its atexit
// destructor 0x142be05c0.
SettingT<INISettingCollection> bEnableBorderRegion("bBorderRegionsEnabled:General", true);
}   // namespace f4m_142aaa120

// @f4 0x142aaa170
// `dynamic initializer for 'bEssentialTakeNoDamage''   playercharacter.cpp:344
namespace f4m_142aaa180 {
// src: PC_PDB_2019 0x142aaa180: bEssentialTakeNoDamage. One definition, two functions: its dynamic initializer 0x142aaa180 and its atexit
// destructor 0x142be0600.
SettingT<INISettingCollection> bEssentialTakeNoDamage("bEssentialTakeNoDamage:GamePlay", true);
}   // namespace f4m_142aaa180

// @f4 0x142aaa1d0
// `dynamic initializer for 'bHealthBarShowing''   playercharacter.cpp:343
namespace f4m_142aaa1e0 {
// src: PC_PDB_2019 0x142aaa1e0: bHealthBarShowing. One definition, two functions: its dynamic initializer 0x142aaa1e0 and its atexit
// destructor 0x142be0640.
SettingT<INISettingCollection> bHealthBarShowing("bHealthBarShowing:GamePlay", false);
}   // namespace f4m_142aaa1e0

// @f4 0x142aaa230
// `dynamic initializer for 'bInstantLevelUp''   playercharacter.cpp:342
namespace f4m_142aaa240 {
// src: PC_PDB_2019 0x142aaa240: bInstantLevelUp. One definition, two functions: its dynamic initializer 0x142aaa240 and its atexit
// destructor 0x142be0680.
SettingT<INISettingCollection> bInstantLevelUp("bInstantLevelUp:GamePlay", false);
}   // namespace f4m_142aaa240

// @f4 0x142aaa2f0
// `dynamic initializer for 'bPipboyEffectColorOnLight''   playercharacter.cpp:15930
namespace f4m_142aaa300 {
// src: PC_PDB_2019 0x142aaa300: bPipboyEffectColorOnLight. One definition, two functions: its dynamic initializer 0x142aaa300 and its atexit
// destructor 0x142be0700.
SettingT<INISettingCollection> bPipboyEffectColorOnLight("bPipboyEffectColorOnLight:Pipboy", true);
}   // namespace f4m_142aaa300

// @f4 0x142aaa410
// `dynamic initializer for 'bPlayerGraphFeedback''   playercharacter.cpp:488
namespace f4m_142aaa420 {
// src: PC_PDB_2019 0x142aaa420: bPlayerGraphFeedback. One definition, two functions: its dynamic initializer 0x142aaa420 and its atexit
// destructor 0x142be07c0.
SettingT<INISettingCollection> bPlayerGraphFeedback("bPlayerGraphFeedback:Controls", false);
}   // namespace f4m_142aaa420

// @f4 0x142aaa470
// `dynamic initializer for 'bPreloadLinkedAreas''   playercharacter.cpp:352
namespace f4m_142aaa480 {
// src: PC_PDB_2019 0x142aaa480: bPreloadLinkedAreas. One definition, two functions: its dynamic initializer 0x142aaa480 and its atexit
// destructor 0x142be0800.
SettingT<INISettingCollection> bPreloadLinkedAreas("bPreloadLinkedAreas:General", false);
}   // namespace f4m_142aaa480

// @f4 0x142aaa4d0
// `dynamic initializer for 'bStroud''   playercharacter.cpp:385
namespace f4m_142aaa4e0 {
// src: PC_PDB_2019 0x142aaa4e0: bStroud. One definition, two functions: its dynamic initializer 0x142aaa4e0 and its atexit
// destructor 0x142be0840.
SettingT<INISettingCollection> bStroud("bStroud:Gameplay", true);
}   // namespace f4m_142aaa4e0

// @f4 0x142aaa530
// `dynamic initializer for 'bTrackProgress''   playercharacter.cpp:358
namespace f4m_142aaa540 {
// src: PC_PDB_2019 0x142aaa540: bTrackProgress. One definition, two functions: its dynamic initializer 0x142aaa540 and its atexit
// destructor 0x142be0880.
SettingT<INISettingCollection> bTrackProgress("bTrackProgress:GamePlay", false);
}   // namespace f4m_142aaa540

// @f4 0x142aaa590
// `dynamic initializer for 'bUseCyclicControlInFirstPersonSC''   playercharacter.cpp:619
namespace f4m_142aaa5a0 {
// src: PC_PDB_2019 0x142aaa5a0: bUseCyclicControlInFirstPersonSC. One definition, two functions: its dynamic initializer 0x142aaa5a0 and its atexit
// destructor 0x142be08c0.
SettingT<INISettingCollection> bUseCyclicControlInFirstPersonSC("bUseCyclicControlInFirstPerson:Controls", false);
}   // namespace f4m_142aaa5a0

// @f4 0x142aaa5f0
// `dynamic initializer for 'bValidateTravelCommand''   playercharacter.cpp:14890
namespace f4m_142aaa600 {
// src: PC_PDB_2019 0x142aaa600: bValidateTravelCommand. One definition, two functions: its dynamic initializer 0x142aaa600 and its atexit
// destructor 0x142be0900.
SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
}   // namespace f4m_142aaa600

// @f4 0x142aaae20
// `dynamic initializer for 'fPipboyEffectColorSaturationOnLight''   playercharacter.cpp:15931
namespace f4m_142aaae30 {
// src: PC_PDB_2019 0x142aaae30: fPipboyEffectColorSaturationOnLight. One definition, two functions: its dynamic initializer 0x142aaae30 and its atexit
// destructor 0x142be3120.
SettingT<INISettingCollection> fPipboyEffectColorSaturationOnLight("fPipboyEffectColorSaturationOnLight:Pipboy", 0.39f);
}   // namespace f4m_142aaae30

// @f4 0x142aab6e0
// `dynamic initializer for 'fPlayerVelocitySampleTime''   playercharacter.cpp:365
namespace f4m_142aab6f0 {
// src: PC_PDB_2019 0x142aab6f0: fPlayerVelocitySampleTime. One definition, two functions: its dynamic initializer 0x142aab6f0 and its atexit
// destructor 0x142be3620.
SettingT<GameSettingCollection> fPlayerVelocitySampleTime("fPlayerVelocitySampleTime", 1.0f);
}   // namespace f4m_142aab6f0

// @f4 0x142aaba40
// `dynamic initializer for 'iDifficultySetting_G''   playercharacter.cpp:360
namespace f4m_142aaba50 {
// src: PC_PDB_2019 0x142aaba50: iDifficultySetting_G. One definition, two functions: its dynamic initializer 0x142aaba50 and its atexit
// destructor 0x142be3840.
SettingT<INIPrefSettingCollection> iDifficultySetting_G("iDifficulty:GamePlay", 2);
}   // namespace f4m_142aaba50

// @f4 0x142aabaa0
// `dynamic initializer for 'iMaxQuestObjectives''   playercharacter.cpp:506
namespace f4m_142aabab0 {
// src: PC_PDB_2019 0x142aabab0: iMaxQuestObjectives. One definition, two functions: its dynamic initializer 0x142aabab0 and its atexit
// destructor 0x142be3880.
SettingT<INISettingCollection> iMaxQuestObjectives("iMaxQuestObjectives", 3000);
}   // namespace f4m_142aabab0

// @f4 0x142aabb00
// `dynamic initializer for 'iPlayerCharacterImagespaceModifierAnimCount''   playercharacter.cpp:363
namespace f4m_142aabb10 {
// src: PC_PDB_2019 0x142aabb10: iPlayerCharacterImagespaceModifierAnimCount. One definition, two functions: its dynamic initializer 0x142aabb10 and its atexit
// destructor 0x142be38c0.
SettingT<INISettingCollection> iPlayerCharacterImagespaceModifierAnimCount("iPlayerCharacterImagespaceModifierAnimCount:Animation", 2);
}   // namespace f4m_142aabb10

// @f4 0x142aabb60
// `dynamic initializer for 'iTerminalLockoutTime''   playercharacter.cpp:16617
namespace f4m_142aabb70 {
// src: PC_PDB_2019 0x142aabb70: iTerminalLockoutTime. One definition, two functions: its dynamic initializer 0x142aabb70 and its atexit
// destructor 0x142be3900.
SettingT<INISettingCollection> iTerminalLockoutTime("iTerminalLockoutTime:Gameplay", 10);
}   // namespace f4m_142aabb70

// @f4 0x142aabbc0
// `dynamic initializer for 'sTrackProgressPath''   playercharacter.cpp:361
namespace f4m_142aabbd0 {
// src: PC_PDB_2019 0x142aabbd0: sTrackProgressPath. One definition, two functions: its dynamic initializer 0x142aabbd0 and its atexit
// destructor 0x142be3940.
SettingT<INISettingCollection> sTrackProgressPath("sTrackProgressPath:GamePlay", "\\\\bgs\\Fallout\\LevelData\\");
}   // namespace f4m_142aabbd0

// @f4 0x142aabc70
// `dynamic initializer for 'strPipboyScreenGlowEffect''   playercharacter.cpp:369
namespace f4m_142aabc80 {
// src: PC_PDB_2019 0x142aabc80: strPipboyScreenGlowEffect. One definition, two functions: its dynamic initializer 0x142aabc80 and its atexit
// destructor 0x142be39f0.
SettingT<INISettingCollection> strPipboyScreenGlowEffect("strPipboyScreenGlowEffect:GamePlay", "ScreenGlowEffect01");
}   // namespace f4m_142aabc80

// @f4 0x142be03b0
// `dynamic atexit destructor for 'bAllowFlyMountedLiveFastTravel''
namespace f4m_142be03c0 {
// src: PC_PDB_2019 0x142aa9e20: bAllowFlyMountedLiveFastTravel. One definition, two functions: its dynamic initializer 0x142aa9e20 and its atexit
// destructor 0x142be03c0.
SettingT<INISettingCollection> bAllowFlyMountedLiveFastTravel("bAllowFlyMountedLiveFastTravel:GamePlay", true);
}   // namespace f4m_142be03c0

// @f4 0x142be03f0
// `dynamic atexit destructor for 'bAllowHavokGrabTheLiving''
namespace f4m_142be0400 {
// src: PC_PDB_2019 0x142aa9e80: bAllowHavokGrabTheLiving. One definition, two functions: its dynamic initializer 0x142aa9e80 and its atexit
// destructor 0x142be0400.
SettingT<INISettingCollection> bAllowHavokGrabTheLiving("bAllowHavokGrabTheLiving:GamePlay", false);
}   // namespace f4m_142be0400

// @f4 0x142be0430
// `dynamic atexit destructor for 'bDampenFirstPlayerControlsSC''
namespace f4m_142be0440 {
// src: PC_PDB_2019 0x142aa9ee0: bDampenFirstPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9ee0 and its atexit
// destructor 0x142be0440.
SettingT<INISettingCollection> bDampenFirstPlayerControlsSC("bDampenFirstPlayerControls:Controls", true);
}   // namespace f4m_142be0440

// @f4 0x142be0470
// `dynamic atexit destructor for 'bDampenThirdPlayerControlsSC''
namespace f4m_142be0480 {
// src: PC_PDB_2019 0x142aa9f40: bDampenThirdPlayerControlsSC. One definition, two functions: its dynamic initializer 0x142aa9f40 and its atexit
// destructor 0x142be0480.
SettingT<INISettingCollection> bDampenThirdPlayerControlsSC("bDampenThirdPlayerControls:Controls", true);
}   // namespace f4m_142be0480

// @f4 0x142be04f0
// `dynamic atexit destructor for 'bDialogueCameraEnable''
namespace f4m_142be0500 {
// src: PC_PDB_2019 0x142aaa000: bDialogueCameraEnable. One definition, two functions: its dynamic initializer 0x142aaa000 and its atexit
// destructor 0x142be0500.
SettingT<INIPrefSettingCollection> bDialogueCameraEnable("bDialogueCameraEnable:Interface", true);
}   // namespace f4m_142be0500

// @f4 0x142be0530
// `dynamic atexit destructor for 'bDisablePlayerCollision''
namespace f4m_142be0540 {
// src: PC_PDB_2019 0x142aaa060: bDisablePlayerCollision. One definition, two functions: its dynamic initializer 0x142aaa060 and its atexit
// destructor 0x142be0540.
SettingT<INISettingCollection> bDisablePlayerCollision("bDisablePlayerCollision:HAVOK", false);
}   // namespace f4m_142be0540

// @f4 0x142be0570
// `dynamic atexit destructor for 'bDisplayAutoLockpickHackingOdds''
namespace f4m_142be0580 {
// src: PC_PDB_2019 0x142aaa0c0: bDisplayAutoLockpickHackingOdds. One definition, two functions: its dynamic initializer 0x142aaa0c0 and its atexit
// destructor 0x142be0580.
SettingT<INISettingCollection> bDisplayAutoLockpickHackingOdds("bDisplayAutoLockpickHackingOdds:Debug", true);
}   // namespace f4m_142be0580

// @f4 0x142be05b0
// `dynamic atexit destructor for 'bEnableBorderRegion''
namespace f4m_142be05c0 {
// src: PC_PDB_2019 0x142aaa120: bEnableBorderRegion. One definition, two functions: its dynamic initializer 0x142aaa120 and its atexit
// destructor 0x142be05c0.
SettingT<INISettingCollection> bEnableBorderRegion("bBorderRegionsEnabled:General", true);
}   // namespace f4m_142be05c0

// @f4 0x142be05f0
// `dynamic atexit destructor for 'bEssentialTakeNoDamage''
namespace f4m_142be0600 {
// src: PC_PDB_2019 0x142aaa180: bEssentialTakeNoDamage. One definition, two functions: its dynamic initializer 0x142aaa180 and its atexit
// destructor 0x142be0600.
SettingT<INISettingCollection> bEssentialTakeNoDamage("bEssentialTakeNoDamage:GamePlay", true);
}   // namespace f4m_142be0600

// @f4 0x142be0630
// `dynamic atexit destructor for 'bHealthBarShowing''
namespace f4m_142be0640 {
// src: PC_PDB_2019 0x142aaa1e0: bHealthBarShowing. One definition, two functions: its dynamic initializer 0x142aaa1e0 and its atexit
// destructor 0x142be0640.
SettingT<INISettingCollection> bHealthBarShowing("bHealthBarShowing:GamePlay", false);
}   // namespace f4m_142be0640

// @f4 0x142be0670
// `dynamic atexit destructor for 'bInstantLevelUp''
namespace f4m_142be0680 {
// src: PC_PDB_2019 0x142aaa240: bInstantLevelUp. One definition, two functions: its dynamic initializer 0x142aaa240 and its atexit
// destructor 0x142be0680.
SettingT<INISettingCollection> bInstantLevelUp("bInstantLevelUp:GamePlay", false);
}   // namespace f4m_142be0680

// @f4 0x142be06f0
// `dynamic atexit destructor for 'bPipboyEffectColorOnLight''
namespace f4m_142be0700 {
// src: PC_PDB_2019 0x142aaa300: bPipboyEffectColorOnLight. One definition, two functions: its dynamic initializer 0x142aaa300 and its atexit
// destructor 0x142be0700.
SettingT<INISettingCollection> bPipboyEffectColorOnLight("bPipboyEffectColorOnLight:Pipboy", true);
}   // namespace f4m_142be0700

// @f4 0x142be07b0
// `dynamic atexit destructor for 'bPlayerGraphFeedback''
namespace f4m_142be07c0 {
// src: PC_PDB_2019 0x142aaa420: bPlayerGraphFeedback. One definition, two functions: its dynamic initializer 0x142aaa420 and its atexit
// destructor 0x142be07c0.
SettingT<INISettingCollection> bPlayerGraphFeedback("bPlayerGraphFeedback:Controls", false);
}   // namespace f4m_142be07c0

// @f4 0x142be07f0
// `dynamic atexit destructor for 'bPreloadLinkedAreas''
namespace f4m_142be0800 {
// src: PC_PDB_2019 0x142aaa480: bPreloadLinkedAreas. One definition, two functions: its dynamic initializer 0x142aaa480 and its atexit
// destructor 0x142be0800.
SettingT<INISettingCollection> bPreloadLinkedAreas("bPreloadLinkedAreas:General", false);
}   // namespace f4m_142be0800

// @f4 0x142be0830
// `dynamic atexit destructor for 'bStroud''
namespace f4m_142be0840 {
// src: PC_PDB_2019 0x142aaa4e0: bStroud. One definition, two functions: its dynamic initializer 0x142aaa4e0 and its atexit
// destructor 0x142be0840.
SettingT<INISettingCollection> bStroud("bStroud:Gameplay", true);
}   // namespace f4m_142be0840

// @f4 0x142be0870
// `dynamic atexit destructor for 'bTrackProgress''
namespace f4m_142be0880 {
// src: PC_PDB_2019 0x142aaa540: bTrackProgress. One definition, two functions: its dynamic initializer 0x142aaa540 and its atexit
// destructor 0x142be0880.
SettingT<INISettingCollection> bTrackProgress("bTrackProgress:GamePlay", false);
}   // namespace f4m_142be0880

// @f4 0x142be08b0
// `dynamic atexit destructor for 'bUseCyclicControlInFirstPersonSC''
namespace f4m_142be08c0 {
// src: PC_PDB_2019 0x142aaa5a0: bUseCyclicControlInFirstPersonSC. One definition, two functions: its dynamic initializer 0x142aaa5a0 and its atexit
// destructor 0x142be08c0.
SettingT<INISettingCollection> bUseCyclicControlInFirstPersonSC("bUseCyclicControlInFirstPerson:Controls", false);
}   // namespace f4m_142be08c0

// @f4 0x142be08f0
// `dynamic atexit destructor for 'bValidateTravelCommand''
namespace f4m_142be0900 {
// src: PC_PDB_2019 0x142aaa600: bValidateTravelCommand. One definition, two functions: its dynamic initializer 0x142aaa600 and its atexit
// destructor 0x142be0900.
SettingT<INISettingCollection> bValidateTravelCommand("bValidateTravelCommand:Pathing", true);
}   // namespace f4m_142be0900

// @f4 0x142be2cd0
// `dynamic atexit destructor for 'fDialogueCameraCollisionCheckDist''
namespace f4m_142be2ce0 {
// src: PC_PDB_2019 0x142aaa680: fDialogueCameraCollisionCheckDist. One definition, two functions: its dynamic initializer 0x142aaa680 and its atexit
// destructor 0x142be2ce0.
SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist("fDialogueCameraCollisionCheckDist:Interface", 128.0f);
}   // namespace f4m_142be2ce0

// @f4 0x142be2d10
// `dynamic atexit destructor for 'fDialogueCameraResumeTime''
namespace f4m_142be2d20 {
// src: PC_PDB_2019 0x142aaa6f0: fDialogueCameraResumeTime. One definition, two functions: its dynamic initializer 0x142aaa6f0 and its atexit
// destructor 0x142be2d20.
SettingT<INISettingCollection> fDialogueCameraResumeTime("fDialogueCameraResumeTime:Dialogue", 1.0f);
}   // namespace f4m_142be2d20

// @f4 0x142be2d50
// `dynamic atexit destructor for 'fDialogueRotationPitchOffset''
namespace f4m_142be2d60 {
// src: PC_PDB_2019 0x142aaa760: fDialogueRotationPitchOffset. One definition, two functions: its dynamic initializer 0x142aaa760 and its atexit
// destructor 0x142be2d60.
SettingT<INISettingCollection> fDialogueRotationPitchOffset("fDialogueRotationPitchOffset:Dialogue", 0.2f);
}   // namespace f4m_142be2d60

// @f4 0x142be2d90
// `dynamic atexit destructor for 'fDialogueRotationPitchOffsetFurniture''
namespace f4m_142be2da0 {
// src: PC_PDB_2019 0x142aaa7d0: fDialogueRotationPitchOffsetFurniture. One definition, two functions: its dynamic initializer 0x142aaa7d0 and its atexit
// destructor 0x142be2da0.
SettingT<INISettingCollection> fDialogueRotationPitchOffsetFurniture("fDialogueRotationPitchOffsetFurniture:Dialogue", 0.2f);
}   // namespace f4m_142be2da0

// @f4 0x142be2dd0
// `dynamic atexit destructor for 'fDialogueRotationSecs''
namespace f4m_142be2de0 {
// src: PC_PDB_2019 0x142aaa840: fDialogueRotationSecs. One definition, two functions: its dynamic initializer 0x142aaa840 and its atexit
// destructor 0x142be2de0.
SettingT<INISettingCollection> fDialogueRotationSecs("fDialogueRotationSecs:Dialogue", 1.85f);
}   // namespace f4m_142be2de0

// @f4 0x142be2e10
// `dynamic atexit destructor for 'fEncumberedReminderTimer''
namespace f4m_142be2e20 {
// src: PC_PDB_2019 0x142aaa8b0: fEncumberedReminderTimer. One definition, two functions: its dynamic initializer 0x142aaa8b0 and its atexit
// destructor 0x142be2e20.
SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);
}   // namespace f4m_142be2e20

// @f4 0x142be2e90
// `dynamic atexit destructor for 'fHorseClampAngle''
namespace f4m_142be2ea0 {
// src: PC_PDB_2019 0x142aaa990: fHorseClampAngle. One definition, two functions: its dynamic initializer 0x142aaa990 and its atexit
// destructor 0x142be2ea0.
SettingT<INISettingCollection> fHorseClampAngle("fHorseClampAngle:Controls", 10.0f);
}   // namespace f4m_142be2ea0

// @f4 0x142be2ed0
// `dynamic atexit destructor for 'fIronSightsFOVRotateMult''
namespace f4m_142be2ee0 {
// src: PC_PDB_2019 0x142aaaa00: fIronSightsFOVRotateMult. One definition, two functions: its dynamic initializer 0x142aaaa00 and its atexit
// destructor 0x142be2ee0.
SettingT<INISettingCollection> fIronSightsFOVRotateMult("fIronSightsFOVRotateMult", 1.0f);
}   // namespace f4m_142be2ee0

// @f4 0x142be2f10
// `dynamic atexit destructor for 'fIronSightsPitchSpeedRatio''
namespace f4m_142be2f20 {
// src: PC_PDB_2019 0x142aaaa70: fIronSightsPitchSpeedRatio. One definition, two functions: its dynamic initializer 0x142aaaa70 and its atexit
// destructor 0x142be2f20.
SettingT<INISettingCollection> fIronSightsPitchSpeedRatio("fIronSightsPitchSpeedRatio:Controls", 0.8f);
}   // namespace f4m_142be2f20

// @f4 0x142be3010
// `dynamic atexit destructor for 'fMapMarkerUpdateTime''
namespace f4m_142be3020 {
// src: PC_PDB_2019 0x142aaac30: fMapMarkerUpdateTime. One definition, two functions: its dynamic initializer 0x142aaac30 and its atexit
// destructor 0x142be3020.
SettingT<INISettingCollection> fMapMarkerUpdateTime("fMapMarkerUpdateTime:GamePlay", 0.05f);
}   // namespace f4m_142be3020

// @f4 0x142be30d0
// `dynamic atexit destructor for 'fPipboyEffectColorSaturationMesh''
namespace f4m_142be30e0 {
// src: PC_PDB_2019 0x142aaadc0: fPipboyEffectColorSaturationMesh. One definition, two functions: its dynamic initializer 0x142aaadc0 and its atexit
// destructor 0x142be30e0.
SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh("fPipboyEffectColorSaturationMesh:Pipboy", 0.65f);
}   // namespace f4m_142be30e0

// @f4 0x142be3110
// `dynamic atexit destructor for 'fPipboyEffectColorSaturationOnLight''
namespace f4m_142be3120 {
// src: PC_PDB_2019 0x142aaae30: fPipboyEffectColorSaturationOnLight. One definition, two functions: its dynamic initializer 0x142aaae30 and its atexit
// destructor 0x142be3120.
SettingT<INISettingCollection> fPipboyEffectColorSaturationOnLight("fPipboyEffectColorSaturationOnLight:Pipboy", 0.39f);
}   // namespace f4m_142be3120

// @f4 0x142be3150
// `dynamic atexit destructor for 'fPipboyLightShadowDepthBias''
namespace f4m_142be3160 {
// src: PC_PDB_2019 0x142aaaea0: fPipboyLightShadowDepthBias. One definition, two functions: its dynamic initializer 0x142aaaea0 and its atexit
// destructor 0x142be3160.
SettingT<INISettingCollection> fPipboyLightShadowDepthBias("fPipboyLightShadowDepthBias", 8.0f);
}   // namespace f4m_142be3160

// @f4 0x142be3190
// `dynamic atexit destructor for 'fPitchSpeedRatioSC''
namespace f4m_142be31a0 {
// src: PC_PDB_2019 0x142aaaf10: fPitchSpeedRatioSC. One definition, two functions: its dynamic initializer 0x142aaaf10 and its atexit
// destructor 0x142be31a0.
SettingT<INISettingCollection> fPitchSpeedRatioSC("fPitchSpeedRatio:Controls", 0.5625f);
}   // namespace f4m_142be31a0

// @f4 0x142be31d0
// `dynamic atexit destructor for 'fPlayerAutoReloadDelaySec''
namespace f4m_142be31e0 {
// src: PC_PDB_2019 0x142aaaf80: fPlayerAutoReloadDelaySec. One definition, two functions: its dynamic initializer 0x142aaaf80 and its atexit
// destructor 0x142be31e0.
SettingT<INISettingCollection> fPlayerAutoReloadDelaySec("fPlayerAutoReloadDelaySec:Controls", 0.66f);
}   // namespace f4m_142be31e0

// @f4 0x142be3210
// `dynamic atexit destructor for 'fPlayerCharacterDrawSheatheTimeoutG''
namespace f4m_142be3220 {
// src: PC_PDB_2019 0x142aaaff0: fPlayerCharacterDrawSheatheTimeoutG. One definition, two functions: its dynamic initializer 0x142aaaff0 and its atexit
// destructor 0x142be3220.
SettingT<INISettingCollection> fPlayerCharacterDrawSheatheTimeoutG("fPlayerCharacterDrawSheatheTimeout:Animation", 3.0f);
}   // namespace f4m_142be3220

// @f4 0x142be3590
// `dynamic atexit destructor for 'fPlayerVelocityCacheTime''
namespace f4m_142be35a0 {
// src: PC_PDB_2019 0x142aab610: fPlayerVelocityCacheTime. One definition, two functions: its dynamic initializer 0x142aab610 and its atexit
// destructor 0x142be35a0.
SettingT<GameSettingCollection> fPlayerVelocityCacheTime("fPlayerVelocityCacheTime", 0.05f);
}   // namespace f4m_142be35a0

// @f4 0x142be35d0
// `dynamic atexit destructor for 'fPlayerVelocitySampleInterval''
namespace f4m_142be35e0 {
// src: PC_PDB_2019 0x142aab680: fPlayerVelocitySampleInterval. One definition, two functions: its dynamic initializer 0x142aab680 and its atexit
// destructor 0x142be35e0.
SettingT<GameSettingCollection> fPlayerVelocitySampleInterval("fPlayerVelocitySampleInterval", 0.05f);
}   // namespace f4m_142be35e0

// @f4 0x142be3610
// `dynamic atexit destructor for 'fPlayerVelocitySampleTime''
namespace f4m_142be3620 {
// src: PC_PDB_2019 0x142aab6f0: fPlayerVelocitySampleTime. One definition, two functions: its dynamic initializer 0x142aab6f0 and its atexit
// destructor 0x142be3620.
SettingT<GameSettingCollection> fPlayerVelocitySampleTime("fPlayerVelocitySampleTime", 1.0f);
}   // namespace f4m_142be3620

// @f4 0x142be3650
// `dynamic atexit destructor for 'fSecondsToBlendOut1stPersonRotationOffset''
namespace f4m_142be3660 {
// src: PC_PDB_2019 0x142aab760: fSecondsToBlendOut1stPersonRotationOffset. One definition, two functions: its dynamic initializer 0x142aab760 and its atexit
// destructor 0x142be3660.
SettingT<INISettingCollection> fSecondsToBlendOut1stPersonRotationOffset("fSecondsToBlendOut1stPersonRotationOffset", 0.6f);
}   // namespace f4m_142be3660

// @f4 0x142be3690
// `dynamic atexit destructor for 'fSprintStopDirectionThresholdDegrees_G''
namespace f4m_142be36a0 {
// src: PC_PDB_2019 0x142aab810: fSprintStopDirectionThresholdDegrees_G. One definition, two functions: its dynamic initializer 0x142aab810 and its atexit
// destructor 0x142be36a0.
SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G("fSprintStopDirectionThresholdDegrees:Controls", 33.0f);
}   // namespace f4m_142be36a0

// @f4 0x142be36d0
// `dynamic atexit destructor for 'fSprintStopSpeedPercentageThreshold_G''
namespace f4m_142be36e0 {
// src: PC_PDB_2019 0x142aab880: fSprintStopSpeedPercentageThreshold_G. One definition, two functions: its dynamic initializer 0x142aab880 and its atexit
// destructor 0x142be36e0.
SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G("fSprintStopSpeedPercentageThreshold:Controls", 0.5f);
}   // namespace f4m_142be36e0

// @f4 0x142be3710
// `dynamic atexit destructor for 'fTeleportPreloadDistance''
namespace f4m_142be3720 {
// src: PC_PDB_2019 0x142aab8f0: fTeleportPreloadDistance. One definition, two functions: its dynamic initializer 0x142aab8f0 and its atexit
// destructor 0x142be3720.
SettingT<INISettingCollection> fTeleportPreloadDistance("fTeleportPreloadDistance:General", 4096.0f);
}   // namespace f4m_142be3720

// @f4 0x142be3750
// `dynamic atexit destructor for 'fTooCloseToBorderDistance''
namespace f4m_142be3760 {
// src: PC_PDB_2019 0x142aab960: fTooCloseToBorderDistance. One definition, two functions: its dynamic initializer 0x142aab960 and its atexit
// destructor 0x142be3760.
SettingT<INISettingCollection> fTooCloseToBorderDistance("fTooCloseToBorderDistance:General", 1024.0f);
}   // namespace f4m_142be3760

// @f4 0x142be3830
// `dynamic atexit destructor for 'iDifficultySetting_G''
namespace f4m_142be3840 {
// src: PC_PDB_2019 0x142aaba50: iDifficultySetting_G. One definition, two functions: its dynamic initializer 0x142aaba50 and its atexit
// destructor 0x142be3840.
SettingT<INIPrefSettingCollection> iDifficultySetting_G("iDifficulty:GamePlay", 2);
}   // namespace f4m_142be3840

// @f4 0x142be3870
// `dynamic atexit destructor for 'iMaxQuestObjectives''
namespace f4m_142be3880 {
// src: PC_PDB_2019 0x142aabab0: iMaxQuestObjectives. One definition, two functions: its dynamic initializer 0x142aabab0 and its atexit
// destructor 0x142be3880.
SettingT<INISettingCollection> iMaxQuestObjectives("iMaxQuestObjectives", 3000);
}   // namespace f4m_142be3880

// @f4 0x142be38b0
// `dynamic atexit destructor for 'iPlayerCharacterImagespaceModifierAnimCount''
namespace f4m_142be38c0 {
// src: PC_PDB_2019 0x142aabb10: iPlayerCharacterImagespaceModifierAnimCount. One definition, two functions: its dynamic initializer 0x142aabb10 and its atexit
// destructor 0x142be38c0.
SettingT<INISettingCollection> iPlayerCharacterImagespaceModifierAnimCount("iPlayerCharacterImagespaceModifierAnimCount:Animation", 2);
}   // namespace f4m_142be38c0

// @f4 0x142be38f0
// `dynamic atexit destructor for 'iTerminalLockoutTime''
namespace f4m_142be3900 {
// src: PC_PDB_2019 0x142aabb70: iTerminalLockoutTime. One definition, two functions: its dynamic initializer 0x142aabb70 and its atexit
// destructor 0x142be3900.
SettingT<INISettingCollection> iTerminalLockoutTime("iTerminalLockoutTime:Gameplay", 10);
}   // namespace f4m_142be3900

// @f4 0x142be3930
// `dynamic atexit destructor for 'sTrackProgressPath''
namespace f4m_142be3940 {
// src: PC_PDB_2019 0x142aabbd0: sTrackProgressPath. One definition, two functions: its dynamic initializer 0x142aabbd0 and its atexit
// destructor 0x142be3940.
SettingT<INISettingCollection> sTrackProgressPath("sTrackProgressPath:GamePlay", "\\\\bgs\\Fallout\\LevelData\\");
}   // namespace f4m_142be3940

// @f4 0x142be39e0
// `dynamic atexit destructor for 'strPipboyScreenGlowEffect''
namespace f4m_142be39f0 {
// src: PC_PDB_2019 0x142aabc80: strPipboyScreenGlowEffect. One definition, two functions: its dynamic initializer 0x142aabc80 and its atexit
// destructor 0x142be39f0.
SettingT<INISettingCollection> strPipboyScreenGlowEffect("strPipboyScreenGlowEffect:GamePlay", "ScreenGlowEffect01");
}   // namespace f4m_142be39f0
