// The inline functions and templates of headers that the original's compiler wrote out for Render_StateBag.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) State; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StateData; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) StateBag; } }

#include "scaleform/render/render_statebag.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<Scaleform::Render::StateData::Interface * (Scaleform::Render::StateData::Interface::*)(), &Scaleform::Render::StateData::Interface::getThis>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(Scaleform::Render::StateData::Interface *p) { p->Scaleform::Render::StateData::Interface::~Interface(); }
#pragma inline_depth()
