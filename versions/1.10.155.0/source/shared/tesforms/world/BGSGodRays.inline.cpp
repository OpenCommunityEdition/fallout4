// The inline functions and templates of headers that the original's compiler wrote out for BGSGodRays.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsgodrays.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool TESFile::GetChunkDataStructStream<BGSGodRays::GodRaysData>(BGSGodRays::GodRaysData &);
template ConcreteFormFactory<BGSGodRays, 157>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::~ConcreteObjectFormFactory();
template struct Emit<void (BGSGodRays::GodRaysData::*)(), &BGSGodRays::GodRaysData::Clear>;
template TESForm * ConcreteFormFactory<BGSGodRays, 157>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSGodRays, 157>::GetFormID() const;
template char const * ConcreteFormFactory<BGSGodRays, 157>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::GetObjectType() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSGodRays::GodRaysData(); }
#pragma inline_depth()
