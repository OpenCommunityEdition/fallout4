// The inline functions and templates of headers that the original's compiler wrote out for BSScriptPropertyTypeInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { namespace Internal { class __declspec(dllexport) AutoPropGetFunction; } }
namespace BSScript { namespace Internal { class __declspec(dllexport) AutoPropSetFunction; } }

#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptpropertytypeinfo.h"
#include "bsscript/bsscripttypetraitsobject.inl"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<bool (*)(const BSScript::Variable &, BSScript::IVirtualMachine &), &BSScript::TypeTraits<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> >::TypeMatches>;
