// The inline functions and templates of headers that the original's compiler wrote out for InternalhkcdSimdTreeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkcdFourAabb;
struct __declspec(dllexport) hkcdSimdTree;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/types/hkcdfouraabb.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkcdSimdTree::Node(a0); }
#pragma inline_depth()
