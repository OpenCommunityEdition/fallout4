// The inline functions and templates of headers that the original's compiler wrote out for BGSEntryPointFunction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEntryPointFunctionData;
class __declspec(dllexport) BGSEntryPointFunctionDataActivateChoice;
class __declspec(dllexport) BGSEntryPointPerkEntry;
class __declspec(dllexport) BGSEntryPointFunctionDataLeveledList;
class __declspec(dllexport) BGSEntryPointFunctionDataAVAndValue;
class __declspec(dllexport) BGSEntryPointFunctionDataBooleanGraphVariable;
class __declspec(dllexport) BGSEntryPointFunctionDataOneValue;
class __declspec(dllexport) BGSEntryPointFunctionDataSpellItem;
class __declspec(dllexport) BGSEntryPointFunctionDataText;
class __declspec(dllexport) BGSEntryPointFunctionDataTwoValue;

#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsentrypointfunction.h"
#include "shared/tesforms/character/bgsperk.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<BGSEntryPointFunctionDataActivateChoice *const &>(unsigned int, unsigned int, BGSEntryPointFunctionDataActivateChoice *const &);
template bool TESFile::GetChunkDataStruct<BGSEntryPoint::TwoValues>(BGSEntryPoint::TwoValues &);
template unsigned int BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::Add(BGSEntryPointFunctionDataActivateChoice *const &);
template unsigned int BSTArray<BGSEntryPointFunctionDataActivateChoice *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template struct Emit<const BSStringT<char, -1, DynamicMemoryManagementPol> & (BGSEntryPointFunctionDataBooleanGraphVariable::*)() const, &BGSEntryPointFunctionDataBooleanGraphVariable::QVariable>;
