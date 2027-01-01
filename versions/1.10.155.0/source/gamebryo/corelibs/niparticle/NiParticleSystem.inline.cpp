// The inline functions and templates of headers that the original's compiler wrote out for NiParticleSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiParticlesData;
class __declspec(dllexport) NiPSysData;
class __declspec(dllexport) NiPSysModifier;
class __declspec(dllexport) NiParticleSystem;

#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

template NiPointer<NiPSysModifier>::NiPointer(NiPSysModifier *);
template NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>();
template NiPointer<NiPSysModifier>::~NiPointer<NiPSysModifier>();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::~NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>();
template NiTPointerList<NiPointer<NiPSysModifier>>::~NiTPointerList<NiPointer<NiPSysModifier>>();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::~NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>();
template NiPointer<NiPSysModifier> & NiPointer<NiPSysModifier>::operator=(NiPointer<NiPSysModifier> const &);
template NiPointer<NiPSysModifier> & NiPointer<NiPSysModifier>::operator=(NiPSysModifier *);
template NiPSysModifier * NiPointer<NiPSysModifier>::Acquire(NiPSysModifier *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::AddHead(NiPointer<NiPSysModifier> const &);
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::AddNodeBefore(void *, NiTListItem<NiPointer<NiPSysModifier>> *);
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::AddNodeHead(NiTListItem<NiPointer<NiPSysModifier>> *);
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::AddNodeTail(NiTListItem<NiPointer<NiPSysModifier>> *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::AddTail(NiPointer<NiPSysModifier> const &);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::DeleteItem(NiTListItem<NiPointer<NiPSysModifier>> *);
template NiPointer<NiPSysModifier> const & NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::Get(void *) const;
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::GetNextPos(void *) const;
template void * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::InsertBefore(void *, NiPointer<NiPSysModifier> const &);
template NiTListItem<NiPointer<NiPSysModifier>> * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::NewItem();
template void NiPointer<NiPSysModifier>::Release(NiPSysModifier *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<NiPSysModifier>>::RemoveAll();
