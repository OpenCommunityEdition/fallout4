// The inline functions and templates of headers that the original's compiler wrote out for ContainerMenuBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Inventory3DManager;
class __declspec(dllexport) IMenu;

#include <memory>
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "game/interface/inventory3dmanager.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/objects/tesobject.h"

template int BSCompare<float>(float, float);
template void BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget, Scaleform::GFx::Movie, char const[22]>(std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> &, Scaleform::GFx::Movie &, char const (&)[22]);
template BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>();
template BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::~BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>();
template void BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
