// The inline functions and templates of headers that the original's compiler wrote out for BSGFxDisplayObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }

#include <new>
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_simd_sse.h"
#include "scaleform/render/render_matrix2x4.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void Scaleform::SIMD::SSE::InstructionSet::PrefetchObj<Scaleform::Render::Matrix2x4<float>>(Scaleform::Render::Matrix2x4<float> const *);
template Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::MemberValue, Scaleform::AllocatorGH_CPP<Scaleform::GFx::MemberValue, 2>, Scaleform::ArrayDefaultPolicy>>::ArrayBase();
template Scaleform::ArrayCPP<Scaleform::GFx::MemberValue, 2, Scaleform::ArrayDefaultPolicy>::ArrayCPP();
template Scaleform::ArrayData<Scaleform::GFx::MemberValue, Scaleform::AllocatorGH_CPP<Scaleform::GFx::MemberValue, 2>, Scaleform::ArrayDefaultPolicy>::ArrayData();
template Scaleform::ArrayDataBase<Scaleform::GFx::MemberValue, Scaleform::AllocatorGH_CPP<Scaleform::GFx::MemberValue, 2>, Scaleform::ArrayDefaultPolicy>::ArrayDataBase();
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(Scaleform::Render::Matrix2x4<float>::NoInitType);
template struct Emit<void (Scaleform::GFx::Value::DisplayInfo::*)(double), &Scaleform::GFx::Value::DisplayInfo::SetXRotation>;
template struct Emit<void (Scaleform::GFx::Value::DisplayInfo::*)(double), &Scaleform::GFx::Value::DisplayInfo::SetXScale>;
template struct Emit<void (Scaleform::GFx::Value::DisplayInfo::*)(double), &Scaleform::GFx::Value::DisplayInfo::SetYRotation>;
template struct Emit<void (Scaleform::GFx::Value::DisplayInfo::*)(double), &Scaleform::GFx::Value::DisplayInfo::SetYScale>;
template struct Emit<void (Scaleform::GFx::Value::DisplayInfo::*)(double), &Scaleform::GFx::Value::DisplayInfo::SetZScale>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, float a0, float a1) { ::new (p) BSGFxDisplayObject::InitialDisplayState(a0, a1); }
void EmitCall2(void *p) { ::new (p) BSGFxDisplayObject::InitialDisplayState(); }
#pragma inline_depth()
