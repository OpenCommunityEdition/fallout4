#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFaceGenAnimationData.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiExtraData.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "Actor.h"
#include "Setting.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include "NiPointer.h"

// @f4 0x142aa8c80
// `dynamic initializer for 'fAimChaseLookingMult''   aiprocess_middlehigh.cpp:191
namespace f4m_142aa8c90 {
// src: PC_PDB_2019 0x142aa8c90: fAimChaseLookingMult. One definition, two functions: its dynamic initializer 0x142aa8c90 and its atexit
// destructor 0x142bdfbd0.
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
}   // namespace f4m_142aa8c90

// @f4 0x142aa8d60
// `dynamic initializer for 'fAimUpDegrees''   aiprocess_middlehigh.cpp:189
namespace f4m_142aa8d70 {
// src: PC_PDB_2019 0x142aa8d70: fAimUpDegrees. One definition, two functions: its dynamic initializer 0x142aa8d70 and its atexit
// destructor 0x142bdfc50.
SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);
}   // namespace f4m_142aa8d70

// @f4 0x142aa8dd0
// `dynamic initializer for 'fApproximateDistanceToWalkSpeedFromStanding''   aiprocess_middlehigh.cpp:195
namespace f4m_142aa8de0 {
// src: PC_PDB_2019 0x142aa8de0: fApproximateDistanceToWalkSpeedFromStanding. One definition, two functions: its dynamic initializer 0x142aa8de0 and its atexit
// destructor 0x142bdfc90.
SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
}   // namespace f4m_142aa8de0

// @f4 0x142aa8e60
// `dynamic initializer for 'fBetaDeferredKillTimer''   aiprocess_middlehigh.cpp:6509
namespace f4m_142aa8e70 {
// src: PC_PDB_2019 0x142aa8e70: fBetaDeferredKillTimer. One definition, two functions: its dynamic initializer 0x142aa8e70 and its atexit
// destructor 0x142bdfcd0.
SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);
}   // namespace f4m_142aa8e70

// @f4 0x142aa8ed0
// `dynamic initializer for 'fFurnitureAnimationStartTimeout''   aiprocess_middlehigh.cpp:196
namespace f4m_142aa8ee0 {
// src: PC_PDB_2019 0x142aa8ee0: fFurnitureAnimationStartTimeout. One definition, two functions: its dynamic initializer 0x142aa8ee0 and its atexit
// destructor 0x142bdfd10.
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
}   // namespace f4m_142aa8ee0

// @f4 0x142bdfbc0
// `dynamic atexit destructor for 'fAimChaseLookingMult''
namespace f4m_142bdfbd0 {
// src: PC_PDB_2019 0x142aa8c90: fAimChaseLookingMult. One definition, two functions: its dynamic initializer 0x142aa8c90 and its atexit
// destructor 0x142bdfbd0.
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
}   // namespace f4m_142bdfbd0

// @f4 0x142bdfc00
// `dynamic atexit destructor for 'fAimDownDegrees''
namespace f4m_142bdfc10 {
// src: PC_PDB_2019 0x142aa8d00: fAimDownDegrees. One definition, two functions: its dynamic initializer 0x142aa8d00 and its atexit
// destructor 0x142bdfc10.
SettingT<INISettingCollection> fAimDownDegrees("fAimDownDegrees:Combat", 90.0f);
}   // namespace f4m_142bdfc10

// @f4 0x142bdfc40
// `dynamic atexit destructor for 'fAimUpDegrees''
namespace f4m_142bdfc50 {
// src: PC_PDB_2019 0x142aa8d70: fAimUpDegrees. One definition, two functions: its dynamic initializer 0x142aa8d70 and its atexit
// destructor 0x142bdfc50.
SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);
}   // namespace f4m_142bdfc50

// @f4 0x142bdfc80
// `dynamic atexit destructor for 'fApproximateDistanceToWalkSpeedFromStanding''
namespace f4m_142bdfc90 {
// src: PC_PDB_2019 0x142aa8de0: fApproximateDistanceToWalkSpeedFromStanding. One definition, two functions: its dynamic initializer 0x142aa8de0 and its atexit
// destructor 0x142bdfc90.
SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
}   // namespace f4m_142bdfc90

// @f4 0x142bdfcc0
// `dynamic atexit destructor for 'fBetaDeferredKillTimer''
namespace f4m_142bdfcd0 {
// src: PC_PDB_2019 0x142aa8e70: fBetaDeferredKillTimer. One definition, two functions: its dynamic initializer 0x142aa8e70 and its atexit
// destructor 0x142bdfcd0.
SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);
}   // namespace f4m_142bdfcd0

// @f4 0x142bdfd00
// `dynamic atexit destructor for 'fFurnitureAnimationStartTimeout''
namespace f4m_142bdfd10 {
// src: PC_PDB_2019 0x142aa8ee0: fFurnitureAnimationStartTimeout. One definition, two functions: its dynamic initializer 0x142aa8ee0 and its atexit
// destructor 0x142bdfd10.
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
}   // namespace f4m_142bdfd10

// @f4 0x142bdfd40
// `dynamic atexit destructor for 'fFurnitureAnimationTimeout''
namespace f4m_142bdfd50 {
// src: PC_PDB_2019 0x142aa8f50: fFurnitureAnimationTimeout. One definition, two functions: its dynamic initializer 0x142aa8f50 and its atexit
// destructor 0x142bdfd50.
SettingT<INISettingCollection> fFurnitureAnimationTimeout("fFurnitureAnimationTimeout:Animation", 24.0f);
}   // namespace f4m_142bdfd50

// @f4 0x142bdfd80
// `dynamic atexit destructor for 'fFurnitureWalkingEntryMinAcceptableDistance''
namespace f4m_142bdfd90 {
// src: PC_PDB_2019 0x142aa8fc0: fFurnitureWalkingEntryMinAcceptableDistance. One definition, two functions: its dynamic initializer 0x142aa8fc0 and its atexit
// destructor 0x142bdfd90.
SettingT<INISettingCollection> fFurnitureWalkingEntryMinAcceptableDistance("fFurnitureWalkingEntryMinAcceptableDistanceSq:Animation", 60.0f);
}   // namespace f4m_142bdfd90

// @f4 0x142bdfdc0
// `dynamic atexit destructor for 'fMountDismountTimeoutG''
namespace f4m_142bdfdd0 {
// src: PC_PDB_2019 0x142aa9070: fMountDismountTimeoutG. One definition, two functions: its dynamic initializer 0x142aa9070 and its atexit
// destructor 0x142bdfdd0.
SettingT<INISettingCollection> fMountDismountTimeoutG("fMountDismountTimeout:Animation", 8.0f);
}   // namespace f4m_142bdfdd0

// @f4 0x142bdfe00
// `dynamic atexit destructor for 'fMovementBlockedTimer''
namespace f4m_142bdfe10 {
// src: PC_PDB_2019 0x142aa90e0: fMovementBlockedTimer. One definition, two functions: its dynamic initializer 0x142aa90e0 and its atexit
// destructor 0x142bdfe10.
SettingT<INISettingCollection> fMovementBlockedTimer("fMovementBlockedTimer:Pathfinding", 0.02f);
}   // namespace f4m_142bdfe10
