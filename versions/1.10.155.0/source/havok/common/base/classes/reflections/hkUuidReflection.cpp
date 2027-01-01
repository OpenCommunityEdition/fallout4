#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8f10
// finishLoadedObjecthkUuid   hkuuidreflection.cpp:65
namespace f4m_141de8f20 {
void hkUuid_ctor(void* object);

void finishLoadedObjecthkUuid_f(void* object)
{
    if (object != 0)
        hkUuid_ctor(object);
}
}   // namespace f4m_141de8f20

// @f4 0x141de8f30
// cleanupLoadedObjecthkUuid   hkuuidreflection.cpp:71
namespace f4m_141de8f40 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkUuid_f() {
}
}   // namespace f4m_141de8f40

// @f4 0x141de8f40
// hkUuid::operator new   hkuuid.h:29
namespace f4m_141de8f50 {
class hkUuid {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkUuid::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8f50

// @f4 0x142b00e40
// `dynamic initializer for 'hkUuidClass''   hkuuidreflection.cpp:55
namespace f4m_142b00e50 {
extern unsigned char hkUuid_Members[];
extern unsigned char hkUuidClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkUuidClass()
{
    hkClass_ctor(hkUuidClass_f, "hkUuid", 0, 16, 0, 0, 0, 0, hkUuid_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b00e50
