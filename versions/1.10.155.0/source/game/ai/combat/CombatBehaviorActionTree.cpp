#include "game/ai/combat/combatbehavioractiontree.local.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "shared/tesforms/objects/tesobjectweapdef.h"

COMBAT_WEAPON_TYPE GetWeaponType(const CombatInventoryItem *apItem);

BSFixedString CombatActionResource("Action");

CombatBehaviorTreeAction::CombatBehaviorTreeAction() : CombatBehaviorTree("Action") {}

void CombatBehaviorTreeAction::Initialize() {
    CreateTree(
        AddNode("Action Repeat", CreateObject<CombatBehaviorRepeat>())[
            AddNode("Acquire Action Resource",
                CreateObject<CombatBehaviorAcquireResource>(CombatActionResource, CombatBehaviorResource::MEDIUM))[
                AddNode("Use Equipment Parallel",
                    CreateObject<CombatBehaviorSpawnParallel>(CreateExpression<CombatInventory>(&CombatInventory::GetEquipSlotCount),
                        CombatBehaviorParallel::COMPLETE_ALL))[
                    AddNode("Equipment Slot Context",
                        CreateContext<CombatBehaviorEquipContext>(CreateExpression<CombatBehaviorThread>(&CombatBehaviorThread::GetChildIndex)))[
                        AddNode("Equipment Slot Action Link", CreateLink("ActionEquipmentSelector"))
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeAction ActionTree;

CombatBehaviorTreeActionEquipmentSelector::CombatBehaviorTreeActionEquipmentSelector() : CombatBehaviorTree("ActionEquipmentSelector") {}

void CombatBehaviorTreeActionEquipmentSelector::Initialize() {
    CreateTree(
        AddNode("Action Equipment Selector Repeat", CreateObject<CombatBehaviorRepeat>())[
            AddValueNode("!Action Equipment Dynamic Conditional Node",
                !CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::CheckEquipmentChanged),
                CreateObject<CombatBehaviorDynamicConditionalNode>())[
                AddNode("Action Equipment Selector Repeat", CreateObject<CombatBehaviorRepeat>())[
                    AddConditionalSequenceNode("Check Equip",
                        CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::CanEquipItem),
                        CreateObject<CombatBehaviorSequence>())[
                        AddValueNode("Action Equipment Selector",
                            CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::GetEquipmentType),
                            CreateObject<CombatBehaviorChildSelector<ValueChildSelector>>())[
                            AddValueNode("Melee Sequence", CombatInventoryItem::MELEE, CreateObject<CombatBehaviorSequence>())[
                                AddNode("Equip Weapon", CreateObject<CombatBehaviorEquipObject>()),
                                AddNode("Melee Link", CreateLink("Melee"))
                            ],
                            AddValueNode("Ranged Sequence", CombatInventoryItem::RANGED, CreateObject<CombatBehaviorSequence>())[
                                AddNode("Equip Ranged Weapon", CreateObject<CombatBehaviorEquipRangedWeapon>()),
                                AddValueNode("Ranged Weapon Selector",
                                    CreateExpression(GetWeaponType,
                                        CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem)),
                                    CreateObject<CombatBehaviorChildSelector<ValueChildSelector>>())[
                                    AddValueNode("Gun Link", COMBAT_WEAPON_GUN, CreateLink("Gun")),
                                    AddValueNode("Grenade Link", COMBAT_WEAPON_GRENADE, CreateLink("Grenade")),
                                    AddValueNode("Thrown Link", COMBAT_WEAPON_THROWN, CreateLink("Throw")),
                                    AddValueNode("Bow Link", COMBAT_WEAPON_BOW, CreateLink("Bow"))
                                ]
                            ],
                            AddValueNode("Shield Sequence", CombatInventoryItem::BLOCK, CreateObject<CombatBehaviorSequence>())[
                                AddNode("Equip Shield", CreateObject<CombatBehaviorEquipObject>()),
                                AddNode("Block Link", CreateLink("Block"))
                            ],
                            AddValueNode("Magic Sequence", CombatInventoryItem::MAGIC, CreateObject<CombatBehaviorSequence>())[
                                AddNode("Equip Magic", CreateObject<CombatBehaviorEquipSpell>()),
                                AddNode("Magic Link", CreateLink("Magic"))
                            ],
                            AddValueNode("Potion Sequence", CombatInventoryItem::POTION, CreateObject<CombatBehaviorSequence>())[
                                AddNode("Equip Potion",
                                    EvaluateFunction(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::EquipItem))),
                                AddNode("Potion Link", CreateLink("UsePotion"))
                            ],
                            AddValueNode("Staff Sequence", CombatInventoryItem::STAFF, CreateObject<CombatBehaviorSequence>())[
                                AddNode("Equip Staff", CreateObject<CombatBehaviorEquipObject>()),
                                AddNode("Staff Link", CreateLink("Magic"))
                            ],
                            AddValueNode("Scroll Sequence", CombatInventoryItem::SCROLL, CreateObject<CombatBehaviorSequence>())[
                                AddNode("Equip Scroll", CreateObject<CombatBehaviorEquipObject>()),
                                AddNode("Scroll Link", CreateLink("Magic"))
                            ],
                            AddValueNode("Empty Sequence", CombatInventoryItem::NONE, CreateObject<CombatBehaviorSequence>())[
                                AddNode("Equip Empty",
                                    EvaluateFunction(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::EquipItem))),
                                AddNode("Equip Pause", CreateObject<CombatBehaviorPause>())
                            ]
                        ]
                    ]
                ]
            ]
        ]);
}

CombatBehaviorTreeActionEquipmentSelector ActionEquipmentSelectorTree;
