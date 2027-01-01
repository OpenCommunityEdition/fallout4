// The inline functions and templates of headers that the original's compiler wrote out for hkRefCountedPropertiesReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRefCountedProperties;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/properties/hkrefcountedproperties.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkRefCountedProperties::Entry(a0); }
#pragma inline_depth()
