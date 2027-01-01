// The inline functions and templates of headers that the original's compiler wrote out for hkVariableTweakingHelperReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVariableTweakingHelper;

#include <new>
#include "havok/behavior/utilities/variables/hkvariabletweakinghelper.h"
#include "havok/common/base/types/hkbasetypes.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkVariableTweakingHelper::BoolVariableInfo(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkVariableTweakingHelper::IntVariableInfo(a0); }
void EmitCall3(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkVariableTweakingHelper::RealVariableInfo(a0); }
void EmitCall4(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkVariableTweakingHelper::Vector4VariableInfo(a0); }
#pragma inline_depth()
