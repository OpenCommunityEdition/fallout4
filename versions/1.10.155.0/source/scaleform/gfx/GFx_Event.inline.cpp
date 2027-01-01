// The inline functions and templates of headers that the original's compiler wrote out for GFx_Event.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) KeyModifiers; }

#include "scaleform/gfx/gfx_event.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_keycodes.h"
#include "scaleform/kernel/sf_refcount.h"

template Scaleform::RefCountBase<Scaleform::GFx::KeyboardState, 2>::RefCountBase();
