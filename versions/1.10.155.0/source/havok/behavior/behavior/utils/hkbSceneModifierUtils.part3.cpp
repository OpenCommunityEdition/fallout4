#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include <windows.h>
#include <Windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1419b7f80
// hkbAttachmentSceneModifier::hkbAttachmentSceneModifier   hkbscenemodifierutils.cpp:27
namespace f4m_1419b7f90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142de8b50[];

Object* hkbAttachmentSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142de8b50;
    return apArg1;
}
}   // namespace f4m_1419b7f90

// @f4 0x1419b7fe0
// hkbAttachmentFixupSceneModifier::hkbAttachmentFixupSceneModifier   hkbscenemodifierutils.cpp:40
namespace f4m_1419b7ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142de8b80[];

Object* hkbAttachmentFixupSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142de8b80;
    return apArg1;
}
}   // namespace f4m_1419b7ff0

// @f4 0x1419b8040
// hkbRagdollSceneModifier::hkbRagdollSceneModifier   hkbscenemodifierutils.cpp:53
namespace f4m_1419b8050 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142de8bb0[];

Object* hkbRagdollSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142de8bb0;
    return apArg1;
}
}   // namespace f4m_1419b8050

// @f4 0x1419b81e0
// hkbCharacterControllerSceneModifier::hkbCharacterControllerSceneModifier   hkbscenemodifierutils.cpp:99
namespace f4m_1419b81f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142de8be0[];

Object* hkbCharacterControllerSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142de8be0;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_1419b81f0
