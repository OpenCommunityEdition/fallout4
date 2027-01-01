// The inline functions and templates of headers that the original's compiler wrote out for HeapMH_AllocEngine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace HeapMH { struct __declspec(dllexport) TreeNodeAccessor; } }
namespace Scaleform { namespace HeapMH { struct __declspec(dllexport) NodeMH; } }
namespace Scaleform { namespace HeapMH { class __declspec(dllexport) RootMH; } }

#include "scaleform/kernel/heapmh/heapmh_root.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

template Scaleform::HeapMH::NodeMH * Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::Insert(Scaleform::HeapMH::NodeMH *);
template void Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH>::PushFront(Scaleform::HeapMH::PageMH *);
template void Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::Remove(Scaleform::HeapMH::NodeMH *, Scaleform::HeapMH::NodeMH *);
template void Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::Remove(Scaleform::HeapMH::NodeMH *);
