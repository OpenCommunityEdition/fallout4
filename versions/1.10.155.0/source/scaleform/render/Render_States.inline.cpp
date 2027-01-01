// The inline functions and templates of headers that the original's compiler wrote out for Render_States.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) State; } }

#include <new>
#include "scaleform/render/render_statebag.h"
#include "scaleform/render/render_states.h"


// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) Scaleform::Render::MaskNodeState::Interface(); }
void EmitCall2(void *p) { ::new (p) Scaleform::Render::OrigScale9ParentState::Interface(); }
void EmitCall3(void *p, Scaleform::Render::StateType a0) { ::new (p) Scaleform::Render::StateData::Interface_RefCountImpl(a0); }
void EmitCall4(void *p, Scaleform::Render::StateType a0) { ::new (p) Scaleform::Render::StateData::Interface_Value(a0); }
void EmitCall5(Scaleform::Render::StateData::Interface_RefCountImpl *p, void * a0, Scaleform::Render::StateData::Interface::RefBehaviour a1) { p->Scaleform::Render::StateData::Interface_RefCountImpl::AddRef(a0, a1); }
void EmitCall6(Scaleform::Render::StateData::Interface_Value *p, void * a0, Scaleform::Render::StateData::Interface::RefBehaviour a1) { p->Scaleform::Render::StateData::Interface_Value::AddRef(a0, a1); }
void EmitCall7(Scaleform::Render::StateData::Interface_RefCountImpl *p, void * a0, Scaleform::Render::StateData::Interface::RefBehaviour a1) { p->Scaleform::Render::StateData::Interface_RefCountImpl::Release(a0, a1); }
void EmitCall8(Scaleform::Render::StateData::Interface_Value *p, void * a0, Scaleform::Render::StateData::Interface::RefBehaviour a1) { p->Scaleform::Render::StateData::Interface_Value::Release(a0, a1); }
#pragma inline_depth()
