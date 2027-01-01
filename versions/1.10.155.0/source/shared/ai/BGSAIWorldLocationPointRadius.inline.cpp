// The inline functions and templates of headers that the original's compiler wrote out for BGSAIWorldLocationPointRadius.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) Setting;
class __declspec(dllexport) BGSAIWorldLocationPointRadius;
class __declspec(dllexport) BGSWorldLocation;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) BGSSaveGameBuffer;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgsaiworldlocationpointradius.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BGSLoadGameBuffer::LoadFormID<TESWorldSpace>(TESWorldSpace *&);
template void BGSSaveGameBuffer::SaveSimpleData<float>(float);
template BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>::BGSTypedItem();
template BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>::~BGSTypedItem();
template struct Emit<const NiPoint3A & (TESObjectREFR::*)() const, &TESObjectREFR::GetLocationOnReference>;
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>::QType() const;
