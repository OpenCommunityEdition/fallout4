#include "f4_common.h"


// @f4 0x142af8430
// `dynamic initializer for 'bhkRagdollPenetrationUtil::fDesiredVel''   bhkragdollpenetrationutil.cpp:51
namespace f4m_142af8440 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDesiredVel();
extern "C" uint8_t bhkRagdollPenetrationUtil_fDesiredVel[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af8440() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &bhkRagdollPenetrationUtil_fDesiredVel);
    etMemContextS = prev;
    atexit_f(destroy_fDesiredVel);
}
}   // namespace f4m_142af8440

// @f4 0x142af84a0
// `dynamic initializer for 'bhkRagdollPenetrationUtil::fDetectionUpdateTimeSec''   bhkragdollpenetrationutil.cpp:55
namespace f4m_142af84b0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDetectionUpdateTimeSec();
extern "C" uint8_t bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af84b0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec);
    etMemContextS = prev;
    atexit_f(destroy_fDetectionUpdateTimeSec);
}
}   // namespace f4m_142af84b0

// @f4 0x142af8510
// `dynamic initializer for 'bhkRagdollPenetrationUtil::fImpulseLimit''   bhkragdollpenetrationutil.cpp:53
namespace f4m_142af8520 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fImpulseLimit();
extern "C" uint8_t bhkRagdollPenetrationUtil_fImpulseLimit[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af8520() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &bhkRagdollPenetrationUtil_fImpulseLimit);
    etMemContextS = prev;
    atexit_f(destroy_fImpulseLimit);
}
}   // namespace f4m_142af8520
