#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormagic.h"
#include "game/ai/combat/combatbehaviormagic.local.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/magiccaster.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

CombatBehaviorTreeMagic::CombatBehaviorTreeMagic() : CombatBehaviorTree("Magic") {}

void CombatBehaviorTreeMagic::Initialize() {
    CreateTree(
        AddNode("Magic Context",
            CreateContext<CombatBehaviorContextMagic>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem)))[
            AddValueNode("Casting Type Selector",
                CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::GetCastingType),
                CreateObject<CombatBehaviorChildSelector<ValueChildSelector>>())[
                AddValueNode("Cast Immediate Repeat", MagicSystem::FIRE_AND_FORGET, CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Cast Immediate Spell Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddRandomNode("Prepare Dual Cast Immediate",
                            CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::CalcDualCastMagicChance),
                            CreateObject<CombatBehaviorPrepareDualCast>())[
                            AddNode("Dual Cast Immediate Spell", CreateObject<CombatBehaviorCastImmediateSpell>(true))
                        ],
                        AddRandomNode("Cast Immediate Spell",
                            CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::CalcCastMagicChance),
                            CreateObject<CombatBehaviorCastImmediateSpell>()),
                        AddNode("Cast Immediate Spell Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                    ]
                ],
                AddValueNode("Cast Concentration Repeat", MagicSystem::CONCENTRATION, CreateObject<CombatBehaviorRepeat>())[
                    AddNode("Cast Concentration Spell Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                        AddRandomNode("Prepare Dual Cast Concentration",
                            CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::CalcDualCastMagicChance),
                            CreateObject<CombatBehaviorPrepareDualCast>())[
                            AddNode("Dual Cast Concentration Spell", CreateObject<CombatBehaviorCastConcentrationSpell>(true))
                        ],
                        AddRandomNode("Cast Concentration Spell",
                            CreateExpression<CombatBehaviorContextMagic>(&CombatBehaviorContextMagic::CalcCastMagicChance),
                            CreateObject<CombatBehaviorCastConcentrationSpell>()),
                        AddNode("Cast Concentration Spell Idle", CreateObject<CombatBehaviorIdle>(0.25f))
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeMagic MagicTree;

bool CombatBehaviorContextMagic::CheckReady() const {
    return pMagicCaster->QMagicCasterState() == MagicCaster::READY;
}

bool CombatBehaviorContextMagic::CheckFinished() const {
    return pMagicCaster->QMagicCasterState() == MagicCaster::NO_SPELL;
}

bool CombatBehaviorContextMagic::CheckCasting() const {
    return pMagicCaster->QMagicCasterState() != MagicCaster::NO_SPELL;
}

MagicSystem::CastingType CombatBehaviorContextMagic::GetCastingType() const {
    return pMagic->GetCastingType();
}

bool CombatBehaviorContextMagic::CheckStopCast() const {
    return spCaster->CheckStopCast(CombatBehaviorController::QCurrentThread()->QController()->QCombatController());
}

bool CombatBehaviorContextMagic::CheckRange() const {
    if (spAimController)
        return spAimController->CheckRange();
    return true;
}

float CombatBehaviorContextMagic::CalcMagicHoldTime() const {
    return spCaster->CalcMagicHoldTime(CombatBehaviorController::QCurrentThread()->QController()->QCombatController());
}

void CombatBehaviorCastImmediateSpell::Exit() {
    CombatBehaviorContextMagic *pcontext = GetContext();
    if (pcontext->CheckCasting())
        pcontext->StopCast();
}

void CombatBehaviorCastImmediateSpell::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    HoldTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&bDualCast, 1, 0);
}

void CombatBehaviorCastImmediateSpell::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    HoldTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&bDualCast, 1);
}

void CombatBehaviorCastConcentrationSpell::Exit() {
    CombatBehaviorContextMagic *pcontext = GetContext();
    if (pcontext->CheckCasting())
        pcontext->StopCast();
}

void CombatBehaviorCastConcentrationSpell::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CheckCastTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&bDualCast, 1, 0);
}

void CombatBehaviorCastConcentrationSpell::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CheckCastTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&bDualCast, 1);
}
