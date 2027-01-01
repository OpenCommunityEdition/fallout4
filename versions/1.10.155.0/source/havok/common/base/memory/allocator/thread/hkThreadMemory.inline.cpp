// The inline functions and templates of headers that the original's compiler wrote out for hkThreadMemory.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkThreadMemory;

#include <new>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/thread/hkthreadmemory.h"
#include "havok/source/common/base/memory/allocator/thread/hkthreadmemory.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template struct Emit<void * (hkThreadMemory::FreeList::*)(), &hkThreadMemory::FreeList::get>;
template struct Emit<void (hkThreadMemory::FreeList::*)(void *), &hkThreadMemory::FreeList::put>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkThreadMemory::FreeList(); }
#pragma inline_depth()
