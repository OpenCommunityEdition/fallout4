// The inline functions and templates of headers that the original's compiler wrote out for BGSGameBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsPlayBinkMenu { struct __declspec(dllexport) InitData; }
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) ImageSpaceEffectHDR;
class __declspec(dllexport) BSAwardsSystemUtility;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bsawardssystemutility.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/playbinkmenu.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgsgamebindings.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobject.h"

template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::PlayBinkFunctor *);
template unsigned int AddUnique<Actor *, BSScrapArrayAllocator>(BSTArray<Actor *, BSScrapArrayAllocator> &, Actor *const &);
template unsigned int Find<Actor *, ArrayEqualFunctor<Actor *, Actor *>, BSScrapArrayAllocator, Actor *>(BSTArray<Actor *, BSScrapArrayAllocator> const &, Actor *const &, unsigned int, ArrayEqualFunctor<Actor *, Actor *> const &);
template unsigned int Find<Actor *, BSScrapArrayAllocator, Actor *>(BSTArray<Actor *, BSScrapArrayAllocator> const &, Actor *const &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[6]>(char const (&)[6], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[66]>(char const (&)[66], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[72]>(char const (&)[72], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSStorageDefs::ErrorCode BSStorage::Read<bool>(bool &) const;
template BSScrapArray<TESBoundObject *>::BSScrapArray(unsigned int);
template BSScrapArray<NiPointer<Actor>>::BSScrapArray();
template BSTArray<TESBoundObject *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::BSTArray();
template GameScript::ConcreteDelayFunctorFactory<GameScript::PlayBinkFunctor, 25>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::PlayBinkFunctor, 25>::~ConcreteDelayFunctorFactory();
template bool ArrayEqualFunctor<Actor *, Actor *>::operator()(Actor *const &, Actor *const &) const;
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::PlayBinkFunctor, 25>::GetFunctorType() const;
