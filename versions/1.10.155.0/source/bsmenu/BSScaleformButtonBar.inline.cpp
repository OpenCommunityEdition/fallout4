// The inline functions and templates of headers that the original's compiler wrote out for BSScaleformButtonBar.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) IBSButtonBar;
class __declspec(dllexport) BSScaleformButtonBar;
#endif

#ifdef BETAVERSION
#include <new>
#include "bscore/bscoremessage.h"
#include "bscore/bstarray.h"
#include "bsmenu/bsguioverlay.h"
#include "scaleform/kernel/sf_refcount.h"
#endif

#ifdef BETAVERSION
// template bool BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::CopyTo<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>(BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator> &) const;
template BSScaleformButtonBar & mustDerefHelper::mustDerefT<BSScaleformButtonBar>(BSScaleformButtonBar *, char const *);
#ifndef BETAVERSION
template BSScaleformButtonBar::GFx_FunctionHandler & mustDerefHelper::mustDerefT<BSScaleformButtonBar::GFx_FunctionHandler>(BSScaleformButtonBar::GFx_FunctionHandler *, char const *);
#endif
template IBSButtonBar & mustDerefHelper::mustDerefT<IBSButtonBar>(IBSButtonBar *, char const *);
#ifndef BETAVERSION
template Scaleform::Ptr<BSScaleformButtonBar::GFx_FunctionHandler>::Ptr(BSScaleformButtonBar::GFx_FunctionHandler &);
#endif
#ifndef BETAVERSION
template Scaleform::Ptr<BSScaleformButtonBar::GFx_FunctionHandler>::~Ptr();
#endif
#ifndef BETAVERSION
template BSScaleformButtonBar::GFx_FunctionHandler * Scaleform::Ptr<BSScaleformButtonBar::GFx_FunctionHandler>::operator->() const;
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::QAllocSize() const;
#endif
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p, BSGUIOverlay * a0, IBSButtonBar * a1, unsigned int a2, unsigned int a3) { ::new (p) IBSButtonBar::PressResult(a0, a1, a2, a3); }
#endif
#pragma inline_depth()
