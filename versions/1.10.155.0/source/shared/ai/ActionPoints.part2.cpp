#include "f4_common.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x140699370
// ActionPoints::AdjustActionPoints   actionpoints.cpp:167
namespace f4m_140699380 {
class PlayerCharacter : public Actor
{
public:
    static bool IsGodMode();
};

template<class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther)
    {
        // Q14: copy through a local; the member-initializer form does not match
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class VATSCommand;
class VATSCameraContext;
class Projectile;
class TESIdleForm;
class BSLight;
struct WeaponFiredEvent;
struct ProjectileBeginUpdateEvent;
struct TESHitEvent;
struct TESDeathEvent;

// src: PC_PDB_2019 VATS layout through spVATSAttacker
class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>,
             public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent>
{
public:
    enum VATS_MODE_ENUM : int {};

    BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;
    VATS_MODE_ENUM eMode;
    VATSCameraContext& rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    TESIdleForm* pMeleeAttack;
    NiPointer<BSLight> spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    NiPointer<TESObjectREFR> spVATSTarget;
    NiPointer<Actor> spVATSAttacker;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT : int {};
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

extern VATS* DAT_1458e2a30;
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fActionPointsPowerAttackMult;
extern SettingT<GameSettingCollection> fActionPointsVATSMeleeMult;
extern SettingT<GameSettingCollection> fActionPointsRunAndGunMult;

class ActionPoints
{
public:
    enum Action : int {};
    static float AdjustActionPoints(Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack);
};

// src: PC_PDB_2019 0x140699380
float ActionPoints::AdjustActionPoints(Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack)
{
    float freloadAdjust;
    float fResult = afBaseActionPoints;
    if (PlayerCharacter::IsGodMode())
        fResult = 0.0f;
    else
    {
        switch (aeAction)
        {
        case static_cast<Action>(5):
            if (abVATS)
            {
                freloadAdjust = 1.0f;
                // Q14: named attacker temporaries; the ternary inline in the call does not match
                const NiPointer<Actor>& rspAttacker = DAT_1458e2a30->spVATSAttacker;
                Actor* pAttacker = rspAttacker ? rspAttacker : NiPointer<Actor>(pPlayer);
                BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x75), pAttacker, &freloadAdjust);
                fResult = freloadAdjust * fResult;
            }
            break;
        case static_cast<Action>(0):
        case static_cast<Action>(1):
        case static_cast<Action>(2):
            if (abSpecialAttack)
                fResult = fActionPointsPowerAttackMult.Float() * fResult;
            if (abVATS)
                fResult *= fActionPointsVATSMeleeMult.Float();
            break;
        }

        if (!abVATS)
            fResult *= fActionPointsRunAndGunMult.Float();
    }
    return fResult;
}
}   // namespace f4m_140699380
