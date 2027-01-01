// The inline functions and templates of headers that the original's compiler wrote out for hkbLayerGeneratorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbLayerGenerator;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char>::hkEnum();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbLayerGenerator::LayerInternalState(a0); }
#pragma inline_depth()
