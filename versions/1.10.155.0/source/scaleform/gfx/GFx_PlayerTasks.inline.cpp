// The inline functions and templates of headers that the original's compiler wrote out for GFx_PlayerTasks.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadQueueEntryMT; } }

#include "scaleform/gfx/gfx_playertasks.h"
#include "scaleform/kernel/sf_refcount.h"

template Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>::Ptr<Scaleform::GFx::LoadBinaryTask>();
template Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>::Ptr<Scaleform::GFx::LoadVarsTask>();
template Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>::~Ptr<Scaleform::GFx::LoadBinaryTask>();
template Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>::~Ptr<Scaleform::GFx::LoadVarsTask>();
template Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask> const & Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>::operator=(Scaleform::GFx::LoadBinaryTask &);
template Scaleform::Ptr<Scaleform::GFx::LoadVarsTask> const & Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>::operator=(Scaleform::GFx::LoadVarsTask &);
template Scaleform::GFx::LoadBinaryTask * Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>::operator->() const;
template Scaleform::GFx::LoadVarsTask * Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>::operator->() const;
