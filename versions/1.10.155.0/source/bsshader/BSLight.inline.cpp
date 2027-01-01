// The inline functions and templates of headers that the original's compiler wrote out for BSLight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4X4A; }
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) NiLight;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadermanager.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"

template unsigned int BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::Add<BSMultiBoundRoom *>(BSMultiBoundRoom *);
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::ConstructItems<BSMultiBoundRoom *>(unsigned int, unsigned int, BSMultiBoundRoom *);
template unsigned int Find<BSMultiBoundNode *, ArrayEqualFunctor<BSMultiBoundNode *, BSMultiBoundRoom *>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &, unsigned int, ArrayEqualFunctor<BSMultiBoundNode *, BSMultiBoundRoom *> const &);
template unsigned int Find<BSMultiBoundNode *, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &);
template BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPortal *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSPortal *>::BSTArrayConstIterator(BSPortal *const *);
template BSTArrayIterator<BSPortal *>::BSTArrayIterator(BSPortal **);
template NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::NiTListBase();
template BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPortal *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSPortal *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPortal *>::~BSTArrayIterator();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::~NiTListBase();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::~NiTPointerListBase();
template bool NiPointer<BSFadeNode>::operator==(NiPointer<BSFadeNode> const &) const;
template bool BSTArrayConstIterator<BSPortal *>::operator!=(BSTArrayConstIterator<BSPortal *> const &) const;
template BSPortal *& BSTArrayIterator<BSPortal *>::operator*() const;
template BSTArrayIterator<BSPortal *> & BSTArrayIterator<BSPortal *>::operator++();
template bool ArrayEqualFunctor<BSMultiBoundNode *, BSMultiBoundRoom *>::operator()(BSMultiBoundNode *const &, BSMultiBoundRoom *const &) const;
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::AddHead(NiPointer<BSFadeNode> const &);
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::AddNodeHead(NiTListItem<NiPointer<BSFadeNode>> *);
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::AddNodeTail(NiTListItem<NiPointer<BSFadeNode>> *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::AddTail(NiPointer<BSFadeNode> const &);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::DeleteItem(NiTListItem<NiPointer<BSFadeNode>> *);
template void * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::FindPos(NiPointer<BSFadeNode> const &, void *) const;
template BSMultiBoundNode *const & BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void * NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::GetHeadPos() const;
template NiPointer<BSFadeNode> const & NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::GetNext(void *&) const;
template void BSTArray<BSLight *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::MoveToBefore(void *, void *);
template NiTListItem<NiPointer<BSFadeNode>> * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::NewItem();
template void BSTArray<BSLight *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::RemoveAll();
template void BSTArray<BSLight *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template NiPointer<BSFadeNode> NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::RemoveHead();
template NiPointer<BSFadeNode> NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::RemovePos(void *&);
template NiPointer<BSFadeNode> NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::RemoveTail();
template BSTArrayIterator<BSPortal *> BSTArray<BSPortal *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPortal *> BSTArray<BSPortal *, BSTArrayHeapAllocator>::end();
