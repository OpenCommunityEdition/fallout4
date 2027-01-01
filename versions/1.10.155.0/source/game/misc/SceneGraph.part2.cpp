#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x142aa3930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa3940 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa3940

// @f4 0x142aa3940
// `dynamic initializer for 'SceneGraph::ms_RTTI''   scenegraph.cpp:31
namespace f4m_142aa3950 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t SceneGraph_ms_RTTI;
extern uint8_t BSSceneGraph_ms_RTTI;
}

// src: string SceneGraph; registers this Gamebryo type.
void RegisterType_SceneGraph()
{
    NiRTTI_ctor(&SceneGraph_ms_RTTI, "SceneGraph", &BSSceneGraph_ms_RTTI);
}
}   // namespace f4m_142aa3950

// @f4 0x142bdc4e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdc4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdc4f0
