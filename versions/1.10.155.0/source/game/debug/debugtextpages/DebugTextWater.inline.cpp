// The inline functions and templates of headers that the original's compiler wrote out for DebugTextWater.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) TESWaterSystem;
class __declspec(dllexport) TESWaterNormals;
class __declspec(dllexport) TESWaterReflections;
class __declspec(dllexport) TESWaterForm;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bscubemapcamera.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/shaders/bswatershadermaterial.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/water/teswater.h"
#endif

#ifdef BETAVERSION
template unsigned int NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::GetSize() const;
#endif
