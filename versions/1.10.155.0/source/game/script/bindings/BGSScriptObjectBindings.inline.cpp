// The inline functions and templates of headers that the original's compiler wrote out for BGSScriptObjectBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) TypeInfo; }
namespace BSScript { class __declspec(dllexport) Object; }
namespace BSScript { class __declspec(dllexport) Variable; }
namespace BSScript { class __declspec(dllexport) Array; }

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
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
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template void BSScript::ArrayWrapper<BSScript::Variable>::GetArrayCopy<BSScrapArrayAllocator>(BSTArray<BSScript::Variable, BSScrapArrayAllocator> &, BSScript::IVirtualMachine &) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[55]>(char const (&)[55], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[56]>(char const (&)[56], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[58]>(char const (&)[58], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[62]>(char const (&)[62], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[63]>(char const (&)[63], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[65]>(char const (&)[65], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[69]>(char const (&)[69], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[75]>(char const (&)[75], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper(BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper(BSScript::ArrayWrapper<BSScript::Variable> const &);
template BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BSAutoLock<BSScript::Array, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSScript::Array &);
template BSAutoLockDefaultPolicy<BSScript::Array>::BSAutoLockDefaultPolicy();
template BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSScript::NativeFunction0<BSScript::Object, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<BSScript::Object, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::Object, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &>::NativeFunction1(char const *, char const *, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::Object, void, BSFixedString const &>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::Object, void, TESForm *>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BSScript::Object, bool, BSFixedString const &>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::Variable>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::Variable), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, float, unsigned int), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSFixedString const &>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSScript::Object *>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, Actor *, TESObjectREFR *>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, Actor *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, BSFixedString const &>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *>::NativeFunction2(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, TESObjectREFR *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::Variable), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::NativeFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object *, BSScript::Object *, float>::NativeFunction3(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, bool>::NativeFunction4(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, TESForm *, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction4<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &>::NativeFunction4(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction9<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool>::NativeFunction9(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction1<BSScript::Object, BSScript::Variable, BSFixedString const &>::NativeLatentFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction2<BSScript::Object, BSScript::Variable, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::NativeLatentFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeLatentFunction2<BSScript::Object, void, BSFixedString const &, BSScript::Variable>::NativeLatentFunction2(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::Variable), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSAutoLock<BSScript::Array, ::BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLockDefaultPolicy<BSScript::Array>::~BSAutoLockDefaultPolicy();
template BSScript::NativeFunction0<BSScript::Object, void>::~NativeFunction0();
template BSScript::NativeFunction0<BSScript::Object, bool>::~NativeFunction0();
template BSScript::NativeFunction1<BSScript::Object, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::Object, void, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object *>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::Object, void, TESForm *>::~NativeFunction1();
template BSScript::NativeFunction1<BSScript::Object, bool, BSFixedString const &>::~NativeFunction1();
template BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, int>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::Variable>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSFixedString const &>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSScript::Object *>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, void, Actor *, TESObjectREFR *>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, BSFixedString const &>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::~NativeFunction2();
template BSScript::NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::~NativeFunction2();
template BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object *, BSScript::Object *, float>::~NativeFunction3();
template BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, bool>::~NativeFunction4();
template BSScript::NativeFunction4<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &>::~NativeFunction4();
template BSScript::NativeFunction9<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool>::~NativeFunction9();
template BSScript::NativeLatentFunction1<BSScript::Object, BSScript::Variable, BSFixedString const &>::~NativeLatentFunction1();
template BSScript::NativeLatentFunction2<BSScript::Object, BSScript::Variable, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::~NativeLatentFunction2();
template BSScript::NativeLatentFunction2<BSScript::Object, void, BSFixedString const &, BSScript::Variable>::~NativeLatentFunction2();
template BSScript::Array & BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::Array * BSTSmartPointerIntrusiveRefCount<BSScript::Array>::Acquire(BSScript::Array *);
template bool BSScript::NativeFunction1<BSScript::Object, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &>::StubHandler<BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &, 0, BSScript::NativeFunction1<BSScript::Object, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::Object, void>::StubHandler<void, 0, BSScript::NativeFunction0<BSScript::Object, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::Object, void, BSFixedString const &>::StubHandler<void, BSFixedString const &, 0, BSScript::NativeFunction1<BSScript::Object, void, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, int>::StubHandler<void, BSFixedString const &, int, 0, BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, int), BSFixedString const &, int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::StubHandler<void, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, 0, BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::Variable>::StubHandler<void, BSFixedString const &, BSScript::Variable, 0, BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::Variable>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::Variable), BSFixedString const &, BSScript::Variable, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::StubHandler<void, unsigned int, 0, BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, unsigned int), unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::StubHandler<void, float, unsigned int, 0, BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, float, unsigned int), float, unsigned int, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, Actor *, TESObjectREFR *>::StubHandler<void, Actor *, TESObjectREFR *, 0, BSScript::NativeFunction2<BSScript::Object, void, Actor *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, Actor *, TESObjectREFR *), Actor *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object *>::StubHandler<void, BSScript::Object *, 0, BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *), BSScript::Object *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSFixedString const &>::StubHandler<void, BSScript::Object *, BSFixedString const &, 0, BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSFixedString const &), BSScript::Object *, BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSScript::Object *>::StubHandler<void, BSScript::Object *, BSScript::Object *, 0, BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSScript::Object *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *), BSScript::Object *, BSScript::Object *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object *, BSScript::Object *, float>::StubHandler<void, BSScript::Object *, BSScript::Object *, float, 0, BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object *, BSScript::Object *, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, float), BSScript::Object *, BSScript::Object *, float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction9<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool>::StubHandler<void, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool, 0, BSScript::NativeFunction9<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool), BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, bool>::StubHandler<void, BSScript::Object *, BSScript::Object *, TESForm *, bool, 0, BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, bool>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, TESForm *, bool), BSScript::Object *, BSScript::Object *, TESForm *, bool, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::Object, void, TESForm *>::StubHandler<void, TESForm *, 0, BSScript::NativeFunction1<BSScript::Object, void, TESForm *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESForm *), TESForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, BSFixedString const &>::StubHandler<void, TESObjectREFR *, BSFixedString const &, 0, BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, BSFixedString const &), TESObjectREFR *, BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *>::StubHandler<void, TESObjectREFR *, TESObjectREFR *, 0, BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, TESObjectREFR *), TESObjectREFR *, TESObjectREFR *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction4<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &>::StubHandler<void, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &, 0, BSScript::NativeFunction4<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &), TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<BSScript::Object, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<BSScript::Object, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<BSScript::Object, bool, BSFixedString const &>::StubHandler<bool, BSFixedString const &, 0, BSScript::NativeFunction1<BSScript::Object, bool, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &), BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::StubHandler<bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, 0, BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::StubHandler<bool, BSFixedString const &, BSScript::Variable, 0, BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSFixedString const &, BSScript::Variable), BSFixedString const &, BSScript::Variable, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::StubHandler<bool, BSScript::Object *, BSFixedString const &, 0, BSScript::NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSFixedString const &), BSScript::Object *, BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::StubHandler<bool, TESObjectREFR *, BSFixedString const &, 0, BSScript::NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, BSScript::Object *, TESObjectREFR *, BSFixedString const &), TESObjectREFR *, BSFixedString const &, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BSScript::ArrayWrapper<BSScript::Variable> BSScript::TypeTraits<BSScript::ArrayWrapper<BSScript::Variable>>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<BSScript::Variable> BSScript::TypeTraits<BSScript::ArrayWrapper<BSScript::Variable>>::GetFromStackFrame(BSScript::StackFrame const &, unsigned int, unsigned int, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction0<BSScript::Object, void>::HasStub() const;
template bool BSScript::NativeFunction0<BSScript::Object, bool>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::Object, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::Object, void, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object *>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::Object, void, TESForm *>::HasStub() const;
template bool BSScript::NativeFunction1<BSScript::Object, bool, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, int>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::Variable>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSScript::Object *>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, Actor *, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object *, BSScript::Object *, float>::HasStub() const;
template bool BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, bool>::HasStub() const;
template bool BSScript::NativeFunction4<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &>::HasStub() const;
template bool BSScript::NativeFunction9<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, TESForm *, int, int, int, int, bool>::HasStub() const;
template bool BSScript::SelfTraits<BSScript::Object>::IsValid(BSScript::Object *&);
template void BSAutoLockDefaultPolicy<BSScript::Array>::Lock(BSScript::Array &);
template bool BSScript::NativeFunction0<BSScript::Object, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<BSScript::Object, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::Object, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::Object, void, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::Object, void, TESForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<BSScript::Object, bool, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSFixedString const &, BSScript::Variable>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object *, BSScript::Object *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, Actor *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object *, BSScript::Object *, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object *, BSScript::Object *, TESForm *, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction4<BSScript::Object, void, TESObjectREFR *, TESObjectREFR *, BSFixedString const &, BSFixedString const &>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template BSScript::TypeInfo BSScript::TypeTraits<BSScript::ArrayWrapper<BSScript::Variable>>::QTypeInfo(BSScript::IVirtualMachine &);
template BSScript::Object * BSScript::SelfTraits<BSScript::Object>::TypeToPointer(BSScript::Object *&);
template void BSAutoLockDefaultPolicy<BSScript::Array>::Unlock(BSScript::Array &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0, const BSFixedString & a1) { ::new (p) GameScript::AnimCallbackMgr::AnimEvent(a0, a1); }
#pragma inline_depth()
