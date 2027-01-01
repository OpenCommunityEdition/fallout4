// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace GameScript { struct __declspec(dllexport) SuspendedScript; }
class __declspec(dllexport) BGSBribeNPCEvent;
class __declspec(dllexport) BGSCraftItemEvent;
class __declspec(dllexport) BGSFavorEvent;
class __declspec(dllexport) BGSFlatterNPCEvent;
class __declspec(dllexport) BGSIntimidateNPCEvent;
class __declspec(dllexport) BGSPlayerGetsFavorEvent;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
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
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamescriptutils.local.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESObjectREFR)(const TESObjectREFR *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESObjectREFR>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_TESForm)(const TESForm *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<TESForm>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSLocation)(const BGSLocation *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSLocation>;
BSScript::Variable (*pBSScript_Internal_CreateVarFromValue_BGSKeyword)(const BGSKeyword *, BSScript::IVirtualMachine &) = &BSScript::Internal::CreateVarFromValue<BGSKeyword>;
void (*pBSScript_Internal_BindCObject_TESObjectREFR)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESObjectREFR *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESObjectREFR>;
void (*pBSScript_Internal_BindCObject_TESForm)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const TESForm *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<TESForm>;
void (*pBSScript_Internal_BindCObject_BGSLocation)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSLocation *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSLocation>;
void (*pBSScript_Internal_BindCObject_BGSKeyword)(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, const BGSKeyword *, const BSScript::IObjectHandlePolicy &, BSScript::IVirtualMachine &) = &BSScript::Internal::BindCObject<BGSKeyword>;
template void BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>::ConstructItems<GameScript::SuspendedScript const &>(unsigned int, unsigned int, GameScript::SuspendedScript const &);
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[49]>(char const (&)[49], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[50]>(char const (&)[50], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[68]>(char const (&)[68], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSStaticStringT<520>::BSStaticStringT();
template BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArrayConstIterator<GameScript::SuspendedScript>::BSTArrayConstIterator(GameScript::SuspendedScript const *);
template FixedLengthMemoryManagementPol<char, 520>::FixedLengthMemoryManagementPol();
template BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArrayConstIterator<GameScript::SuspendedScript>::~BSTArrayConstIterator();
template FixedLengthMemoryManagementPol<char, 520>::~FixedLengthMemoryManagementPol();
template bool BSTArrayConstIterator<GameScript::SuspendedScript>::operator!=(BSTArrayConstIterator<GameScript::SuspendedScript> const &) const;
template GameScript::SuspendedScript const & BSTArrayConstIterator<GameScript::SuspendedScript>::operator*() const;
template BSTArrayConstIterator<GameScript::SuspendedScript> & BSTArrayConstIterator<GameScript::SuspendedScript>::operator++();
template unsigned int BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>::Add(GameScript::SuspendedScript const &);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 520>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template BSScript::Variable BSScript::TypeTraits<BGSKeyword const *>::CreateVarFromValue(BGSKeyword const *, BSScript::IVirtualMachine &);
template void FixedLengthMemoryManagementPol<char, 520>::Deallocate(char *&);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::Init();
template unsigned __int64 BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::QString() const;
template BSScript::TypeInfo BSScript::TypeTraits<BGSKeyword const *>::QTypeInfo(BSScript::IVirtualMachine &);
template int BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template int BSStringT<char, 520, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template BSTArrayConstIterator<GameScript::SuspendedScript> BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<GameScript::SuspendedScript> BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>::end() const;
