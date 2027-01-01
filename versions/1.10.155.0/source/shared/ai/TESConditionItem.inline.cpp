// The inline functions and templates of headers that the original's compiler wrote out for TESConditionItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) CONDITION_ITEM_DATA;
struct __declspec(dllexport) ConditionCheckParams;
struct __declspec(dllexport) FUNCTION_DATA;
class __declspec(dllexport) TESConditionItem;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/ai/tesconditionitem.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template IAITarget const * BSBetaDyncast<IAITarget const *, IPackageData const *>(IPackageData const *);
template bool TESFile::GetChunkDataStruct<PersistConditionItem>(PersistConditionItem &);
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QEventCamRef>;
