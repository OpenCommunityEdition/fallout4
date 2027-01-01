#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedca0
// finishLoadedObjecthkbCameraShakeEventPayload   hkbcamerashakeeventpayloadreflection.cpp:111
namespace f4m_141dedcb0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e67a48;

void finishLoadedObjecthkbCameraShakeEventPayload_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e67a48;
    }
}
}   // namespace f4m_141dedcb0

// @f4 0x141dedcc0
// cleanupLoadedObjecthkbCameraShakeEventPayload   hkbcamerashakeeventpayloadreflection.cpp:117
namespace f4m_141dedcd0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCameraShakeEventPayload_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dedcd0

// @f4 0x141dedcd0
// getVtablehkbCameraShakeEventPayload   hkbcamerashakeeventpayloadreflection.cpp:121
namespace f4m_141dedce0 {
extern unsigned char DAT_142e67a48[];

void* getVtablehkbCameraShakeEventPayload_f()
{
    return DAT_142e67a48;
}
}   // namespace f4m_141dedce0

// @f4 0x142b03c60
// `dynamic initializer for 'hkbCameraShakeEventPayloadClass''   hkbcamerashakeeventpayloadreflection.cpp:101
namespace f4m_142b03c70 {
extern char hkbCameraShakeEventPayloadClass_f;
extern char hkbEventPayloadClass;
extern char hkbCameraShakeEventPayloadClass_Members;
extern char hkbCameraShakeEventPayload_Default;

extern void hkClass_ctor(char*, const char*, char*, int,
                           void*, int, void*, int, void*, int,
                           void*, void*, int, int);

void init_hkbCameraShakeEventPayloadClass()
{
    hkClass_ctor(&hkbCameraShakeEventPayloadClass_f, "hkbCameraShakeEventPayload", &hkbEventPayloadClass, 0x18,
                  0, 0, 0, 0,
                  &hkbCameraShakeEventPayloadClass_Members, 2,
                  &hkbCameraShakeEventPayload_Default, 0, 0, 0);
}
}   // namespace f4m_142b03c70

// @f4 0x142b03cd0
// `dynamic initializer for 'hkbCameraShakeEventPayloadTypeInfo''   hkbcamerashakeeventpayloadreflection.cpp:143
namespace f4m_142b03ce0 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbCameraShakeEventPayloadTypeInfo_f;
void finishLoadedObjecthkbCameraShakeEventPayload_2(void* object, int finishing);
void cleanupLoadedObjecthkbCameraShakeEventPayload_2(void* object);
const void* getVtablehkbCameraShakeEventPayload_f();

void init_hkbCameraShakeEventPayloadTypeInfo()
{
    const void* payloadVtable = getVtablehkbCameraShakeEventPayload_f();
    hkbCameraShakeEventPayloadTypeInfo_f.name = "hkbCameraShakeEventPayload";
    hkbCameraShakeEventPayloadTypeInfo_f.scopedName = "!hkbCameraShakeEventPayload";
    hkbCameraShakeEventPayloadTypeInfo_f.finish = finishLoadedObjecthkbCameraShakeEventPayload_2;
    hkbCameraShakeEventPayloadTypeInfo_f.cleanup = cleanupLoadedObjecthkbCameraShakeEventPayload_2;
    hkbCameraShakeEventPayloadTypeInfo_f.vtable = payloadVtable;
    hkbCameraShakeEventPayloadTypeInfo_f.objectSize = 0x18;
}
}   // namespace f4m_142b03ce0
