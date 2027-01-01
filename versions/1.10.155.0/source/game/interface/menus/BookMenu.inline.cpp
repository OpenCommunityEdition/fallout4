// The inline functions and templates of headers that the original's compiler wrote out for BookMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) RemapTable; }
class __declspec(dllexport) TESObjectBOOK;
namespace Interface3D { class __declspec(dllexport) Renderer; }

#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/bsscaleformexternaltexture.h"
#include "bsresource/bsresourceid.h"
#include "game/interface/interface3drenderer.h"
#include "shared/tesforms/objects/tesobjectbook.h"

template BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>();
template BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::~BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>();
template BSTSingletonImplicit<BSResource::RemapTable>::~BSTSingletonImplicit<BSResource::RemapTable>();
template BSScaleformExternalTexture & BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSResource::RemapTable & BSTSingletonImplicit<BSResource::RemapTable>::QInstance();
