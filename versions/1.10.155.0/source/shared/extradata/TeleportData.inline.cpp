// The inline functions and templates of headers that the original's compiler wrote out for TeleportData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) DoorTeleportData;
class __declspec(dllexport) BGSWorldLocation;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool TESForm::InitItemT<TESObjectCELL>(TESObjectCELL *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESObjectCELL, TESForm::DefaultFormIDResolver<TESObjectCELL>>(TESObjectCELL *&, unsigned int &, TESForm *);
template TESObjectCELL * TESForm::DefaultFormIDResolver<TESObjectCELL>::operator()(unsigned int &);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (DoorTeleportData::*)() const, &DoorTeleportData::QLinkedDoor>;
