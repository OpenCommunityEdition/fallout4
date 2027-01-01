// The inline functions and templates of headers that the original's compiler wrote out for CombatManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "game/ai/combat/combatdebugmanager.h"
#include "game/ai/combat/combatdialoguemanager.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/combat/combatpositionmap.h"
#include "game/ai/combat/combatthreatmap.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>();
template BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>();
template BSTSingletonSDMOpStaticBuffer<CombatManager>::BSTSingletonSDMOpStaticBuffer<CombatManager>();
template NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<CombatGroup *>::NiTPrimitiveArray(unsigned int, unsigned int);
template BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>>>();
template BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<CombatManager, BSTSingletonSDMOpStaticBuffer<CombatManager>>>();
template BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::~BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>();
template BSTSingletonSDMOpStaticBuffer<CombatManager>::~BSTSingletonSDMOpStaticBuffer<CombatManager>();
template NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::~NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>();
template NiTPrimitiveArray<CombatGroup *>::~NiTPrimitiveArray<CombatGroup *>();
template unsigned int NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::AddFirstEmpty(CombatGroup *const &);
template CombatGroup ** NiTMallocInterface<CombatGroup *>::Allocate(unsigned int);
template void NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::Compact();
template CombatDialogueManager * BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::Create();
template CombatMagicEffectDataManager * BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>::Create();
template CombatPositionMap * BSTSingletonSDMOpStaticBuffer<CombatPositionMap>::Create();
template CombatThreatMap * BSTSingletonSDMOpStaticBuffer<CombatThreatMap>::Create();
template void NiTMallocInterface<CombatGroup *>::Deallocate(CombatGroup **);
template void BSTSingletonSDMOpStaticBuffer<CombatDebugManager>::Destroy(CombatDebugManager *);
template void BSTSingletonSDMOpStaticBuffer<CombatDialogueManager>::Destroy(CombatDialogueManager *);
template void BSTSingletonSDMOpStaticBuffer<CombatMagicEffectDataManager>::Destroy(CombatMagicEffectDataManager *);
template void BSTSingletonSDMOpStaticBuffer<CombatPositionMap>::Destroy(CombatPositionMap *);
template void BSTSingletonSDMOpStaticBuffer<CombatThreatMap>::Destroy(CombatThreatMap *);
template unsigned int NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::GetEffectiveSize() const;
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
template void NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::RemoveAll();
template void NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::SetAt(unsigned int, CombatGroup *const &);
template unsigned int NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::SetAtGrow(unsigned int, CombatGroup *const &);
template void NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::SetSize(unsigned int);
