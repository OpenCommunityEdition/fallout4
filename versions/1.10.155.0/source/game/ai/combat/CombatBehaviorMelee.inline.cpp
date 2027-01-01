// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMelee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatStaticBlackboardMemberBase;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatMotionStateChangeEvent;
class __declspec(dllexport) BGSAttackData;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/tesforms/character/bgsequipslot.h"

template unsigned int Find<InteractionUtils::InteractionCombatData, bool (InteractionUtils::InteractionCombatData const &, BSFixedString const &), BSScrapArrayAllocator, BSFixedString>(BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator> const &, BSFixedString const &, unsigned int, bool (&)(InteractionUtils::InteractionCombatData const &, BSFixedString const &));
template unsigned int CombatEventUtilities::GetEventID<CombatMotionStateChangeEvent>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatMeleeAimController>(BGSLoadGameBuffer *, NiPointer<CombatMeleeAimController> &);
template void CombatEventSource::Register<CombatMotionStateChangeEvent>(CombatDelegate<void (CombatMotionStateChangeEvent &)> const &);
template void CombatEventSource::Unregister<CombatMotionStateChangeEvent>(CombatPtr const &);
template CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::CombatBlackboardMember(char const *);
template CombatDelegate<void (CombatMotionStateChangeEvent &)>::CombatDelegate(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatMotionStateChangeEvent &));
template NiPointer<CombatMeleeAimController>::NiPointer();
template CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::~CombatBlackboardMember();
template NiPointer<CombatMeleeAimController>::~NiPointer();
template NiPointer<CombatMeleeAimController> & NiPointer<CombatMeleeAimController>::operator=(CombatMeleeAimController *);
template CombatMeleeAimController * NiPointer<CombatMeleeAimController>::Acquire(CombatMeleeAimController *);
template unsigned int BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::AddUninitialized();
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::CreateObject(void *) const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::DestroyObject(void *) const;
template unsigned int CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::GetObjectSize() const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::MergeObjects(void *, void const *) const;
template void NiPointer<CombatMeleeAimController>::Release(CombatMeleeAimController *);
template void CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>::SaveObject(BGSSaveGameBuffer *, void *) const;
