// The inline functions and templates of headers that the original's compiler wrote out for hkbHandIkControlsModifierReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbHandIkControlData;
class __declspec(dllexport) hkbHandIkControlsModifier;

#include <new>
#include "havok/behavior/behavior/modifier/handik/hkbhandikcontroldata.h"
#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkEnum<hkbHandIkControlData::HandleChangeMode, signed char>::hkEnum();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbHandIkControlsModifier::Hand(a0); }
#pragma inline_depth()
