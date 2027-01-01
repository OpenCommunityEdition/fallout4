#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea3e0
// finishLoadedObjecthkbWorldEnums   hkbworldreflection.cpp:104
namespace f4m_141dea3f0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbWorldEnums_f() {
}
}   // namespace f4m_141dea3f0

// @f4 0x141dea3f0
// cleanupLoadedObjecthkbWorldEnums   hkbworldreflection.cpp:110
namespace f4m_141dea400 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbWorldEnums_f() {
}
}   // namespace f4m_141dea400

// @f4 0x141dea400
// hkbWorldEnums::hkbWorldEnums   hkbworld.h:37
namespace f4m_141dea410 {
struct Obj_141dea410
{
    void* hkbWorldEnums_ctor();
};

void* Obj_141dea410::hkbWorldEnums_ctor()
{
    return this;
}
}   // namespace f4m_141dea410

// @f4 0x141dea410
// hkbWorldEnums::operator new   hkbworld.h:34
namespace f4m_141dea420 {
// src: PC_PDB_2019 0x141dea420
class hkbWorldEnums {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbWorldEnums::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141dea420

// @f4 0x142b02300
// `dynamic initializer for 'hkbWorldEnumsClass''   hkbworldreflection.cpp:94
namespace f4m_142b02310 {
extern char hkbWorldEnumsEnums[];
extern char hkbWorldEnumsClass_f[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkbWorldEnums (hkClass_ctor).
void init_hkbWorldEnumsClass()
{
    hkClass_ctor(hkbWorldEnumsClass_f, "hkbWorldEnums", 0, 1, 0, 0, hkbWorldEnumsEnums, 2, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b02310
