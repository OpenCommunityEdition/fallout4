// The inline functions and templates of headers that the original's compiler wrote out for BGSTESFormBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgslistform.h"

template unsigned int BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Add<BGSKeyword *>(BGSKeyword *);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[32]>(char const (&)[32], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSScript::NativeFunction0<TESForm, int>::NativeFunction0(char const *, char const *, int (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESForm, unsigned int>::NativeFunction0(char const *, char const *, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESForm, void>::NativeFunction0(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction0<TESForm, bool>::NativeFunction0(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESForm, bool, BGSKeyword *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *, BGSKeyword *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<TESForm, bool, BGSListForm *>::NativeFunction1(char const *, char const *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *, BGSListForm *), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BGSKeyword const **, BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSScript::NativeFunction0<TESForm, int>::~NativeFunction0();
template BSScript::NativeFunction0<TESForm, unsigned int>::~NativeFunction0();
template BSScript::NativeFunction0<TESForm, void>::~NativeFunction0();
template BSScript::NativeFunction0<TESForm, bool>::~NativeFunction0();
template BSScript::NativeFunction1<TESForm, bool, BGSKeyword *>::~NativeFunction1();
template BSScript::NativeFunction1<TESForm, bool, BGSListForm *>::~NativeFunction1();
template bool BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BGSKeyword const *& BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Add(BGSKeyword const *&&);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template bool BSScript::NativeFunction0<TESForm, int>::StubHandler<int, 0, BSScript::NativeFunction0<TESForm, int>::DummyStruct>::CallStub(BSScript::Variable &, int (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESForm, unsigned int>::StubHandler<unsigned int, 0, BSScript::NativeFunction0<TESForm, unsigned int>::DummyStruct>::CallStub(BSScript::Variable &, unsigned int (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESForm, void>::StubHandler<void, 0, BSScript::NativeFunction0<TESForm, void>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction0<TESForm, bool>::StubHandler<bool, 0, BSScript::NativeFunction0<TESForm, bool>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *), BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESForm, bool, BGSKeyword *>::StubHandler<bool, BGSKeyword *, 0, BSScript::NativeFunction1<TESForm, bool, BGSKeyword *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *, BGSKeyword *), BGSKeyword *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template bool BSScript::NativeFunction1<TESForm, bool, BGSListForm *>::StubHandler<bool, BGSListForm *, 0, BSScript::NativeFunction1<TESForm, bool, BGSListForm *>::DummyStruct>::CallStub(BSScript::Variable &, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESForm *, BGSListForm *), BGSListForm *, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template void BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSScript::NativeFunction0<TESForm, int>::HasStub() const;
template bool BSScript::NativeFunction0<TESForm, unsigned int>::HasStub() const;
template bool BSScript::NativeFunction0<TESForm, void>::HasStub() const;
template bool BSScript::NativeFunction0<TESForm, bool>::HasStub() const;
template bool BSScript::NativeFunction1<TESForm, bool, BGSKeyword *>::HasStub() const;
template bool BSScript::NativeFunction1<TESForm, bool, BGSListForm *>::HasStub() const;
template bool BSScript::SelfTraits<TESForm>::IsValid(TESForm *&);
template bool BSScript::NativeFunction0<TESForm, int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESForm, unsigned int>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESForm, void>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction0<TESForm, bool>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESForm, bool, BGSKeyword *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::NativeFunction1<TESForm, bool, BGSListForm *>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template char const * BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSKeyword const *const * BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template TESForm * BSScript::SelfTraits<TESForm>::TypeToPointer(TESForm *&);
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<BGSKeyword const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
