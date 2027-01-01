// The inline functions and templates of headers that the original's compiler wrote out for hkResourceHandleReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMemoryResourceContainer;
class __declspec(dllexport) hkMemoryResourceHandle;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/resourcedatabase/hkresourcehandle.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkMemoryResourceHandle::ExternalLink(a0); }
#pragma inline_depth()
