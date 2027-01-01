// The inline functions and templates of headers that the original's compiler wrote out for ContainerMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectCONT;

#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/objects/tesobjectcont.h"

template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[48]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[48]);
template unsigned int const & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::Insert(unsigned int, unsigned int const &);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::InsertUninitialized(unsigned int);
