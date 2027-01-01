// The inline functions and templates of headers that the original's compiler wrote out for HeapMH_Root.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) LockSafe; }
namespace Scaleform { namespace HeapMH { struct __declspec(dllexport) MagicHeader; } }
namespace Scaleform { namespace HeapMH { class __declspec(dllexport) AllocEngineMH; } }

#include "scaleform/kernel/heapmh/heapmh_allocengine.h"
#include "scaleform/kernel/heapmh/heapmh_root.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_radixtree.h"

template Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH>::List();
template Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::RadixTree();
template Scaleform::HeapMH::PageMH * Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH>::GetFirst();
template bool Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH>::IsEmpty() const;
template void Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH>::PushBack(Scaleform::HeapMH::PageMH *);
template void Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH>::Remove(Scaleform::HeapMH::PageMH *);
