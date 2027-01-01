// The inline functions and templates of headers that the original's compiler wrote out for BGSEntryPointFunction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEntryPointFunctionData;
class __declspec(dllexport) BGSEntryPointFunctionDataAVAndValue;
class __declspec(dllexport) BGSEntryPointFunctionDataActivateChoice;
class __declspec(dllexport) BGSEntryPointFunctionDataBooleanGraphVariable;
class __declspec(dllexport) BGSEntryPointFunctionDataLeveledList;
class __declspec(dllexport) BGSEntryPointFunctionDataOneValue;
class __declspec(dllexport) BGSEntryPointFunctionDataSpellItem;
class __declspec(dllexport) BGSEntryPointFunctionDataText;
class __declspec(dllexport) BGSEntryPointFunctionDataTwoValue;
class __declspec(dllexport) BGSEntryPointPerkEntry;

#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/character/bgsentrypointfunction.local.h"
#include "shared/tesforms/character/bgsperk.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<BGSEntryPointFunctionDataActivateChoice *const &>(unsigned int, unsigned int, BGSEntryPointFunctionDataActivateChoice *const &);
template void IAnimationGraphManagerHolder::ForEachAnimationGraph<ApplyOnAddAnimationGraphVisitor>(ApplyOnAddAnimationGraphVisitor &);
template bool TESFile::GetChunkDataStruct<BGSEntryPoint::TwoValues>(BGSEntryPoint::TwoValues &);
template unsigned int BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::Add(BGSEntryPointFunctionDataActivateChoice *const &);
template unsigned int BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template struct Emit<const BSStringT<char, -1, DynamicMemoryManagementPol> & (BGSEntryPointFunctionDataBooleanGraphVariable::*)() const, &BGSEntryPointFunctionDataBooleanGraphVariable::QVariable>;
