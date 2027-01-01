// The inline functions and templates of headers that the original's compiler wrote out for SF_String.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { class __declspec(dllexport) String; }
namespace Scaleform { class __declspec(dllexport) StringDH; }
namespace Scaleform { class __declspec(dllexport) StringLH; }
namespace Scaleform { class __declspec(dllexport) StringDataPtr; }

#include "scaleform/kernel/sf_string.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (Scaleform::String::DataDesc::*)(), &Scaleform::String::DataDesc::AddRef>;
template struct Emit<unsigned __int64 (Scaleform::String::DataDesc::*)() const, &Scaleform::String::DataDesc::GetLengthFlag>;
template struct Emit<bool (Scaleform::String::DataDesc::*)() const, &Scaleform::String::DataDesc::LengthIsSize>;
