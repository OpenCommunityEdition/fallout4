#include "f4_common.h"


// @f4 0x1429a0e40
// `anonymous namespace'::`dynamic initializer for 'fMinDistToJogC''   bgsprocedurerange.cpp:277
namespace f4m_1429a0e50 {
struct SettingMgr_1429a0e50 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429a0e50* SettingT_pCollection;
extern uint8_t DAT_1436cc478;
void SettingT_InitCollection();
void destroy_fMinDistToJogC();
int atexit_f(void (*fn)());
}

// Initializes and registers the fMinDistToJog:Pathing INI setting under TLS context 0x63.
// src: reasoned name
int init_fMinDistToJogC() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(&DAT_1436cc478);
    etMemContextS = prev;
    return atexit_f(destroy_fMinDistToJogC);
}
}   // namespace f4m_1429a0e50

// @f4 0x1429a1310
// `anonymous namespace'::`dynamic initializer for 'fRangingRetainCurrentWaypointTimeoutSC''   bgsprocedurerange.cpp:173
namespace f4m_1429a1320 {
struct SettingMgr_1429a1320 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr_1429a1320* SettingT_pCollection_2;
extern uint8_t DAT_1436cc448;
void SettingT_InitCollection_2();
void destroy_fRangingRetainCurrentWaypointTimeoutSC();
int atexit_f(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_fRangingRetainCurrentWaypointTimeoutSC() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(&DAT_1436cc448);
    etMemContextS = prev;
    return atexit_f(destroy_fRangingRetainCurrentWaypointTimeoutSC);
}
}   // namespace f4m_1429a1320
