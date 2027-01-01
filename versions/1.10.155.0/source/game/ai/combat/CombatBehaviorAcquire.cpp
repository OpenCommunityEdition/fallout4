#include <float.h>
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavioracquire.h"
#include "game/ai/combat/combatbehavioracquire.local.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

extern SettingT<GameSettingCollection> fCombatAcquireObjectScoreRatioMax;
extern SettingT<GameSettingCollection> fCombatUseTurretInitialUpdateTime;
extern BSFixedString CombatMovementResource;
extern BSFixedString CombatActionResource;

CombatBlackboardKey<AITimer> AcquireObjectTimerKey("AcquireObjectTimer");

CombatBehaviorTreeAcquireObject::CombatBehaviorTreeAcquireObject() : CombatBehaviorTree("AcquireObject") {}

void CombatBehaviorTreeAcquireObject::Initialize() {
    CreateTree(
        AddNode("!Acquire Object Repeat", CreateObject<CombatBehaviorRepeat>(0.25f))[
            AddNode("Acquire Object Context", CreateContext<CombatBehaviorContextAcquireObject>())[
                AddNode("Find Object Sequence", CreateObject<CombatBehaviorSequence>())[
                    AddNode("Find Object", CreateObject<CombatBehaviorFindObject>()),
                    AddNode("Acquire Movement Resource",
                        CreateObject<CombatBehaviorAcquireResource>(CombatMovementResource, CombatBehaviorResource::HIGH,
                            CombatBehaviorAcquireResource::DONT_RETRY))[
                        AddValueNode("Acquire Object Selector",
                            CreateExpression<CombatBehaviorContextAcquireObject>(&CombatBehaviorContextAcquireObject::IsFurniture) == true,
                            CreateObject<CombatBehaviorChildSelector<IndexChildSelector>>())[
                            AddNode("Acquire Weapon Sequence", CreateObject<CombatBehaviorSequence>())[
                                AddNode("Move to Weapon",
                                    CreateObject<CombatBehaviorFollowPath>(CreateExpression<CombatBehaviorContextAcquireObject>(&CombatBehaviorContextAcquireObject::RetrievePath))),
                                AddNode("Acquire Action Resource",
                                    CreateObject<CombatBehaviorAcquireResource>(CombatActionResource, CombatBehaviorResource::HIGH,
                                        CombatBehaviorAcquireResource::DONT_RETRY))[
                                    AddNode("Acquire Weapon/Ammo Sequence", CreateObject<CombatBehaviorSequence>())[
                                        AddNode("Acquire Weapon",
                                            CreateObject<CombatBehaviorAcquireItem>(CreateExpression<CombatBehaviorContextAcquireObject>(&CombatBehaviorContextAcquireObject::QObject))),
                                        AddConditionalSequenceNode("Acquire Ammo",
                                            CreateExpression<CombatBehaviorContextAcquireObject>(&CombatBehaviorContextAcquireObject::QHasSecondaryObject),
                                            CreateObject<CombatBehaviorAcquireItem>(CreateExpression<CombatBehaviorContextAcquireObject>(&CombatBehaviorContextAcquireObject::QSecondaryObject))),
                                        AddNode("Acquire Idle", CreateObject<CombatBehaviorIdle>(0.01f))
                                    ]
                                ]
                            ],
                            AddNode("Acquire Furniture Sequence", CreateObject<CombatBehaviorSequence>())[
                                AddConditionalSequenceNode("Acquire Furniture Object",
                                    CreateExpression<CombatBehaviorContextAcquireObject>(&CombatBehaviorContextAcquireObject::QHasSecondaryObject),
                                    CreateObject<CombatBehaviorAcquireItem>(CreateExpression<CombatBehaviorContextAcquireObject>(&CombatBehaviorContextAcquireObject::QSecondaryObject))),
                                AddNode("Acquire Furniture",
                                    CreateObject<CombatBehaviorAcquireFurniture>(CreateExpression<CombatBehaviorContextAcquireObject>(&CombatBehaviorContextAcquireObject::QObject))),
                                AddConditionalSequenceNode("Use Turret",
                                    CreateExpression<AIProcess>(&AIProcess::IsInCombatFurniture),
                                    CreateObject<CombatBehaviorUseTurret>()),
                                AddNode("Acquire Idle", CreateObject<CombatBehaviorIdle>(0.01f))
                            ]
                        ]
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeAcquireObject AcquireObjectTree;

void CombatBehaviorContextAcquireObject::Update() {
    if (CheckObject(Object)) {
        if (CheckObject(SecondaryObject))
            return;
    }
    Fail();
}

void CombatBehaviorContextAcquireObject::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    const CombatBehaviorContextAcquireObject *pCombatBehaviorContextAcquireObject = this;
    const_cast<CombatBehaviorContextAcquireObject *>(pCombatBehaviorContextAcquireObject)->CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase> >::SaveGame(apSaveGameBuffer);
    pCombatBehaviorContextAcquireObject->Object.SaveGame(apSaveGameBuffer);
    pCombatBehaviorContextAcquireObject->SecondaryObject.SaveGame(apSaveGameBuffer);
    CombatObject *v = pCombatBehaviorContextAcquireObject->spPath;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, v);
}

CombatBehaviorFindObject::SearchData::~SearchData() {}

float CombatBehaviorFindObject::SearchData::CalculateModifiedMaxRadius(float afObjectScore, float afCurrentScore) const {
    float fValue = afCurrentScore > 0.0f ? afObjectScore / afCurrentScore : FLT_MAX;
    if (fValue < fCombatAcquireObjectScoreRatioMax.Float())
        return (fValue - 1.0f) / (fCombatAcquireObjectScoreRatioMax.Float() - 1.0f) * (AcquireRange.QMaxRange() - AcquireRange.QMinRange()) + AcquireRange.QMinRange();
    return AcquireRange.QMaxRange();
}

CombatBehaviorFindObject::ObjectData::ObjectData() {
}

bool CombatBehaviorFindObject::ObjectData::operator>(const CombatBehaviorFindObject::ObjectData &arObjectData) const {
    return fScore < arObjectData.fScore;
}

#ifdef BETAVERSION
void CombatBehaviorFindObject::DisplayDebugText(const CombatDebugText &arDebugText) const {
    DisplayDebugTextHeader(arDebugText);
    CombatBehaviorContextAcquireObject *pContext = CombatBehaviorContext<CombatBehaviorContextAcquireObject>::GetContext();
    if (0.0f <= pContext->QObject().QRadius())
        pContext->QObject().DisplayDebugText(arDebugText);
    if (0.0f <= pContext->QSecondaryObject().QRadius())
        pContext->QSecondaryObject().DisplayDebugText(arDebugText);
    arDebugText.FlushLine();
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorAcquireItem::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    Item.SaveGame(apSaveGameBuffer);
    WaitTimer.SaveGame(apSaveGameBuffer);
    PickupTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorAcquireItem::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    Item.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
    PickupTimer.LoadGame(apLoadGameBuffer);
}

void CombatBehaviorAcquireFurniture::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    CombatObject::Save(apSaveGameBuffer, spPath);
    Furniture.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorAcquireFurniture::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatObject::Load(apLoadGameBuffer, spPath);
    Furniture.LoadGame(apLoadGameBuffer);
}

#ifdef BETAVERSION
void CombatBehaviorAcquireFurniture::DisplayDebugText(const CombatDebugText &arDebugText) const {
    DisplayDebugTextHeader(arDebugText);
    Furniture.DisplayDebugText(arDebugText);
    arDebugText.FlushLine();
    if (spPath)
        spPath->DisplayDebugText(arDebugText);
}
#endif

void CombatBehaviorUseTurret::Enter() {
    UpdateTimer.Reset(fCombatUseTurretInitialUpdateTime.Float());
}

void CombatBehaviorUseTurret::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorUseTurret::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    UpdateTimer.LoadGame(apLoadGameBuffer);
}

AutoRegisterCombatObject<CombatAcquireSearchDebugData> registerCombatAcquireSearchDebugData;

CombatAcquireSearchDebugData::~CombatAcquireSearchDebugData() {
}
