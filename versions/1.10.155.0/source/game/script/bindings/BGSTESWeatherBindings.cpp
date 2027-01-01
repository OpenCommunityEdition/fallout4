#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/misc/taskqueueinterface.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/world/tesweather.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESWeatherBindings.cpp"
namespace GameScript { namespace { int mem_Weather_GetClassification(BSScript::IVirtualMachine *, unsigned int, TESWeather *); }}
namespace GameScript { namespace { void mem_Weather_SetActive(BSScript::IVirtualMachine *, unsigned int, TESWeather *, bool, bool); }}

namespace GameScript { namespace {

void mem_Weather_ForceActive(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESWeather *apSelf, bool arg1) {
    TaskQueueInterface::GetInstance()->QueueForceWeather(apSelf, arg1);
}

void mem_Weather_SetActive(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESWeather *apSelf, bool arg1, bool arg2) {
    Sky::GetInstance()->SetWeatherExternal(apSelf, arg1, arg2);
}

int mem_Weather_GetClassification(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, TESWeather *apSelf) {
    if (apSelf->IsPleasant())
        return 0;
    if (apSelf->IsCloudy())
        return 1;
    if (apSelf->IsRain())
        return 2;
    return apSelf->IsSnow() ? 3 : -1;
}

}}  // namespace GameScript

namespace GameScript {

void BindTESWeatherTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESWeather::uiTypeID, "Weather");
}

void BindTESWeatherToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 74);

    BIND_INLINE_STATIC_1(Weather, EnableAmbientParticles, void, bool, Sky::SetEffectsEnabled(arg1));
    BIND_INLINE_STATIC_1(Weather, FindWeather, TESWeather *, unsigned int, return Sky::GetInstance()->FindWeatherOfType(arg1));
    BIND_MEM(1, TESWeather, Weather, ForceActive, void, bool);
    BIND_MEM(0, TESWeather, Weather, GetClassification, int);
    BIND_INLINE_STATIC_0(Weather, GetCurrentWeather, TESWeather *, return Sky::GetInstance()->GetCurrentWeather());
    BIND_INLINE_STATIC_0(Weather, GetCurrentWeatherTransition, float, return Sky::GetInstance()->GetCurrentWeatherPct());
    BIND_INLINE_STATIC_0(Weather, GetOutgoingWeather, TESWeather *, return Sky::GetInstance()->GetLastWeather());
    BIND_INLINE_STATIC_0(Weather, GetSkyMode, unsigned int, return Sky::GetInstance()->GetMode());
    BIND_INLINE_STATIC_0(Weather, ReleaseOverride, void, Sky::GetInstance()->ReleaseWeatherOverride());
    BIND_MEM(2, TESWeather, Weather, SetActive, void, bool, bool);
}

}  // namespace GameScript
