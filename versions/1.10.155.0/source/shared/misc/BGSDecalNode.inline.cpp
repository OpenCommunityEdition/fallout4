// The inline functions and templates of headers that the original's compiler wrote out for BGSDecalNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BGSDecalNode;
class __declspec(dllexport) BSTempEffectGeometryDecal;
class __declspec(dllexport) NiNode;

#include "bscore/bstarray.h"
#include "bsshader/bsshadermanager.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsdecalnode.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectgeometrydecal.h"

template unsigned int BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::Add<BSTempEffect *>(BSTempEffect *);
template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConstructItems<BSTempEffect *>(unsigned int, unsigned int, BSTempEffect *);
template bool NiPointer<BSTempEffect>::operator==(BSTempEffect *) const;
template NiPointer<BSTempEffect> & BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSTriShape>::operator BSTriShape *() const;
template BSTArrayConstIterator<NiPointer<BSTempEffect>> & BSTArrayConstIterator<NiPointer<BSTempEffect>>::operator--();
template unsigned int BSTArray<unsigned int, BSTArrayHeapAllocator>::Add(unsigned int &&);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<NiPointer<BSTempEffect>> BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::REnd();
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
