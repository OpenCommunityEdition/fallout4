// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSShaderParticleGeometryDataBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptinternalvirtualmachine.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionimpl.inl"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/world/bgsshaderparticlegeometrydata.h"

template BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>::NativeFunction1(char const *, char const *, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSShaderParticleGeometryData *, float), BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>::~NativeFunction1();
template bool BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>::StubHandler<void, float, 0, BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>::DummyStruct>::CallStub(BSScript::Variable &, void (*)(BSScript::IVirtualMachine *, unsigned int, BGSShaderParticleGeometryData *, float), float, BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Variable &);
template BGSShaderParticleGeometryData * BSScript::TypeTraits<BGSShaderParticleGeometryData *>::ExtractFromVariable(BSScript::Variable const &, BSScript::IVirtualMachine &);
template bool BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>::HasStub() const;
template bool BSScript::SelfTraits<BGSShaderParticleGeometryData>::IsValid(BGSShaderParticleGeometryData *&);
template bool BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>::MarshallAndDispatch(BSScript::Variable &, BSScript::Internal::VirtualMachine &, unsigned int, BSScript::Variable &, BSScript::StackFrame const &) const;
template bool BSScript::TypeTraits<BGSShaderParticleGeometryData *>::TypeMatches(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BGSShaderParticleGeometryData * BSScript::SelfTraits<BGSShaderParticleGeometryData>::TypeToPointer(BGSShaderParticleGeometryData *&);
