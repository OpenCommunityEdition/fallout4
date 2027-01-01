#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8c40
// hkbDefaultMessageLog::staticClass   hkbdefaultmessagelogreflection.cpp:53
namespace f4m_141de8c50 {
extern unsigned char hkbDefaultMessageLogClass_f[];

void* hkbDefaultMessageLog_staticClass()
{
    return hkbDefaultMessageLogClass_f;
}
}   // namespace f4m_141de8c50

// @f4 0x141de8c50
// finishLoadedObjecthkbDefaultMessageLog   hkbdefaultmessagelogreflection.cpp:60
namespace f4m_141de8c60 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbDefaultMessageLog_f() {
}
}   // namespace f4m_141de8c60

// @f4 0x141de8c60
// cleanupLoadedObjecthkbDefaultMessageLog   hkbdefaultmessagelogreflection.cpp:66
namespace f4m_141de8c70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbDefaultMessageLog_f() {
}
}   // namespace f4m_141de8c70

// @f4 0x141de8c70
// hkbDefaultMessageLog::hkbDefaultMessageLog   hkbdefaultmessagelog.h:50
namespace f4m_141de8c80 {
struct Obj_141de8c80
{
    void* hkbDefaultMessageLog_ctor();
};

void* Obj_141de8c80::hkbDefaultMessageLog_ctor()
{
    return this;
}
}   // namespace f4m_141de8c80

// @f4 0x141de8c80
// hkbDefaultMessageLog::operator new   hkbdefaultmessagelog.h:23
namespace f4m_141de8c90 {
// src: PC_PDB_2019 0x141de8c90
class hkbDefaultMessageLog {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDefaultMessageLog::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141de8c90

// @f4 0x142b00a90
// `dynamic initializer for 'hkbDefaultMessageLogClass''   hkbdefaultmessagelogreflection.cpp:50
namespace f4m_142b00aa0 {
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern const char DAT_142e60590[]; // "hkbDefaultMessageLog"
extern hkClass hkbDefaultMessageLogClass_f;

void hkClass_ctor(
    hkClass* thisPtr,
    const char* className,
    const hkClass* parentClass,
    int objectSizeInBytes,
    const hkClass** implementedInterfaces,
    int numImplementedInterfaces,
    const hkClassEnum* declaredEnums,
    int numDeclaredEnums,
    const hkClassMember* declaredMembers,
    int numDeclaredMembers,
    const void* defaults,
    const hkCustomAttributes* attributes,
    uint32_t flags,
    uint32_t version);

// Dynamic initializer for hkbDefaultMessageLogClass // src: PDB 1.10.155
void init_hkbDefaultMessageLogClass(void)
{
    hkClass_ctor(
        &hkbDefaultMessageLogClass_f,
        DAT_142e60590,
        nullptr,
        1,
        nullptr,
        0,
        nullptr,
        0,
        nullptr,
        0,
        nullptr,
        nullptr,
        0,
        0);
}
}   // namespace f4m_142b00aa0
