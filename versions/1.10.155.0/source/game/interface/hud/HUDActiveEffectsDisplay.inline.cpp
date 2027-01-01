// The inline functions and templates of headers that the original's compiler wrote out for HUDActiveEffectsDisplay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) String; }
namespace Scaleform { struct __declspec(dllexport) AtomicOpsRaw_4ByteImpl; }
namespace Scaleform { class __declspec(dllexport) Memory; }
class __declspec(dllexport) HUDComponentBase;

#include <memory>
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_string.h"
#ifdef BETAVERSION
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_array.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::Add<BSGFxShaderFXTarget *>(BSGFxShaderFXTarget *);
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::ConstructItems<BSGFxShaderFXTarget *>(unsigned int, unsigned int, BSGFxShaderFXTarget *);
template BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>();
template std::_Unique_ptr_base<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>, 1>::_Unique_ptr_base(BSGFxShaderFXTarget *);
template std::default_delete<BSGFxShaderFXTarget>::default_delete<BSGFxShaderFXTarget>();
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::unique_ptr(BSGFxShaderFXTarget *);
template BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::~BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>();
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> & BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template long Scaleform::AtomicOps<long>::ExchangeAdd_NoSync(long volatile *, long);
template void Scaleform::AllocatorBaseGH<2>::Free(void *);
template std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>> & BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>, BSTArrayHeapAllocator>::GetLast();
template struct Emit<void (Scaleform::String::DataDesc::*)(), &Scaleform::String::DataDesc::Release>;

#ifdef BETAVERSION
template Scaleform::ArrayDataBase<Scaleform::GFx::MemberValue, Scaleform::AllocatorGH_CPP<Scaleform::GFx::MemberValue, 2>, Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::GFx::MemberValue, Scaleform::AllocatorGH_CPP<Scaleform::GFx::MemberValue, 2>, Scaleform::ArrayDefaultPolicy>();
template BSGFxShaderFXTarget & std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::operator*() const;
#endif
