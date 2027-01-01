// The inline functions and templates of headers that the original's compiler wrote out for TESObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSMod { namespace Template { class __declspec(dllexport) Items; } }
class __declspec(dllexport) NiNPShortPoint3;
class __declspec(dllexport) BSBound;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESObjectSTAT;
class __declspec(dllexport) TESBoundObject;
class __declspec(dllexport) BSMaterialObject;
class __declspec(dllexport) BSXFlags;
class __declspec(dllexport) TESObject;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSFadeNode;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsbound.h"
#include "bsmain/bsmaterialobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsxflags.h"
#include "bsmain/nishortpoint3.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::BSTArray();
template TBO_InstanceData * BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template struct Emit<void (TESObjectREFR::*)(), &TESObjectREFR::ClearModelHandles>;
