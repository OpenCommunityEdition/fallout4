#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "BSTArray.h"
#include <utility>
#include "MemoryManager.h"
#include "Actor.h"

// @f4 0x140abceb0
// <lambda_8022aa1ecef21b90f81b2e7ef14cf80a>::operator()   hudrollovermodel.cpp:715
namespace f4m_140abcec0 {
enum CrosshairMode
{
    INVALID = 0,
    HOLSTERED = 1,
    MELEE = 2,
    HAND_TO_HAND = 3,
    GUN = 4,
    ADS_NO_SCOPE = 5,
    ADS = 6,
    COMMAND = 7,
    ACTIVATE = 8
};

template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

template <class TFunctor>
class BSTCachedCalculation;

class HUDRolloverModel;
class lambda_93f6bb602d78c5515970ab71c23b7e0a;
class lambda_e9b5912bfaf07e2906df034070109dc4;
class lambda_5a817c840c9f9d8a8a0880b297b4e4ed;
class lambda_4fb85a08f9654f1b5e6f6ea5af460f37;
class lambda_34357358392e405b1fc4c5107cadc693;
class lambda_d446bb1e501fc3edb675fd42c15d57eb;
class lambda_f869debaeec46f69b86f8ad22d64165d;
class lambda_4a847f2b1b62f6b42ea0048b4261237a;
class lambda_ffd5fc989af2362490fe5078ce0c7b78;
class lambda_cbd5779dc508b30efb9b5e3d90f1c272;
class lambda_46d9b811a0317e3fbecbfe2986656634;
class lambda_b9f595b149132af044412d54a73e03d1;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_6a9bf61a07403d15e32d451c0a13a74c;
class lambda_de2e78296680cee40c0ba07f7abfa906;

bool lambda_a7aca241_op_call(const class lambda_a7aca2418be375bbf678a8f5ed5d5859* apClosure);

class lambda_a7aca2418be375bbf678a8f5ed5d5859
{
public:
    bool operator()() const;
    HUDRolloverModel* __this;
};

template <>
class BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_a7aca241_op_call(&Functor));
        return this->QValue();
    }
    lambda_a7aca2418be375bbf678a8f5ed5d5859 Functor;
};

bool lambda_f9cf8c49_op_call(const class lambda_f9cf8c493007a86a599fa5a389cc1725* apClosure);

class lambda_f9cf8c493007a86a599fa5a389cc1725
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_93f6bb602d78c5515970ab71c23b7e0a>& pipboyActive;
    BSTCachedCalculation<lambda_e9b5912bfaf07e2906df034070109dc4>& rolloverSuppressed;
    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_5a817c840c9f9d8a8a0880b297b4e4ed>& showingCompanionMenu;
    BSTCachedCalculation<lambda_4fb85a08f9654f1b5e6f6ea5af460f37>& dialogueRefUsed;
    BSTCachedCalculation<lambda_34357358392e405b1fc4c5107cadc693>& useMultiActivateButtons;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_d446bb1e501fc3edb675fd42c15d57eb>& suppressCommandText;
    BSTCachedCalculation<lambda_f869debaeec46f69b86f8ad22d64165d>& useActivateText;
    BSTCachedCalculation<lambda_4a847f2b1b62f6b42ea0048b4261237a>& useAutoLoadDoorText;
};

template <>
class BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_f9cf8c49_op_call(&Functor));
        return this->QValue();
    }
    lambda_f9cf8c493007a86a599fa5a389cc1725 Functor;
};

class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
};

template <>
class BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }
    lambda_ffd5fc989af2362490fe5078ce0c7b78 Functor;
};

bool lambda_cbd5779d_op_call(const lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak;
};

template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_cbd5779d_op_call(&Functor));
        return this->QValue();
    }
    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor;
};

bool lambda_46d9b811_op_call(const lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent;
};

template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_46d9b811_op_call(&Functor));
        return this->QValue();
    }
    lambda_46d9b811a0317e3fbecbfe2986656634 Functor;
};

bool lambda_b9f595b1_op_call(const lambda_b9f595b149132af044412d54a73e03d1* apClosure);

class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;
};

template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_b9f595b1_op_call(&Functor));
        return this->QValue();
    }
    lambda_b9f595b149132af044412d54a73e03d1 Functor;
};

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    uint8_t unknown00C[0x4];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}
    unsigned int QIndex() const { return uiIndex; }
private:
    unsigned int uiIndex;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    }
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        bool GetFlags(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
        uint8_t unknown010[0x100];
        unsigned int uiFlags;
        uint8_t unknown114[0x23];
        char eType;
    };
    uint8_t unknown068[0x130];
    InstanceData WeaponData;
};

enum WEAPON_STATE
{
    WEAPON_SHEATHED = 0,
    WEAPON_WANT_TO_DRAW = 1,
    WEAPON_DRAWING = 2,
    WEAPON_DRAWN = 3,
    WEAPON_WANT_TO_SHEATH = 4,
    WEAPON_SHEATHING = 5,
    WEAPON_STATE_COUNT = 6
};

enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

class ActorState
{
public:
    WEAPON_STATE GetWeaponState() const { return WEAPON_STATE(nWeaponState); }
    GUN_STATE QGunState() const { return GUN_STATE(nGunState); }

    uint8_t unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t unknown008[0x10];
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xf0];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class PlayerCharacter : public Actor
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class lambda_8022aa1ecef21b90f81b2e7ef14cf80a
{
public:
    CrosshairMode operator()() const;

    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725>& showRollover;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
};

// src: PC_PDB_2019 0x140abcec0
CrosshairMode lambda_8022aa1ecef21b90f81b2e7ef14cf80a::operator()() const
{
    CrosshairMode mode = ACTIVATE;
    if (pickRefIsQuickContainer())
    {
        mode = ACTIVATE;
    }
    else if (showRollover())
    {
        if (useCommandText() && hasActorDoingPlayerCommand() && (!playerShouldActivate() || inRoboticsExpertCommandMode()))
        {
            mode = COMMAND;
        }
        else
        {
            mode = ACTIVATE;
        }
    }
    else
    {
        BGSObjectInstanceT<TESObjectWEAP> weaponInstance = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        const WEAPON_STATE state = pPlayer->GetWeaponState();
        // Q14: Bind the base pointer after the first state read so VC11
        // reloads the packed state only on the ranged crosshair path.
        const ActorState* playerState = pPlayer.m_pObject;
        if (state != WEAPON_WANT_TO_DRAW && state != WEAPON_DRAWING && state != WEAPON_DRAWN)
        {
            mode = HOLSTERED;
        }
        else
        {
            TESObjectWEAP* pWeapon = weaponInstance.QObject();
            if (!pWeapon)
            {
                mode = HAND_TO_HAND;
            }
            else if (static_cast<unsigned int>(pWeapon->WeaponData.eType + 1) <= 7)
            {
                mode = MELEE;
            }
            else
            {
                const bool sighted = playerState->QGunState() == GUN_STATE_SIGHTED ||
                                     playerState->QGunState() == GUN_STATE_FIRING_SIGHTED;
                if (sighted)
                {
                    const TESObjectWEAP::InstanceData* pInstanceData = weaponInstance.QInstanceData();
                    mode = (pInstanceData ? pInstanceData->GetFlags(0x200000)
                                          : pWeapon->WeaponData.GetFlags(0x200000)) ? ADS : ADS_NO_SCOPE;
                }
                else
                {
                    mode = GUN;
                }
            }
        }
    }
    return mode;
}
}   // namespace f4m_140abcec0

// @f4 0x140ac9000
// BSTCachedCalculation<<lambda_f36bc0b57b0f34e66cffe948de5f22ad> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9010 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_102();
};

uint8_t lambda_f36bc0b5_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_102()
{
    if (!ready) {
        value = lambda_f36bc0b5_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9010

// @f4 0x140ac9040
// BSTCachedCalculation<<lambda_f4087031aa2597e0d7c431c310137444> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9050 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_103();
};

uint8_t lambda_f4087031_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_103()
{
    if (!ready) {
        value = lambda_f4087031_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9050

// @f4 0x140ac9080
// BSTCachedCalculation<<lambda_f869debaeec46f69b86f8ad22d64165d> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9090 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_104();
};

uint8_t lambda_f869deba_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_104()
{
    if (!ready) {
        value = lambda_f869deba_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9090

// @f4 0x140ac91b0
// BSTCachedCalculation<<lambda_ffd5fc989af2362490fe5078ce0c7b78> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac91c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_108();
};

uint8_t lambda_ffd5fc98_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_108()
{
    if (!ready) {
        value = lambda_ffd5fc98_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac91c0

// @f4 0x142a81500
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a81510 {
// A 3x4 orientation transform stored as three rows of four floats.
struct Transform {
    float r0c0, r0c1, r0c2, r0c3;
    float r1c0, r1c1, r1c2, r1c3;
    float r2c0, r2c1, r2c2, r2c3;
};

extern "C" {
extern Transform Render_Matrix3x4_Identity;
}

// Reset the transform to the identity orientation.  // src: RTTI of the global transform object
void init_Identity()
{
    uint64_t z = 0;
    *(uint64_t*)&Render_Matrix3x4_Identity.r0c0 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r1c0 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r2c2 = z;
    Render_Matrix3x4_Identity.r0c0 = 1.0f;
    Render_Matrix3x4_Identity.r1c1 = 1.0f;
    Render_Matrix3x4_Identity.r2c2 = 1.0f;
    *(uint64_t*)&Render_Matrix3x4_Identity.r0c2 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r1c2 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r2c0 = z;
}
}   // namespace f4m_142a81510

// @f4 0x142a815a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a815b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a815b0

// @f4 0x142bcb0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcb0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bcb0b0
