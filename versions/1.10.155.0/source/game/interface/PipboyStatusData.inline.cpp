// The inline functions and templates of headers that the original's compiler wrote out for PipboyStatusData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) UI;
namespace LoadingStatusChanged { struct __declspec(dllexport) Event; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/ui.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/playercharacter.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template PipboyPrimitiveValue<float> & PipboyArray::CreateElement<float>(float);
template PipboyPrimitiveValue<float> * PipboyArray::GetElement<PipboyPrimitiveValue<float>>(unsigned int);
template bool NiPointer<PlayerCharacter>::operator==(PlayerCharacter *) const;
template bool BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera, BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>::QInitialized();
