// The inline functions and templates of headers that the original's compiler wrote out for BGSTESNPCBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) TESActorBaseData;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsoutfit.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESClass)(const TESClass *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESClass>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSListForm)(const BGSListForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSListForm>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESRace)(const TESRace *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESRace>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_Actor)(const Actor *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<Actor>;
void (*pBSScript_Internal_BindCObject_TESClass)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESClass *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESClass>;
void (*pBSScript_Internal_BindCObject_BGSListForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSListForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSListForm>;
void (*pBSScript_Internal_BindCObject_TESRace)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESRace *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESRace>;
void (*pBSScript_Internal_BindCObject_Actor)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const Actor *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<Actor>;
template BSScript::NativeFunction0<TESNPC, int>::NativeFunction0(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESNPC, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESNPC, Actor *>::NativeFunction0(char const *, char const *, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESNPC, BGSListForm *>::NativeFunction0(char const *, char const *, BGSListForm * (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESNPC, TESClass *>::NativeFunction0(char const *, char const *, TESClass * (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESNPC, TESRace *>::NativeFunction0(char const *, char const *, TESRace * (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESNPC, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESNPC, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESNPC, void, BGSOutfit *, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *, BGSOutfit *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESNPC, int>::~NativeFunction0();
template BSScript::NativeFunction0<TESNPC, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<TESNPC, Actor *>::~NativeFunction0();
template BSScript::NativeFunction0<TESNPC, BGSListForm *>::~NativeFunction0();
template BSScript::NativeFunction0<TESNPC, TESClass *>::~NativeFunction0();
template BSScript::NativeFunction0<TESNPC, TESRace *>::~NativeFunction0();
template BSScript::NativeFunction0<TESNPC, bool>::~NativeFunction0();
template BSScript::NativeFunction1<TESNPC, void, bool>::~NativeFunction1();
template BSScript::NativeFunction2<TESNPC, void, BGSOutfit *, bool>::~NativeFunction2();
template bool BSScript::NativeFunction0<TESNPC, int>::StubHandler<int, 0, BSScript::NativeFunction0<TESNPC, int>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESNPC, unsigned int>::StubHandler<unsigned int, 0, BSScript::NativeFunction0<TESNPC, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESNPC, Actor *>::StubHandler<Actor *, 0, BSScript::NativeFunction0<TESNPC, Actor *>::DummyStruct>::CallStub(BSScript::Variable &, Actor * (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESNPC, BGSListForm *>::StubHandler<BGSListForm *, 0, BSScript::NativeFunction0<TESNPC, BGSListForm *>::DummyStruct>::CallStub(BSScript::Variable &, BGSListForm * (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESNPC, TESClass *>::StubHandler<TESClass *, 0, BSScript::NativeFunction0<TESNPC, TESClass *>::DummyStruct>::CallStub(BSScript::Variable &, TESClass * (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESNPC, TESRace *>::StubHandler<TESRace *, 0, BSScript::NativeFunction0<TESNPC, TESRace *>::DummyStruct>::CallStub(BSScript::Variable &, TESRace * (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESNPC, void, BGSOutfit *, bool>::StubHandler<void, BGSOutfit *, bool, 0, BSScript::NativeFunction2<TESNPC, void, BGSOutfit *, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *, BGSOutfit *, bool), BGSOutfit *, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESNPC, void, bool>::StubHandler<void, bool, 0, BSScript::NativeFunction1<TESNPC, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESNPC, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<TESNPC, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESNPC *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::Variable BSScript::TypeTraits<BGSListForm *>::CreateVarFromValue(BGSListForm *, BSScript::IVirtualMachine &);
template BSScript::Variable BSScript::TypeTraits<TESClass *>::CreateVarFromValue(TESClass *, BSScript::IVirtualMachine &);
template TESNPC * BSScript::TypeTraits<TESNPC *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESNPC, int>::HasStub() const;
template bool BSScript::NativeFunction0<TESNPC, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<TESNPC, Actor *>::HasStub() const;
template bool BSScript::NativeFunction0<TESNPC, BGSListForm *>::HasStub() const;
template bool BSScript::NativeFunction0<TESNPC, TESClass *>::HasStub() const;
template bool BSScript::NativeFunction0<TESNPC, TESRace *>::HasStub() const;
template bool BSScript::NativeFunction0<TESNPC, bool>::HasStub() const;
template bool BSScript::NativeFunction1<TESNPC, void, bool>::HasStub() const;
template bool BSScript::NativeFunction2<TESNPC, void, BGSOutfit *, bool>::HasStub() const;
template bool BSScript::SelfTraits<TESNPC>::IsValid(TESNPC *&);
template bool BSScript::NativeFunction0<TESNPC, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESNPC, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESNPC, Actor *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESNPC, BGSListForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESNPC, TESClass *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESNPC, TESRace *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESNPC, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESNPC, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESNPC, void, BGSOutfit *, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<TESClass *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSListForm const *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESClass const *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<TESNPC *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template TESNPC * BSScript::SelfTraits<TESNPC>::TypeToPointer(TESNPC *&);

#ifdef BETAVERSION
template struct Emit<void (TESActorBaseData::*)(bool), &TESActorBaseData::SetInvulnerable>;
template struct Emit<void (TESActorBaseData::*)(bool), &TESActorBaseData::SetProtected>;
#endif
