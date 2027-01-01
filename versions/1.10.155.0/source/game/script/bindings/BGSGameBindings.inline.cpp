// The inline functions and templates of headers that the original's compiler wrote out for BGSGameBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace nsPlayBinkMenu { struct __declspec(dllexport) InitData; }
class __declspec(dllexport) ImageSpaceEffectHDR;
class __declspec(dllexport) BSAwardsSystemUtility;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsshader/imagespaceeffecthdr.h"
#include "bssystem/bsstorage.h"
#include "bssystemutilities/bsawardssystemutility.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/interface/menus/playbinkmenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobject.h"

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
template bool ArrayEqualFunctor<Actor *, Actor *>::operator()(Actor *const &, Actor *const &) const;
