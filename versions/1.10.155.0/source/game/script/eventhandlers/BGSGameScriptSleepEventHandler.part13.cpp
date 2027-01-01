#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141355530
// BSScript::TypeTraits<TESObjectREFR &>::CreateVarFromValue   bsscripttypetraitsobject.inl:519
namespace f4m_141355540 {
struct ScriptObject;

void BSScript_Internal_CreateVarFromValue(ScriptObject* object);

// Initializes the object and returns it.
ScriptObject* BSScript_TypeTraits_CreateVarFromValue(ScriptObject* object)
{
    BSScript_Internal_CreateVarFromValue(object);
    return object;
}
}   // namespace f4m_141355540
