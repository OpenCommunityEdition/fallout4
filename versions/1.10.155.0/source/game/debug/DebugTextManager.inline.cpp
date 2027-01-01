// The inline functions and templates of headers that the original's compiler wrote out for DebugTextManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/debug/debugtextmanager.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "scaleform/render/render_matrix2x4.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template NiTMap<unsigned int, IDebugTextPage *>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::NiTMapBase(unsigned int);
template NiTMap<unsigned int, IDebugTextPage *>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::~NiTMapBase();
template void * DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>::Allocate();
template struct Emit<void (*)(int &, int, int), &BSWrap>;
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::ClearValue(NiTMapItem<unsigned int, IDebugTextPage *> *);
template void DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>::Deallocate(void *);
template void NiTMap<unsigned int, IDebugTextPage *>::DeleteItem(NiTMapItem<unsigned int, IDebugTextPage *> *);
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::GetAt(unsigned int, IDebugTextPage *&) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::GetCount() const;
template void * NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::GetFirstPos() const;
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::GetNext(void *&, unsigned int &, IDebugTextPage *&) const;
template float Scaleform::Render::Matrix2x4<float>::GetXScale() const;
template float Scaleform::Render::Matrix2x4<float>::GetYScale() const;
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::IsKeysEqual(unsigned int, unsigned int) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::KeyToHashIndex(unsigned int) const;
template NiTMapItem<unsigned int, IDebugTextPage *> * NiTMap<unsigned int, IDebugTextPage *>::NewItem();
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::RemoveAll();
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::RemoveAt(unsigned int);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::SetAt(unsigned int, IDebugTextPage *);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, IDebugTextPage *>>, unsigned int, IDebugTextPage *>::SetValue(NiTMapItem<unsigned int, IDebugTextPage *> *, unsigned int, IDebugTextPage *);
template float Scaleform::Render::Matrix2x4<float>::_sqrt(float);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
#ifdef BETAVERSION
void EmitCall1(void *p) { ::new (p) DebugTextManager::DTPEntry(); }
#endif
#pragma inline_depth()
