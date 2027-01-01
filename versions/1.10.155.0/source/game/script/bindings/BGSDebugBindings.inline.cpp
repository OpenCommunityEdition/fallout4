// The inline functions and templates of headers that the original's compiler wrote out for BGSDebugBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLocAlias;
class __declspec(dllexport) GameVM;
namespace BSScript { class __declspec(dllexport) ObjectTypeInfo; }
class __declspec(dllexport) UI;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmenu/ui.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/processlists.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bindings/bgsdebugbindings.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/character/tesquest.h"

template BSContainer::ForEachResult BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::ForEach<GameScript::AliasDumpFunctor>(GameScript::AliasDumpFunctor &);
template void TESQuest::ForEachAlias<GameScript::AliasDumpFunctor>(GameScript::AliasDumpFunctor &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[52]>(char const (&)[52], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[59]>(char const (&)[59], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char[128]>(char const (&)[128], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSTSingletonImplicit<GameScript::LatentPlayerMover>::BSTSingletonImplicit();
template BSTSingletonImplicit<GameScript::LatentPlayerMover>::~BSTSingletonImplicit();
