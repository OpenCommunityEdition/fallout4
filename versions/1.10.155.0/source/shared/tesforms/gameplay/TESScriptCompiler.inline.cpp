// The inline functions and templates of headers that the original's compiler wrote out for TESScriptCompiler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) SCRIPT_LINE;
struct __declspec(dllexport) SCRIPT_WORD;
class __declspec(dllexport) CExpression;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/expression.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSSimpleList<SCRIPT_LINE *>::BSSimpleList(SCRIPT_LINE *const &);
template BSSimpleList<SCRIPT_LINE *>::BSSimpleList();
template BSSimpleList<SCRIPT_LINE *>::~BSSimpleList();
template void BSSimpleList<SCRIPT_LINE *>::AddTail(SCRIPT_LINE *const &, BSSimpleList<SCRIPT_LINE *> * (*)(SCRIPT_LINE *, void *), void *);
template struct Emit<int (*)(char *, const char *, char *), &BSvsprintf>;
template SCRIPT_LINE *const & BSSimpleList<SCRIPT_LINE *>::GetItem() const;
template BSSimpleList<SCRIPT_LINE *> * BSSimpleList<SCRIPT_LINE *>::GetNext() const;
template struct Emit<BSSimpleList<SCRIPT_LINE *> * (ScriptCompileData::*)(), &ScriptCompileData::GetScriptLineList>;
template bool BSSimpleList<SCRIPT_LINE *>::IsEmpty() const;
template struct Emit<void (Script::*)(bool), &Script::SetIsCompiled>;
template int BSStringT<char, -1, ::DynamicMemoryManagementPol>::StrCmp(char const *, bool) const;
