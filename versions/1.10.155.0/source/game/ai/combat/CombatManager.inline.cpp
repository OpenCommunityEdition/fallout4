// The inline functions and templates of headers that the original's compiler wrote out for CombatManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatDebugManager;
class __declspec(dllexport) CombatController;

#include "bscore/bstsingleton.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdebugmanager.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/combat/combatpositionmap.h"
#include "game/ai/combat/combatthreatmap.h"

template BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>();
template BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<CombatManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>();
template BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<CombatManager>::~BSTSingletonSDMOpStaticBuffer();
template CombatDialogueManager * BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::Create();
template CombatMagicEffectDataManager * BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>::Create();
template CombatPositionMap * BSTSingletonSDMOpStaticBuffer<CombatPositionMap>::Create();
template CombatThreatMap * BSTSingletonSDMOpStaticBuffer<CombatThreatMap>::Create();
template void BSTSingletonSDMOpStaticBuffer<CombatDebugManager>::Destroy(CombatDebugManager *);
template void BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::Destroy(CombatDialogueManager *);
template void BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>::Destroy(CombatMagicEffectDataManager *);
template void BSTSingletonSDMOpStaticBuffer<CombatPositionMap>::Destroy(CombatPositionMap *);
template void BSTSingletonSDMOpStaticBuffer<CombatThreatMap>::Destroy(CombatThreatMap *);
template void BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<CombatThreatMap, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap, BSTSingletonSDMOpStaticBuffer<CombatPositionMap>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatThreatMap, BSTSingletonSDMOpStaticBuffer<CombatThreatMap>>>::InitSDM();
template void BSTSingletonSDM<CombatDebugManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<CombatThreatMap, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatDebugManager, BSTSingletonSDMOpStaticBuffer<CombatDebugManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatPositionMap, BSTSingletonSDMOpStaticBuffer<CombatPositionMap>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatThreatMap, BSTSingletonSDMOpStaticBuffer<CombatThreatMap>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<CombatPositionMap>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<CombatThreatMap>::QBuffer();
