// The inline functions and templates of headers that the original's compiler wrote out for TESScript.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) SCRIPT_LOCAL;
struct __declspec(dllexport) SCRIPT_REFERENCED_OBJECT;
class __declspec(dllexport) BSCriticalSection;
class __declspec(dllexport) TESQuest;
#ifdef BETAVERSION
class __declspec(dllexport) DebugText;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstsingleton.h"
#include "bscore/newoverloads.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/gameplay/tesscriptvariable.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsmenu/debugtext.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void TESDataHandler::ForEachFormOfType<BSContainer::ForEachResult (TESForm *)>(ENUM_FORM_ID, BSContainer::ForEachResult (&)(TESForm *));
template BSSimpleList<ACTION_OBJECT *>::BSSimpleList(ACTION_OBJECT *const &);
template BSSimpleList<ACTION_OBJECT *>::BSSimpleList();
template BSSimpleList<SCRIPT_LOCAL *>::BSSimpleList(SCRIPT_LOCAL *const &);
template BSSimpleList<SCRIPT_LOCAL *>::BSSimpleList();
template BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::BSSimpleList(SCRIPT_REFERENCED_OBJECT *const &);
template BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::BSSimpleList();
template BSSimpleList<ScriptVariable *>::BSSimpleList(ScriptVariable *const &);
template BSSimpleList<ScriptVariable *>::BSSimpleList();
template ConcreteFormFactory<Script, 22>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<Script, 22, 66, 9>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<ACTION_OBJECT *>::~BSSimpleList();
template BSSimpleList<SCRIPT_LOCAL *>::~BSSimpleList();
template BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::~BSSimpleList();
template BSSimpleList<ScriptVariable *>::~BSSimpleList();
template ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<Script, 22, 66, 9>::~ConcreteObjectFormFactory();
template BSStringT<char, -1, ::DynamicMemoryManagementPol> & BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator=(BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template void BSSimpleList<ACTION_OBJECT *>::AddHead(ACTION_OBJECT *const &, BSSimpleList<ACTION_OBJECT *> * (*)(ACTION_OBJECT *, void *), void *);
template void BSSimpleList<ACTION_OBJECT *>::AddTail(ACTION_OBJECT *const &, BSSimpleList<ACTION_OBJECT *> * (*)(ACTION_OBJECT *, void *), void *);
template void BSSimpleList<SCRIPT_LOCAL *>::AddTail(SCRIPT_LOCAL *const &, BSSimpleList<SCRIPT_LOCAL *> * (*)(SCRIPT_LOCAL *, void *), void *);
template void BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::AddTail(SCRIPT_REFERENCED_OBJECT *const &, BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * (*)(SCRIPT_REFERENCED_OBJECT *, void *), void *);
template void BSSimpleList<ScriptVariable *>::AddTail(ScriptVariable *const &, BSSimpleList<ScriptVariable *> * (*)(ScriptVariable *, void *), void *);
template struct Emit<void (Script::*)(), &Script::ClearProfilerTimer>;
template TESForm * ConcreteFormFactory<Script, 22>::Create();
template struct Emit<BSSimpleList<ACTION_OBJECT *> * (ScriptLocals::*)(), &ScriptLocals::GetActionList>;
template struct Emit<char * (Script::*)(), &Script::GetCompiledData>;
template ENUM_FORM_ID ConcreteFormFactory<Script, 22>::GetFormID() const;
template char const * ConcreteFormFactory<Script, 22>::GetFormName() const;
template ACTION_OBJECT *const & BSSimpleList<ACTION_OBJECT *>::GetItem() const;
template SCRIPT_LOCAL *const & BSSimpleList<SCRIPT_LOCAL *>::GetItem() const;
template SCRIPT_REFERENCED_OBJECT *const & BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::GetItem() const;
template ScriptVariable *const & BSSimpleList<ScriptVariable *>::GetItem() const;
template struct Emit<BSSimpleList<SCRIPT_LOCAL *> * (ScriptLocals::*)(), &ScriptLocals::GetLocalList>;
template struct Emit<const BSSimpleList<SCRIPT_LOCAL *> * (ScriptLocals::*)() const, &ScriptLocals::GetLocalList>;
template BSSimpleList<ACTION_OBJECT *> * BSSimpleList<ACTION_OBJECT *>::GetNext() const;
template BSSimpleList<SCRIPT_LOCAL *> * BSSimpleList<SCRIPT_LOCAL *>::GetNext() const;
template BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::GetNext() const;
template BSSimpleList<ScriptVariable *> * BSSimpleList<ScriptVariable *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectType() const;
template struct Emit<BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * (Script::*)(), &Script::GetReferencedObjectList>;
template struct Emit<BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * (ScriptCompileData::*)(), &ScriptCompileData::GetReferencedObjectList>;
template struct Emit<char * (Script::*)(), &Script::GetText>;
template struct Emit<BSSimpleList<ScriptVariable *> * (Script::*)(), &Script::GetVariableList>;
template struct Emit<const BSSimpleList<ScriptVariable *> * (Script::*)() const, &Script::GetVariableList>;
template struct Emit<BSSimpleList<ScriptVariable *> * (ScriptCompileData::*)(), &ScriptCompileData::GetVariableList>;
template bool BSSimpleList<ACTION_OBJECT *>::IsEmpty() const;
template bool BSSimpleList<SCRIPT_LOCAL *>::IsEmpty() const;
template bool BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::IsEmpty() const;
template bool BSSimpleList<ScriptVariable *>::IsEmpty() const;
template unsigned int BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::ItemsInList() const;
template unsigned int BSSimpleList<ScriptVariable *>::ItemsInList() const;
template struct Emit<TESQuest * (Script::*)() const, &Script::QParentQuest>;
template void BSSimpleList<ACTION_OBJECT *>::RemoveAll(void (*)(BSSimpleList<ACTION_OBJECT *> *, void *), void *);
template void BSSimpleList<SCRIPT_LOCAL *>::RemoveAll(void (*)(BSSimpleList<SCRIPT_LOCAL *> *, void *), void *);
template void BSSimpleList<ACTION_OBJECT *>::RemoveHead(void (*)(BSSimpleList<ACTION_OBJECT *> *, void *), void *);
template void BSSimpleList<SCRIPT_LOCAL *>::RemoveHead(void (*)(BSSimpleList<SCRIPT_LOCAL *> *, void *), void *);
template bool BSStringT<char, -1, ::DynamicMemoryManagementPol>::Set(BSStringT<char, -1, ::DynamicMemoryManagementPol> const &);
template struct Emit<Actor * (*)(Actor *), &Script::SetScopeActor>;
template struct Emit<const BGSStoryEvent * (*)(const BGSStoryEvent *), &Script::SetScopeEvent>;
template struct Emit<const BGSPackageDataList * (*)(const BGSPackageDataList *), &Script::SetScopePackageDataList>;
template struct Emit<const TESQuest * (*)(const TESQuest *), &Script::SetScopeQuest>;
template struct Emit<TESObjectREFR * (*)(TESObjectREFR *), &Script::SetScopeRef>;
