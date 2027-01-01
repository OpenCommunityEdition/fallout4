// The inline functions and templates of headers that the original's compiler wrote out for GFx_PlayerTasks.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) LoadQueueEntryMT; } }

#include "scaleform/gfx/gfx_playertasks.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>::Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>::~Ptr();
template Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask> const & Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>::operator=(Scaleform::GFx::LoadBinaryTask &);
template Scaleform::Ptr<Scaleform::GFx::LoadVarsTask> const & Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>::operator=(Scaleform::GFx::LoadVarsTask &);
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>, Scaleform::GFx::LoadBinaryTask *>;
template struct EmitConversion<Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>, Scaleform::GFx::LoadVarsTask *>;
template Scaleform::GFx::LoadBinaryTask * Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask>::operator->() const;
template Scaleform::GFx::LoadVarsTask * Scaleform::Ptr<Scaleform::GFx::LoadVarsTask>::operator->() const;
