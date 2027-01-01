// The inline functions and templates of headers that the original's compiler wrote out for TESScriptVariable.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) SCRIPT_LOCAL;

#include "bscore/bsstring.h"
#include "shared/tesforms/gameplay/tesscriptvariable.h"

template bool BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator==(BSStringT<char, -1, ::DynamicMemoryManagementPol> const &) const;
template bool BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator!=(BSStringT<char, -1, ::DynamicMemoryManagementPol> const &) const;
template int BSStringT<char, -1, ::DynamicMemoryManagementPol>::StrCmp(BSStringT<char, -1, ::DynamicMemoryManagementPol> const &, bool) const;
