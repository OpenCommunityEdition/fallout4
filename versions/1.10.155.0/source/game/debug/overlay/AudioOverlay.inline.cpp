// The inline functions and templates of headers that the original's compiler wrote out for AudioOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSImpactManager;
class __declspec(dllexport) BGSAcousticSpace;
class __declspec(dllexport) BSAudioDebugData;
class __declspec(dllexport) BGSSoundCategorySnapshot;
class __declspec(dllexport) BSIMusicType;
#endif

#ifdef BETAVERSION
#include <functional>
#include <xmemory0>
#include <xtr1common>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bsmusic/bsimusictype.h"
#include "game/misc/bgsimpactmanager.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
// template unsigned int BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::Add<char const *, int>(char const *, int);
#ifndef BETAVERSION
template void BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::ConstructItems<IBSButtonBar::ButtonDefinition const &>(unsigned int, unsigned int, IBSButtonBar::ButtonDefinition const &);
#endif
#ifndef BETAVERSION
template void BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::ConstructItems<char const *, int>(unsigned int, unsigned int, char const *, int);
#endif
#ifndef BETAVERSION
template IBSTextWidget & std::forward<IBSTextWidget &>(IBSTextWidget &);
#endif
#ifndef BETAVERSION
template BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::BSTArray(BSTArray<IBSTextWidget *, BSTArrayHeapAllocator> const &);
#endif
#ifndef BETAVERSION
template BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::BSTArray(BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator> const &);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSTextWidget *>::BSTArrayConstIterator(IBSTextWidget *const *);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSAudioDebugDataEntry>::BSTArrayConstIterator(BSAudioDebugDataEntry const *);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSButtonBar::ButtonDefinition>::BSTArrayConstIterator(IBSButtonBar::ButtonDefinition const *);
#endif
#ifndef BETAVERSION
template std::allocator<std::_Func_class<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
#endif
#ifndef BETAVERSION
template std::allocator<std::_Func_class<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSTextWidget *>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSAudioDebugDataEntry>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSButtonBar::ButtonDefinition>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template std::_Func_base<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
#endif
#ifndef BETAVERSION
template std::_Func_class<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
#endif
#ifndef BETAVERSION
template std::function<void (IBSTextWidget &, unsigned int)>::~function();
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<IBSTextWidget *>::operator!=(BSTArrayConstIterator<IBSTextWidget *> const &) const;
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<BSAudioDebugDataEntry>::operator!=(BSTArrayConstIterator<BSAudioDebugDataEntry> const &) const;
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<IBSButtonBar::ButtonDefinition>::operator!=(BSTArrayConstIterator<IBSButtonBar::ButtonDefinition> const &) const;
#endif
#ifndef BETAVERSION
template BSAudioDebugDataEntry const & BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#endif
#ifndef BETAVERSION
template IBSTextWidget *const & BSTArrayConstIterator<IBSTextWidget *>::operator*() const;
#endif
#ifndef BETAVERSION
template BSAudioDebugDataEntry const & BSTArrayConstIterator<BSAudioDebugDataEntry>::operator*() const;
#endif
#ifndef BETAVERSION
template IBSButtonBar::ButtonDefinition const & BSTArrayConstIterator<IBSButtonBar::ButtonDefinition>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSTextWidget *> & BSTArrayConstIterator<IBSTextWidget *>::operator++();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSAudioDebugDataEntry> & BSTArrayConstIterator<BSAudioDebugDataEntry>::operator++();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSButtonBar::ButtonDefinition> & BSTArrayConstIterator<IBSButtonBar::ButtonDefinition>::operator++();
#endif
#ifndef BETAVERSION
template void std::_Func_class<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(IBSTextWidget &, unsigned int) const;
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::Add(IBSButtonBar::ButtonDefinition const &);
#endif
#ifndef BETAVERSION
template struct Emit<const BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator> & (BSAudioDebugData::*)() const, &BSAudioDebugData::QSoundArray>;
#endif
#ifndef BETAVERSION
template bool BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
#endif
#ifndef BETAVERSION
template bool BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
#endif
#ifndef BETAVERSION
template bool std::_Func_class<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
#endif
#ifndef BETAVERSION
template void std::_Func_class<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
#endif
#ifndef BETAVERSION
template void std::_Func_class<void, IBSTextWidget &, unsigned int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSTextWidget *> BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::begin() const;
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSAudioDebugDataEntry> BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::begin() const;
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSButtonBar::ButtonDefinition> BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::begin() const;
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSTextWidget *> BSTArray<IBSTextWidget *, BSTArrayHeapAllocator>::end() const;
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BSAudioDebugDataEntry> BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::end() const;
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<IBSButtonBar::ButtonDefinition> BSTArray<IBSButtonBar::ButtonDefinition, BSTArrayHeapAllocator>::end() const;
#endif
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(BGSImpactManager::IBGSImpactHarvester *p) { p->BGSImpactManager::IBGSImpactHarvester::~IBGSImpactHarvester(); }
#endif
#pragma inline_depth()
