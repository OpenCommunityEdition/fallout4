// The inline functions and templates of headers that the original's compiler wrote out for TESScriptCompiler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CExpression;
class __declspec(dllexport) Script;

#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "shared/tesforms/gameplay/expression.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"

template BSSimpleList<SCRIPT_LINE *>::BSSimpleList(SCRIPT_LINE *const &);
template BSSimpleList<SCRIPT_LINE *>::BSSimpleList<SCRIPT_LINE *>();
template BSSimpleList<SCRIPT_LINE *>::~BSSimpleList<SCRIPT_LINE *>();
template void BSSimpleList<SCRIPT_LINE *>::AddTail(SCRIPT_LINE *const &, BSSimpleList<SCRIPT_LINE *> * (*)(SCRIPT_LINE *, void *), void *);
template SCRIPT_LINE *const & BSSimpleList<SCRIPT_LINE *>::GetItem() const;
template BSSimpleList<SCRIPT_LINE *> * BSSimpleList<SCRIPT_LINE *>::GetNext() const;
template bool BSSimpleList<SCRIPT_LINE *>::IsEmpty() const;
template int BSStringT<char, -1, DynamicMemoryManagementPol>::StrCmp(char const *, bool) const;
