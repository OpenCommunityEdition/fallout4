// The inline functions and templates of headers that the original's compiler wrote out for HeapMH_AllocEngine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace HeapMH { struct __declspec(dllexport) TreeNodeAccessor; } }
namespace Scaleform { namespace HeapMH { struct __declspec(dllexport) NodeMH; } }
namespace Scaleform { namespace HeapMH { class __declspec(dllexport) RootMH; } }

#include <new>
#include "scaleform/kernel/heapmh/heapmh_root.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

template Scaleform::HeapMH::NodeMH * Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::Insert(Scaleform::HeapMH::NodeMH *);
template void Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH>::PushFront(Scaleform::HeapMH::PageMH *);
template void Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::Remove(Scaleform::HeapMH::NodeMH *, Scaleform::HeapMH::NodeMH *);
template void Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::Remove(Scaleform::HeapMH::NodeMH *);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Scaleform::LockSafe * a0) { ::new (p) Scaleform::LockSafe::TmpUnlocker(a0); }
void EmitCall2(Scaleform::LockSafe::TmpUnlocker *p) { p->Scaleform::LockSafe::TmpUnlocker::~TmpUnlocker(); }
#pragma inline_depth()
