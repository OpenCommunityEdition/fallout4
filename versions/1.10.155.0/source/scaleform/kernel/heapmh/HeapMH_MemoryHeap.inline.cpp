// The inline functions and templates of headers that the original's compiler wrote out for HeapMH_MemoryHeap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) CounterStat; }
namespace Scaleform { class __declspec(dllexport) MemoryHeap; }
namespace Scaleform { class __declspec(dllexport) MemoryHeapMH; }
namespace Scaleform { class __declspec(dllexport) StatBag; }
namespace Scaleform { class __declspec(dllexport) Lock; }
namespace Scaleform { class __declspec(dllexport) LockSafe; }
namespace Scaleform { namespace HeapMH { struct __declspec(dllexport) TreeNodeAccessor; } }
namespace Scaleform { namespace HeapMH { class __declspec(dllexport) AllocEngineMH; } }
namespace Scaleform { namespace HeapMH { struct __declspec(dllexport) NodeMH; } }
namespace Scaleform { namespace HeapMH { class __declspec(dllexport) RootMH; } }

#include "scaleform/kernel/heapmh/heapmh_allocengine.h"
#include "scaleform/kernel/heapmh/heapmh_memoryheap.h"
#include "scaleform/kernel/heapmh/heapmh_root.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_radixtree.h"
#include "scaleform/kernel/sf_stats.h"

template Scaleform::HeapMH::NodeMH const * Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::FindGrEq(unsigned __int64) const;
template Scaleform::MemoryHeap * Scaleform::List<Scaleform::MemoryHeap, Scaleform::MemoryHeap>::GetFirst();
template Scaleform::MemoryHeap const * Scaleform::List<Scaleform::MemoryHeap, Scaleform::MemoryHeap>::GetFirst() const;
template Scaleform::HeapMH::NodeMH const * Scaleform::RadixTree<Scaleform::HeapMH::NodeMH, Scaleform::HeapMH::TreeNodeAccessor>::GetLeftmost(Scaleform::HeapMH::NodeMH const *);
template bool Scaleform::List<Scaleform::MemoryHeap, Scaleform::MemoryHeap>::IsNull(Scaleform::MemoryHeap const *) const;
template void Scaleform::List<Scaleform::MemoryHeap, Scaleform::MemoryHeap>::PushBack(Scaleform::MemoryHeap *);
template void Scaleform::List<Scaleform::MemoryHeap, Scaleform::MemoryHeap>::Remove(Scaleform::MemoryHeap *);
