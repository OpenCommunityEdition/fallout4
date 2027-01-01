// The inline functions and templates of headers that the original's compiler wrote out for BGSInputEnableLayerBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSInputEnableLayer;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsdevices/bsinputenablemanager.h"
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
#include "game/script/bgsgamescripttypetraits.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_GameScript_Internal_BSInputEnableLayerWrapper)(const GameScript::Internal::BSInputEnableLayerWrapper *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<GameScript::Internal::BSInputEnableLayerWrapper>;
void (*pBSScript_Internal_BindCObject_GameScript_Internal_BSInputEnableLayerWrapper)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const GameScript::Internal::BSInputEnableLayerWrapper *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<GameScript::Internal::BSInputEnableLayerWrapper>;
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer *>::NativeFunction0(char const *, char const *, BSInputEnableLayer * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSInputEnableLayer, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSInputEnableLayer, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::NativeFunction11(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSInputEnableLayer, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer *>::~NativeFunction0();
template BSScript::NativeFunction0<BSInputEnableLayer, void>::~NativeFunction0();
template BSScript::NativeFunction0<BSInputEnableLayer, bool>::~NativeFunction0();
template BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::~NativeFunction11();
template BSScript::NativeFunction1<BSInputEnableLayer, void, bool>::~NativeFunction1();
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer *>::StubHandler<BSInputEnableLayer *, 1, BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer *>::DummyStruct>::CallStub(BSScript::Variable &, BSInputEnableLayer * (*)(BSScript::IVirtualMachine *, unsigned int, void *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSInputEnableLayer, void>::StubHandler<void, 0, BSScript::NativeFunction0<BSInputEnableLayer, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSInputEnableLayer, void, bool>::StubHandler<void, bool, 0, BSScript::NativeFunction1<BSInputEnableLayer, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::StubHandler<void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, 0, BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool), bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSInputEnableLayer, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<BSInputEnableLayer, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSInputEnableLayer *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::Variable BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *>::CreateVarFromValue(GameScript::Internal::BSInputEnableLayerWrapper *, BSScript::IVirtualMachine &);
template struct Emit<BSScript::Variable (*)(BSInputEnableLayer *, BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSInputEnableLayer *>::CreateVarFromValue>;
template GameScript::Internal::BSInputEnableLayerWrapper * BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template struct Emit<BSInputEnableLayer * (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSInputEnableLayer *>::ExtractFromVariable>;
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer *>::HasStub() const;
template bool BSScript::NativeFunction0<BSInputEnableLayer, void>::HasStub() const;
template bool BSScript::NativeFunction0<BSInputEnableLayer, bool>::HasStub() const;
template bool BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::HasStub() const;
template bool BSScript::NativeFunction1<BSInputEnableLayer, void, bool>::HasStub() const;
template bool BSScript::SelfTraits<BSInputEnableLayer>::IsValid(BSInputEnableLayer *&);
template bool BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSInputEnableLayer, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSInputEnableLayer, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSInputEnableLayer, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *>::QTypeInfo(BSScript::IVirtualMachine &);
template struct Emit<BSScript::TypeInfo (*)(BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSInputEnableLayer *>::QTypeInfo>;
template BSScript::TypeInfo BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper const *>::QTypeInfo(BSScript::IVirtualMachine &);
template bool BSScript::TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BSInputEnableLayer * BSScript::SelfTraits<BSInputEnableLayer>::TypeToPointer(BSInputEnableLayer *&);
