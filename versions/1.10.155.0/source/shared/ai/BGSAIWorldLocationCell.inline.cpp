// The inline functions and templates of headers that the original's compiler wrote out for BGSAIWorldLocationCell.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) AutoMemContext;
class __declspec(dllexport) BGSWorldLocation;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BGSAIWorldLocationInteriorCell;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) BGSSaveGameBuffer;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgsaiworldlocationcell.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BGSLoadGameBuffer::LoadFormID<TESObjectCELL>(TESObjectCELL *&);
template void BGSSaveGameBuffer::SaveSimpleData<NiPoint3>(NiPoint3);
template BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>::BGSTypedItem();
template BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>::~BGSTypedItem();
template struct Emit<MEM_CONTEXT (*)(), &QMemContext>;
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>::QType() const;
template struct Emit<void (*)(MEM_CONTEXT), &SetMemContext>;
