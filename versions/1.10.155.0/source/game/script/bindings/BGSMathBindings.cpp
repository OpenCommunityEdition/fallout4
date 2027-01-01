#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"

extern const float RAD_TO_DEG;
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSMathBindings.cpp"
namespace GameScript { namespace { float st_Math_acos(BSScript::IVirtualMachine *, unsigned int, void *, float); }}
namespace GameScript { namespace { float st_Math_asin(BSScript::IVirtualMachine *, unsigned int, void *, float); }}
namespace GameScript { namespace { int st_Math_Ceiling(BSScript::IVirtualMachine *, unsigned int, void *, float); }}
namespace GameScript { namespace { float st_Math_cos(BSScript::IVirtualMachine *, unsigned int, void *, float); }}
namespace GameScript { namespace { float st_Math_DegreesToRadians(BSScript::IVirtualMachine *, unsigned int, void *, float); }}
namespace GameScript { namespace { int st_Math_Floor(BSScript::IVirtualMachine *, unsigned int, void *, float); }}
namespace GameScript { namespace { float st_Math_pow(BSScript::IVirtualMachine *, unsigned int, void *, float, float); }}
namespace GameScript { namespace { float st_Math_sin(BSScript::IVirtualMachine *, unsigned int, void *, float); }}
namespace GameScript { namespace { float st_Math_tan(BSScript::IVirtualMachine *, unsigned int, void *, float); }}

namespace GameScript { namespace {

float st_Math_atan(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, float afValue) {
    return atanf(afValue) * RAD_TO_DEG;
}

int st_Math_Ceiling(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, float arg1) {
    return static_cast<int>(ceilf(arg1));
}

int st_Math_Floor(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, float arg1) {
    return static_cast<int>(floorf(arg1));
}

float st_Math_RadiansToDegrees(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, float afValue) {
    return RAD_TO_DEG * afValue;
}

}}  // namespace GameScript

namespace GameScript {

void BindMathToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 177);

    BIND_INLINE_STATIC_1(Math, abs, float, float, return fabs(arg1));
    apVM->SetCallableFromTasklets("Math", "abs", true);
    BIND_STATIC(1, Math, acos, float, float);
    apVM->SetCallableFromTasklets("Math", "acos", true);
    BIND_STATIC(1, Math, asin, float, float);
    apVM->SetCallableFromTasklets("Math", "asin", true);
    BIND_STATIC(1, Math, atan, float, float);
    apVM->SetCallableFromTasklets("Math", "atan", true);
    BIND_STATIC(1, Math, Ceiling, int, float);
    apVM->SetCallableFromTasklets("Math", "Ceiling", true);
    BIND_STATIC(1, Math, cos, float, float);
    apVM->SetCallableFromTasklets("Math", "cos", true);
    BIND_STATIC(1, Math, DegreesToRadians, float, float);
    apVM->SetCallableFromTasklets("Math", "DegreesToRadians", true);
    BIND_STATIC(1, Math, Floor, int, float);
    apVM->SetCallableFromTasklets("Math", "Floor", true);
    BIND_STATIC(2, Math, pow, float, float, float);
    apVM->SetCallableFromTasklets("Math", "pow", true);
    BIND_STATIC(1, Math, RadiansToDegrees, float, float);
    apVM->SetCallableFromTasklets("Math", "RadiansToDegrees", true);
    BIND_STATIC(1, Math, sin, float, float);
    apVM->SetCallableFromTasklets("Math", "sin", true);
    BIND_INLINE_STATIC_1(Math, sqrt, float, float, return sqrtf(arg1));
    apVM->SetCallableFromTasklets("Math", "sqrt", true);
    BIND_STATIC(1, Math, tan, float, float);
    apVM->SetCallableFromTasklets("Math", "tan", true);
}

}  // namespace GameScript
