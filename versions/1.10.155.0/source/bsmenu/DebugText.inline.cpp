// The inline functions and templates of headers that the original's compiler wrote out for DebugText.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Color; } }
class __declspec(dllexport) IDebugText;
class __declspec(dllexport) DebugText;

#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/debugtext.local.h"
#include "bsmenu/idebugtext.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_types2d.h"
#ifdef BETAVERSION
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_context.h"
#include "scaleform/src/gfx/gfx_drawtext.h"
#endif

template void BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::ConstructItems<DebugText::sPrintData *const &>(unsigned int, unsigned int, DebugText::sPrintData *const &);
template BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<DebugText::sPrintData *>::BSTArrayConstIterator(DebugText::sPrintData *const *);
template BSTArrayIterator<DebugText::sPrintData *>::BSTArrayIterator(DebugText::sPrintData **);
template NiTListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::NiTListBase();
template BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<DebugText::sPrintData *>::~BSTArrayConstIterator();
template BSTArrayIterator<DebugText::sPrintData *>::~BSTArrayIterator();
template NiTListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::~NiTListBase();
template NiTPointerListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::~NiTPointerListBase();
template bool BSTArrayConstIterator<DebugText::sPrintData *>::operator!=(BSTArrayConstIterator<DebugText::sPrintData *> const &) const;
template DebugText::sPrintData *& BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::operator[](unsigned int);
template DebugText::sPrintData *& BSTArrayIterator<DebugText::sPrintData *>::operator*() const;
template BSTArrayIterator<DebugText::sPrintData *> & BSTArrayIterator<DebugText::sPrintData *>::operator++();
template Scaleform::Render::Point<float> const Scaleform::Render::Point<float>::operator+(Scaleform::Render::Size<float> const &) const;
template unsigned int BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::Add(DebugText::sPrintData *const &);
template unsigned int BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::Clear(bool);
template void DFALL<NiTListItem<DebugTextData *>>::Deallocate(void *);
template void NiTPointerListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::DeleteItem(NiTListItem<DebugTextData *> *);
template void BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void * NiTPointerListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::FindPos(DebugTextData *const &, void *) const;
template void * NiTListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::GetHeadPos() const;
template DebugTextData *const & NiTPointerListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::GetNext(void *&) const;
template float Scaleform::Render::Size<float>::HCenter() const;
template void NiTPointerListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::RemoveAll();
template DebugTextData * NiTPointerListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::RemoveHead();
template DebugTextData * NiTPointerListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::RemovePos(void *&);
template DebugTextData * NiTPointerListBase<DFALL<NiTListItem<DebugTextData *>>, DebugTextData *>::RemoveTail();
template void Scaleform::Render::Rect<float>::SetBottomRight(Scaleform::Render::Point<float> const &);
template void Scaleform::Render::Rect<float>::SetTopLeft(Scaleform::Render::Point<float> const &);
template BSTArrayIterator<DebugText::sPrintData *> BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<DebugText::sPrintData *> BSTArray<DebugText::sPrintData *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template Scaleform::Render::Point<float>::Point(float, float);
template Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::Ptr(Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData> const &);
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::Ptr();
template Scaleform::Render::Rect<float>::Rect();
template Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::~Ptr();
template Scaleform::GFx::DrawTextManager * Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator->() const;
template void Scaleform::Render::Point<float>::SetPoint(float, float);
template void Scaleform::Render::Rect<float>::SetRect(float, float, float, float);
template Scaleform::Render::Point<float> Scaleform::Render::Rect<float>::TopLeft() const;
#endif
