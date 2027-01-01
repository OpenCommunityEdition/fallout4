// The inline functions and templates of headers that the original's compiler wrote out for BGSActorBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { class __declspec(dllexport) DelayFunctor; }
namespace GameScript { class __declspec(dllexport) DelayFunctorFactory; }

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/interface/menus/bartermenu.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsscript/bsscripttypeinfo.h"
#endif

template void BSScript::IVirtualMachine::PostErrorToLogger<char[256]>(char const (&)[256], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[24]>(char const (&)[24], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[25]>(char const (&)[25], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[26]>(char const (&)[26], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[27]>(char const (&)[27], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[28]>(char const (&)[28], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[29]>(char const (&)[29], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[30]>(char const (&)[30], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[33]>(char const (&)[33], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[35]>(char const (&)[35], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[36]>(char const (&)[36], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[37]>(char const (&)[37], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[38]>(char const (&)[38], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[39]>(char const (&)[39], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[41]>(char const (&)[41], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[42]>(char const (&)[42], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[43]>(char const (&)[43], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[44]>(char const (&)[44], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[45]>(char const (&)[45], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[47]>(char const (&)[47], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[48]>(char const (&)[48], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[51]>(char const (&)[51], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[53]>(char const (&)[53], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[54]>(char const (&)[54], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[61]>(char const (&)[61], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char[1024]>(char const (&)[1024], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[74]>(char const (&)[74], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const *>(char const *const &, unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::ArrayWrapper<Actor *>::ReplaceArray<BSScrapArrayAllocator>(BSTArray<Actor *, BSScrapArrayAllocator> const &, BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<Actor *>::ArrayWrapper(BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<Actor *>::ArrayWrapper(BSScript::ArrayWrapper<Actor *> const &);
template BSScrapArray<BGSEquipSlot const *>::BSScrapArray();
template BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BGSEquipSlot const *>::BSTArrayConstIterator(BGSEquipSlot const *const *);
template BSTArrayIterator<BGSEquipSlot const *>::BSTArrayIterator(BGSEquipSlot const **);
template BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSEquipSlot const *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSEquipSlot const *>::~BSTArrayIterator();
template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount> &&);
template bool BSTArrayConstIterator<BGSEquipSlot const *>::operator!=(BSTArrayConstIterator<BGSEquipSlot const *> const &) const;
template void BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>::Destroy(GameScript::PathingCallbackMgr *);
template void BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSScript::SelfTraits<Actor>::IsValid(Actor *&);
template void BSTSingletonSDM<GameScript::PathingCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>>>::KillSDM();
template BSScript::Variable BSScript::ArrayWrapper<Actor *>::QVariable() const;
template Actor * BSScript::SelfTraits<Actor>::TypeToPointer(Actor *&);
template BSTArrayIterator<BGSEquipSlot const *> BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSEquipSlot const *> BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template BSScript::TypeInfo BSScript::ArrayWrapper<Actor *>::QTypeInfo(BSScript::IVirtualMachine &);
#endif
