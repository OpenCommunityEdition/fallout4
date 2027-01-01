// @f4 0x140668420
// BSFaceGenAnimationData::BSFaceGenAnimationData   bsfacegenanimationdata.cpp:158
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

// The name every BSFaceGenAnimationData carries as extra data, "FAD": a function-local static BSFixedString (its once flag
// at 0x1459de7f8, its exit-time destructor 0x142bb6e90), built here or by 0x140668690, whichever runs first.
extern unsigned int DAT_1459de7f8;
extern BSFixedString tag_f;
extern const char DAT_142cea420[];   // "FAD"
void Tag_2_destroy_tag();
// An empty BSFixedString kept the same way (0x1458d4170, once flag 0x1458d4178, exit-time destructor 0x142b57d10), shared
// with other units.
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];   // the empty string
void QEmptyString_2_destroy_empty();
extern const void* DAT_142ce9c58[];   // the vftable, ??_7BSFaceGenAnimationData@@6B@
extern const char* DAT_143733488;   // the default expression: a game setting's string value (its name is not in the symbol map)
extern float DAT_143733398;   // fBlinkDelayMin
extern float DAT_1437333b0;   // fBlinkDelayMax
extern float DAT_1437334b8;   // the transition time into the first emotional idle

// The base's constructor and BSFixedString's, called by name: include/ has no NiExtraData yet, so the base cannot be
// named in an initialiser list and the members cannot be constructed in one either (they would run before the base).
void NiExtraData_ctor(void* apThis, const BSFixedString& arName);   // NiExtraData::NiExtraData(const BSFixedString&)
FaceEmotionalIdles::InstanceData* FaceEmotionalIdles_InstanceData_ctor(FaceEmotionalIdles::InstanceData* apHandle);   // FaceEmotionalIdles::InstanceData::InstanceData()
int FaceEmotionalIdles_RequestInstanceHandle(FaceEmotionalIdles::InstanceData* apHandle);   // a FaceEmotionalIdles::InstanceData function whose name is not in the symbol map
void BSFixedString_ctor(BSFixedString* apThis);   // BSFixedString::BSFixedString()
BSFixedString* BSFixedString_ctor_2(BSFixedString* apThis, const char* apString);   // BSFixedString::BSFixedString(const char*)
BSFixedString& BSFixedString_op_shift_left(BSFixedString* apThis, const char* apString);   // BSFixedString::operator=(const char*)
BSFixedString& BSFixedString_op_assign(BSFixedString* apThis, const BSFixedString* apOther);   // BSFixedString::operator=(const BSFixedString&)
namespace BSRandom {
    float Float(float afMin, float afMax);   // 0x141b12e50
}

// A face at rest: no morphs, the first blink due after a random delay, no lip sync, and the default expression as its
// emotional idle (the empty expression when that idle cannot be entered).
// src: PC_PDB_2019 0x140668430
BSFaceGenAnimationData::BSFaceGenAnimationData()
{
    if (!(DAT_1459de7f8 & 1)) {
        DAT_1459de7f8 |= 1;
        BSFixedString_ctor_2(&tag_f, DAT_142cea420);
        atexit(Tag_2_destroy_tag);
    }
    NiExtraData_ctor(this, tag_f);
    *reinterpret_cast<const void**>(NiExtraData_) = DAT_142ce9c58;
    fCurrentSpeechTime = 0.0f;
    FaceEmotionalIdles_InstanceData_ctor(&EmotionalIdleHandle);
    // eBlinkState, below, and hLipSynchAnim, further down, are the two stores this function cannot make through their
    // member: written as `eBlinkState = 0` the compiler knows the store cannot touch the members around it and schedules
    // it one instruction later than the game's build does, and the same for the handle. Through this they keep their
    // place. The subscript is part of it: `*(uint32_t*)((char*)this + 0x2a8) = 0` schedules like the member again.
    // With NiExtraData in include/ this whole body becomes an initialiser list, which has no such freedom.
    ((uint32_t*)((char*)this + 0x2a8))[0] = 0;   // eBlinkState
    fLidsFollowingEyes = 0.0f;
    AnimLock.owningThread = 0;
    AnimLock.lockCount = 0;
    (void)*reinterpret_cast<volatile uint64_t*>(&AnimLock);   // the game reads the lock back as one quadword here
    ((uint64_t*)((char*)this + 0x2c0))[0] = 0;   // hLipSynchAnim.pEntry
    hCurrentSound.iSoundID = 0xffffffff;
    hCurrentSound.bAssumeSuccess = false;
    hCurrentSound.eState = 0;
    BSFixedString_ctor(&sExpression);
    bChangedLastUpdate = false;
    bMustUpdate = false;
    bDoNotUpdateNextTime = false;
    bDead = false;
    eSex = static_cast<SEX>(0);
    ucLipSynchState = LIP_SYNC_STATE_NO_LIP;
    memset(CurrentSpeechMorphData, 0, sizeof(CurrentSpeechMorphData));
    memset(CurrentMorphData, 0, sizeof(CurrentMorphData));
    memset(CurrentEmotionalStateData, 0, sizeof(CurrentEmotionalStateData));
    fBlinkTime = BSRandom::Float(DAT_143733398, DAT_1437333b0);
    FaceEmotionalIdles_RequestInstanceHandle(&EmotionalIdleHandle);
    BSFixedString_op_shift_left(&sExpression, DAT_143733488);
    if (FaceEmotionalIdles::TransitionToState(sExpression, EmotionalIdleHandle, DAT_1437334b8) != 0) {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        BSFixedString_op_assign(&sExpression, &DAT_1458d4170);
    }
}
