#include "f4_common.h"


// @f4 0x142af4f40
// `dynamic initializer for 'BSSceneGraph::fDefault1stPersonFOV''   bsscenegraph.cpp:34
namespace f4m_142af4f50 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDefault1stPersonFOV();
extern "C" uint8_t BSSceneGraph_fDefault1stPersonFOV[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af4f50() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSSceneGraph_fDefault1stPersonFOV);
    etMemContextS = prev;
    atexit_f(destroy_fDefault1stPersonFOV);
}
}   // namespace f4m_142af4f50

// @f4 0x142af4fb0
// `dynamic initializer for 'BSSceneGraph::fDefaultWorldFOV''   bsscenegraph.cpp:33
namespace f4m_142af4fc0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDefaultWorldFOV();
extern "C" uint8_t BSSceneGraph_fDefaultWorldFOV[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af4fc0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSSceneGraph_fDefaultWorldFOV);
    etMemContextS = prev;
    atexit_f(destroy_fDefaultWorldFOV);
}
}   // namespace f4m_142af4fc0

// @f4 0x142af5020
// `dynamic initializer for 'BSSceneGraph::fNear1stPersonDistance''   bsscenegraph.cpp:32
namespace f4m_142af5030 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fNear1stPersonDistance();
extern "C" uint8_t BSSceneGraph_fNear1stPersonDistance[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af5030() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSSceneGraph_fNear1stPersonDistance);
    etMemContextS = prev;
    atexit_f(destroy_fNear1stPersonDistance);
}
}   // namespace f4m_142af5030

// @f4 0x142af5090
// `dynamic initializer for 'BSSceneGraph::fNearDistance''   bsscenegraph.cpp:31
namespace f4m_142af50a0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fNearDistance();
extern "C" uint8_t BSSceneGraph_fNearDistance[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af50a0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSSceneGraph_fNearDistance);
    etMemContextS = prev;
    atexit_f(destroy_fNearDistance);
}
}   // namespace f4m_142af50a0

// @f4 0x142af5100
// `dynamic initializer for 'BSSceneGraph::fNoLODFarDistanceMax''   bsscenegraph.cpp:29
namespace f4m_142af5110 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fNoLODFarDistanceMax();
extern "C" uint8_t BSSceneGraph_fNoLODFarDistanceMax[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af5110() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSSceneGraph_fNoLODFarDistanceMax);
    etMemContextS = prev;
    atexit_f(destroy_fNoLODFarDistanceMax);
}
}   // namespace f4m_142af5110

// @f4 0x142af5170
// `dynamic initializer for 'BSSceneGraph::fNoLODFarDistanceMin''   bsscenegraph.cpp:28
namespace f4m_142af5180 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fNoLODFarDistanceMin();
extern "C" uint8_t BSSceneGraph_fNoLODFarDistanceMin[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af5180() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSSceneGraph_fNoLODFarDistanceMin);
    etMemContextS = prev;
    atexit_f(destroy_fNoLODFarDistanceMin);
}
}   // namespace f4m_142af5180

// @f4 0x142af51e0
// `dynamic initializer for 'BSSceneGraph::fNoLODFarDistancePct''   bsscenegraph.cpp:30
namespace f4m_142af51f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fNoLODFarDistancePct();
extern "C" uint8_t BSSceneGraph_fNoLODFarDistancePct[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142af51f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSSceneGraph_fNoLODFarDistancePct);
    etMemContextS = prev;
    atexit_f(destroy_fNoLODFarDistancePct);
}
}   // namespace f4m_142af51f0
