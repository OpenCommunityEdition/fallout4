// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSEncounterZoneBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/processlists.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgsencounterzone.h"

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
template BSScript::NativeFunction0<BGSEncounterZone, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSEncounterZone *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword *, BGSKeyword *>::NativeFunction2(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, BGSEncounterZone *, BGSKeyword *, BGSKeyword *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *>::NativeFunction2(char const *, char const *, BSScript::ArrayWrapper<Actor *> (*)(BSScript::IVirtualMachine *, unsigned int, BGSEncounterZone *, BGSKeyword *, BGSKeyword *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BGSEncounterZone, void>::~NativeFunction0();
template BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword *, BGSKeyword *>::~NativeFunction2();
template BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *>::~NativeFunction2();
template bool BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword *, BGSKeyword *>::StubHandler<int, BGSKeyword *, BGSKeyword *, 0, BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword *, BGSKeyword *>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, BGSEncounterZone *, BGSKeyword *, BGSKeyword *), BGSKeyword *, BGSKeyword *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *>::StubHandler<BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *, 0, BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *>::DummyStruct>::CallStub(BSScript::Variable &, BSScript::ArrayWrapper<Actor *> (*)(BSScript::IVirtualMachine *, unsigned int, BGSEncounterZone *, BGSKeyword *, BGSKeyword *), BGSKeyword *, BGSKeyword *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BGSEncounterZone, void>::StubHandler<void, 0, BSScript::NativeFunction0<BGSEncounterZone, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSEncounterZone *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSEncounterZone * BSScript::TypeTraits<BGSEncounterZone *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BGSEncounterZone, void>::HasStub() const;
template bool BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword *, BGSKeyword *>::HasStub() const;
template bool BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *>::HasStub() const;
template bool BSScript::SelfTraits<BGSEncounterZone>::IsValid(BGSEncounterZone *&);
template bool BSScript::NativeFunction0<BGSEncounterZone, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword *, BGSKeyword *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSEncounterZone *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSEncounterZone * BSScript::SelfTraits<BGSEncounterZone>::TypeToPointer(BGSEncounterZone *&);
