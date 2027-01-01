// The inline functions and templates of headers that the original's compiler wrote out for BGSTESQuestBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESQuest;
namespace GameScript { class __declspec(dllexport) QuestCallbackMgr; }

#include <limits>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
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
#include "bsscript/bsscriptnativelatentfunctionimpl.inl"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesglobal.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSBaseAlias)(const BGSBaseAlias *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSBaseAlias>;
void (*pBSScript_Internal_BindCObject_BGSBaseAlias)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSBaseAlias *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSBaseAlias>;
template BSScript::NativeFunction0<TESQuest, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESQuest, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESQuest, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESQuest, BGSBaseAlias *, unsigned int>::NativeFunction1(char const *, char const *, BGSBaseAlias * (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESQuest, void, bool>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESQuest, bool, int>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESQuest, bool, unsigned int>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESQuest, bool, TESGlobal *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, TESGlobal *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<TESQuest, void, unsigned int, bool>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<TESQuest, void, unsigned int, bool, bool>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int, bool, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction0<TESQuest, bool>::NativeLatentFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction1<TESQuest, bool, int>::NativeLatentFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESQuest, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<TESQuest, void>::~NativeFunction0();
template BSScript::NativeFunction0<TESQuest, bool>::~NativeFunction0();
template BSScript::NativeFunction1<TESQuest, BGSBaseAlias *, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<TESQuest, void, bool>::~NativeFunction1();
template BSScript::NativeFunction1<TESQuest, bool, int>::~NativeFunction1();
template BSScript::NativeFunction1<TESQuest, bool, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<TESQuest, bool, TESGlobal *>::~NativeFunction1();
template BSScript::NativeFunction2<TESQuest, void, unsigned int, bool>::~NativeFunction2();
template BSScript::NativeFunction3<TESQuest, void, unsigned int, bool, bool>::~NativeFunction3();
template BSScript::NativeLatentFunction0<TESQuest, bool>::~NativeLatentFunction0();
template BSScript::NativeLatentFunction1<TESQuest, bool, int>::~NativeLatentFunction1();
template bool BSScript::NativeFunction0<TESQuest, unsigned int>::StubHandler<unsigned int, 0, BSScript::NativeFunction0<TESQuest, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESQuest, BGSBaseAlias *, unsigned int>::StubHandler<BGSBaseAlias *, unsigned int, 0, BSScript::NativeFunction1<TESQuest, BGSBaseAlias *, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, BGSBaseAlias * (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESQuest, void>::StubHandler<void, 0, BSScript::NativeFunction0<TESQuest, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<TESQuest, void, unsigned int, bool>::StubHandler<void, unsigned int, bool, 0, BSScript::NativeFunction2<TESQuest, void, unsigned int, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int, bool), unsigned int, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<TESQuest, void, unsigned int, bool, bool>::StubHandler<void, unsigned int, bool, bool, 0, BSScript::NativeFunction3<TESQuest, void, unsigned int, bool, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int, bool, bool), unsigned int, bool, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESQuest, void, bool>::StubHandler<void, bool, 0, BSScript::NativeFunction1<TESQuest, void, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, bool), bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESQuest, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<TESQuest, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESQuest, bool, int>::StubHandler<bool, int, 0, BSScript::NativeFunction1<TESQuest, bool, int>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, int), int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESQuest, bool, unsigned int>::StubHandler<bool, unsigned int, 0, BSScript::NativeFunction1<TESQuest, bool, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESQuest, bool, TESGlobal *>::StubHandler<bool, TESGlobal *, 0, BSScript::NativeFunction1<TESQuest, bool, TESGlobal *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESQuest *, TESGlobal *), TESGlobal *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template GameScript::QuestCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::Create();
template BSScript::Variable BSScript::TypeTraits<BGSBaseAlias *>::CreateVarFromValue(BGSBaseAlias *, BSScript::IVirtualMachine &);
template void BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::Destroy(GameScript::QuestCallbackMgr *);
template TESGlobal * BSScript::TypeTraits<TESGlobal *>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<TESQuest, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<TESQuest, void>::HasStub() const;
template bool BSScript::NativeFunction0<TESQuest, bool>::HasStub() const;
template bool BSScript::NativeFunction1<TESQuest, BGSBaseAlias *, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<TESQuest, void, bool>::HasStub() const;
template bool BSScript::NativeFunction1<TESQuest, bool, int>::HasStub() const;
template bool BSScript::NativeFunction1<TESQuest, bool, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<TESQuest, bool, TESGlobal *>::HasStub() const;
template bool BSScript::NativeFunction2<TESQuest, void, unsigned int, bool>::HasStub() const;
template bool BSScript::NativeFunction3<TESQuest, void, unsigned int, bool, bool>::HasStub() const;
template void BSTSingletonSDM<GameScript::QuestCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>>>::InitSDM();
template bool BSScript::SelfTraits<TESQuest>::IsValid(TESQuest *&);
template void BSTSingletonSDM<GameScript::QuestCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>>>::KillSDM();
template bool BSScript::NativeFunction0<TESQuest, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESQuest, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESQuest, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESQuest, BGSBaseAlias *, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESQuest, void, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESQuest, bool, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESQuest, bool, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESQuest, bool, TESGlobal *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<TESQuest, void, unsigned int, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<TESQuest, void, unsigned int, bool, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template void * BSTSingletonSDMOpStaticBuffer<GameScript::QuestCallbackMgr>::QBuffer();
template BSScript::TypeInfo BSScript::TypeTraits<BGSBaseAlias *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<TESGlobal *>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::TypeInfo BSScript::TypeTraits<BGSBaseAlias const *>::QTypeInfo(BSScript::IVirtualMachine &);
template TESQuest * BSScript::SelfTraits<TESQuest>::TypeToPointer(TESQuest *&);
template struct Emit<unsigned short (*)(), &std::numeric_limits<unsigned short>::max>;
template struct Emit<unsigned short (*)(), &std::numeric_limits<unsigned short>::min>;
