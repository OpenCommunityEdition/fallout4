// The inline functions and templates of headers that the original's compiler wrote out for TESScriptVariable.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) SCRIPT_LOCAL;

#include "bscore/bsstring.h"
#include "shared/tesforms/gameplay/tesscriptvariable.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<int (BSStringT<char, -1, DynamicMemoryManagementPol>::*)(const BSStringT<char, -1, DynamicMemoryManagementPol> &, bool) const, &BSStringT<char, -1, DynamicMemoryManagementPol>::StrCmp>;
