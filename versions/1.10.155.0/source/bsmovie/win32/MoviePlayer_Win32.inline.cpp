// The inline functions and templates of headers that the original's compiler wrote out for MoviePlayer_Win32.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsautolock.h"
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template unsigned int BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::Add<BSTriShape *>(BSTriShape *);
template void BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::ConstructItems<BSTriShape *>(unsigned int, unsigned int, BSTriShape *);
template BSAutoLock<BSGraphics::Renderer, BSAutoLockDefaultPolicy>::BSAutoLock(BSGraphics::Renderer &);
template BSAutoLockDefaultPolicy<BSGraphics::Renderer>::BSAutoLockDefaultPolicy<BSGraphics::Renderer>();
template BSAutoLock<BSGraphics::Renderer, BSAutoLockDefaultPolicy>::~BSAutoLock<BSGraphics::Renderer, BSAutoLockDefaultPolicy>();
template BSAutoLockDefaultPolicy<BSGraphics::Renderer>::~BSAutoLockDefaultPolicy<BSGraphics::Renderer>();
template NiPointer<BSTriShape> & BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSAutoLockDefaultPolicy<BSGraphics::Renderer>::Lock(BSGraphics::Renderer &);
template void BSAutoLockDefaultPolicy<BSGraphics::Renderer>::Unlock(BSGraphics::Renderer &);
