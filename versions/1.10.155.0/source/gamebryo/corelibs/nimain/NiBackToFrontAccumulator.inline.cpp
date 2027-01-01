// The inline functions and templates of headers that the original's compiler wrote out for NiBackToFrontAccumulator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiVisibleArray;
class __declspec(dllexport) NiBackToFrontAccumulator;

#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nibacktofrontaccumulator.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/nimain/nivisiblearray.h"

template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::NiTListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::~NiTListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::~NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>();
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::AddNodeTail(NiTListItem<BSGeometry *> *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::AddTail(BSGeometry *const &);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::DeleteItem(NiTListItem<BSGeometry *> *);
template unsigned int NiTListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::GetSize() const;
template NiTListItem<BSGeometry *> * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::NewItem();
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::RemoveAll();
template BSGeometry * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSGeometry *>::RemoveHead();
