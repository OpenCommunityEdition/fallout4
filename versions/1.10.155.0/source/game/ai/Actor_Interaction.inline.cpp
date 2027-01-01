// The inline functions and templates of headers that the original's compiler wrote out for Actor_Interaction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PlayerCamera;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/passengerinteraction.h"
#include "game/ai/refrinteraction.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/misc/lipsynchanimdb.h"

template BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<RefrInteraction, ::BSTSmartPointerIntrusiveRefCount>::operator=(RefrInteraction *);
