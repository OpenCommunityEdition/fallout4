#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <stdarg.h>
#include <emmintrin.h>

// @f4 0x1419f7c60
// hkbLuaBase::initLua   hkbluabase.cpp:63
namespace f4m_1419f7c70 {
void hkbLuaBase_openLuaStdLibs(void*);
void hkbLuaBase_openLuaBase(void*);
void hkbLuaBase_openLuaBehaviorBase(void*);
void hkbLuaBase_openLuaCharacterBase(void*);
void hkbLuaBase_openLuaModifierBase(void*);
void hkbLuaBase_openLuaUtilsBase(void*);
void* hkbLuaBase_openLua();
void* hkbLuaBase_convertToLuaState(void*);
void hkbLuaUser_openLuaUser(void*);

void* hkbLuaBase_initLua()
{
    void* result = hkbLuaBase_openLua();
    void* result2 = hkbLuaBase_convertToLuaState(result);
    if (result2 != 0)
    {
        hkbLuaBase_openLuaStdLibs(result2);
        hkbLuaBase_openLuaBase(result2);
        hkbLuaBase_openLuaBehaviorBase(result2);
        hkbLuaBase_openLuaCharacterBase(result2);
        hkbLuaBase_openLuaModifierBase(result2);
        hkbLuaBase_openLuaUtilsBase(result2);
        hkbLuaUser_openLuaUser(result2);
    }
    return result2;
}
}   // namespace f4m_1419f7c70

// @f4 0x1419f7cd0
// hkbLuaBase::closeLua   hkbluabase.cpp:88
namespace f4m_1419f7ce0 {
extern void hkbLuaBase_closeLuaDebugger(uint64_t);
extern uint64_t hkbLuaBase_convertToLuaState(void);
extern void hkbInternal_lua_close(uint64_t);

void hkbLuaBase_closeLua(void)
{
  uint64_t value1;

  value1 = hkbLuaBase_convertToLuaState();
  hkbLuaBase_closeLuaDebugger((uint64_t)(value1));
  hkbInternal_lua_close((uint64_t)(value1));
  return;
}
}   // namespace f4m_1419f7ce0

// @f4 0x1419f7d00
// hkbLuaBase::openLuaStdLibs   hkbluabase.cpp:101
namespace f4m_1419f7d10 {
void hkbInternal_luaL_openlibs();

void hkbLuaBase_openLuaStdLibs(void)
{
    hkbInternal_luaL_openlibs();
    return;
}
}   // namespace f4m_1419f7d10

// @f4 0x1419f7d10
// hkbLuaBase::openLuaBase   hkbluabase.cpp:129
namespace f4m_1419f7d20 {
void hkbLuaBase_registerFunction(void*, const char*, void (*)());
void hkbLuaBase_hklua_dofile();
void hkbLuaBase_hkVector4_open(void*);
void hkbLuaBase_hkQuaternion_open(void*);
void hkbLuaBase_hkQsTransform_open(void*);

void hkbLuaBase_openLuaBase(void* apArg1)
{
    hkbLuaBase_hkVector4_open(apArg1);
    hkbLuaBase_hkQuaternion_open(apArg1);
    hkbLuaBase_hkQsTransform_open(apArg1);
    hkbLuaBase_registerFunction(apArg1, "dofile", hkbLuaBase_hklua_dofile);
}
}   // namespace f4m_1419f7d20

// @f4 0x1419f7d50
// hkbLuaBase::openLuaBehaviorBase   hkbluabase.cpp:161
namespace f4m_1419f7d60 {
extern void hkbLuaBase_registerFunction(uint64_t, uint64_t, uint64_t);
extern void hkbLuaBase_hklua_hkbGetVariable(void);
extern void hkbLuaBase_hklua_hkbSetVariable(void);
extern void hkbLuaBase_hklua_hkbGetTimestep(void);

void hkbLuaBase_openLuaBehaviorBase(uint64_t argument1)
{
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetVariable"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetVariable)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbSetVariable"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbSetVariable)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetTimestep"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetTimestep)));
  return;
}
}   // namespace f4m_1419f7d60

// @f4 0x1419f7db0
// hkbLuaBase::openLuaCharacterBase   hkbluabase.cpp:223
namespace f4m_1419f7dc0 {
extern void hkbLuaBase_registerFunction(uint64_t, uint64_t, uint64_t);
extern void hkbLuaBase_hklua_hkbGetOldWorldFromModel(void);
extern void hkbLuaBase_hklua_hkbGetCharacterControllerVelocity(void);
extern void hkbLuaBase_hklua_hkbGetCharacterControllerIsSupported(void);
extern void hkbLuaBase_hklua_hkbGetCharacterControllerSupportingNormal(void);
extern void hkbLuaBase_hklua_hkbGetNumBones(void);
extern void hkbLuaBase_hklua_hkbGetBoneName(void);
extern void hkbLuaBase_hklua_hkbGetBoneParent(void);
extern void hkbLuaBase_hklua_hkbGetBoneIndex(void);
extern void hkbLuaBase_hklua_hkbGetOldBoneLocalSpace(void);
extern void hkbLuaBase_hklua_hkbGetOldBoneModelSpace(void);
extern void hkbLuaBase_hklua_hkbLoadAnimationAssets(void);
extern void hkbLuaBase_hklua_hkbUnloadAnimationAssets(void);
extern void hkbLuaBase_hklua_hkbAssignLineDockingTarget(void);
extern void hkbLuaBase_hklua_hkbAssignPlaneDockingTarget(void);
extern void hkbLuaBase_hklua_hkbAssignNullDockingTarget(void);
extern void hkbLuaBase_hklua_hkbGetUpAxis(void);

void hkbLuaBase_openLuaCharacterBase(uint64_t argument1)
{
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetNumBones"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetNumBones)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneName"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneName)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneIndex"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneIndex)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneParent"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneParent)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetOldBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetOldBoneLocalSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetOldBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetOldBoneModelSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetOldWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetOldWorldFromModel)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerVelocity"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetCharacterControllerVelocity)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerIsSupported"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetCharacterControllerIsSupported)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerSupportingNormal"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetCharacterControllerSupportingNormal)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbAssignPlaneDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbAssignPlaneDockingTarget)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbAssignLineDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbAssignLineDockingTarget)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbAssignNullDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbAssignNullDockingTarget)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbLoadAnimationAssets"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbLoadAnimationAssets)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbUnloadAnimationAssets"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbUnloadAnimationAssets)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetUpAxis"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetUpAxis)));
  return;
}
}   // namespace f4m_1419f7dc0

// @f4 0x1419f7f30
// hkbLuaBase::openLuaModifierBase   hkbluabase.cpp:2451
namespace f4m_1419f7f40 {
extern void hkbLuaBase_registerFunction(uint64_t, uint64_t, uint64_t);
extern void hkbLuaBase_hklua_hkbGetWorldFromModel(void);
extern void hkbLuaBase_hklua_hkbSetWorldFromModel(void);
extern void hkbLuaBase_hklua_hkbGetBoneLocalSpace(void);
extern void hkbLuaBase_hklua_hkbSetBoneLocalSpace(void);
extern void hkbLuaBase_hklua_hkbGetBoneModelSpace(void);
extern void hkbLuaBase_hklua_hkbSetBoneModelSpace(void);
extern void hkbLuaBase_hklua_hkbIsBoneValid(void);
extern void hkbLuaBase_hklua_hkbFireEvent(void);
extern void hkbLuaBase_hklua_hkbGetHandleEventName(void);
extern void hkbLuaBase_hklua_hkbIsNodeActive(void);

void hkbLuaBase_openLuaModifierBase(uint64_t argument1)
{
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetHandleEventName"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetHandleEventName)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbFireEvent"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbFireEvent)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbIsNodeActive"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbIsNodeActive)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbIsBoneValid"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbIsBoneValid)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetWorldFromModel)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbSetWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbSetWorldFromModel)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneLocalSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbSetBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbSetBoneLocalSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneModelSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbSetBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbSetBoneModelSpace)));
  return;
}
}   // namespace f4m_1419f7f40

// @f4 0x1419f8020
// hkbLuaBase::openLuaUtilsBase   hkbluabase.cpp:293
namespace f4m_1419f8030 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern int hkColor_RED;
extern int hkColor_MAGENTA;
extern int hkColor_BLUE;
extern int hkColor_CYAN;
extern int hkColor_GREEN;
extern int hkColor_YELLOW;
extern int hkColor_GOLDENROD;
extern unsigned char hkDebugDisplay_lib_functions[];
struct lua_State;
class hkbLuaBase
{
public:
    static void openLuaUtilsBase(lua_State* L);
};
void hkbLuaBase_registerFunction(void*, const char*, void (*)());
void hkbLuaBase_hklua_setglobal(void*, const char*);
void hkbLuaBase_hklua_hkbPrint();
void hkbLuaBase_hklua_hkbCastRay();
void hkbInternal_lua_createtable(void*, int, int);
void hkbInternal_luaL_register(void*, const char*, void*);
void hkbInternal_lua_pushnumber(void*, float);
void hkbInternal_lua_pushstring(void*, const char*);
void hkbInternal_lua_settable(void*, unsigned int);

// src: PC_PDB_2019 0x1419f8030
void hkbLuaBase::openLuaUtilsBase(lua_State* L)
{
    hkbLuaBase_registerFunction(L, "hkbPrint", hkbLuaBase_hklua_hkbPrint);
    hkbLuaBase_registerFunction(L, "hkbCastRay", hkbLuaBase_hklua_hkbCastRay);
    hkbInternal_lua_createtable(L, 0, 0 + 3);
    hkbInternal_lua_pushstring(L, "RED");
    hkbInternal_lua_pushnumber(L, (float)((__int64)((unsigned int)(hkColor_RED & 0xffffff))));
    hkbInternal_lua_settable(L, 0xfffffffd);
    hkbInternal_lua_pushstring(L, "GREEN");
    hkbInternal_lua_pushnumber(L, (float)((__int64)((unsigned int)(hkColor_GREEN & 0xffffff))));
    hkbInternal_lua_settable(L, 0xfffffffd);
    hkbInternal_lua_pushstring(L, "BLUE");
    hkbInternal_lua_pushnumber(L, (float)((__int64)((unsigned int)(hkColor_BLUE & 0xffffff))));
    hkbInternal_lua_settable(L, 0xfffffffd);
    hkbInternal_lua_pushstring(L, "YELLOW");
    hkbInternal_lua_pushnumber(L, (float)((__int64)((unsigned int)(hkColor_YELLOW & 0xffffff))));
    hkbInternal_lua_settable(L, 0xfffffffd);
    hkbInternal_lua_pushstring(L, "CYAN");
    hkbInternal_lua_pushnumber(L, (float)((__int64)((unsigned int)(hkColor_CYAN & 0xffffff))));
    hkbInternal_lua_settable(L, 0xfffffffd);
    hkbInternal_lua_pushstring(L, "MAGENTA");
    hkbInternal_lua_pushnumber(L, (float)((__int64)((unsigned int)(hkColor_MAGENTA & 0xffffff))));
    hkbInternal_lua_settable(L, 0xfffffffd);
    hkbInternal_lua_pushstring(L, "GOLDENROD");
    hkbInternal_lua_pushnumber(L, (float)((__int64)((unsigned int)(hkColor_GOLDENROD & 0xffffff))));
    hkbInternal_lua_settable(L, 0xfffffffd);
    hkbLuaBase_hklua_setglobal(L, "hkDebugDisplay");
    hkbInternal_luaL_register(L, "hkDebugDisplay", hkDebugDisplay_lib_functions);
}
}   // namespace f4m_1419f8030

// @f4 0x1419f8250
// hkbLuaBase::LuaOptions::LuaOptions   hkbluabase.cpp:2510
namespace f4m_1419f8260 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    unsigned __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x88];
    Object3* m88; // +0x88
};

struct Object3
{
    uint8_t pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

void* hkbCharacter_getSpatialQueryInterface(Object2*, Object2*, void*, void*);

Object* hkbLuaBase_LuaOptions_ctor(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m30 = -1082130432;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m38 = 0;
    void* value = apArg2->m88->m20;
    apArg1->m8 = ((unsigned __int64)apArg2->m88->m20->m68) & 0xfffffffffffffffe;
    void* result = hkbCharacter_getSpatialQueryInterface(apArg2, apArg2, apArg3, value);
    apArg1->m28 = result;
    apArg1->m10 = apArg3;
    return apArg1;
}
}   // namespace f4m_1419f8260

// @f4 0x1419f82b0
// hkbLuaBase::LuaOptions::LuaOptions   hkbluabase.cpp:2522
namespace f4m_1419f82c0 {
extern uint64_t hkbCharacter_getSpatialQueryInterface(uint64_t);

int64_t hkbLuaBase_LuaOptions_ctor_2(int64_t argument1,int64_t *argument2)
{
  uint64_t value1;

  *(uint64_t *)(argument1 + 0x30) = 0xffffffffbf800000;
  *(uint64_t *)(argument1 + 0x18) = 0;
  *(uint64_t *)(argument1 + 0x20) = 0;
  *(uint32_t *)(argument1 + 0x38) = 0;
  *(uint64_t *)(argument1 + 8) =
       *(uint64_t *)(*(int64_t *)(*(int64_t *)(*argument2 + 0x88) + 0x20) + 0x68) &
       0xfffffffffffffffe;
  value1 = hkbCharacter_getSpatialQueryInterface((uint64_t)(*argument2));
  *(int64_t **)(argument1 + 0x10) = argument2;
  *(uint64_t *)(argument1 + 0x28) = value1;
  return argument1;
}
}   // namespace f4m_1419f82c0

// @f4 0x1419f8320
// hkbLuaBase::LuaOptions::isValid   hkbluabase.cpp:2483
namespace f4m_1419f8330 {
struct ChainHead_1419f8330
{
    void* unk00;
    void* unk08;
    void* node;
};

struct ChainNode_1419f8330
{
    void* value;
};

void* hkbCharacter_getLuaState(void* value);

bool hkbLuaBase_LuaOptions_isValid(ChainHead_1419f8330* chain)
{
    if (chain->unk00 != 0)
    {
        ChainNode_1419f8330* node = (ChainNode_1419f8330*)chain->node;
        if (node != 0)
        {
            void* value = node->value;
            if (value != 0)
            {
                if (hkbCharacter_getLuaState(value) != 0)
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1419f8330

// @f4 0x1419f8360
// hkbLuaBase::LuaOptions::getLuaState   hkbluabase.cpp:2488
namespace f4m_1419f8370 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

void hkbCharacter_getLuaState(void*);

void hkbLuaBase_LuaOptions_getLuaState(Object* apArg1)
{
    hkbCharacter_getLuaState(apArg1->m10->m0);
}
}   // namespace f4m_1419f8370

// @f4 0x1419f8380
// hkbLuaBase::LuaBufferWriter::LuaBufferWriter   hkbluabase.cpp:2530
namespace f4m_1419f8390 {
unsigned __int64* hkbLuaBase_LuaBufferWriter_ctor(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_1419f8390

// @f4 0x1419f8390
// hkbLuaBase::LuaBufferWriter::write   hkbluabase.cpp:2534
namespace f4m_1419f83a0 {
// hkbLuaBase::LuaBufferWriter::write
// src: PC_PDB_2019 0x1419f83a0

struct lua_State;
void hkString_memCpy(void* dst, const void* src, int nbytes);

class hkbLuaBase {
public:
    struct LuaBufferWriter {
        static int write(lua_State* L, const void* p, size_t sz, void* ud);

        hkArray<char>* m_buffer;  // 00
    };
};

int hkbLuaBase::LuaBufferWriter::write(lua_State* L, const void* p, size_t sz, void* ud)
{
    LuaBufferWriter* writer = static_cast<LuaBufferWriter*>(ud);
    if (sz != 0) {
        int size = writer->m_buffer->getSize();
        writer->m_buffer->expandBy(int(sz));
        hkString_memCpy(writer->m_buffer->begin() + size, p, int(sz));
    }
    return 0;
}
}   // namespace f4m_1419f83a0

// @f4 0x1419f8910
// hkbLuaBase::unloadScript   hkbluabase.cpp:679
namespace f4m_1419f8920 {
struct ChainHead_1419f8330;

struct Object_1419f8920
{
    uint8_t unk00[0x34];
    int32_t unk34;              
};
bool hkbLuaBase_LuaOptions_isValid(ChainHead_1419f8330*);
void* hkbLuaBase_LuaOptions_getLuaState(Object_1419f8920* object);
void hkbInternal_luaL_unref(void* target, int32_t value, int32_t id);

int32_t hkbLuaBase_unloadScript(Object_1419f8920* object)
{
    if (object != 0 && object->unk34 != -1 && hkbLuaBase_LuaOptions_isValid(reinterpret_cast<ChainHead_1419f8330*>(object)))
    {
        void* target = hkbLuaBase_LuaOptions_getLuaState(object);
        hkbInternal_luaL_unref(target, -10000, object->unk34);
    }
    return -1;
}
}   // namespace f4m_1419f8920

// @f4 0x1419f8970
// hkbLuaBase::changeLuaPath   hkbluabase.cpp:369
namespace f4m_1419f8980 {
namespace hkbInternal {
struct lua_State {
};
}

extern "C" void hkbInternal_lua_pushstring(hkbInternal::lua_State* L);
extern "C" void hkbLuaBase_hklua_setglobal(hkbInternal::lua_State* L, const char* name);

class hkbLuaBase {
public:
    static void changeLuaPath(hkbInternal::lua_State* L, const char* path);
};

// src: PC_PDB_2019 0x1419f8980
void hkbLuaBase::changeLuaPath(hkbInternal::lua_State* L, const char* path)
{
    if (path == nullptr) return;
    hkbInternal_lua_pushstring(L);
    hkbLuaBase_hklua_setglobal(L, "havok_lua_path");
}
}   // namespace f4m_1419f8980

// @f4 0x1419f89a0
// hkbLuaBase::registerFunction   hkbluabase.cpp:385
namespace f4m_1419f89b0 {
void hkbInternal_hks_pushnamedcclosure(void* self, void* arg, uint32_t zero, void* r9, uint32_t stackZero);
void hkbLuaBase_hklua_setglobal(void* self, void* arg);

void hkbLuaBase_registerFunction(void* self, void* arg, void* arg2)
{
    hkbInternal_hks_pushnamedcclosure(self, arg2, 0, arg, 0);
    hkbLuaBase_hklua_setglobal(self, arg);
}
}   // namespace f4m_1419f89b0

// @f4 0x1419f89f0
// hkbLuaBase::hklua_setglobal   hkbluabase.cpp:395
namespace f4m_1419f8a00 {
void hkbInternal_lua_setfield(void*, unsigned int, void*);

void hkbLuaBase_hklua_setglobal(void* apArg1, void* apArg2)
{
    hkbInternal_lua_setfield(apArg1, 0xffffd8ee, apArg2);
}
}   // namespace f4m_1419f8a00

// @f4 0x1419f8a10
// hkbLuaBase::luaGarbageCollect   hkbluabase.cpp:2392
namespace f4m_1419f8a20 {
// src: PC_PDB_2019 0x1419f8a20
namespace hkbInternal
{
    struct lua_State;
    int lua_gc(lua_State* L, int gcOperationMode, int data);
}

class hkbLuaBase
{
public:
    static int luaGarbageCollect(hkbInternal::lua_State* L, int gcOperationMode, int data);
};

// src: PC_PDB_2019 0x1419f8a20
int hkbLuaBase::luaGarbageCollect(hkbInternal::lua_State* L, int gcOperationMode, int data)
{
    return hkbInternal::lua_gc(L, gcOperationMode, data);
}
}   // namespace f4m_1419f8a20

// @f4 0x1419f8a20
// hkbLuaBase::hklua_hkbGetWorldFromModel   hkbluabase.cpp:1538
namespace f4m_1419f8a30 {
extern void hkbLuaBase_checkNumArgs(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbLuaBase_getOptions(uint64_t);
extern uint64_t hkbLuaBase_accessGeneratorOutput(uint64_t, uint64_t);
extern void hkbLuaBase_hkQsTransform_push(uint64_t, uint64_t);

uint64_t hkbLuaBase_hklua_hkbGetWorldFromModel(uint64_t argument1)
{
  uint64_t value1;
  int64_t *value2;

  hkbLuaBase_checkNumArgs((uint64_t)(argument1), (uint64_t)(0), (uint64_t)("getWorldFromModel"));
  value1 = hkbLuaBase_getOptions((uint64_t)(argument1));
  value2 = (int64_t *)hkbLuaBase_accessGeneratorOutput((uint64_t)(argument1), (uint64_t)(value1));
  hkbLuaBase_hkQsTransform_push((uint64_t)(argument1), (uint64_t)((int64_t)*(short *)(*value2 + 0x14) + *value2));
  return 1;
}
}   // namespace f4m_1419f8a30

// @f4 0x1419f8a70
// hkbLuaBase::hklua_hkbSetWorldFromModel   hkbluabase.cpp:1698
namespace f4m_1419f8a80 {
namespace hkbInternal {
struct lua_State;
}

__declspec(align(16)) struct hkVector4f
{
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    __m128 m_quad;
};
struct hkQuaternionf
{
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkbGeneratorOutput
{
public:
    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        signed char m_elementSizeBytes;
        float m_onFraction;
        signed char m_flags;
        signed char m_type;
    };
    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        signed char m_unused[8];
    };
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };
    class Track
    {
    public:
        Track(TrackHeader* header, float* data) : m_header(header), m_data(data) {}
        hkQsTransformf* getDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
        TrackHeader* m_header;
        float* m_data;
    };
    float* getTrackData(int trackIndex) const
    {
        return reinterpret_cast<float*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackIndex].m_dataOffset);
    }
    Track getTrack(int trackIndex) { return Track(&m_tracks->m_trackHeaders[trackIndex], getTrackData(trackIndex)); }
    Tracks* m_tracks;
};

class hkbLuaBase
{
public:
    class LuaOptions;
private:
    static int hklua_hkbSetWorldFromModel(hkbInternal::lua_State* L);
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* o);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int idx);
};

// src: PC_PDB_2019 0x1419f8a80
int hkbLuaBase::hklua_hkbSetWorldFromModel(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "setWorldFromModel");
    hkQsTransformf& t = hkQsTransform_check(L, 1);
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);
    *output->getTrack(0).getDataQsTransform() = t;
    return 0;
}
}   // namespace f4m_1419f8a80

// @f4 0x1419f8af0
// hkbLuaBase::hklua_hkbGetOldWorldFromModel   hkbluabase.cpp:1561
namespace f4m_1419f8b00 {
extern void hkbLuaBase_checkNumArgs(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbLuaBase_getOptions(uint64_t);
extern uint64_t hkbLuaBase_accessCharacter(uint64_t, uint64_t);
extern void hkbLuaBase_hkQsTransform_push(uint64_t, uint64_t);

uint64_t hkbLuaBase_hklua_hkbGetOldWorldFromModel(uint64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  hkbLuaBase_checkNumArgs((uint64_t)(argument1), (uint64_t)(0), (uint64_t)("getOldWorldFromModel"));
  value1 = hkbLuaBase_getOptions((uint64_t)(argument1));
  value2 = hkbLuaBase_accessCharacter((uint64_t)(argument1), (uint64_t)(value1));
  hkbLuaBase_hkQsTransform_push((uint64_t)(argument1), (uint64_t)((int64_t)*(short *)(**(int64_t **)(value2 + 0x30) + 0x14) +
                        **(int64_t **)(value2 + 0x30)));
  return 1;
}
}   // namespace f4m_1419f8b00

// @f4 0x1419f8b50
// hkbLuaBase::hklua_hkbGetCharacterControllerVelocity   hkbluabase.cpp:1607
namespace f4m_1419f8b60 {
// src: PC_PDB_2019 0x1419f8b60 (hkbLuaBase::hklua_hkbGetCharacterControllerVelocity, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the linear velocity of the character's controller, or zero when the character has no controller
// driver.

namespace hkbInternal
{
    struct lua_State;
}

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// The zero vector.  src: Havok (hkVector4f::getZero, g_vectorfConstants[HK_QUADREAL_0])
extern __m128 DAT_143828470;

// src: Havok (hkbCharacterControllerDriver)
class hkbCharacterControllerDriver
{
public:
    const hkVector4f& getLinearVelocity() const;
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    int m_memSizeAndRefCount;                                      // 08 hkReferencedObject
    char m_unk10[0x40];
    hkbCharacterControllerDriver* m_characterControllerDriver;     // 50 hkRefPtr
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetCharacterControllerVelocity(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& v);
};

int hkbLuaBase::hklua_hkbGetCharacterControllerVelocity(hkbInternal::lua_State* L)
{
    const hkbCharacter* character = accessCharacter(L, getOptions(L));
    if (character->m_characterControllerDriver)
    {
        hkVector4_push(L, character->m_characterControllerDriver->getLinearVelocity());
    }
    else
    {
        hkVector4_push(L, reinterpret_cast<const hkVector4f&>(DAT_143828470));
    }
    return 1;
}
}   // namespace f4m_1419f8b60

// @f4 0x1419f8bb0
// hkbLuaBase::hklua_hkbGetCharacterControllerIsSupported   hkbluabase.cpp:1635
namespace f4m_1419f8bc0 {
struct Context1419f8bc0_1419f8bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* subObject;            
};

extern "C" void* hkbLuaBase_getOptions();
extern "C" void* hkbLuaBase_accessCharacter(void* context, void* result);
extern "C" bool hkbCharacterControllerDriver_isSupported(void* ptr);
extern "C" void hkbLuaBase_hkBool_push(void* context, uint32_t value);

int hkbLuaBase_hklua_hkbGetCharacterControllerIsSupported(void* context)
{
    void* initial = hkbLuaBase_getOptions();
    void* object = hkbLuaBase_accessCharacter(context, initial);
    void* subObject = ((Context1419f8bc0_1419f8bc0*)object)->subObject;

    if (subObject != 0) {
        bool result = hkbCharacterControllerDriver_isSupported(subObject);
        hkbLuaBase_hkBool_push(context, (uint32_t)result);
    } else {
        hkbLuaBase_hkBool_push(context, 1);
    }

    return 1;
}
}   // namespace f4m_1419f8bc0

// @f4 0x1419f8c10
// hkbLuaBase::hklua_hkbGetCharacterControllerSupportingNormal   hkbluabase.cpp:1663
namespace f4m_1419f8c20 {
namespace hkbInternal { struct lua_State; }

class hkVector4f
{
public:
    float m_quad[4];
};

class hkbWorld
{
public:
    const hkVector4f& getUp() const;
};

class hkbCharacterControllerDriver
{
public:
    const hkVector4f& getSupportingNormal() const;
};

class hkbCharacter
{
public:
    char pad00[0x50];
    hkbCharacterControllerDriver* m_characterControllerDriver;      // 0x50
    char pad58[0xa0 - 0x58];
    hkbWorld* m_world;                                              // 0xa0
};

class hkbLuaBase
{
private:
    class LuaOptions;
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& v);
    static int hklua_hkbGetCharacterControllerSupportingNormal(hkbInternal::lua_State* L);
};

extern const hkVector4f DAT_143828470;

// src: PC_PDB_2019 0x1419f8c20
int hkbLuaBase::hklua_hkbGetCharacterControllerSupportingNormal(hkbInternal::lua_State* L)
{
    const hkbCharacter* character = accessCharacter(L, getOptions(L));
    if (character->m_characterControllerDriver)
    {
        hkVector4_push(L, character->m_characterControllerDriver->getSupportingNormal());
        return 1;
    }
    if (character->m_world)
    {
        hkVector4_push(L, character->m_world->getUp());
        return 1;
    }
    hkVector4_push(L, DAT_143828470);
    return 1;
}
}   // namespace f4m_1419f8c20

// @f4 0x1419f8ca0
// hkbLuaBase::hklua_hkbGetNumBones   hkbluabase.cpp:1258
namespace f4m_1419f8cb0 {
extern void hkbLuaBase_checkNumArgs(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbLuaBase_getOptions(uint64_t);
extern uint64_t hkbLuaBase_accessSkeleton(uint64_t, uint64_t);
extern void hkbInternal_lua_pushinteger(uint64_t, uint64_t);

uint64_t hkbLuaBase_hklua_hkbGetNumBones(uint64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  hkbLuaBase_checkNumArgs((uint64_t)(argument1), (uint64_t)(0), (uint64_t)("getNumBones"));
  value1 = hkbLuaBase_getOptions((uint64_t)(argument1));
  value2 = hkbLuaBase_accessSkeleton((uint64_t)(argument1), (uint64_t)(value1));
  hkbInternal_lua_pushinteger((uint64_t)(argument1), (uint64_t)(*(uint32_t *)(value2 + 0x30)));
  return 1;
}
}   // namespace f4m_1419f8cb0

// @f4 0x1419f8cf0
// hkbLuaBase::hklua_hkbGetBoneName   hkbluabase.cpp:1280
namespace f4m_1419f8d00 {
// src: PC_PDB_2019 0x1419f8d00 (hkbLuaBase::hklua_hkbGetBoneName, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: takes a bone index or bone name and pushes the name of that bone of the current character's skeleton.

namespace hkbInternal
{
    struct lua_State;

    int lua_isnumber(lua_State* L, int index);
    int lua_isthread(lua_State* L, int index);
    int luaL_checkinteger(lua_State* L, int index);
    const char* luaL_checklstring(lua_State* L, int index, size_t* length);
    void lua_pushstring(lua_State* L, const char* s);
}

class hkbGeneratorOutput;

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const
    {
        const char* s = (const char*)((size_t)m_stringAndFlag & ~(size_t)OWNED_FLAG);
        return s ? s : "";
    }

    const char* m_stringAndFlag;
};

// src: Havok (hkaBone)
struct hkaBone
{
    hkStringPtr m_name;       // 00
    bool m_lockTranslation;   // 08
};

// src: Havok (hkaSkeleton)
class hkaSkeleton
{
public:
    char m_header[0x28];      // 00 hkReferencedObject + name + parent indices
    hkaBone* m_bones;         // 28 hkArray<hkaBone>::m_data
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetBoneName(hkbInternal::lua_State* L);

    class LuaOptions;

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int getBoneIndexFromNameInternal(const hkaSkeleton* skeleton, const char* name);
    static bool isBoneValidInternal(int boneIndex, const hkaSkeleton* skeleton, const hkbGeneratorOutput* output);
};

int hkbLuaBase::hklua_hkbGetBoneName(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "getBoneName");
    hklua_error(L, hkbInternal::lua_isnumber(L, 1) || hkbInternal::lua_isthread(L, 1), "Expected name or number for bone identifier");

    if (hkbInternal::lua_isnumber(L, 1))
    {
        int boneIndex = hkbInternal::luaL_checkinteger(L, 1);
        const hkaSkeleton* skeleton = accessSkeleton(L, getOptions(L));
        hklua_error(L, isBoneValidInternal(boneIndex, skeleton, 0), "Error: Bone %d does not exist for current character.", boneIndex);
        hkbInternal::lua_pushstring(L, skeleton->m_bones[boneIndex].m_name.cString());
    }
    else
    {
        const char* boneName = hkbInternal::luaL_checklstring(L, 1, 0);
        const hkaSkeleton* skeleton = accessSkeleton(L, getOptions(L));
        int boneIndex = getBoneIndexFromNameInternal(skeleton, boneName);
        hklua_error(L, isBoneValidInternal(boneIndex, skeleton, 0), "Error: Bone %s does not exist for current character.", boneName);
        hkbInternal::lua_pushstring(L, boneName);
    }
    return 1;
}
}   // namespace f4m_1419f8d00

// @f4 0x1419f8e40
// hkbLuaBase::hklua_hkbGetBoneParent   hkbluabase.cpp:1334
namespace f4m_1419f8e50 {
// src: PC_PDB_2019 0x1419f8e50 (hkbLuaBase::hklua_hkbGetBoneParent, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: takes a bone index or bone name and pushes the index of that bone's parent in the current character's
// skeleton.

namespace hkbInternal
{
    struct lua_State;

    int lua_isnumber(lua_State* L, int index);
    int lua_isthread(lua_State* L, int index);
    int luaL_checkinteger(lua_State* L, int index);
    const char* luaL_checklstring(lua_State* L, int index, size_t* length);
    void lua_pushinteger(lua_State* L, int n);
}

class hkbGeneratorOutput;

// src: Havok (hkaSkeleton)
class hkaSkeleton
{
public:
    virtual ~hkaSkeleton();

    int m_memSizeAndRefCount;     // 08 hkReferencedObject
    const char* m_name;           // 10 hkStringPtr
    short* m_parentIndices;       // 18 hkArray<hkInt16>
    int m_parentIndicesSize;      // 20
    int m_parentIndicesCapacity;  // 24
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetBoneParent(hkbInternal::lua_State* L);

    class LuaOptions;

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int getBoneIndexFromNameInternal(const hkaSkeleton* skeleton, const char* name);
    static bool isBoneValidInternal(int boneIndex, const hkaSkeleton* skeleton, const hkbGeneratorOutput* output);
};

int hkbLuaBase::hklua_hkbGetBoneParent(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "getBoneParent");
    hklua_error(L, hkbInternal::lua_isnumber(L, 1) || hkbInternal::lua_isthread(L, 1), "Expected name or number for bone identifier");

    const hkaSkeleton* skeleton = accessSkeleton(L, getOptions(L));
    int boneIndex;
    if (hkbInternal::lua_isnumber(L, 1))
    {
        boneIndex = hkbInternal::luaL_checkinteger(L, 1);
        hklua_error(L, isBoneValidInternal(boneIndex, skeleton, 0), "Error: Bone %d does not exist for current character.", boneIndex);
    }
    else
    {
        const char* boneName = hkbInternal::luaL_checklstring(L, 1, 0);
        boneIndex = getBoneIndexFromNameInternal(skeleton, boneName);
        hklua_error(L, isBoneValidInternal(boneIndex, skeleton, 0), "Error: Bone %s does not exist for current character.", boneName);
    }
    hkbInternal::lua_pushinteger(L, skeleton->m_parentIndices[boneIndex]);
    return 1;
}
}   // namespace f4m_1419f8e50

// @f4 0x1419f8f70
// hkbLuaBase::hklua_hkbGetBoneIndex   hkbluabase.cpp:1381
namespace f4m_1419f8f80 {
namespace hkbInternal {
struct lua_State;
int lua_isnumber(lua_State* L, int idx);
int lua_isthread(lua_State* L, int idx);
int luaL_checkinteger(lua_State* L, int idx);
const char* luaL_checklstring(lua_State* L, int idx, unsigned __int64* len);
void lua_pushinteger(lua_State* L, int n);
}

class hkaSkeleton;
class hkbGeneratorOutput;
extern const char DAT_142df3ba0[];
extern const char DAT_142df3b60[];
extern const char DAT_142df3b70[];

class hkbLuaBase
{
public:
    class LuaOptions;
private:
    static int hklua_hkbGetBoneIndex(hkbInternal::lua_State* L);
    static int hklua_error(hkbInternal::lua_State* L, bool cond, const char* fmt, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* o);
    static int getBoneIndexFromNameInternal(const hkaSkeleton* s, const char* name);
    static bool isBoneValidInternal(int idx, const hkaSkeleton* s, const hkbGeneratorOutput* out);
};

// src: PC_PDB_2019 0x1419f8f80
int hkbLuaBase::hklua_hkbGetBoneIndex(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, DAT_142df3b60);
    hklua_error(L, hkbInternal::lua_isnumber(L, 1) || hkbInternal::lua_isthread(L, 1),
                DAT_142df3b70);
    if (hkbInternal::lua_isnumber(L, 1))
    {
        int boneIndex = hkbInternal::luaL_checkinteger(L, 1);
        hklua_error(L, isBoneValidInternal(boneIndex, accessSkeleton(L, getOptions(L)), 0),
                    DAT_142df3ba0, boneIndex);
        hkbInternal::lua_pushinteger(L, boneIndex);
    }
    else
    {
        const char* name = hkbInternal::luaL_checklstring(L, 1, 0);
        int boneIndex = getBoneIndexFromNameInternal(accessSkeleton(L, getOptions(L)), name);
        hkbInternal::lua_pushinteger(L, boneIndex);
    }
    return 1;
}
}   // namespace f4m_1419f8f80

// @f4 0x1419f9070
// hkbLuaBase::hklua_hkbGetBoneLocalSpace   hkbluabase.cpp:1723
namespace f4m_1419f9080 {
// src: PC_PDB_2019 0x1419f9080 (hkbLuaBase::hklua_hkbGetBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the local-space transform of a bone from the generator output the script is working on, or the
// identity when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf hkQsTransformf_identityStorage_f;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);

    if (output->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, options);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
        hkQsTransform_push(L, output->getPoseLocal()[boneIndex]);
    }
    else
    {
        hkQsTransform_push(L, hkQsTransformf_identityStorage_f);
    }
    return 1;
}
}   // namespace f4m_1419f9080

// @f4 0x1419f9130
// hkbLuaBase::hklua_hkbSetBoneLocalSpace   hkbluabase.cpp:1765
namespace f4m_1419f9140 {
// src: PC_PDB_2019 0x1419f9140 (hkbLuaBase::hklua_hkbSetBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: sets the local-space transform of a bone in the generator output the script is working on, when that
// output has a valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// src: Havok (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    hkQsTransformf* accessPoseLocal()
    {
        return (hkQsTransformf*)((char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbSetBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
};

int hkbLuaBase::hklua_hkbSetBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);

    if (output->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 2, "setBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, options);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
        const hkQsTransformf& transform = hkQsTransform_check(L, 2);
        output->accessPoseLocal()[boneIndex] = transform;
    }
    return 0;
}
}   // namespace f4m_1419f9140

// @f4 0x1419f9200
// hkbLuaBase::hklua_hkbGetBoneModelSpace   hkbluabase.cpp:1807
namespace f4m_1419f9210 {
namespace hkbInternal {
struct lua_State;
}

class hkaSkeleton;
class hkbGeneratorOutput;

class hkQsTransformf
{
public:
    float data[12];
};

class hkbLuaBase
{
public:
    class LuaOptions;
private:
    static int hklua_hkbGetBoneModelSpace(hkbInternal::lua_State* L);
    static int hklua_error(hkbInternal::lua_State* L, bool cond, const char* fmt, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* o);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* o);
    static hkQsTransformf* getLocalPose(hkbInternal::lua_State* L, hkbGeneratorOutput* out);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int idx, const hkaSkeleton* s, bool b, const hkbGeneratorOutput* out);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* s, const hkQsTransformf* localPose, hkQsTransformf& out);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& t);
};

// src: PC_PDB_2019 0x1419f9210
int hkbLuaBase::hklua_hkbGetBoneModelSpace(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "getBoneModelSpace");
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);
    const hkaSkeleton* skeleton = accessSkeleton(L, options);
    int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
    hkQsTransformf* localPose = getLocalPose(L, output);
    hklua_error(L, localPose != 0, "Local pose is not available.");
    hkQsTransformf boneMS;
    getBoneModelSpaceInternal(boneIndex, skeleton, localPose, boneMS);
    hkQsTransform_push(L, boneMS);
    return 1;
}
}   // namespace f4m_1419f9210

// @f4 0x1419f92e0
// hkbLuaBase::hklua_hkbSetBoneModelSpace   hkbluabase.cpp:1847
namespace f4m_1419f92f0 {
namespace hkbInternal {
struct lua_State;
}

class hkbGeneratorOutput;

class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;
};

class hkbLuaBase {
    class LuaOptions;

    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argument, const hkaSkeleton* skeleton,
                                      bool requirePose, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int argument);
    static hkQsTransformf* getLocalPose(hkbInternal::lua_State* L, hkbGeneratorOutput* output);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* skeleton,
                                          const hkQsTransformf* pose, hkQsTransformf& transform);

    static int hklua_hkbSetBoneModelSpace(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419f92f0
int hkbLuaBase::hklua_hkbSetBoneModelSpace(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "setBoneModelSpace");
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);
    const hkaSkeleton* skeleton = accessSkeleton(L, options);
    const int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
    const hkQsTransformf& boneMS = hkQsTransform_check(L, 2);
    hkQsTransformf* pose = getLocalPose(L, output);

    hkQsTransformf parentMS;
    getBoneModelSpaceInternal(skeleton->m_parentIndices[boneIndex], skeleton, pose, parentMS);
    hkQsTransformf boneLocal;
    boneLocal.setMulInverseMul(parentMS, boneMS);
    pose[boneIndex] = boneLocal;
    return 0;
}
}   // namespace f4m_1419f92f0

// @f4 0x1419f9530
// hkbLuaBase::hklua_hkbGetOldBoneLocalSpace   hkbluabase.cpp:1896
namespace f4m_1419f9540 {
// src: PC_PDB_2019 0x1419f9540 (hkbLuaBase::hklua_hkbGetOldBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the local-space transform of a bone from the character's previous pose output, or the identity
// when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf hkQsTransformf_identityStorage_f;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 30
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetOldBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const hkbCharacter* character);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetOldBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    const hkbCharacter* character = accessCharacter(L, options);

    if (character->m_generatorOutput->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, character);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, 0);
        hkQsTransform_push(L, character->m_generatorOutput->getPoseLocal()[boneIndex]);
    }
    else
    {
        hkQsTransform_push(L, hkQsTransformf_identityStorage_f);
    }
    return 1;
}
}   // namespace f4m_1419f9540

// @f4 0x1419f95f0
// hkbLuaBase::hklua_hkbGetOldBoneModelSpace   hkbluabase.cpp:1934
namespace f4m_1419f9600 {
// src: PC_PDB_2019 0x1419f9600 (hkbLuaBase::hklua_hkbGetOldBoneModelSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the model-space transform of a bone, built from the character's last generator output pose, or
// the identity when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf hkQsTransformf_identityStorage_f;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 30
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetOldBoneModelSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const hkbCharacter* character);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* skeleton, const hkQsTransformf* poseLocal, hkQsTransformf& boneModelSpace);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetOldBoneModelSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    const hkbCharacter* character = accessCharacter(L, options);

    if (character->m_generatorOutput->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneModelSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, character);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, 0);
        const hkQsTransformf* poseLocal = character->m_generatorOutput->getPoseLocal();
        hklua_error(L, poseLocal != 0, "Local pose is not available.");
        hkQsTransformf boneModelSpace;
        getBoneModelSpaceInternal(boneIndex, skeleton, poseLocal, boneModelSpace);
        hkQsTransform_push(L, boneModelSpace);
    }
    else
    {
        hkQsTransform_push(L, hkQsTransformf_identityStorage_f);
    }
    return 1;
}
}   // namespace f4m_1419f9600

// @f4 0x1419f9700
// hkbLuaBase::hklua_hkbIsBoneValid   hkbluabase.cpp:2234
namespace f4m_1419f9710 {
extern void hkbLuaBase_checkNumArgs(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbLuaBase_getOptions(uint64_t);
extern uint64_t hkbLuaBase_accessSkeleton(uint64_t, uint64_t);
extern uint64_t hkbLuaBase_accessGeneratorOutput(uint64_t, uint64_t);
extern uint64_t hkbLuaBase_checkBoneIndexInternal(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_lua_pushboolean(uint64_t, uint64_t);

uint64_t hkbLuaBase_hklua_hkbIsBoneValid(uint64_t argument1)
{
  int value1;
  uint64_t value2;
  uint64_t value3;

  hkbLuaBase_checkNumArgs((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("isBoneValid"));
  value2 = hkbLuaBase_getOptions((uint64_t)(argument1));
  value3 = hkbLuaBase_accessGeneratorOutput((uint64_t)(argument1), (uint64_t)(value2));
  value2 = hkbLuaBase_accessSkeleton((uint64_t)(argument1), (uint64_t)(value2));
  value1 = (int)hkbLuaBase_checkBoneIndexInternal((uint64_t)(argument1), (uint64_t)(1), (uint64_t)(value2), (uint64_t)(0), (uint64_t)(value3));
  hkbInternal_lua_pushboolean((uint64_t)(argument1), (uint64_t)(value1 != -1));
  return 1;
}
}   // namespace f4m_1419f9710

// @f4 0x1419f9790
// hkbLuaBase::hklua_hkbFireEvent   hkbluabase.cpp:2141
namespace f4m_1419f97a0 {
// src: PC_PDB_2019 0x1419f97a0 (hkbLuaBase::hklua_hkbFireEvent, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: looks up the named behavior event and queues it on the context's event queue (or the character's when
// the context has none). Not allowed while the behavior graph is generating.

namespace hkbInternal
{
    struct lua_State;

    const char* luaL_checklstring(lua_State* L, int index, size_t* length);
}

class hkbEventPayload;
class hkbNode;

// src: Havok (hkbEvent)
class hkbEvent
{
public:
    hkbEvent(int id) : m_id(id), m_payload(0), m_sender(0) {}

    int m_id;                     // 00
    hkbEventPayload* m_payload;   // 08
    hkbNode* m_sender;            // 10
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
};

// src: Havok (hkbEventQueue)
class hkbEventQueue : public hkQueue<hkbEvent>
{
};

// src: Havok (hkbWorld)
class hkbWorld
{
public:
    int getEventId(const char* eventName) const;
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    char m_unk10[0x90];
    hkbWorld* m_world;             // a0
    char m_unkA8[0x10];
    hkbEventQueue* m_eventQueue;   // b8
};

// src: Havok (hkbContext)
class hkbContext
{
public:
    hkbEventQueue* getEventQueue() const
    {
        return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
    }

    hkbCharacter* m_character;     // 00
    void* m_rootBehavior;          // 08
    void* m_behavior;              // 10
    void* m_projectData;           // 18
    hkbEventQueue* m_eventQueue;   // 20
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbFireEvent(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static bool isGenerating(const LuaOptions* options);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
};

// hkbLuaBase::accessBehavior (src: PC_PDB_2019), not bound in the shared symbol map: returns the behavior context.
const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

int hkbLuaBase::hklua_hkbFireEvent(hkbInternal::lua_State* L)
{
    const char* eventName = hkbInternal::luaL_checklstring(L, 1, 0);
    const LuaOptions* options = getOptions(L);
    hklua_error(L, !isGenerating(options), "Cannot raise events during generate");

    const hkbContext* context = hkbLuaBase_accessContext(L, options);
    const hkbCharacter* character = accessCharacter(L, context);
    int eventId = character->m_world->getEventId(eventName);
    hklua_error(L, eventId >= 0, "Event '%s' not found.", eventName);

    hkbEventQueue* eventQueue = context->getEventQueue();
    eventQueue->enqueue(hkbEvent(eventId));
    return 0;
}
}   // namespace f4m_1419f97a0

// @f4 0x1419f9870
// hkbLuaBase::hklua_hkbGetHandleEventName   hkbluabase.cpp:2177
namespace f4m_1419f9880 {
// src: PC_PDB_2019 0x1419f9880 (hkbLuaBase::hklua_hkbGetHandleEventName, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the name of the event the script is currently handling, looked up in the behavior's string data.

namespace hkbInternal
{
    struct lua_State;

    void lua_pushstring(lua_State* L, const char* s);
}

class hkbContext;

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const { return (const char*)((size_t)m_stringAndFlag & ~(size_t)OWNED_FLAG); }

    const char* m_stringAndFlag;
};

// src: Havok (hkbEvent)
class hkbEvent
{
public:
    int getId() const { return m_id; }

    int m_id;   // 00
};

// src: Havok (hkbBehaviorGraphStringData)
class hkbBehaviorGraphStringData
{
public:
    virtual ~hkbBehaviorGraphStringData();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    hkStringPtr* m_eventNames;     // 10 hkArray<hkStringPtr>
    int m_eventNamesSize;          // 18
    int m_eventNamesCapacity;      // 1c
};

// src: Havok (hkbBehaviorGraphData)
class hkbBehaviorGraphData
{
public:
    virtual ~hkbBehaviorGraphData();

    char m_unk08[0x60];
    hkbBehaviorGraphStringData* m_stringData;   // 68
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();

    char m_unk08[0xc0];
    hkbBehaviorGraphData* m_data;   // c8
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbGetHandleEventName(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbEvent* accessHandleEvent(hkbInternal::lua_State* L, const LuaOptions* options);
};

// hkbLuaBase::accessBehavior overloads (src: PC_PDB_2019), not bound in the shared symbol map.
const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);
hkbBehaviorGraph* hkbLuaBase_accessBehavior(hkbInternal::lua_State* L, const hkbContext* context);

int hkbLuaBase::hklua_hkbGetHandleEventName(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    int eventId = accessHandleEvent(L, options)->getId();
    hkbBehaviorGraph* behavior = hkbLuaBase_accessBehavior(L, hkbLuaBase_accessContext(L, options));

    hkbBehaviorGraphData* data = behavior->m_data;
    hklua_error(L, data != 0, "No event names available for this behavior");
    hkbBehaviorGraphStringData* stringData = data->m_stringData;
    hklua_error(L, eventId >= 0 && eventId < stringData->m_eventNamesSize, "Event %d does not exist for this behavior", eventId);

    hkbInternal::lua_pushstring(L, stringData->m_eventNames[eventId].cString());
    return 1;
}
}   // namespace f4m_1419f9880

// @f4 0x1419f9930
// hkbLuaBase::hklua_hkbIsNodeActive   hkbluabase.cpp:2217
namespace f4m_1419f9940 {
void* hkbInternal_luaL_checklstring(void* obj, int mode, int zero);
void* hkbLuaBase_getOptions(void* obj);
void* hkbLuaBase_accessContext(void* obj, void* arg);
void* hkbLuaBase_accessBehavior(void* obj, void* arg);
bool hkbBehaviorQueryUtils_isNodeActive(void* a, void* b);
void hkbInternal_lua_pushboolean(void* obj, uint8_t flag);

int hkbLuaBase_hklua_hkbIsNodeActive(void* obj)
{
    void* a = hkbInternal_luaL_checklstring(obj, 1, 0);
    void* b = hkbLuaBase_getOptions(obj);
    void* c = hkbLuaBase_accessContext(obj, b);
    void* d = hkbLuaBase_accessBehavior(obj, c);
    bool result = hkbBehaviorQueryUtils_isNodeActive(d, a);
    hkbInternal_lua_pushboolean(obj, result);
    return 1;
}
}   // namespace f4m_1419f9940

// @f4 0x1419f9b40
// hkbLuaBase::hklua_hkbCastRay   hkbluabase.cpp:2321
namespace f4m_1419f9b50 {
namespace hkbInternal {
struct lua_State;
}

struct hkbSpatialQueryInterface;

struct hkbSpatialQueryInterfaceVTable {
    void (*destroy)(hkbSpatialQueryInterface*);
    hkBool* (*castRay)(hkbSpatialQueryInterface*, hkBool*, const hkVector4f*, const hkVector4f*, unsigned int, float*,
                       hkVector4f*);
    hkBool* (*castRay_2)(hkbSpatialQueryInterface*, hkBool*, const hkVector4f*, const hkVector4f*, float*, hkVector4f*);
    void (*getNearbyRigidBodies)();
    void (*lock)(hkbSpatialQueryInterface*);
    void (*unlock)(hkbSpatialQueryInterface*);
};

struct hkbSpatialQueryInterface {
    hkbSpatialQueryInterfaceVTable* vftable;
};

extern __declspec(align(16)) float DAT_143828470;
extern const char DAT_142df3f50[];

extern "C" {
int hkbLuaBase_hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...);
const void* hkbLuaBase_getOptions(hkbInternal::lua_State* L);
hkbSpatialQueryInterface* hkbLuaBase_accessQueryInterface(hkbInternal::lua_State* L, const void* options);
void hkbLuaBase_hkBool_push(hkbInternal::lua_State* L, bool value);
void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);
void hkbLuaBase_hkVector4_push(hkbInternal::lua_State* L, const hkVector4f* value);
hkVector4f* hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
int hkbInternal_luaL_checkinteger(hkbInternal::lua_State* L, int index);
int hkbInternal_lua_gettop(hkbInternal::lua_State* L);
}

class hkbLuaBase {
    static int hklua_hkbCastRay(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419f9b50
int hkbLuaBase::hklua_hkbCastRay(hkbInternal::lua_State* L)
{
    hkVector4f* from = hkbLuaBase_hkVector4_check(L, 1);
    hkVector4f* to = hkbLuaBase_hkVector4_check(L, 2);
    hkbLuaBase_hklua_error(L,
                  (_mm_movemask_ps(_mm_cmpord_ps(from->m_quad, from->m_quad)) & 7) == 7 &&
                      (_mm_movemask_ps(_mm_cmpord_ps(to->m_quad, to->m_quad)) & 7) == 7,
                  DAT_142df3f50);

    int filter = 0;
    if (hkbInternal_lua_gettop(L) == 3)
        filter = hkbInternal_luaL_checkinteger(L, 3);

    const void* options = hkbLuaBase_getOptions(L);
    hkbSpatialQueryInterface* interface = hkbLuaBase_accessQueryInterface(L, options);
    hkVector4f normalWSOut;
    hkBool hit;
    float hitFraction;
    hitFraction = 0.0f;
    normalWSOut.m_quad = *reinterpret_cast<const __m128*>(&DAT_143828470);
    interface->vftable->lock(interface);
    bool didHit = static_cast<bool>(*interface->vftable->castRay(interface, &hit, from, to,
                                                                  static_cast<unsigned int>(filter), &hitFraction,
                                                                  &normalWSOut));
    interface->vftable->unlock(interface);

    hkVector4f hitPosition;
    hitPosition.m_quad = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(to->m_quad, from->m_quad), _mm_set1_ps(hitFraction)),
                                    from->m_quad);
    hkbLuaBase_hkBool_push(L, didHit);
    hkbLuaBase_hkReal_push(L, hitFraction);
    hkbLuaBase_hkVector4_push(L, &normalWSOut);
    hkbLuaBase_hkVector4_push(L, &hitPosition);
    return 4;
}
}   // namespace f4m_1419f9b50

// @f4 0x1419f9cc0
// hkbLuaBase::hklua_hkbGetVariable   hkbluabase.cpp:820
namespace f4m_1419f9cd0 {
// src: PC_PDB_2019 0x1419f9cd0 (hkbLuaBase::hklua_hkbGetVariable, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: looks up a behavior variable by name (world id, then the behavior's internal id) and pushes its value.

namespace hkbInternal
{
    struct lua_State;

    const char* luaL_checklstring(lua_State* L, int index, size_t* length);
}

class hkClass;
class hkbContext;

// src: Havok (hkbWorld)
class hkbWorld
{
public:
    int getVariableId(const char* variableName) const;
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    char m_unk10[0x90];
    hkbWorld* m_world;             // a0
};

// src: Havok (hkbSymbolIdMap): maps world-wide symbol ids to the ids a behavior graph uses internally.
class hkbSymbolIdMap
{
public:
    // hkBaseObject / hkReferencedObject slots.  src: Havok
    virtual ~hkbSymbolIdMap();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(void* collector, const hkClass* cls) const;
    virtual void deleteThisReferencedObject() const;

    // src: reasoned (takes the world variable id, returns the behavior's id, negative when not mapped)
    virtual int getInternal(int externalId) const;
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();

    char m_unk08[0xf8];
    hkbSymbolIdMap* m_variableIdMap;   // 100 hkRefPtr
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbGetVariable(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
    static void pushVariableValueInternal(hkbInternal::lua_State* L, int variableIndex, const hkbContext& context);
};

// hkbLuaBase::accessBehavior overloads (src: PC_PDB_2019), not bound in the shared symbol map.
const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);
hkbBehaviorGraph* hkbLuaBase_accessBehavior(hkbInternal::lua_State* L, const hkbContext* context);

int hkbLuaBase::hklua_hkbGetVariable(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "getVariable");
    const char* variableName = hkbInternal::luaL_checklstring(L, 1, 0);
    const hkbContext* context = hkbLuaBase_accessContext(L, getOptions(L));

    int variableId = accessCharacter(L, context)->m_world->getVariableId(variableName);
    hklua_error(L, variableId >= 0, "Variable '%s' was not found", variableName);

    int variableIndex = hkbLuaBase_accessBehavior(L, context)->m_variableIdMap->getInternal(variableId);
    hklua_error(L, variableIndex >= 0, "Variable '%s' was not found", variableName);

    pushVariableValueInternal(L, variableIndex, *context);
    return 1;
}
}   // namespace f4m_1419f9cd0

// @f4 0x1419f9db0
// hkbLuaBase::hklua_hkbSetVariable   hkbluabase.cpp:856
namespace f4m_1419f9dc0 {
// src: PC_PDB_2019 0x1419f9dc0
// Original source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp

namespace hkbInternal
{
    struct lua_State;
    const char* luaL_checklstring(lua_State*, int, unsigned __int64*);
    const char* lua_tolstring(lua_State*, int, unsigned __int64*);
}

class hkbContext;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbWorld;

struct VariableTable
{
    virtual ~VariableTable() {}
    virtual int unused1() = 0;
    virtual int unused2() = 0;
    virtual int unused3() = 0;
    virtual int unused4() = 0;
    virtual int getValue(int) const = 0;
};

class hkbContext
{
public:
    char m_reserved0[0x10];
    hkbContext* m_context;
    char m_reserved1[0xe8];
    VariableTable* m_table;
};

class hkbBehaviorGraph : public hkbContext
{
};

class hkbCharacter
{
public:
    char m_reserved[0xa0];
    hkbWorld* m_world;
};

class hkbWorld
{
public:
    int getVariableId(const char*) const;
};

extern "C" hkbContext* hkbLuaBase_accessBehavior(hkbInternal::lua_State*, const hkbContext*);

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    // src: PC_PDB_2019 0x1419f9dc0
    static int hklua_hkbSetVariable(hkbInternal::lua_State* L);

    static int checkNumArgs(hkbInternal::lua_State*, int, int, const char*);
    static const LuaOptions* getOptions(hkbInternal::lua_State*);
    static const hkbBehaviorGraph* accessBehavior(hkbInternal::lua_State*, const hkbContext*);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State*, const hkbContext*);
    static int hklua_error(hkbInternal::lua_State*, bool, const char*, ...);
    static void setVariableValueInternal(hkbInternal::lua_State*, int, int, int, bool, const hkbContext&);
};

class hkbLuaBase::LuaOptions : public hkbContext
{
};

int hkbLuaBase::hklua_hkbSetVariable(hkbInternal::lua_State* L)
{
    int nArgs = checkNumArgs(L, 2, 3, "setVariable");
    const char* name = hkbInternal::luaL_checklstring(L, 1, 0);
    const LuaOptions* options = getOptions(L);
    const hkbBehaviorGraph* behavior = accessBehavior(L, options);
    const hkbCharacter* character = accessCharacter(L, behavior);
    int variableId = character->m_world->getVariableId(name);
    hklua_error(L, variableId >= 0, "Variable \"%s\" was not found", name);

    hkbContext* context = hkbLuaBase_accessBehavior(L, behavior);
    int value = context->m_table->getValue(variableId);
    hklua_error(L, value >= 0, "Variable \"%s\" was not found", name);

    bool hasValue = true;
    if (nArgs == 3)
    {
        typedef int (*CheckFn)(hkbInternal::lua_State*, int);
        CheckFn check = reinterpret_cast<CheckFn>(&hkbInternal::lua_tolstring);
        hasValue = check(L, 3) != 0;
    }
    setVariableValueInternal(L, variableId, value, 2, hasValue, *behavior);
    return 0;
}
}   // namespace f4m_1419f9dc0

// @f4 0x1419f9ed0
// hkbLuaBase::hklua_hkbGetTimestep   hkbluabase.cpp:798
namespace f4m_1419f9ee0 {
// addr: 0x1419f9ee0
// src: STRING "getTimestep"; reasoned from the exported Havok Lua binding symbols

struct lua_State;
struct LuaOptions;

void hkbLuaBase_checkNumArgs(lua_State* L, int numArgs, const char* functionName);
const LuaOptions* hkbLuaBase_getOptions(lua_State* L);
float hkbLuaBase_accessTimestep(lua_State* L, const LuaOptions* options);
void hkbInternal_lua_pushnumber(lua_State* L, float value);

int hkbLuaBase_hklua_hkbGetTimestep(lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 0, "getTimestep");
    hkbInternal_lua_pushnumber(L, hkbLuaBase_accessTimestep(L, hkbLuaBase_getOptions(L)));
    return 1;
}
}   // namespace f4m_1419f9ee0

// @f4 0x1419fa630
// hkbLuaBase::hklua_hkbAssignNullDockingTarget   hkbluabase.cpp:2122
namespace f4m_1419fa640 {
// src: PC_PDB_2019 0x1419fa640 (hkbLuaBase::hklua_hkbAssignNullDockingTarget,
// Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: clears the docking target of the current character's controller driver.

namespace hkbInternal
{
    struct lua_State;
}

class hkbContext;

// src: Havok (hkbCharacterControllerDriver, reduced)
class hkbCharacterControllerDriver : public hkReferencedObject
{
public:
    hkRefPtr<hkReferencedObject> m_dockingTarget;   // 10 (reasoned name, from the error text)
};

// src: Havok (hkbCharacter, reduced)
class hkbCharacter : public hkReferencedObject
{
public:
    char m_unk10[0x68 - 0x10];
    hkbCharacterControllerDriver* m_characterControllerDriver;   // 68
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbAssignNullDockingTarget(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
};

// hkbLuaBase::accessBehavior overload taking the options (src: PC_PDB_2019); the shared map binds this address under
// another overload's signature.
const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

int hkbLuaBase::hklua_hkbAssignNullDockingTarget(hkbInternal::lua_State* L)
{
    const hkbCharacter* character = accessCharacter(L, hkbLuaBase_accessContext(L, getOptions(L)));
    hklua_error(L, character->m_characterControllerDriver != 0,
        "Cannot set the docking target of a character that doesn't support a character controller.");
    character->m_characterControllerDriver->m_dockingTarget = 0;
    return 0;
}
}   // namespace f4m_1419fa640

// @f4 0x1419fa6d0
// hkbLuaBase::hklua_hkbGetUpAxis   hkbluabase.cpp:1584
namespace f4m_1419fa6e0 {
extern uint64_t hkbWorld_getUp(uint64_t);
extern void hkbLuaBase_checkNumArgs(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbLuaBase_getOptions(uint64_t);
extern uint64_t hkbLuaBase_accessCharacter(uint64_t, uint64_t);
extern void hkbLuaBase_hkVector4_push(uint64_t, uint64_t);

uint64_t hkbLuaBase_hklua_hkbGetUpAxis(uint64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  hkbLuaBase_checkNumArgs((uint64_t)(argument1), (uint64_t)(0), (uint64_t)("getUpAxis"));
  value1 = hkbLuaBase_getOptions((uint64_t)(argument1));
  value2 = hkbLuaBase_accessCharacter((uint64_t)(argument1), (uint64_t)(value1));
  value1 = hkbWorld_getUp((uint64_t)(*(uint64_t *)(value2 + 0xa0)));
  hkbLuaBase_hkVector4_push((uint64_t)(argument1), (uint64_t)(value1));
  return 1;
}
}   // namespace f4m_1419fa6e0

// @f4 0x1419fab30
// hkbLuaBase::precompileFileContents   hkbluabase.cpp:490
namespace f4m_1419fab40 {
struct LuaBufferWriter
{
    void* array;
};

struct Ostream
{
    void* a;
    void* b;
    void* c;
    void* d;
};

extern char DAT_142df36e8[];
extern char DAT_142df370c[];
extern char DAT_142df3770[];

void hkError_messageWarning(uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4);
void* hkErrStream_ctor(void* ostr, void* buf, int bufSize);
void hkErrStream_dtor(void* ostr);
void* hkOstream_op_shift_left(void* os, const char* text);
void* hkOstream_op_shift_left_2(void* os, void* str);
void hkbLuaBase_LuaBufferWriter_ctor(void* bufferWriter, void* array);
int hkbLuaBase_LuaBufferWriter_write(void* state, const void* data, uint64_t size, void* bufferWriter);
void* hkbLuaBase_convertToLuaState(void* vL);
int hkbInternal_lua_dump(void* state, void* writer, void* bufferWriter);
int hkbInternal_luaL_loadbuffer(void* state, const void* data, uint64_t size, const char* name);
void hkbInternal_lua_pop(void* state, int n);
char* hkbInternal_lua_tostring(void* state, int index);

bool hkbLuaBase_precompileFileContents(void* vL, void* outBytecode, void* fullPath, void* fileContents)
{
    void* luaState = hkbLuaBase_convertToLuaState(vL);
    const char* name = *(const char**)fullPath;
    int size = *(int*)((uint8_t*)fileContents + 8);
    const void* data = *(void**)fileContents;
    if (hkbInternal_luaL_loadbuffer(luaState, data, (uint64_t)(int64_t)size, name) != 0)
    {
        const char* errString = hkbInternal_lua_tostring(luaState, -1);
        Ostream ostr;
        char assertBuf[0x200];
        hkErrStream_ctor(&ostr, assertBuf, 0x200);
        void* os = hkOstream_op_shift_left(&ostr, DAT_142df36e8);
        os = hkOstream_op_shift_left_2(os, fullPath);
        os = hkOstream_op_shift_left(os, DAT_142df370c);
        hkOstream_op_shift_left(os, errString);
        hkError_messageWarning(0x3b51aa2d, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 499);
        hkErrStream_dtor(&ostr);
        hkbInternal_lua_pop(luaState, 1);
        return false;
    }
    *(uint32_t*)((uint8_t*)outBytecode + 8) = 0;
    LuaBufferWriter bufferWriter;
    hkbLuaBase_LuaBufferWriter_ctor(&bufferWriter, outBytecode);
    bool result = true;
    if (hkbInternal_lua_dump(luaState, (void*)hkbLuaBase_LuaBufferWriter_write, &bufferWriter) != 0)
    {
        Ostream ostr;
        char assertBuf[0x200];
        hkErrStream_ctor(&ostr, assertBuf, 0x200);
        void* os = hkOstream_op_shift_left(&ostr, DAT_142df3770);
        hkOstream_op_shift_left_2(os, fullPath);
        hkError_messageWarning(0x3a67ac8e, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 0x200);
        hkErrStream_dtor(&ostr);
        result = false;
    }
    hkbInternal_lua_pop(luaState, 1);
    return result;
}
}   // namespace f4m_1419fab40

// @f4 0x1419faf30
// hkbLuaBase::hklua_error   hkbluabase.cpp:705
namespace f4m_1419faf40 {
void hkbInternal_lua_concat(uint64_t a1, int a2);
uint64_t hkbInternal_lua_error(uint64_t a1);
int64_t hkbInternal_lua_pushvfstring(uint64_t a1, uint64_t a2, uint64_t a3);
void hkbInternal_luaL_where(uint64_t a1, int a2);

int hkbLuaBase_hklua_error(uint64_t a1, char a2, uint64_t a3, ...)
{
    if (a2 != '\0')
        return 0;
    va_list args;
    va_start(args, a3);
    hkbInternal_luaL_where(a1, 1);
    hkbInternal_lua_pushvfstring(a1, a3, (uint64_t)args);
    hkbInternal_lua_concat(a1, 2);
    return (int)hkbInternal_lua_error(a1);
}
}   // namespace f4m_1419faf40

// @f4 0x1419fafa0
// hkbLuaBase::checkNumArgs   hkbluabase.cpp:731
namespace f4m_1419fafb0 {
int hkbInternal_lua_gettop(void*);
int hkbInternal_luaL_error(void*, const char*, ...);

void hkbLuaBase_checkNumArgs(void* apArg1, int apArg2, const char* apArg3)
{
    int result = hkbInternal_lua_gettop(apArg1);
    if (result != apArg2)
    {
        hkbInternal_luaL_error(apArg1, "Error: %s expected %d arguments, found %d.", apArg3, apArg2, result);
    }
}
}   // namespace f4m_1419fafb0

// @f4 0x1419faff0
// hkbLuaBase::checkNumArgs   hkbluabase.cpp:744
namespace f4m_1419fb000 {
int hkbInternal_lua_gettop(void* self);
void hkbInternal_luaL_error(void* self, const char* format, void* arg, int min, int max, int value);

extern char DAT_142df3898;

int hkbLuaBase_checkNumArgs_2(void* self, int min, int max, void* arg)
{
    int value = hkbInternal_lua_gettop(self);
    if (value < min || value > max)
    {
        hkbInternal_luaL_error(self, &DAT_142df3898, arg, min, max, value);
        return -1;
    }
    return value;
}
}   // namespace f4m_1419fb000

// @f4 0x1419fb060
// hkbLuaBase::isUserData   hkbluabase.cpp:764
namespace f4m_1419fb070 {
namespace hkbInternal {
struct lua_State;
void* lua_touserdata(lua_State* L, int idx);
void lua_pop(lua_State* L, int n);
int lua_rawequal(lua_State* L, int a, int b);
}
int hkbInternal_lua_getmetatable(hkbInternal::lua_State* L, int idx);
void hkbInternal_lua_getfield(hkbInternal::lua_State* L, int idx, const char* name);

class hkbLuaBase
{
public:
    static bool isUserData(hkbInternal::lua_State* L, int i, const char* name);
};

// src: PC_PDB_2019 0x1419fb070
bool hkbLuaBase::isUserData(hkbInternal::lua_State* L, int i, const char* name)
{
    if (hkbInternal::lua_touserdata(L, i))
    {
        if (hkbInternal_lua_getmetatable(L, i))
        {
            hkbInternal_lua_getfield(L, -10000, name);
            if (hkbInternal::lua_rawequal(L, -1, -2))
            {
                hkbInternal::lua_pop(L, 2);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1419fb070

// @f4 0x1419fb0f0
// hkbLuaBase::getOptions   hkbluabase.cpp:1025
namespace f4m_1419fb100 {
namespace hkbInternal {
    struct lua_State;

    void lua_getglobal(lua_State* L, const char* name);
    int lua_isnil(lua_State* L, int n);
    void lua_pop(lua_State* L, int n);
    lua_State* lua_tothread(lua_State* L, int idx);
}

class hkbLuaBase {
public:
    class LuaOptions;

private:
    static int hklua_error(hkbInternal::lua_State* L, bool cond, const char* fmt, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fb100
const hkbLuaBase::LuaOptions* hkbLuaBase::getOptions(hkbInternal::lua_State* L) {
    hkbInternal::lua_getglobal(L, "hkbSelf");
    hklua_error(L, !hkbInternal::lua_isnil(L, 1), "The Behavior Context is not available from this callback.");
    const LuaOptions* options = (const LuaOptions*)hkbInternal::lua_tothread(L, -1);
    hkbInternal::lua_pop(L, 1);
    return options;
}
}   // namespace f4m_1419fb100

// @f4 0x1419fb160
// hkbLuaBase::accessTimestep   hkbluabase.cpp:1046
namespace f4m_1419fb170 {
namespace hkbInternal
{
    struct lua_State;
}

class hkbContext;
class hkbGeneratorOutput;
class hkbEvent;
class hkbSpatialQueryInterface;

extern const char DAT_142df39a8[];

int hkbLuaBase_hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...);

class hkbLuaBase_9fb170
{
public:
    class LuaOptions
    {
    public:
        const char* m_script;
        const char* m_rootPath;
        const hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        const hkbEvent* m_event;
        hkbSpatialQueryInterface* m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned int m_internalData;
        const char* m_callerName;
    };

    static float accessTimestep(hkbInternal::lua_State* L, const LuaOptions* options);
};

// src: PC_PDB_2019 0x1419fb170
float hkbLuaBase_9fb170::accessTimestep(hkbInternal::lua_State* L, const LuaOptions* options)
{
    float timestep = options->m_timestep;
    hkbLuaBase_hklua_error(L, timestep >= 0.0f, DAT_142df39a8);
    return timestep;
}
}   // namespace f4m_1419fb170

// @f4 0x1419fb1a0
// hkbLuaBase::accessContext   hkbluabase.cpp:1064
namespace f4m_1419fb1b0 {
extern const char DAT_142df3968[];

class hkbBehaviorGraph;
class hkbContext;

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static int hklua_error(hkbInternal::lua_State* L, bool a2, const char* a3, ...);
    static const hkbBehaviorGraph* accessBehavior(hkbInternal::lua_State* L, const hkbContext* context);
};

// src: PC_PDB_2019 0x1419fb1b0
const hkbBehaviorGraph* hkbLuaBase::accessBehavior(hkbInternal::lua_State* L, const hkbContext* context)
{
    const hkbBehaviorGraph* behavior = *reinterpret_cast<const hkbBehaviorGraph* const*>(reinterpret_cast<const char*>(context) + 0x10);
    hklua_error(L, behavior != 0, DAT_142df3968);
    return behavior;
}
}   // namespace f4m_1419fb1b0

// @f4 0x1419fb1d0
// hkbLuaBase::accessBehavior   hkbluabase.cpp:1082
namespace f4m_1419fb1e0 {
namespace hkbInternal {
    struct lua_State;
}

class hkbBehaviorGraph;

class hkbContext {
public:
    void* m_character;                  // +0x00
    hkbBehaviorGraph* m_rootBehavior;   // +0x08
    hkbBehaviorGraph* m_behavior;       // +0x10
};

class hkbLuaBase {
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* fmt, ...);
    static hkbBehaviorGraph const* hkbLuaBase_accessBehavior(hkbInternal::lua_State* L, hkbContext const* context);
};

extern uint8_t DAT_142df39e0[];

// src: PC_PDB_2019 0x1419fb1e0
hkbBehaviorGraph const* hkbLuaBase::hkbLuaBase_accessBehavior(hkbInternal::lua_State* L, hkbContext const* context)
{
    hkbBehaviorGraph const* behavior = context->m_behavior;
    hklua_error(L, behavior != 0, (const char*)DAT_142df39e0);
    return behavior;
}
}   // namespace f4m_1419fb1e0

// @f4 0x1419fb200
// hkbLuaBase::accessCharacter   hkbluabase.cpp:1100
namespace f4m_1419fb210 {
// Stand-ins for the Havok types used here; names and field offsets follow the game's own layouts.
namespace hkbInternal
{
struct lua_State;
}

class hkbCharacter;

class hkbContext
{
public:
    const hkbCharacter* m_character; // +0x00
};

extern "C"
{
extern const char DAT_142df3a18[];
}

class hkbLuaBase
{
public:
    // src: PC_PDB_2019 0x1419fb210
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);

private:
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...);
};

const hkbCharacter* hkbLuaBase::accessCharacter(hkbInternal::lua_State* L, const hkbContext* context)
{
    const hkbCharacter* character = context->m_character;
    hklua_error(L, character != nullptr, DAT_142df3a18);
    return character;
}
}   // namespace f4m_1419fb210

// @f4 0x1419fb230
// hkbLuaBase::accessCharacter   hkbluabase.cpp:1118
namespace f4m_1419fb240 {
extern uint64_t hkbLuaBase_accessContext(void);
extern void hkbLuaBase_accessCharacter_2(uint64_t, uint64_t);

void hkbLuaBase_accessCharacter(uint64_t argument1)
{
  uint64_t value1;

  value1 = hkbLuaBase_accessContext();
  hkbLuaBase_accessCharacter_2((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1419fb240

// @f4 0x1419fb260
// hkbLuaBase::accessSkeleton   hkbluabase.cpp:1133
namespace f4m_1419fb270 {
namespace hkbInternal { struct lua_State { }; }
struct Rig { unsigned char pad[0x20]; void* skeleton; };
struct HkbCharacter { unsigned char pad[0x78]; Rig* rig; };
class hkaSkeleton { };

extern "C" void hkbLuaBase_hklua_error(hkbInternal::lua_State* L, int available,
                              const void* message);
extern unsigned char DAT_142df3a50[];

class hkbLuaBase {
public:
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L,
                                              const HkbCharacter* character);
};

// src: PC_PDB_2019 0x1419fb270
const hkaSkeleton* hkbLuaBase::accessSkeleton(hkbInternal::lua_State* L,
                                               const HkbCharacter* character)
{
    void* skeleton = character->rig->skeleton;
    struct B { bool b; } x; if (skeleton) x.b = true; else x.b = false;

    hkbLuaBase_hklua_error(L, x.b, DAT_142df3a50);
    return (const hkaSkeleton*)skeleton;
}
}   // namespace f4m_1419fb270

// @f4 0x1419fb2a0
// hkbLuaBase::accessSkeleton   hkbluabase.cpp:1151
namespace f4m_1419fb2b0 {
extern uint64_t hkbLuaBase_accessContext(void);
extern uint64_t hkbLuaBase_accessCharacter_2(uint64_t, uint64_t);
extern void hkbLuaBase_accessSkeleton_2(uint64_t, uint64_t);

void hkbLuaBase_accessSkeleton(uint64_t argument1)
{
  uint64_t value1;

  value1 = hkbLuaBase_accessContext();
  value1 = hkbLuaBase_accessCharacter_2((uint64_t)(argument1), (uint64_t)(value1));
  hkbLuaBase_accessSkeleton_2((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1419fb2b0

// @f4 0x1419fb2d0
// hkbLuaBase::accessQueryInterface   hkbluabase.cpp:1166
namespace f4m_1419fb2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
};

void hkbLuaBase_hklua_error(void*, bool, const char*, ...);

void* hkbLuaBase_accessQueryInterface(void* apArg1, Object* apArg2)
{
    void* value = apArg2->m28;
    hkbLuaBase_hklua_error(apArg1, value != 0, "The Spatial Query Interface is not available from this callback.");
    return value;
}
}   // namespace f4m_1419fb2e0

// @f4 0x1419fb300
// hkbLuaBase::accessHandleEvent   hkbluabase.cpp:1184
namespace f4m_1419fb310 {
// src: PC_PDB_2019 0x1419fb310
// src: Havok Content Tools 2012.1.0

class hkbEvent;
class hkbContext;
class hkbGeneratorOutput;
class hkbSpatialQueryInterface;

namespace hkbInternal {
    struct lua_State;
}

class hkbLuaBase {
    // Stand-in for the layout in the 2019 PDB; only field offsets matter here.
    class LuaOptions {
    public:
        const char* m_script;                        // 0
        const char* m_rootPath;                      // 8
        const hkbContext* m_context;                 // 16
        hkbGeneratorOutput* m_output;                // 24
        const hkbEvent* m_event;                     // 32
        hkbSpatialQueryInterface* m_queryInterface;  // 40
        float m_timestep;                            // 48
        int m_refId;                                 // 52
        unsigned int m_internalData;                 // 56
        const char* m_callerName;                    // 64
    };

    static int hklua_error(hkbInternal::lua_State* L, bool isError, const char* message, ...);

    // Declaration from the 2019 PDB:
    // static hkbEvent const* hkbLuaBase::accessHandleEvent(hkbInternal::lua_State* L, hkbLuaBase::LuaOptions const* options)
    static const hkbEvent* accessHandleEvent(hkbInternal::lua_State* L, const LuaOptions* options);
};

// src: PC_PDB_2019 0x1419fb310
const hkbEvent* hkbLuaBase::accessHandleEvent(hkbInternal::lua_State* L, const LuaOptions* options) {
    hklua_error(L, options->m_event != nullptr,
                "The hkbEvent is not available from this callback.");
    return options->m_event;
}
}   // namespace f4m_1419fb310

// @f4 0x1419fb330
// hkbLuaBase::accessGeneratorOutput   hkbluabase.cpp:1201
namespace f4m_1419fb340 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hkbLuaBase_hklua_error(void*, int, const char*);
unsigned char hkbLuaBase_isGenerating(void*, void*);

void* hkbLuaBase_accessGeneratorOutput(void* apArg1, Object* apArg2)
{
    hkbLuaBase_hklua_error(apArg1, hkbLuaBase_isGenerating(apArg2, apArg2), "The Generator Output is not available from this callback.");
    return apArg2->m18;
}
}   // namespace f4m_1419fb340

// @f4 0x1419fb370
// hkbLuaBase::getLocalPose   hkbluabase.cpp:1216
namespace f4m_1419fb380 {
// src: symbol map
class hkQsTransformf;
class GeneratorOutput_1419fb380;
namespace hkbInternal { struct lua_State; }

class LuaBase_1419fb380 {
private:
    static hkQsTransformf* getLocalPose(hkbInternal::lua_State* L, GeneratorOutput_1419fb380* output);
};

struct TrackHeader_1419fb380 {
    short capacity;
    short numData;
    short dataOffset;
    short elementSize;
    float onFraction;
    char flags;
    char type;
    char pad[2];

    int getNumData() const { return numData; }
};

struct Tracks_1419fb380 {
    int numBytes;
    int numTracks;
    int unused[2];
    TrackHeader_1419fb380 headers[1];
};

class GeneratorOutput_1419fb380 {
public:
    Tracks_1419fb380* tracks;
};

struct PoseView_1419fb380 {
    int size;
    TrackHeader_1419fb380* header;

    PoseView_1419fb380(TrackHeader_1419fb380* h, int n) : size(n), header(h) {}
};

inline PoseView_1419fb380 getPose_1419fb380(Tracks_1419fb380* tracks)
{
    TrackHeader_1419fb380* header = &tracks->headers[2];
    return PoseView_1419fb380(header, header->getNumData());
}

// src: PC_PDB_2019 0x1419fb380
hkQsTransformf* LuaBase_1419fb380::getLocalPose(hkbInternal::lua_State*, GeneratorOutput_1419fb380* output)
{
    Tracks_1419fb380* tracks = output->tracks;
    if (tracks->numTracks > 2 && !(tracks->headers[2].flags & 0x10)) {
        PoseView_1419fb380 pose = getPose_1419fb380(tracks);
        if (pose.size > 0) {
            return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + pose.header->dataOffset);
        }
    }
    return 0;
}
}   // namespace f4m_1419fb380

// @f4 0x1419fb3a0
// hkbLuaBase::isGenerating   hkbluabase.cpp:1244
namespace f4m_1419fb3b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


bool hkbLuaBase_isGenerating(Object* apArg1)
{
    return (apArg1->m18 != 0);
}
}   // namespace f4m_1419fb3b0

// @f4 0x1419fb3b0
// hkbLuaBase::pushVariableValueInternal   hkbluabase.cpp:899
namespace f4m_1419fb3c0 {
namespace hkbInternal {
struct lua_State;
void lua_pushinteger(lua_State *, int);
void lua_pushboolean(lua_State *, int);
void lua_pushnumber(lua_State *, float);
int luaL_error(lua_State *, const char *, ...);
} // namespace hkbInternal
struct hkbVariableValue {
  int m_value;
  template <class T> T get() const {
    int bits = m_value;
    T out;
    memcpy(&out, &bits, sizeof(T));
    return out;
  }
};

class hkbVariableValueSet : public hkReferencedObject {
public:
  hkArray<hkbVariableValue> m_wordVariableValues;
  hkArray<hkVector4f> m_quadVariableValues;
};
struct hkbVariableInfo {
  short role, flags;
  signed char m_type;
};
struct hkbVariableBounds {
  hkbVariableValue m_min, m_max;
};
class hkbBehaviorGraphData : public hkReferencedObject {
public:
  hkArray<float> m_attributeDefaults;
  hkArray<hkbVariableInfo> m_variableInfos, m_characterPropertyInfos;
  hkArray<int> m_eventInfos;
  hkArray<hkbVariableBounds> m_variableBounds;
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternal(int) const;
  virtual int getInternal(int) const;
};
class hkbBehaviorGraph {
public:
  char m_nodeState[200];
  hkbBehaviorGraphData *m_data;
  char m_instanceState[48];
  hkbSymbolIdMap *m_variableIdMap;
  void *m_characterPropertyIdMap;
  hkbVariableValueSet *m_variableValueSet;
};
class hkbCharacter {
public:
  char m_characterState[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  hkbBehaviorGraph &getRootBehavior() const {
    return *(m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph);
  }
};

namespace hkbUtils {
inline int convertInternalIdToInternalId(const hkbSymbolIdMap *aToExternalIdMap,
                                         const hkbSymbolIdMap *bToExternalIdMap,
                                         const int aInternalIndex) {
  if (aToExternalIdMap == bToExternalIdMap)
    return aInternalIndex;
  int externalIndex = (aToExternalIdMap == 0)
                          ? aInternalIndex
                          : aToExternalIdMap->getExternal(aInternalIndex);
  return (bToExternalIdMap == 0) ? externalIndex
                                 : bToExternalIdMap->getInternal(externalIndex);
}

} // namespace hkbUtils
class hkbLuaBase {
  static hkVector4f &hkVector4_push(hkbInternal::lua_State *,
                                    const hkVector4f &);
  static hkQuaternionf &hkQuaternion_push(hkbInternal::lua_State *,
                                          const hkQuaternionf &);
  static void pushVariableValueInternal(hkbInternal::lua_State *, int,
                                        const hkbContext &);
};
// src: PC_PDB_2019 0x1419fb3c0
void hkbLuaBase::pushVariableValueInternal(hkbInternal::lua_State *L,
                                           int variableId,
                                           const hkbContext &context) {

  const hkbBehaviorGraph *current = context.m_behavior;
  const hkbBehaviorGraphData *data = context.m_behavior->m_data;
  const hkbBehaviorGraph &root = context.getRootBehavior();
  const int id = hkbUtils::convertInternalIdToInternalId(
      current->m_variableIdMap, root.m_variableIdMap, variableId);
  switch (data->m_variableInfos[variableId].m_type) {
  case 0:
    hkbInternal::lua_pushboolean(
        L, context.getRootBehavior()
                   .m_variableValueSet->m_wordVariableValues[id]
                   .m_value != 0);
    break;
  case 1:
    hkbInternal::lua_pushinteger(
        L, context.getRootBehavior()
               .m_variableValueSet->m_wordVariableValues[id]
               .get<signed char>());
    break;
  case 2:
    hkbInternal::lua_pushinteger(
        L, context.getRootBehavior()
               .m_variableValueSet->m_wordVariableValues[id]
               .get<short>());
    break;
  case 3:
    hkbInternal::lua_pushinteger(
        L, context.getRootBehavior()
               .m_variableValueSet->m_wordVariableValues[id]
               .get<int>());
    break;
  case 4:
    hkbInternal::lua_pushnumber(
        L, context.getRootBehavior()
               .m_variableValueSet->m_wordVariableValues[id]
               .get<float>());
    break;

  case 7: {
    hkbVariableValueSet *set = context.getRootBehavior().m_variableValueSet;
    hkVector4_push(
        L, set->m_quadVariableValues[set->m_wordVariableValues[id].m_value]);
    break;
  }
  case 8: {
    hkbVariableValueSet *set = context.getRootBehavior().m_variableValueSet;
    hkQuaternion_push(
        L,
        reinterpret_cast<const hkQuaternionf &>(
            set->m_quadVariableValues[set->m_wordVariableValues[id].m_value]));
    break;
  }
  default:
    hkbInternal::luaL_error(L, "Variable type is not supported");
    break;
  }
}
}   // namespace f4m_1419fb3c0

// @f4 0x1419fb620
// hkbLuaBase::setVariableValueInternal   hkbluabase.cpp:965
namespace f4m_1419fb630 {
namespace hkbInternal {
struct lua_State;
float luaL_checknumber(lua_State *, int);
int luaL_error(lua_State *, const char *, ...);
} // namespace hkbInternal
extern int hkbInternal_lua_toboolean(hkbInternal::lua_State *, int);
struct hkbVariableValue {
  int m_value;
  template <class T> T get() const {
    int bits = m_value;
    T out;
    memcpy(&out, &bits, sizeof(T));
    return out;
  }
  template <class T> void set(T v) { m_value = int(v); }
};
template <> inline void hkbVariableValue::set<float>(float v) {
  m_value = *reinterpret_cast<int *>(&v);
}
class hkbVariableValueSet : public hkReferencedObject {
public:
  hkArray<hkbVariableValue> m_wordVariableValues;
  hkArray<hkVector4f> m_quadVariableValues;
};
struct hkbVariableInfo {
  short role, flags;
  signed char m_type;
};
struct hkbVariableBounds {
  hkbVariableValue m_min, m_max;
};
class hkbBehaviorGraphData : public hkReferencedObject {
public:
  hkArray<float> m_attributeDefaults;
  hkArray<hkbVariableInfo> m_variableInfos, m_characterPropertyInfos;
  hkArray<int> m_eventInfos;
  hkArray<hkbVariableBounds> m_variableBounds;
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternal(int) const;
  virtual int getInternal(int) const;
};
class hkbBehaviorGraph {
public:
  char m_nodeState[200];
  hkbBehaviorGraphData *m_data;
  char m_instanceState[48];
  hkbSymbolIdMap *m_variableIdMap;
  void *m_characterPropertyIdMap;
  hkbVariableValueSet *m_variableValueSet;
  template <class T>
  __forceinline void setVariableValueWord(int id, T value, bool clamp) {
    int index = m_variableIdMap->getInternal(id);
    if (clamp && m_data->m_variableBounds.getSize()) {
      const hkbVariableBounds *bound = m_data->m_variableBounds.begin() + index;
      const T high = bound->m_max.get<T>();
      const T low = bound->m_min.get<T>();
      value = hkMath::clamp(value, low, high);
    }
    if (index != -1)
      m_variableValueSet->m_wordVariableValues[index].set(value);
  }
  __forceinline void setVariableValueQuad(int id, const hkVector4f &v) {
    int i = m_variableIdMap->getInternal(id);
    m_variableValueSet->m_quadVariableValues
        [m_variableValueSet->m_wordVariableValues[i].m_value] = v;
  }
};
class hkbCharacter {
public:
  char m_characterState[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  hkbBehaviorGraph &root() const {
    return *(m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph);
  }
};
class hkbLuaBase {
  static hkVector4f &hkVector4_check(hkbInternal::lua_State *, int);
  static hkQuaternionf &hkQuaternion_check(hkbInternal::lua_State *, int);
  static void setVariableValueInternal(hkbInternal::lua_State *, int, int, int,
                                       bool, const hkbContext &);
};
// src: PC_PDB_2019 0x1419fb630
void hkbLuaBase::setVariableValueInternal(hkbInternal::lua_State *L,
                                          int externalBehaviorID,
                                          int internalBehaviorID,
                                          int stackIndex, bool clamp,
                                          const hkbContext &context) {
  switch (
      context.m_behavior->m_data->m_variableInfos[internalBehaviorID].m_type) {
  case 0:
    context.root().setVariableValueWord(
        externalBehaviorID, hkbInternal_lua_toboolean(L, stackIndex) != 0, false);
    break;
  case 1:
    context.root().setVariableValueWord(
        externalBehaviorID,
        (signed char)hkbInternal::luaL_checknumber(L, stackIndex), clamp);
    break;
  case 2:
    context.root().setVariableValueWord(
        externalBehaviorID, (short)hkbInternal::luaL_checknumber(L, stackIndex),
        clamp);
    break;
  case 3:
    context.root().setVariableValueWord(
        externalBehaviorID, (int)hkbInternal::luaL_checknumber(L, stackIndex),
        clamp);
    break;
  case 4:
    context.root().setVariableValueWord(
        externalBehaviorID, hkbInternal::luaL_checknumber(L, stackIndex),
        clamp);
    break;
  case 7:
    context.root().setVariableValueQuad(externalBehaviorID,
                                        hkVector4_check(L, stackIndex));
    break;
  case 8:
    context.root().setVariableValueQuad(
        externalBehaviorID, hkQuaternion_check(L, stackIndex).m_vec);
    break;
  default:
    hkbInternal::luaL_error(L, "Variable type is not supported");
    break;
  }
}
}   // namespace f4m_1419fb630

// @f4 0x1419fba10
// hkbLuaBase::checkBoneIndexInternal   hkbluabase.cpp:1429
namespace f4m_1419fba20 {
namespace hkbInternal {
struct lua_State;
int lua_isnumber(lua_State* L, int idx);
int lua_isthread(lua_State* L, int idx);
int lua_tointeger(lua_State* L, int idx);
const char* lua_tostring(lua_State* L, int idx);
int luaL_error(lua_State* L, const char* fmt, ...);
}

class hkaSkeleton;
class hkbGeneratorOutput;
extern const char DAT_142df3c48[];

class hkbLuaBase
{
public:
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int i, const hkaSkeleton* skeleton, bool throwContextError, const hkbGeneratorOutput* output);
private:
    static int hklua_error(hkbInternal::lua_State* L, bool cond, const char* fmt, ...);
    static int getBoneIndexFromNameInternal(const hkaSkeleton* s, const char* name);
    static bool isBoneValidInternal(int idx, const hkaSkeleton* s, const hkbGeneratorOutput* out);
};

// src: PC_PDB_2019 0x1419fba20
int hkbLuaBase::checkBoneIndexInternal(hkbInternal::lua_State* L, int i, const hkaSkeleton* skeleton, bool throwContextError, const hkbGeneratorOutput* output)
{
    int boneIndex = -1;
    if (hkbInternal::lua_isnumber(L, i))
    {
        boneIndex = hkbInternal::lua_tointeger(L, i);
    }
    else if (hkbInternal::lua_isthread(L, i))
    {
        const char* name = hkbInternal::lua_tostring(L, i);
        boneIndex = getBoneIndexFromNameInternal(skeleton, name);
    }
    else
    {
        hkbInternal::luaL_error(L, "Expected bone index or bone name.");
    }
    if (!isBoneValidInternal(boneIndex, skeleton, output))
    {
        hklua_error(L, !throwContextError, DAT_142df3c48, boneIndex);
        return -1;
    }
    return boneIndex;
}
}   // namespace f4m_1419fba20

// @f4 0x1419fbae0
// hkbLuaBase::getBoneIndexFromNameInternal   hkbluabase.cpp:1472
namespace f4m_1419fbaf0 {
// hkbLuaBase::getBoneIndexFromNameInternal
// src: PC_PDB_2019 0x1419fbaf0

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;  // 00
        hkUint32 m_time0;                 // 08
        hkUint32 m_time1;                 // 0C

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    static __forceinline hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }
    __forceinline hkBool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline void* getEnd() { return m_end; }
    __forceinline void setEnd(void* ptr) { m_end = static_cast<char*>(ptr); }

    char* m_start;            // 00
    char* m_end;              // 08
    char* m_capacity;         // 10
    char* m_capacityMinus16;  // 18
};

struct hkaBone {
    hkStringPtr m_name;       // 00
    hkBool m_lockTranslation; // 08
};

class hkaSkeleton {
public:
    char pad00[0x28];         // 00
    hkArray<hkaBone> m_bones; // 28
};

struct hkbInternal_lua_State;

class hkbLuaBase {
private:
    static int getBoneIndexFromNameInternal(const hkaSkeleton* skeleton, const char* boneName);
};

static __forceinline int findBoneWithName(const hkaSkeleton* skeleton, const char* boneName)
{
    for (int i = 0; i < skeleton->m_bones.getSize(); ++i) {
        const char* name = skeleton->m_bones[i].m_name.cString();
        if (name != 0 && hkString::strCmp(boneName, name) == 0) {
            return i;
        }
    }
    return -1;
}

int hkbLuaBase::getBoneIndexFromNameInternal(const hkaSkeleton* skeleton, const char* boneName)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "TthkbLuaBase::getBoneIndexFromNameInternal";
        h->setTime();
        stream.setEnd(h + 1);
    }
    int boneIndex = findBoneWithName(skeleton, boneName);
    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = DAT_142c630d0;
        h->setTime();
        stream.setEnd(h + 1);
    }
    return boneIndex;
}
}   // namespace f4m_1419fbaf0

// @f4 0x1419fbbc0
// hkbLuaBase::isBoneValidInternal   hkbluabase.cpp:1508
namespace f4m_1419fbbd0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?isBoneValidInternal@hkbLuaBase@@CA_NHPEBVhkaSkeleton@@PEBVhkbGeneratorOutput@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkLocalFrame;
class hkaBone;
class hkaSkeleton;
class hkbGeneratorOutput;
class hkbGeneratorOutputUtils;
class hkbGeneratorPartitionInfo;
class hkbLuaBase;
class hkbLuaBase
{
public:
private:
	static bool isBoneValidInternal(int bone, hkaSkeleton const * __restrict skeleton, hkbGeneratorOutput const * __restrict output) throw();
public:
};
class hkaSkeleton : public hkReferencedObject
{
public:
	struct LocalFrameOnBone;
	struct Partition;
	hkStringPtr m_name;
	hkArray<short,hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone,hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;
	hkArray<float,hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;
	hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;
	hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;
};
class hkaBone
{
public:
	hkStringPtr m_name;
	hkBool m_lockTranslation;
};
class hkbGeneratorOutput
{
public:
	struct TrackHeader;
	struct TrackMasterHeader;
	struct Tracks;
	enum TrackFlags {};
	enum TrackTypes {};
	struct TrackHeader
	{
		short m_capacity;
		short m_numData;
		short m_dataOffset;
		short m_elementSizeBytes;
		float m_onFraction;
		hkFlags<hkbGeneratorOutput::TrackFlags,signed char> m_flags;
		hkEnum<hkbGeneratorOutput::TrackTypes,signed char> m_type;
	};
	struct TrackMasterHeader
	{
		int m_numBytes;
		int m_numTracks;
		char m_unused[8];
	};
	struct Tracks
	{
		hkbGeneratorOutput::TrackMasterHeader m_masterHeader;
		hkbGeneratorOutput::TrackHeader m_trackHeaders[1];
	};
	hkbGeneratorOutput::Tracks* m_tracks;
	bool m_deleteTracks;
};
class hkbGeneratorOutputUtils
{
public:
	static bool hasBoneIndex(hkbGeneratorPartitionInfo const & partitionInfo, int numPoseLocal, short boneIdx);
};
bool hkbLuaBase::isBoneValidInternal(int bone, hkaSkeleton const * __restrict skeleton, hkbGeneratorOutput const * __restrict output)
{
    if (bone >= 0 && bone < skeleton->m_bones.getSize())
    {
        if (output != 0)
        {
            hkbGeneratorOutput::Tracks* t = output->m_tracks;
            t = output->m_tracks;
int boneIdx = (int)(short)bone;
            if (t->m_masterHeader.m_numTracks > 2)
            {
                hkbGeneratorOutput::TrackHeader const& h = t->m_trackHeaders[2];
                if (h.m_flags.noneIsSet(0x10))
                {
                    int numPoseLocal = h.m_numData;
                    if (numPoseLocal > 0)
                    {
                        float* __restrict data = (float*)((char*)t + t->m_trackHeaders[2].m_dataOffset);
                        hkbGeneratorPartitionInfo const* info = (hkbGeneratorPartitionInfo const*)(data + (((__int64)(numPoseLocal + 4) & ~0x3) + (__int64)t->m_trackHeaders[2].m_numData * 12));
                        return hkbGeneratorOutputUtils::hasBoneIndex(*info, numPoseLocal, (short)boneIdx);
                    }
                }
            }
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1419fbbd0

// @f4 0x1419fbc30
// hkbLuaBase::getBoneModelSpaceInternal   hkbluabase.cpp:2369
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419fbc40 {
// The game's vector constant table is external data at a known address; bind the
// shared header's table name to that placeholder so every constant load resolves.
#define g_vectorfConstants g_vectorfConstants_f


// src: PC_PDB_2019 0x1419fbc40

class hkaSkeleton : public hkReferencedObject
{
public:
    void const* m_name;                                          // 0x10
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;    // 0x18
    hkArray<char, hkContainerHeapAllocator> m_bones;             // 0x28
    hkArray<char, hkContainerHeapAllocator> m_referencePose;     // 0x38
    hkArray<char, hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    char m_reserved58[0x30];                                     // 0x58 .. 0x88
};

class hkbLuaBase
{
private:
    static void getBoneModelSpaceInternal(int bone, hkaSkeleton const* skeleton,
                                          hkQsTransformf const* poseLocal, hkQsTransformf& boneMSOut);
};

void hkbLuaBase::getBoneModelSpaceInternal(int bone, hkaSkeleton const* skeleton,
                                           hkQsTransformf const* poseLocal, hkQsTransformf& boneMSOut)
{
    boneMSOut.setIdentity();
    if (!poseLocal || bone < 0) return;
    for (int index = bone; index >= 0; index = skeleton->m_parentIndices[index])
    {
        boneMSOut.setMul(poseLocal[index], boneMSOut);
    }
}
}   // namespace f4m_1419fbc40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1419fbdb0
// hkbLuaBase::bool_check   hkbluabool.cxx:37
namespace f4m_1419fbdc0 {
int hkbInternal_lua_toboolean();

bool hkbLuaBase_bool_check()
{
    return (hkbInternal_lua_toboolean() != 0);
}
}   // namespace f4m_1419fbdc0

// @f4 0x1419fbdd0
// hkbLuaBase::bool_push   hkbluabool.cxx:42
namespace f4m_1419fbde0 {
void hkbInternal_lua_pushboolean(void*, int);

void hkbLuaBase_bool_push(void* apArg1, unsigned char apArg2)
{
    hkbInternal_lua_pushboolean(apArg1, apArg2);
}
}   // namespace f4m_1419fbde0

// @f4 0x1419fbde0
// hkbLuaBase::hkBool_check   hkbluabool.cxx:47
namespace f4m_1419fbdf0 {
extern uint64_t hkbInternal_lua_toboolean(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkBool_check(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int value1;

  value1 = (int)hkbInternal_lua_toboolean((uint64_t)(argument2), (uint64_t)(argument3));
  *(bool *)argument1 = value1 != 0;
  return argument1;
}
}   // namespace f4m_1419fbdf0

// @f4 0x1419fbe10
// hkbLuaBase::hkBool_push   hkbluabool.cxx:52
namespace f4m_1419fbe20 {
void hkbInternal_lua_pushboolean(void* L, int b);

void hkbLuaBase_hkBool_push(void* L, int b)
{
    hkbInternal_lua_pushboolean(L, b != 0);
}
}   // namespace f4m_1419fbe20

// @f4 0x1419fbe30
// hkbLuaBase::hkBool32_check   hkbluabool.cxx:57
namespace f4m_1419fbe40 {
int hkbInternal_lua_toboolean(void* apState, int aiIndex);

// src: PC_PDB_2019 0x1419fbe40
unsigned int hkbLuaBase_hkBool32_check(void* apState, int aiIndex)
{
    return hkbInternal_lua_toboolean(apState, aiIndex) != 0;
}
}   // namespace f4m_1419fbe40

// @f4 0x1419fbe50
// hkbLuaBase::hkBool32_push   hkbluabool.cxx:62
namespace f4m_1419fbe60 {
namespace hkbInternal
{
struct lua_State;
void lua_pushboolean(lua_State* L, int b);
}

class hkbLuaBase
{
public:
    static void hkBool32_push(hkbInternal::lua_State* L, int b);
};

// src: PC_PDB_2019 0x1419fbe60
void hkbLuaBase::hkBool32_push(hkbInternal::lua_State* L, int b)
{
    hkbInternal::lua_pushboolean(L, b != 0);
}
}   // namespace f4m_1419fbe60

// @f4 0x1419fbe70
// hkbLuaBase::hkBool_open   hkbluabool.cxx:67
namespace f4m_1419fbe80 {
namespace hkbInternal
{
	struct lua_State;
}

class hkbLuaBase
{
	static void hkBool_open(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fbe80
void hkbLuaBase::hkBool_open(hkbInternal::lua_State* L)
{
}
}   // namespace f4m_1419fbe80

// @f4 0x1419fbe80
// hkbLuaBase::hkReal_check   hkbluareal.cxx:31
namespace f4m_1419fbe90 {
void hkbInternal_luaL_checknumber();

void hkbLuaBase_hkReal_check(void)
{
    hkbInternal_luaL_checknumber();
    return;
}
}   // namespace f4m_1419fbe90

// @f4 0x1419fbe90
// hkbLuaBase::hkReal_push   hkbluareal.cxx:36
namespace f4m_1419fbea0 {
void hkbInternal_lua_pushnumber();

void hkbLuaBase_hkReal_push(void)
{
    hkbInternal_lua_pushnumber();
    return;
}
}   // namespace f4m_1419fbea0

// @f4 0x1419fbea0
// hkbLuaBase::hkReal_isType   hkbluareal.cxx:41
namespace f4m_1419fbeb0 {
int hkbInternal_lua_isnumber();

bool hkbLuaBase_hkReal_isType()
{
    return (hkbInternal_lua_isnumber() != 0);
}
}   // namespace f4m_1419fbeb0

// @f4 0x1419fbee0
// hkbLuaBase::int_push   hkbluaint.cxx:33
namespace f4m_1419fbef0 {
void hkbInternal_lua_pushinteger();

void hkbLuaBase_int_push(void)
{
    hkbInternal_lua_pushinteger();
    return;
}
}   // namespace f4m_1419fbef0

// @f4 0x1419fbef0
// hkbLuaBase::int_isType   hkbluaint.cxx:38
namespace f4m_1419fbf00 {
int hkbInternal_lua_isnumber();

bool hkbLuaBase_int_isType()
{
    return (hkbInternal_lua_isnumber() != 0);
}
}   // namespace f4m_1419fbf00

// @f4 0x1419fbf20
// hkbLuaBase::hkVector4_set   hkbluavector4.cxx:12
namespace f4m_1419fbf30 {
struct Quaternion_1419feae0;

extern const char DAT_142df1760;
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0*,int);
void* hkbLuaBase_hkVector4_check(void* context, int index);

int hkbLuaBase_hkVector4_set(void* context)
{
    hkbLuaBase_checkNumArgs(context, 5, &DAT_142df1760);

    float fifth = hkbLuaBase_hkReal_check((Quaternion_1419feae0*)context, 5);
    float fourth = hkbLuaBase_hkReal_check((Quaternion_1419feae0*)context, 4);
    float third = hkbLuaBase_hkReal_check((Quaternion_1419feae0*)context, 3);
    float second = hkbLuaBase_hkReal_check((Quaternion_1419feae0*)context, 2);

    __m128 packed = _mm_set_ps(fifth, fourth, third, second);
    float* target = (float*)hkbLuaBase_hkVector4_check(context, 1);
    _mm_store_ps(target, packed);

    return 0;
}
}   // namespace f4m_1419fbf30

// @f4 0x1419fbfe0
// hkbLuaBase::hkVector4_setAll   hkbluavector4.cxx:13
namespace f4m_1419fbff0 {
namespace hkbInternal { struct lua_State; }

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int narg);  // checked float arg

class hkVector4f
{
public:
	void setAll(float x) { m_quad = _mm_set1_ps(x); }
	__m128 m_quad;
};

class hkbLuaBase
{
public:
	static int hkVector4_setAll(hkbInternal::lua_State* L);
private:
	static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int narg);
};

// src: PC_PDB_2019 0x1419fbff0
int hkbLuaBase::hkVector4_setAll(hkbInternal::lua_State* L)
{
	checkNumArgs(L, 2, "hkVector4:setAll");
	float value = hkbLuaBase_hkReal_check(L, 2);
	hkVector4_check(L, 1).setAll(value);
	return 0;
}
}   // namespace f4m_1419fbff0

// @f4 0x1419fc040
// hkbLuaBase::hkVector4_setAll3   hkbluavector4.cxx:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419fc050 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkbInternal {
struct lua_State;
}

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_setAll3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fc050
int hkbLuaBase::hkVector4_setAll3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:setAll3");
    const float value = hkbLuaBase_hkReal_check(L, 2);
    hkVector4f& vector = hkVector4_check(L, 1);
    vector.setAll3(value);
    return 0;
}
}   // namespace f4m_1419fc050
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419fc0b0
// hkbLuaBase::hkVector4_setZero4   hkbluavector4.cxx:15
namespace f4m_1419fc0c0 {
extern const char DAT_142df17a0[];

void* hkbLuaBase_checkNumArgs(void* self, int index, const char* name);
void* hkbLuaBase_hkVector4_check(void* self, int index);

struct VectorResult1419fc0c0_1419fc0c0 {
    float x;
    float y;
    float z;
    float w;
};

int hkbLuaBase_hkVector4_setZero4(void* self)
{
    void* saved = self;
    hkbLuaBase_checkNumArgs(self, 1, DAT_142df17a0);
    VectorResult1419fc0c0_1419fc0c0* result = (VectorResult1419fc0c0_1419fc0c0*)hkbLuaBase_hkVector4_check(saved, 1);
    __m128 zero = _mm_setzero_ps();
    *(__m128*)result = zero;
    return 0;
}
}   // namespace f4m_1419fc0c0

// @f4 0x1419fc0f0
// hkbLuaBase::hkVector4_add4   hkbluavector4.cxx:16
namespace f4m_1419fc100 {
namespace hkbInternal { struct lua_State; }
void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
hkVector4f& hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);
extern const char DAT_142df17b8[];

// src: PC_PDB_2019 0x1419fc100
int hkVector4_add4(hkbInternal::lua_State* state)
{
    hkbLuaBase_checkNumArgs(state, 2, DAT_142df17b8);
    const hkVector4f& increment = hkbLuaBase_hkVector4_check(state, 2);
    hkVector4f& vector = hkbLuaBase_hkVector4_check(state, 1);
    vector.m_quad = _mm_add_ps(_mm_load_ps(&increment(0)), vector.m_quad);
    return 0;
}
}   // namespace f4m_1419fc100

// @f4 0x1419fc150
// hkbLuaBase::hkVector4_add3clobberW   hkbluavector4.cxx:17
namespace f4m_1419fc160 {
namespace hkbInternal { struct lua_State; }
void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
hkVector4f& hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);
extern const char DAT_142df17c8[];

// src: PC_PDB_2019 0x1419fc160
int hkVector4_add3clobberW(hkbInternal::lua_State* state)
{
    hkbLuaBase_checkNumArgs(state, 2, DAT_142df17c8);
    const hkVector4f& increment = hkbLuaBase_hkVector4_check(state, 2);
    hkVector4f& vector = hkbLuaBase_hkVector4_check(state, 1);
    vector.m_quad = _mm_add_ps(_mm_load_ps(&increment(0)), vector.m_quad);
    return 0;
}
}   // namespace f4m_1419fc160

// @f4 0x1419fc1b0
// hkbLuaBase::hkVector4_setAdd4   hkbluavector4.cxx:18
namespace f4m_1419fc1c0 {
// src: PC_PDB_2019 0x1419fc1c0

namespace hkbInternal
{
	struct lua_State;
}

class hkVector4f
{
public:
	__m128 m_quad;
};

class hkbLuaBase
{
private:
	static void checkNumArgs(hkbInternal::lua_State* state, int numArgs, const char* functionName);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
	static int hkVector4_setAdd4(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_setAdd4(hkbInternal::lua_State* L)
{
	hkbLuaBase::checkNumArgs(L, 3, "hkVector4:setAdd4");
	hkVector4f& v3 = hkbLuaBase::hkVector4_check(L, 3);
	hkVector4f& v2 = hkbLuaBase::hkVector4_check(L, 2);
	hkVector4f& v1 = hkbLuaBase::hkVector4_check(L, 1);
	v1.m_quad = _mm_add_ps(v2.m_quad, v3.m_quad);
	return 0;
}
}   // namespace f4m_1419fc1c0

// @f4 0x1419fc230
// hkbLuaBase::hkVector4_sub4   hkbluavector4.cxx:19
namespace f4m_1419fc240 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void sub(const hkVector4f& v) { m_quad = _mm_sub_ps(m_quad, v.m_quad); }
};

class hkbLuaBase
{
public:
    static int hkVector4_sub4(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fc240
int hkbLuaBase::hkVector4_sub4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:sub4");
    const hkVector4f& b = hkVector4_check(L, 2);
    hkVector4f& a = hkVector4_check(L, 1);
    a.sub(b);
    return 0;
}
}   // namespace f4m_1419fc240

// @f4 0x1419fc290
// hkbLuaBase::hkVector4_sub3clobberW   hkbluavector4.cxx:20
namespace f4m_1419fc2a0 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void sub(const hkVector4f& v) { m_quad = _mm_sub_ps(m_quad, v.m_quad); }
};

class hkbLuaBase
{
public:
    static int hkVector4_sub3clobberW(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fc2a0
int hkbLuaBase::hkVector4_sub3clobberW(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:sub3clobberW");
    const hkVector4f& b = hkVector4_check(L, 2);
    hkVector4f& a = hkVector4_check(L, 1);
    a.sub(b);
    return 0;
}
}   // namespace f4m_1419fc2a0

// @f4 0x1419fc2f0
// hkbLuaBase::hkVector4_setSub4   hkbluavector4.cxx:21
namespace f4m_1419fc300 {
namespace hkbInternal {
struct lua_State;
}

struct hkVector4f_9fc300
{
    __m128 m_quad;
};

void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
hkVector4f_9fc300* hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);

class hkbLuaBase_9fc300
{
public:
    static int hkVector4_setSub4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fc300
int hkbLuaBase_9fc300::hkVector4_setSub4(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 3, "hkVector4:setSub4");
    hkVector4f_9fc300* value = hkbLuaBase_hkVector4_check(L, 3);
    hkVector4f_9fc300* minuend = hkbLuaBase_hkVector4_check(L, 2);
    hkVector4f_9fc300* result = hkbLuaBase_hkVector4_check(L, 1);
    result->m_quad = _mm_sub_ps(minuend->m_quad, value->m_quad);
    return 0;
}
}   // namespace f4m_1419fc300

// @f4 0x1419fc370
// hkbLuaBase::hkVector4_mul4   hkbluavector4.cxx:22
namespace f4m_1419fc380 {
// src: PC_PDB_2019 0x1419fc380
// Lua binding for hkVector4:mul4: multiplies arg 1 component-wise by arg 2 in place.

namespace hkbInternal
{
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;

    void mul(const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(b.m_quad, m_quad);
    }
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_mul4(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_mul4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:mul4");
    hkVector4_check(L, 1).mul(hkVector4_check(L, 2));
    return 0;
}
}   // namespace f4m_1419fc380

// @f4 0x1419fc3d0
// hkbLuaBase::hkVector4_setMul4   hkbluavector4.cxx:23
namespace f4m_1419fc3e0 {
struct Vec4_1419fc3e0
{
    float x;  
    float y;  
    float z;  
    float w;  
};

extern const char DAT_142df1848[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setMul4(void* self)
{
    hkbLuaBase_checkNumArgs(self, 3, DAT_142df1848);
    Vec4_1419fc3e0* a = reinterpret_cast<Vec4_1419fc3e0*>(hkbLuaBase_hkVector4_check(self, 3));
    Vec4_1419fc3e0* b = reinterpret_cast<Vec4_1419fc3e0*>(hkbLuaBase_hkVector4_check(self, 2));
    Vec4_1419fc3e0* dst = reinterpret_cast<Vec4_1419fc3e0*>(hkbLuaBase_hkVector4_check(self, 1));
    __m128 va = *(__m128*)a;
    __m128 vb = *(__m128*)b;
    *(__m128*)dst = _mm_mul_ps(vb, va);
    return 0;
}
}   // namespace f4m_1419fc3e0

// @f4 0x1419fc450
// hkbLuaBase::hkVector4_addMul4   hkbluavector4.cxx:24
namespace f4m_1419fc460 {
// src: PC_PDB_2019 0x1419fc460

namespace hkbInternal {
struct lua_State;
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_addMul4(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_addMul4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 3, "hkVector4:addMul4");
    hkVector4f& mul = hkVector4_check(L, 3);
    hkVector4f& rhs = hkVector4_check(L, 2);
    hkVector4f& dst = hkVector4_check(L, 1);
    dst.m_quad = _mm_add_ps(_mm_mul_ps(rhs.m_quad, mul.m_quad), dst.m_quad);
    return 0;
}
}   // namespace f4m_1419fc460

// @f4 0x1419fc4d0
// hkbLuaBase::hkVector4_subMul4   hkbluavector4.cxx:25
namespace f4m_1419fc4e0 {
namespace hkbInternal { struct lua_State; }

class hkVector4f
{
public:
	void subMul(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad)); }
	__m128 m_quad;
};

class hkbLuaBase
{
public:
	static int hkVector4_subMul4(hkbInternal::lua_State* L);

private:
	static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fc4e0
int hkbLuaBase::hkVector4_subMul4(hkbInternal::lua_State* L)
{
	checkNumArgs(L, 3, "hkVector4:subMul4");
	const hkVector4f& c = hkVector4_check(L, 3);
	const hkVector4f& b = hkVector4_check(L, 2);
	hkVector4f& a = hkVector4_check(L, 1);
	a.subMul(b, c);
	return 0;
}
}   // namespace f4m_1419fc4e0

// @f4 0x1419fc550
// hkbLuaBase::hkVector4_setAddMul4   hkbluavector4.cxx:26
namespace f4m_1419fc560 {
struct Vector4_1419fc560
{
    __m128 data;                      
};
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setAddMul4(void* context)
{
    hkbLuaBase_checkNumArgs(context, 4, "hkVector4:setAddMul4");

    Vector4_1419fc560* c = reinterpret_cast<Vector4_1419fc560*>(hkbLuaBase_hkVector4_check(context, 4));
    Vector4_1419fc560* b = reinterpret_cast<Vector4_1419fc560*>(hkbLuaBase_hkVector4_check(context, 3));
    Vector4_1419fc560* a = reinterpret_cast<Vector4_1419fc560*>(hkbLuaBase_hkVector4_check(context, 2));
    Vector4_1419fc560* result = reinterpret_cast<Vector4_1419fc560*>(hkbLuaBase_hkVector4_check(context, 1));

    result->data = _mm_add_ps(_mm_mul_ps(b->data, c->data), a->data);

    return 0;
}
}   // namespace f4m_1419fc560

// @f4 0x1419fc5e0
// hkbLuaBase::hkVector4_setCross   hkbluavector4.cxx:27
namespace f4m_1419fc5f0 {
struct Vector4_1419fc5f0 {
    float x;    
    float y;    
    float z;    
    float w;    
};

extern const char DAT_142df18a8[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setCross(void* context)
{
    hkbLuaBase_checkNumArgs(context, 3, DAT_142df18a8);

    Vector4_1419fc5f0* operandB;
    Vector4_1419fc5f0* operandA = reinterpret_cast<Vector4_1419fc5f0*>(hkbLuaBase_hkVector4_check(context, 3));
    operandB = reinterpret_cast<Vector4_1419fc5f0*>(hkbLuaBase_hkVector4_check(context, 2));
    Vector4_1419fc5f0* result = reinterpret_cast<Vector4_1419fc5f0*>(hkbLuaBase_hkVector4_check(context, 1));

    __m128 b = _mm_load_ps(&operandB->x);
    __m128 a = _mm_load_ps(&operandA->x);

    __m128 t0 = _mm_shuffle_ps(a, a, 0xc9);
    t0 = _mm_mul_ps(t0, b);
    __m128 t1 = _mm_shuffle_ps(b, b, 0xc9);
    t1 = _mm_mul_ps(t1, a);
    t0 = _mm_sub_ps(t0, t1);
    t0 = _mm_shuffle_ps(t0, t0, 0xc9);

    _mm_store_ps(&result->x, t0);
    return 0;
}
}   // namespace f4m_1419fc5f0

// @f4 0x1419fc670
// hkbLuaBase::hkVector4_setInterpolate4   hkbluavector4.cxx:28
namespace f4m_1419fc680 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void setInterpolate4(const hkVector4f& a, const hkVector4f& b, float t)
    {
        m_quad = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(b.m_quad, a.m_quad), _mm_set1_ps(t)), a.m_quad);
    }
};

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
public:
    static int hkVector4_setInterpolate4(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fc680
int hkbLuaBase::hkVector4_setInterpolate4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 4, "hkVector4:setInterpolate4");
    hkVector4_check(L, 1).setInterpolate4(hkVector4_check(L, 2), hkVector4_check(L, 3), hkbLuaBase_hkReal_check(L, 4));
    return 0;
}
}   // namespace f4m_1419fc680

// @f4 0x1419fc710
// hkbLuaBase::hkVector4_equals3   hkbluavector4.cxx:29
namespace f4m_1419fc720 {
struct Quaternion_1419feae0;

extern const char DAT_142df18e0[];

struct Vector4_1419fc720 {
    float x;                     
    float y;                     
    float z;                     
    float w;                     
};

void* hkbLuaBase_checkNumArgs(void*, int, const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0*, int);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkBool32_push(void*, int);

int hkbLuaBase_hkVector4_equals3(void* context)
{
    hkbLuaBase_checkNumArgs(context, 3, DAT_142df18e0);
    float tolerance = hkbLuaBase_hkReal_check(reinterpret_cast<Quaternion_1419feae0*>(context), 3);
    Vector4_1419fc720* rhs = reinterpret_cast<Vector4_1419fc720*>(hkbLuaBase_hkVector4_check(context, 2));
    Vector4_1419fc720* lhs = reinterpret_cast<Vector4_1419fc720*>(hkbLuaBase_hkVector4_check(context, 1));

    __m128 toleranceVector = _mm_set1_ps(tolerance);
    __m128 difference = _mm_sub_ps(_mm_load_ps((const float*)lhs), _mm_load_ps((const float*)rhs));
    __m128i bits = _mm_castps_si128(difference);
    bits = _mm_srli_epi32(_mm_slli_epi32(bits, 1), 1);
    difference = _mm_castsi128_ps(bits);

    __m128 within = _mm_cmple_ps(difference, toleranceVector);
    bool allWithin = (_mm_movemask_ps(within) & 7) == 7;

    hkbLuaBase_hkBool32_push(context, allWithin);
    return 1;
}
}   // namespace f4m_1419fc720

// @f4 0x1419fc7b0
// hkbLuaBase::hkVector4_equals4   hkbluavector4.cxx:30
namespace f4m_1419fc7c0 {
struct Quaternion_1419feae0;

struct CallFrame_1419fc7c0;

extern const char DAT_142df18f8[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0*, int);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkBool32_push(void*, int);

int hkbLuaBase_hkVector4_equals4(CallFrame_1419fc7c0* frame)
{
    hkbLuaBase_checkNumArgs(frame, 3, DAT_142df18f8);

    float tolerance = hkbLuaBase_hkReal_check(reinterpret_cast<Quaternion_1419feae0*>(frame), 3);
    const float* reference = reinterpret_cast<const float*>(hkbLuaBase_hkVector4_check(frame, 2));
    const float* candidate = reinterpret_cast<const float*>(hkbLuaBase_hkVector4_check(frame, 1));

    __m128 difference = _mm_sub_ps(_mm_load_ps(candidate), _mm_load_ps(reference));
    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(difference), 1), 1));
    __m128 within = _mm_cmple_ps(absolute, _mm_set1_ps(tolerance));

    hkbLuaBase_hkBool32_push(frame, _mm_movemask_ps(within) == 0xF);

    return 1;
}
}   // namespace f4m_1419fc7c0

// @f4 0x1419fc850
// hkbLuaBase::hkVector4_allLessThan3   hkbluavector4.cxx:31
namespace f4m_1419fc860 {
struct Vector4_1419fc860 {
    float x;
    float y;
    float z;
    float w;
};

extern const char DAT_142df1910[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkBool32_push(void* self, int result);

int hkbLuaBase_hkVector4_allLessThan3(void* self)
{
    hkbLuaBase_checkNumArgs(self, 2, DAT_142df1910);
    Vector4_1419fc860* b = reinterpret_cast<Vector4_1419fc860*>(hkbLuaBase_hkVector4_check(self, 2));
    Vector4_1419fc860* a = reinterpret_cast<Vector4_1419fc860*>(hkbLuaBase_hkVector4_check(self, 1));
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 cmp = _mm_cmplt_ps(va, vb);
    int mask = _mm_movemask_ps(cmp) & 7;
    hkbLuaBase_hkBool32_push(self, mask == 7);
    return 1;
}
}   // namespace f4m_1419fc860

// @f4 0x1419fc8c0
// hkbLuaBase::hkVector4_allLessThan4   hkbluavector4.cxx:32
namespace f4m_1419fc8d0 {
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
void* hkbLuaBase_hkVector4_check(void* self, int index);
void hkbLuaBase_hkBool32_push(void* self, int result);

int hkbLuaBase_hkVector4_allLessThan4(void* self)
{
    hkbLuaBase_checkNumArgs(self, 2, "hkVector4:allLessThan4");
    void* a = hkbLuaBase_hkVector4_check(self, 2);
    void* b = hkbLuaBase_hkVector4_check(self, 1);
    __m128 vb = _mm_load_ps((const float*)b);
    __m128 va = _mm_load_ps((const float*)a);
    __m128 cmp = _mm_cmplt_ps(vb, va);
    int mask = _mm_movemask_ps(cmp);
    hkbLuaBase_hkBool32_push(self, mask == 0xf);
    return 1;
}
}   // namespace f4m_1419fc8d0

// @f4 0x1419fc930
// hkbLuaBase::hkVector4_setNeg3   hkbluavector4.cxx:33
namespace f4m_1419fc940 {
struct Vector4__1419fc940
{
    float x;    
    float y;    
    float z;    
    float w;    
};

extern char DAT_142df1940;
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setNeg3(void* context)
{
    hkbLuaBase_checkNumArgs(context, 2, &DAT_142df1940);
    Vector4__1419fc940* src = reinterpret_cast<Vector4__1419fc940*>(hkbLuaBase_hkVector4_check(context, 2));
    Vector4__1419fc940* dst = reinterpret_cast<Vector4__1419fc940*>(hkbLuaBase_hkVector4_check(context, 1));

    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    sign = _mm_shuffle_epi32(sign, 0x40);
    __m128 value = _mm_xor_ps(_mm_castsi128_ps(sign), *(__m128*)src);
    *(__m128*)dst = value;

    return 0;
}
}   // namespace f4m_1419fc940

// @f4 0x1419fc9a0
// hkbLuaBase::hkVector4_setNeg4   hkbluavector4.cxx:34
namespace f4m_1419fc9b0 {
namespace hkbInternal {
struct lua_State;
}

struct hkVector4f_9fc9b0
{
    __m128 m_quad;
};

void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
hkVector4f_9fc9b0* hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);

class hkbLuaBase_9fc9b0
{
public:
    static int hkVector4_setNeg4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fc9b0
int hkbLuaBase_9fc9b0::hkVector4_setNeg4(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 2, "hkVector4:setNeg4");
    hkVector4f_9fc9b0* value = hkbLuaBase_hkVector4_check(L, 2);
    hkVector4f_9fc9b0* result = hkbLuaBase_hkVector4_check(L, 1);
    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_castps_si128(_mm_setzero_ps()), 0x8000, 1), 0));
    result->m_quad = _mm_xor_ps(signMask, value->m_quad);
    return 0;
}
}   // namespace f4m_1419fc9b0

// @f4 0x1419fca10
// hkbLuaBase::hkVector4_setAbs4   hkbluavector4.cxx:35
namespace f4m_1419fca20 {
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
void* hkbLuaBase_hkVector4_check(void* self, int index);

struct Vector4_1419fca20 {
    __m128 value;
};

int hkbLuaBase_hkVector4_setAbs4(void* self)
{
    hkbLuaBase_checkNumArgs(self, 2, "hkVector4:setAbs4");

    Vector4_1419fca20* source = (Vector4_1419fca20*)hkbLuaBase_hkVector4_check(self, 2);
    Vector4_1419fca20* dest = (Vector4_1419fca20*)hkbLuaBase_hkVector4_check(self, 1);

    __m128i v = _mm_castps_si128(source->value);
    v = _mm_slli_epi32(v, 1);
    v = _mm_srli_epi32(v, 1);
    dest->value = _mm_castsi128_ps(v);

    return 0;
}
}   // namespace f4m_1419fca20

// @f4 0x1419fca70
// hkbLuaBase::hkVector4_setMin4   hkbluavector4.cxx:36
namespace f4m_1419fca80 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

extern const char DAT_142df1988[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setMin4(void* self)
{
    hkbLuaBase_checkNumArgs(self, 3, DAT_142df1988);
    Vector4* a = reinterpret_cast<Vector4*>(hkbLuaBase_hkVector4_check(self, 3));
    Vector4* b = reinterpret_cast<Vector4*>(hkbLuaBase_hkVector4_check(self, 2));
    Vector4* c = reinterpret_cast<Vector4*>(hkbLuaBase_hkVector4_check(self, 1));
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 result = _mm_min_ps(vb, va);
    _mm_store_ps(&c->x, result);
    return 0;
}
}   // namespace f4m_1419fca80

// @f4 0x1419fcaf0
// hkbLuaBase::hkVector4_setMax4   hkbluavector4.cxx:37
namespace f4m_1419fcb00 {
struct Vector4_1419fcb00
{
    float x;  
    float y;  
    float z;  
    float w;  
};

extern const char DAT_142df19a0[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setMax4(void* self)
{
    hkbLuaBase_checkNumArgs(self, 3, DAT_142df19a0);
    Vector4_1419fcb00* a = reinterpret_cast<Vector4_1419fcb00*>(hkbLuaBase_hkVector4_check(self, 3));
    Vector4_1419fcb00* b = reinterpret_cast<Vector4_1419fcb00*>(hkbLuaBase_hkVector4_check(self, 2));
    Vector4_1419fcb00* c = reinterpret_cast<Vector4_1419fcb00*>(hkbLuaBase_hkVector4_check(self, 1));

    __m128 va = _mm_load_ps(&b->x);
    va = _mm_max_ps(va, _mm_load_ps(&a->x));
    _mm_store_ps(&c->x, va);

    return 0;
}
}   // namespace f4m_1419fcb00

// @f4 0x1419fcb70
// hkbLuaBase::hkVector4_setRotatedDir   hkbluavector4.cxx:38
namespace f4m_1419fcb80 {
void hkVector4f_setRotatedDir(void*, void*, void*);
void hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkVector4_setRotatedDir(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 3, "hkVector4:setRotatedDir");
    void* result2 = hkbLuaBase_hkVector4_check(apArg1, 3);
    void* result3 = hkbLuaBase_hkQuaternion_check(apArg1, 2);
    void* result4 = hkbLuaBase_hkVector4_check(apArg1, 1);
    hkVector4f_setRotatedDir(result4, result3, result2);
    return 0;
}
}   // namespace f4m_1419fcb80

// @f4 0x1419fcbf0
// hkbLuaBase::hkVector4_setRotatedInverseDir   hkbluavector4.cxx:39
namespace f4m_1419fcc00 {
void hkVector4f_setRotatedInverseDir(void*, void*, void*);
void hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkVector4_setRotatedInverseDir(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 3, "hkVector4:setRotatedInverseDir");
    void* result2 = hkbLuaBase_hkVector4_check(apArg1, 3);
    void* result3 = hkbLuaBase_hkQuaternion_check(apArg1, 2);
    void* result4 = hkbLuaBase_hkVector4_check(apArg1, 1);
    hkVector4f_setRotatedInverseDir(result4, result3, result2);
    return 0;
}
}   // namespace f4m_1419fcc00

// @f4 0x1419fcc70
// hkbLuaBase::hkVector4_setTransformedPos   hkbluavector4.cxx:40
namespace f4m_1419fcc80 {
void hkVector4f_setTransformedPos(void*, void*, void*);
void hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void* hkbLuaBase_hkQsTransform_check(void*, int);

int hkbLuaBase_hkVector4_setTransformedPos(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 3, "hkVector4:setTransformedPos");
    void* result2 = hkbLuaBase_hkVector4_check(apArg1, 3);
    void* result3 = hkbLuaBase_hkQsTransform_check(apArg1, 2);
    void* result4 = hkbLuaBase_hkVector4_check(apArg1, 1);
    hkVector4f_setTransformedPos(result4, result3, result2);
    return 0;
}
}   // namespace f4m_1419fcc80

// @f4 0x1419fccf0
// hkbLuaBase::hkVector4_setTransformedInversePos   hkbluavector4.cxx:41
namespace f4m_1419fcd00 {
void hkVector4f_setTransformedInversePos(void*, void*, void*);
void hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void* hkbLuaBase_hkQsTransform_check(void*, int);

int hkbLuaBase_hkVector4_setTransformedInversePos(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 3, "hkVector4:setTransformedInversePos");
    void* result2 = hkbLuaBase_hkVector4_check(apArg1, 3);
    void* result3 = hkbLuaBase_hkQsTransform_check(apArg1, 2);
    void* result4 = hkbLuaBase_hkVector4_check(apArg1, 1);
    hkVector4f_setTransformedInversePos(result4, result3, result2);
    return 0;
}
}   // namespace f4m_1419fcd00

// @f4 0x1419fcd70
// hkbLuaBase::hkVector4_dot3   hkbluavector4.cxx:42
namespace f4m_1419fcd80 {
struct Object
{
    __m128 m0;
};

extern char DAT_142df1a38[];

void hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkReal_push(void*, float);

static inline void Help_1(__m128& y, __m128 v)
{
    y = _mm_add_ps(y, (_mm_shuffle_ps(v, v, 0xaa)));
    y = y;
}

static __forceinline void Help_2(__m128& v, void*& L)
{
    {
      __m128 y = _mm_shuffle_ps(v, v, 0x55);
      y = _mm_add_ps(y, (_mm_shuffle_ps(v, v, 0x00)));
      Help_1(y, v);
      hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(y));
    }
}

int hkbLuaBase_hkVector4_dot3(void* __restrict L)
{
    hkbLuaBase_checkNumArgs(L, 2, DAT_142df1a38);
    Object* a = (Object*)hkbLuaBase_hkVector4_check(L, 2);
    Help_2((_mm_mul_ps((&a->m0)[0], ((Object*)hkbLuaBase_hkVector4_check(L, 1))->m0)), L);
    return 1;
}
}   // namespace f4m_1419fcd80

// @f4 0x1419fcdf0
// hkbLuaBase::hkVector4_setDot3   hkbluavector4.cxx:43
namespace f4m_1419fce00 {
struct Vector4_1419fce00 {
    float x;
    float y;
    float z;
    float w;
};

struct Context_1419fce00 {
    uint8_t unk00[0x100];
};

extern const char DAT_142df1a48[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setDot3(Context_1419fce00* context)
{
    hkbLuaBase_checkNumArgs(context, 3, DAT_142df1a48);
    Vector4_1419fce00* first = reinterpret_cast<Vector4_1419fce00*>(hkbLuaBase_hkVector4_check(context, 3));
    Vector4_1419fce00* second = reinterpret_cast<Vector4_1419fce00*>(hkbLuaBase_hkVector4_check(context, 2));
    Vector4_1419fce00* result = reinterpret_cast<Vector4_1419fce00*>(hkbLuaBase_hkVector4_check(context, 1));

    __m128 product = _mm_mul_ps(_mm_load_ps((const float*)second),
                                _mm_load_ps((const float*)first));
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x55),
                                       _mm_shuffle_ps(product, product, 0x00)),
                            _mm_shuffle_ps(product, product, 0xaa));
    _mm_store_ps((float*)result, sum);
    return 0;
}
}   // namespace f4m_1419fce00

// @f4 0x1419fce80
// hkbLuaBase::hkVector4_dot3fpu   hkbluavector4.cxx:44
namespace f4m_1419fce90 {
struct Vec4_1419fce90
{
    float x;
    float y;
    float z;
    float w;
};
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkReal_push(void* context, float value);

int hkbLuaBase_hkVector4_dot3fpu(void* context)
{
    hkbLuaBase_checkNumArgs(context, 2, "hkVector4:dot3fpu");

    Vec4_1419fce90* a = reinterpret_cast<Vec4_1419fce90*>(hkbLuaBase_hkVector4_check(context, 2));
    Vec4_1419fce90* b = reinterpret_cast<Vec4_1419fce90*>(hkbLuaBase_hkVector4_check(context, 1));

    float dot = a->x * b->x + a->y * b->y + a->z * b->z;

    hkbLuaBase_hkReal_push(context, dot);
    return 1;
}
}   // namespace f4m_1419fce90

// @f4 0x1419fcf00
// hkbLuaBase::hkVector4_dot4   hkbluavector4.cxx:45
namespace f4m_1419fcf10 {
struct Object
{
    __m128 m0;
};

void hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkReal_push(void*, float);

int hkbLuaBase_hkVector4_dot4(void* L)
{
    hkbLuaBase_checkNumArgs(L, 2, "hkVector4:dot4");
    __m128 value4 = _mm_mul_ps(((Object*)(hkbLuaBase_hkVector4_check(L, 2)))->m0, ((Object*)(hkbLuaBase_hkVector4_check(L, 1)))->m0);
    __m128 value5 = _mm_shuffle_ps(value4, value4, 0x4e);
    __m128 value6 = _mm_add_ps(value5, value4);
    __m128 value7 = _mm_shuffle_ps(value6, value6, 0xb1);
    {
      __m128 value8 = _mm_add_ps(value6, value7);
      hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(value8));
    }
    return 1;
}
}   // namespace f4m_1419fcf10

// @f4 0x1419fcf80
// hkbLuaBase::hkVector4_setDot4   hkbluavector4.cxx:46
namespace f4m_1419fcf90 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void setDot4(const hkVector4f& a, const hkVector4f& b)
    {
        __m128 m = _mm_mul_ps(a.m_quad, b.m_quad);
        __m128 s = _mm_add_ps(_mm_shuffle_ps(m, m, 0x4e), m);
        m_quad = _mm_add_ps(_mm_shuffle_ps(s, s, 0xb1), s);
    }
};

class hkbLuaBase
{
public:
    static int hkVector4_setDot4(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fcf90
int hkbLuaBase::hkVector4_setDot4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 3, "hkVector4:setDot4");
    hkVector4_check(L, 1).setDot4(hkVector4_check(L, 2), hkVector4_check(L, 3));
    return 0;
}
}   // namespace f4m_1419fcf90

// @f4 0x1419fd010
// hkbLuaBase::hkVector4_horizontalAdd3   hkbluavector4.cxx:47
namespace f4m_1419fd020 {
extern char DAT_142df1aa0[];

void hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkReal_push(void*, float);

int hkbLuaBase_hkVector4_horizontalAdd3(void* L)
{
    hkbLuaBase_checkNumArgs(L, 1, DAT_142df1aa0);
    __m128 v = *(__m128*)hkbLuaBase_hkVector4_check(L, 1);
    __m128 x1 = v;
    __m128 x0 = v;
    x1 = _mm_shuffle_ps(x1, v, 0x55);
    x0 = _mm_shuffle_ps(x0, v, 0x00);
    v = _mm_shuffle_ps(v, v, 0xaa);
    x1 = _mm_add_ps(x1, x0);
    x1 = _mm_add_ps(x1, v);
    x1 = x1;
    hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(x1));
    return 1;
}
}   // namespace f4m_1419fd020

// @f4 0x1419fd070
// hkbLuaBase::hkVector4_horizontalAdd4   hkbluavector4.cxx:48
namespace f4m_1419fd080 {
namespace hkbInternal {
struct lua_State;
}

void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
hkVector4f* hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);
void hkbLuaBase_hkReal_push(hkbInternal::lua_State*, float);

class hkbLuaBase_9fd080
{
public:
    static int hkVector4_horizontalAdd4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd080
int hkbLuaBase_9fd080::hkVector4_horizontalAdd4(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 1, "hkVector4:horizontalAdd4");
    const hkVector4f* vec = hkbLuaBase_hkVector4_check(L, 1);
    __m128 value = vec->m_quad;
    __m128 swapped = _mm_shuffle_ps(value, value, 0x4e);
    swapped = _mm_add_ps(swapped, value);
    __m128 paired = _mm_shuffle_ps(swapped, swapped, 0xb1);
    swapped = _mm_add_ps(swapped, paired);
    hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(swapped));
    return 1;
}
}   // namespace f4m_1419fd080

// @f4 0x1419fd0d0
// hkbLuaBase::hkVector4_length3   hkbluavector4.cxx:49
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd0e0 {
// This unit has its own copy of the reciprocal square root constants.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

namespace hkbInternal
{
    struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int count, const char* function);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_length3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd0e0
int hkbLuaBase::hkVector4_length3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:length3");
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkSimdFloat32 length = vector.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    hkbLuaBase_hkReal_push(L, length.getReal());
    return 1;
}


}   // namespace f4m_1419fd0e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd170
// hkbLuaBase::hkVector4_lengthSquared3   hkbluavector4.cxx:50
namespace f4m_1419fd180 {
// src: PC_PDB_2019 0x1419fd180

namespace hkbInternal {
struct lua_State;
}

struct hkVector4f {
    __m128 m_quad;
};

extern void hkbLuaBase_checkNumArgs(hkbInternal::lua_State* L, int32_t numArgs, const char* funcName);
extern hkVector4f& hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int32_t index);
extern void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

class hkbLuaBase {
public:
    static int hkVector4_lengthSquared3(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_lengthSquared3(hkbInternal::lua_State* L) {
    hkbLuaBase_checkNumArgs(L, 1, "hkVector4:lengthSquared3");
    hkVector4f& v = hkbLuaBase_hkVector4_check(L, 1);
    __m128 sq = _mm_mul_ps(v.m_quad, v.m_quad);
    __m128 y = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 x = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 z = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 dot = _mm_add_ps(_mm_add_ps(y, x), z);
    hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(dot));
    return 1;
}
}   // namespace f4m_1419fd180

// @f4 0x1419fd1e0
// hkbLuaBase::hkVector4_lengthInverse3   hkbluavector4.cxx:51
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd1f0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthInverse3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd1f0
int hkbLuaBase::hkVector4_lengthInverse3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthInverse3");
    const hkVector4f& vector = hkVector4_check(L, 1);
    hkbLuaBase_hkReal_push(L, vector.lengthInverse<3>().getReal());
    return 1;
}
}   // namespace f4m_1419fd1f0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd270
// hkbLuaBase::hkVector4_length4   hkbluavector4.cxx:52
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd280 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_length4(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd280
int hkbLuaBase::hkVector4_length4(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:length4");
    const hkVector4f& vector = hkVector4_check(state, 1);
    hkbLuaBase_hkReal_push(state, vector.length<4>().getReal());
    return 1;
}
}   // namespace f4m_1419fd280
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd300
// hkbLuaBase::hkVector4_lengthSquared4   hkbluavector4.cxx:53
namespace f4m_1419fd310 {
namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, hkReal value);

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthSquared4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd310
int hkbLuaBase::hkVector4_lengthSquared4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthSquared4");
    const hkVector4f& v = hkVector4_check(L, 1);
    hkbLuaBase_hkReal_push(L, v.lengthSquared<4>().getReal());
    return 1;
}
}   // namespace f4m_1419fd310

// @f4 0x1419fd360
// hkbLuaBase::hkVector4_lengthInverse4   hkbluavector4.cxx:54
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd370 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthInverse4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd370
int hkbLuaBase::hkVector4_lengthInverse4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthInverse4");
    const hkVector4f& vector = hkVector4_check(L, 1);
    hkbLuaBase_hkReal_push(L, vector.lengthInverse<4>().getReal());
    return 1;
}
}   // namespace f4m_1419fd370
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd3f0
// hkbLuaBase::hkVector4_normalize3   hkbluavector4.cxx:55
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd400 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_normalize3(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd400
int hkbLuaBase::hkVector4_normalize3(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:normalize3");
    hkVector4_check(state, 1).normalize<3>();
    return 0;
}
}   // namespace f4m_1419fd400
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd480
// hkbLuaBase::hkVector4_normalizeWithLength3   hkbluavector4.cxx:56
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd490 {
// The Havok SSE constants this unit reads live in the executable's read-only data. The linker names of those copies
// are not recorded, so they are referred to by address here, as the rest of the unit's external data is.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
public:
    static int hkVector4_normalizeWithLength3(hkbInternal::lua_State* L);
};

void hkbLuaBase_checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
hkVector4f& hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float length);

extern const char DAT_142df1ba8[];

// src: PC_PDB_2019 0x1419fd490
int hkbLuaBase::hkVector4_normalizeWithLength3(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 1, DAT_142df1ba8);
    hkVector4f& vec = hkbLuaBase_hkVector4_check(L, 1);
    hkSimdFloat32 len = vec.normalizeWithLength3();
    hkbLuaBase_hkReal_push(L, len);
    return 1;
}
}   // namespace f4m_1419fd490
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd520
// hkbLuaBase::hkVector4_normalize4   hkbluavector4.cxx:57
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd530 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_normalize4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd530
int hkbLuaBase::hkVector4_normalize4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:normalize4");
    hkVector4_check(L, 1).normalize<4>();
    return 0;
}
}   // namespace f4m_1419fd530
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd5b0
// hkbLuaBase::hkVector4_normalizeWithLength4   hkbluavector4.cxx:58
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd5c0 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_normalizeWithLength4(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd5c0
int hkbLuaBase::hkVector4_normalizeWithLength4(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:normalizeWithLength4");
    hkVector4f& vector = hkVector4_check(state, 1);
    const hkSimdFloat32 length = vector.normalizeWithLength<4>();
    hkbLuaBase_hkReal_push(state, length.getReal());
    return 1;
}
}   // namespace f4m_1419fd5c0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd650
// hkbLuaBase::hkVector4_fastNormalize3   hkbluavector4.cxx:59
namespace f4m_1419fd660 {
namespace hkbInternal {
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline void fastNormalize3()
    {
        __m128 p = _mm_mul_ps(m_quad, m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 s = _mm_add_ps(_mm_add_ps(y, x), z);

        __m128 mask = _mm_cmple_ps(s, _mm_setzero_ps());
        __m128& s_ref = s;
        s_ref = _mm_rsqrt_ps(s_ref);
        m_quad = _mm_mul_ps(_mm_andnot_ps(mask, s), m_quad);
    }
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, char const* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_fastNormalize3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd660
int hkbLuaBase::hkVector4_fastNormalize3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:fastNormalize3");
    hkVector4f& v = hkVector4_check(L, 1);
    v.fastNormalize3();
    return 0;
}
}   // namespace f4m_1419fd660

// @f4 0x1419fd6c0
// hkbLuaBase::hkVector4_fastNormalizeWithLength3   hkbluavector4.cxx:60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419fd6d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkbInternal {
struct lua_State;
}

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_fastNormalizeWithLength3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd6d0
int hkbLuaBase::hkVector4_fastNormalizeWithLength3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:fastNormalizeWithLength3");
    hkVector4f& vector = hkVector4_check(L, 1);
    const hkSimdFloat32 length = vector.fastNormalizeWithLength3();
    hkbLuaBase_hkReal_push(L, length.getReal());
    return 1;
}
}   // namespace f4m_1419fd6d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419fd740
// hkbLuaBase::hkVector4_fastNormalize3NonZero   hkbluavector4.cxx:61
namespace f4m_1419fd750 {
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_fastNormalize3NonZero(void* object)
{
    hkbLuaBase_checkNumArgs(object, 1, "hkVector4:fastNormalize3NonZero");
    float* data = reinterpret_cast<float*>(hkbLuaBase_hkVector4_check(object, 1));

    __m128 regs[4];
    regs[3] = _mm_load_ps(data);
    regs[2] = _mm_mul_ps(regs[3], regs[3]);
    regs[1] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(1, 1, 1, 1));
    regs[0] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(0, 0, 0, 0));
    regs[2] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(2, 2, 2, 2));
    regs[1] = _mm_add_ps(regs[1], regs[0]);
    regs[1] = _mm_add_ps(regs[1], regs[2]);
    regs[0] = _mm_rsqrt_ps(regs[1]);
    regs[3] = _mm_mul_ps(regs[3], regs[0]);
    _mm_store_ps(data, regs[3]);

    return 0;
}
}   // namespace f4m_1419fd750

// @f4 0x1419fd7a0
// hkbLuaBase::hkVector4_setXYZW   hkbluavector4.cxx:62
namespace f4m_1419fd7b0 {
namespace hkbInternal
{
	struct lua_State;
}

// Stand-in for the 16-byte SIMD vector used by hkVector4f.
class hkVector4f
{
public:
	union
	{
		__m128 m_quad;
		struct
		{
			float x;
			float y;
			float z;
			float w;
		};
	};
};

class hkbLuaBase
{
private:
	static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* signature);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
	static int hkVector4_setXYZW(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd7b0
int hkbLuaBase::hkVector4_setXYZW(hkbInternal::lua_State* L)
{
	checkNumArgs(L, 3, "hkVector4:setXYZW");
	const hkVector4f& w = hkVector4_check(L, 3);
	const hkVector4f& xyz = hkVector4_check(L, 2);
	hkVector4f& result = hkVector4_check(L, 1);
	result.m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_quad), 0xC4);
	return 0;
}
}   // namespace f4m_1419fd7b0

// @f4 0x1419fd820
// hkbLuaBase::hkVector4_setW   hkbluavector4.cxx:63
namespace f4m_1419fd830 {
struct Object_1419fd830 {
    __m128 values;                     
};

extern char DAT_142df1c80[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);

int hkbLuaBase_hkVector4_setW(void* context)
{
    hkbLuaBase_checkNumArgs(context, 2, DAT_142df1c80);
    Object_1419fd830* wSource = reinterpret_cast<Object_1419fd830*>(hkbLuaBase_hkVector4_check(context, 2));
    Object_1419fd830* target = reinterpret_cast<Object_1419fd830*>(hkbLuaBase_hkVector4_check(context, 1));

    __m128 targetVec = target->values;
    __m128 combined = _mm_unpackhi_ps(targetVec, wSource->values);
    target->values = _mm_shuffle_ps(targetVec, combined, 0xc4);

    return 0;
}
}   // namespace f4m_1419fd830

// @f4 0x1419fd880
// hkbLuaBase::hkVector4_setXYZ   hkbluavector4.cxx:64
namespace f4m_1419fd890 {
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
void* hkbLuaBase_hkVector4_check(void* self, int index);

int hkbLuaBase_hkVector4_setXYZ(void* self)
{
    hkbLuaBase_checkNumArgs(self, 2, "hkVector4:setXYZ");

    void* a = hkbLuaBase_hkVector4_check(self, 2);
    void* b = hkbLuaBase_hkVector4_check(self, 1);

    __m128 va = *(__m128*)a;
    __m128 vb = *(__m128*)b;

    __m128 hi = _mm_unpackhi_ps(va, vb);
    __m128 result = _mm_shuffle_ps(va, hi, 0xC4);
    *(__m128*)b = result;

    return 0;
}
}   // namespace f4m_1419fd890

// @f4 0x1419fd8e0
// hkbLuaBase::hkVector4_setXYZ0   hkbluavector4.cxx:65
namespace f4m_1419fd8f0 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void setXYZ_0(const hkVector4f& v)
    {
        m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4));
    }
};

class hkbLuaBase
{
public:
    static int hkVector4_setXYZ0(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fd8f0
int hkbLuaBase::hkVector4_setXYZ0(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:setXYZ0");
    const hkVector4f& v = hkVector4_check(L, 2);
    hkVector4f& self = hkVector4_check(L, 1);
    self.setXYZ_0(v);
    return 0;
}
}   // namespace f4m_1419fd8f0

// @f4 0x1419fd940
// hkbLuaBase::hkVector4_setReciprocal4   hkbluavector4.cxx:66
namespace f4m_1419fd950 {
class hkbLuaBase;
namespace hkbInternal {
struct lua_State;
}
class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State *, int, char const *);
    static int hkVector4_setReciprocal4(hkbInternal::lua_State * L);
};

extern __m128 hkMath_hkSse_floatTwo;

uint8_t * hkbLuaBase_hkVector4_check(uint8_t *, int);

// src: PC_PDB_2019 0x1419fd950
int hkbLuaBase::hkVector4_setReciprocal4(hkbInternal::lua_State * L)
{
    uint8_t * a1 = (uint8_t *)L;
    uint8_t *v1;
    uint8_t *v2;
    __m128 v3;
    __m128 v4;

    hkbLuaBase::checkNumArgs((hkbInternal::lua_State *)(a1), 2, (char const *)("hkVector4:setReciprocal4"));
    v1 = hkbLuaBase_hkVector4_check(a1,2);
    v2 = hkbLuaBase_hkVector4_check(a1,1);
    v4 = _mm_rcp_ps(*(__m128 *)v1);
    v3 = _mm_mul_ps(*(__m128 *)v1, v4);
    v3 = _mm_sub_ps(hkMath_hkSse_floatTwo, v3);
    v3 = _mm_mul_ps(v3, v4);
    *(__m128 *)v2 = v3;
    return 0;
}
}   // namespace f4m_1419fd950

// @f4 0x1419fd9b0
// hkbLuaBase::hkVector4_setReciprocal3   hkbluavector4.cxx:67
namespace f4m_1419fd9c0 {
namespace hkbInternal { struct lua_State; }
extern const __m128 hkMath_hkSse_floatTwo;   // hkQuadReal 2
extern const __m128 DAT_143828480;   // g_vectorfConstants[HK_QUADREAL_1]
class hkVector4f {
public:
    void setReciprocal(const hkVector4f& a) {
        const __m128 r = _mm_rcp_ps(a.m_quad);
        m_quad = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatTwo, _mm_mul_ps(a.m_quad, r)), r);
    }
    void setW(const __m128 w) { m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w), _MM_SHUFFLE(3, 0, 1, 0)); }
    __m128 m_quad;
};
class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int i);
    static int hkVector4_setReciprocal3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd9c0
int hkbLuaBase::hkVector4_setReciprocal3(hkbInternal::lua_State* L) {
    checkNumArgs(L, 2, "hkVector4:setReciprocal3");
    hkVector4f& v = hkVector4_check(L, 2);
    hkVector4f& self = hkVector4_check(L, 1);
    self.setReciprocal(v);
    self.setW(DAT_143828480);
    return 0;
}
}   // namespace f4m_1419fd9c0

// @f4 0x1419fda30
// hkbLuaBase::hkVector4_setSqrtInverse4   hkbluavector4.cxx:68
namespace f4m_1419fda40 {
extern const __m128 hkMath_hkSse_floatThree;
extern const __m128 hkMath_hkSse_floatHalf;

namespace hkbInternal {
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline void setSqrtInverse4(const hkVector4f& vec)
    {
        const __m128 approx = _mm_rsqrt_ps(vec.m_quad);
        const __m128 refined = _mm_mul_ps(
            _mm_sub_ps(hkMath_hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(vec.m_quad, approx), approx)),
            _mm_mul_ps(hkMath_hkSse_floatHalf, approx));
        m_quad = refined;
    }
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, char const* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_setSqrtInverse4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fda40
int hkbLuaBase::hkVector4_setSqrtInverse4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:setSqrtInverse4");
    hkVector4f& v2 = hkVector4_check(L, 2);
    hkVector4f& v1 = hkVector4_check(L, 1);
    v1.setSqrtInverse4(v2);
    return 0;
}
}   // namespace f4m_1419fda40

// @f4 0x1419fdab0
// hkbLuaBase::hkVector4_isOk3   hkbluavector4.cxx:69
namespace f4m_1419fdac0 {
struct Vector4_1419fdac0 {
    float x;
    float y;
    float z;
    float w;
};

extern const char DAT_142df1d20[];
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_bool_push(void* self, bool ok);

int hkbLuaBase_hkVector4_isOk3(void* self)
{
    hkbLuaBase_checkNumArgs(self, 1, DAT_142df1d20);

    Vector4_1419fdac0* v = reinterpret_cast<Vector4_1419fdac0*>(hkbLuaBase_hkVector4_check(self, 1));

    __m128 vec = _mm_load_ps(&v->x);
    __m128 cmp = _mm_cmpord_ps(vec, vec);
    int mask = _mm_movemask_ps(cmp) & 7;
    bool ok = (mask == 7);

    hkbLuaBase_bool_push(self, ok);

    return 1;
}
}   // namespace f4m_1419fdac0

// @f4 0x1419fdb10
// hkbLuaBase::hkVector4_isOk4   hkbluavector4.cxx:70
namespace f4m_1419fdb20 {
extern char DAT_142df1d30[];

struct Vector4_1419fdb20 {
    float x;
    float y;
    float z;
    float w;
};

struct Object_1419fdb20;

extern "C" void hkbLuaBase_checkNumArgs(Object_1419fdb20* self, int a2, const char* name);
extern "C" Vector4_1419fdb20* hkbLuaBase_hkVector4_check(Object_1419fdb20* self, int a2);
extern "C" void hkbLuaBase_bool_push(Object_1419fdb20* self, bool ok);

int hkbLuaBase_hkVector4_isOk4(Object_1419fdb20* self)
{
    Object_1419fdb20* saved = self;
    hkbLuaBase_checkNumArgs(self, 1, DAT_142df1d30);
    Vector4_1419fdb20* value = hkbLuaBase_hkVector4_check(self, 1);
    __m128 v = _mm_load_ps(reinterpret_cast<const float*>(value));
    int mask = _mm_movemask_ps(_mm_cmpord_ps(v, v));
    bool ok = (mask == 0xf);
    hkbLuaBase_bool_push(saved, ok);
    return 1;
}
}   // namespace f4m_1419fdb20

// @f4 0x1419fdb60
// hkbLuaBase::hkVector4_isNormalized3   hkbluavector4.cxx:71
namespace f4m_1419fdb70 {
namespace hkbInternal
{
struct lua_State;
}

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void bool_push(hkbInternal::lua_State* L, bool value);
    static int hkVector4_isNormalized3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fdb70
int hkbLuaBase::hkVector4_isNormalized3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:isNormalized3");
    const float epsilon = hkbLuaBase_hkReal_check(L, 2);
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkBool normalized = vector.isNormalized<3>(epsilon);
    bool_push(L, normalized);
    return 1;
}
}   // namespace f4m_1419fdb70

// @f4 0x1419fdc20
// hkbLuaBase::hkVector4_isNormalized4   hkbluavector4.cxx:72
namespace f4m_1419fdc30 {
namespace hkbInternal
{
struct lua_State;
}

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void bool_push(hkbInternal::lua_State* L, bool value);
    static int hkVector4_isNormalized4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fdc30
int hkbLuaBase::hkVector4_isNormalized4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:isNormalized4");
    const float epsilon = hkbLuaBase_hkReal_check(L, 2);
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkBool normalized = vector.isNormalized<4>(epsilon);
    bool_push(L, normalized);
    return 1;
}
}   // namespace f4m_1419fdc30

// @f4 0x1419fdce0
// hkbLuaBase::hkVector4_getMajorAxis3   hkbluavector4.cxx:73
namespace f4m_1419fdcf0 {
namespace hkbInternal
{
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* signature);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void int_push(hkbInternal::lua_State* L, int value);
    static int hkVector4_getMajorAxis3(hkbInternal::lua_State* L);
};

extern const char DAT_142df1d70[];
extern const __m128 DAT_142df16d0;
extern const unsigned char hkVector4Comparison_maskToLastIndex_f[];

// src: PC_PDB_2019 0x1419fdcf0
int hkbLuaBase::hkVector4_getMajorAxis3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, DAT_142df1d70);
    __m128i raw = _mm_load_si128(reinterpret_cast<const __m128i*>(&hkVector4_check(L, 1)));
    __m128 absValues = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(raw, 1), 1));
    __m128 axes[3] = {
        _mm_shuffle_ps(absValues, absValues, 0x55),
        _mm_shuffle_ps(absValues, absValues, 0x00),
        _mm_shuffle_ps(absValues, absValues, 0xaa)
    };
    __m128 largest = _mm_max_ps(axes[0], axes[1]);
    largest = _mm_max_ps(axes[2], largest);
    __m128 major = _mm_and_ps(_mm_cmple_ps(largest, absValues), DAT_142df16d0);
    int index = _mm_movemask_ps(major);
    int_push(L, hkVector4Comparison_maskToLastIndex_f[index]);
    return 1;
}
}   // namespace f4m_1419fdcf0

// @f4 0x1419fdd70
// hkbLuaBase::hkVector4_push   hkbluavector4.cxx:102
namespace f4m_1419fdd80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object4* vf1(int);
};

struct Object3
{
    __m128 m0; // +0x0
};

struct Object4
{
    __m128 m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};


extern int hkMemoryRouter_s_memoryRouter;
Object5* hkbInternal_lua_newuserdata(void*, int);
void* hkbInternal_luaL_getmetatable(void*, const char*);
void* hkbInternal_lua_setmetatable(void*, unsigned int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkbLuaBase_hkVector4_push(void* L, Object3* vv)
{
    Object5* result = (Object5*)(hkbInternal_lua_newuserdata(L, 8));
    Object* result2 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object4* result3 = (Object4*)result2->m58->vf1(0x10);
    if (result3 != 0)
    {
        result3->m0 = vv->m0;
    }
    result->m0 = result3;
    hkbInternal_luaL_getmetatable(L, "Havok.hkVector4");
    hkbInternal_lua_setmetatable(L, 0xfffffffe);
    return result->m0;
}
}   // namespace f4m_1419fdd80

// @f4 0x1419fde00
// hkbLuaBase::hkVector4_new   hkbluavector4.cxx:118
namespace f4m_1419fde10 {
// src: PC_PDB_2019 0x1419fde10

namespace hkbInternal
{
    struct lua_State;
    int lua_gettop(lua_State* L);
    float luaL_checknumber(lua_State* L, int idx);
    int luaL_error(lua_State* L, const char* fmt, ...);
}

class hkbLuaBase
{
    static int hkVector4_new(hkbInternal::lua_State* L);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, hkVector4f const& value);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int idx);
};

extern hkVector4f DAT_143828470;

int hkbLuaBase::hkVector4_new(hkbInternal::lua_State* L)
{
    switch (hkbInternal::lua_gettop(L))
    {
    case 0:
        hkVector4_push(L, DAT_143828470);
        return 1;
    case 1:
        hkVector4_push(L, hkVector4_check(L, 1));
        return 1;
    case 3:
        {
            float a = hkbInternal::luaL_checknumber(L, 1);
            float b = hkbInternal::luaL_checknumber(L, 2);
            float c = hkbInternal::luaL_checknumber(L, 3);
            hkVector4f value(a, b, c);
            hkVector4_push(L, value);
            return 1;
        }
    case 4:
        {
            float a = hkbInternal::luaL_checknumber(L, 1);
            float b = hkbInternal::luaL_checknumber(L, 2);
            float c = hkbInternal::luaL_checknumber(L, 3);
            float d = hkbInternal::luaL_checknumber(L, 4);
            hkVector4f value(a, b, c, d);
            hkVector4_push(L, value);
            return 1;
        }
    default:
        hkbInternal::luaL_error(L, "Error: %s expected %s arguments, found %d.",
                                "hkVector4.new", "0, 1, 2 or 4", hkbInternal::lua_gettop(L));
        return 1;
    }
}
}   // namespace f4m_1419fde10

// @f4 0x1419fdf80
// hkbLuaBase::hkVector4_check   hkbluavector4.cxx:175
namespace f4m_1419fdf90 {
struct FloatQuad_1419fdf90
{
    __m128 data;
};

extern uint32_t DAT_145b0a490;
extern uint8_t unreachableCode;

bool hkbLuaBase_hkVector4_isType(void* object, uint32_t type);
void** hkbInternal_lua_touserdata(void* object, uint32_t type);
uint32_t hkbInternal_lua_isnumber(void* object, uint32_t type);
float hkbInternal_lua_tonumber(void* object, uint32_t type);
void* hkbLuaBase_hkVector4_push(void* object, FloatQuad_1419fdf90* value);
void hkbInternal_lua_replace(void* object, uint32_t type);
void hkbInternal_luaL_argcheck(void* object, int code, uint32_t type, const char* message);

void* hkbLuaBase_hkVector4_check(void* object, uint32_t type)
{
    if (hkbLuaBase_hkVector4_isType(object, type))
        return *hkbInternal_lua_touserdata(object, type);

    if (hkbInternal_lua_isnumber(object, type))
    {
        float value = hkbInternal_lua_tonumber(object, type);
        FloatQuad_1419fdf90 quad;
        quad.data = _mm_set_ps(value, value, value, value);
        void* result = hkbLuaBase_hkVector4_push(object, &quad);
        hkbInternal_lua_replace(object, type);
        return result;
    }

    hkbInternal_luaL_argcheck(object, 0, type, "Unexpected type found");
    if ((DAT_145b0a490 & 1) == 0)
        DAT_145b0a490 |= 1;
    return &unreachableCode;
}
}   // namespace f4m_1419fdf90

// @f4 0x1419fe050
// hkbLuaBase::hkVector4_isType   hkbluavector4.cxx:214
namespace f4m_1419fe060 {
void hkbLuaBase_isUserData(void*, void*, const char*);

void hkbLuaBase_hkVector4_isType(void* apArg1, void* apArg2)
{
    hkbLuaBase_isUserData(apArg1, apArg2, "Havok.hkVector4");
}
}   // namespace f4m_1419fe060

// @f4 0x1419fe070
// hkbLuaBase::hkVector4___gc   hkbluavector4.cxx:219
namespace f4m_1419fe080 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkbLuaBase_hkVector4_check(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkVector4_gc(uint64_t argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = hkbLuaBase_hkVector4_check((uint64_t)(argument1), (uint64_t)(1));
  if (value1 != 0) {
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x10));
  }
  return 0;
}
}   // namespace f4m_1419fe080

// @f4 0x1419fe0c0
// hkbLuaBase::hkVector4___tostring   hkbluavector4.cxx:226
namespace f4m_1419fe0d0 {
namespace hkbInternal { struct lua_State; const char* lua_pushfstring(lua_State* L, const char* fmt, ...); }
class hkVector4f { public: float operator()(int i) const { return m_f[i]; } float m_f[4]; };
class hkbLuaBase {
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int i);
    static int hkVector4___tostring(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe0d0
int hkbLuaBase::hkVector4___tostring(hkbInternal::lua_State* L) {
    hkVector4f& v = hkVector4_check(L, 1);
    hkbInternal::lua_pushfstring(L, "%f %f %f %f", v(0), v(1), v(2), v(3));
    return 1;
}
}   // namespace f4m_1419fe0d0

// @f4 0x1419fe130
// hkbLuaBase::hkVector4___index   hkbluavector4.cxx:233
namespace f4m_1419fe140 {
struct lua_State;

extern const char DAT_142c9c16c[];
extern const char DAT_142df1e10[];

void hkbLuaBase_checkNumArgs(lua_State* L, int numArgs, const char* funcName);
float* hkbLuaBase_hkVector4_check(lua_State* L, int index);
int hkbInternal_lua_isnumber(lua_State* L, int index);
int hkbInternal_lua_tointeger(lua_State* L, int index);
int hkbLuaBase_hklua_error(lua_State* L, bool condition, const char* fmt, ...);
void hkbLuaBase_hkReal_push(lua_State* L, float value);
void hkbInternal_lua_getmetatable(lua_State* L, int index);
void hkbInternal_lua_replace(lua_State* L, int index);
void hkbInternal_lua_gettable(lua_State* L, int index);

int hkbLuaBase_hkVector4_index(lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 2, DAT_142c9c16c);
    float* vec = hkbLuaBase_hkVector4_check(L, 1);
    if (hkbInternal_lua_isnumber(L, 2))
    {
        int idx = hkbInternal_lua_tointeger(L, 2);
        hkbLuaBase_hklua_error(L, static_cast<uint32_t>(idx) <= 3, DAT_142df1e10, idx);
        hkbLuaBase_hkReal_push(L, vec[idx]);
        return 1;
    }
    else
    {
        hkbInternal_lua_getmetatable(L, 1);
        hkbInternal_lua_replace(L, 1);
        hkbInternal_lua_gettable(L, 1);
        hkbInternal_lua_replace(L, 1);
        return 1;
    }
}
}   // namespace f4m_1419fe140

// @f4 0x1419fe210
// hkbLuaBase::hkVector4___newindex   hkbluavector4.cxx:259
namespace f4m_1419fe220 {
namespace hkbInternal
{
    struct lua_State;
}

struct hkVector4f_9fe220
{
    float m_quad[4];
};

extern const char DAT_142c9c16c[];
extern const char DAT_142df1e10[];

void hkbLuaBase_checkNumArgs(hkbInternal::lua_State* L, int count, const char* expected);
hkVector4f_9fe220& hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
int hkbInternal_luaL_checkinteger(hkbInternal::lua_State* L, int index);
int hkbLuaBase_hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...);
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

struct hkbLuaBase_9fe220
{
    static int hkVector4___newindex(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe220
int hkbLuaBase_9fe220::hkVector4___newindex(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 3, DAT_142c9c16c);
    hkVector4f_9fe220& vec = hkbLuaBase_hkVector4_check(L, 1);
    int index = hkbInternal_luaL_checkinteger(L, 2);
    hkbLuaBase_hklua_error(L, (unsigned int)index <= 3, DAT_142df1e10, index);
    float value = hkbLuaBase_hkReal_check(L, 3);
    vec.m_quad[index] = value;
    return 0;
}
}   // namespace f4m_1419fe220

// @f4 0x1419fe2a0
// hkbLuaBase::hkVector4_open   hkbluavector4.cxx:289
namespace f4m_1419fe2b0 {
extern uint8_t hkVector4_lib_functions[];
extern uint8_t hkVector4_lib_members[];
extern void hkbInternal_luaL_newmetatable(uint64_t, uint64_t);
extern void hkbInternal_luaL_register(uint64_t, uint64_t, uint64_t);

uint64_t hkbLuaBase_hkVector4_open(uint64_t argument1)
{
  hkbInternal_luaL_newmetatable((uint64_t)(argument1), (uint64_t)("Havok.hkVector4"));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(hkVector4_lib_members));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)("hkVector4"), (uint64_t)(hkVector4_lib_functions));
  return 1;
}
}   // namespace f4m_1419fe2b0

// @f4 0x1419fe2f0
// hkbLuaBase::hkVector4___unm   hkbluavector4.cxx:282
namespace f4m_1419fe300 {
namespace hkbInternal { struct lua_State; }

struct hkVector4f { __m128 m_quad; };

extern "C" hkVector4f* hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
extern "C" void hkbLuaBase_hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& value);

class hkbLuaBase {
public:
    static int hkVector4___unm(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe300
int hkbLuaBase::hkVector4___unm(hkbInternal::lua_State* L)
{
    hkVector4f* v = hkbLuaBase_hkVector4_check(L, 1);
    __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    hkVector4f result;
    result.m_quad = _mm_xor_ps(v->m_quad, signs);
    hkbLuaBase_hkVector4_push(L, result);
    return 1;
}
}   // namespace f4m_1419fe300

// @f4 0x1419fe340
// hkbLuaBase::hkVector4___add   hkbluavector4.cxx:283
namespace f4m_1419fe350 {
struct Vector4_1419fe3b0;

struct Context_1419fe350;
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkVector4_push(void*, Vector4_1419fe3b0*);

int hkbLuaBase_hkVector4_add(Context_1419fe350* context)
{
    __m128* first = reinterpret_cast<__m128*>(hkbLuaBase_hkVector4_check(context, 2));
    __m128* second = reinterpret_cast<__m128*>(hkbLuaBase_hkVector4_check(context, 1));
    __m128 sum = _mm_add_ps(*second, *first);
    hkbLuaBase_hkVector4_push(context, reinterpret_cast<Vector4_1419fe3b0*>(&sum));
    return 1;
}
}   // namespace f4m_1419fe350

// @f4 0x1419fe3a0
// hkbLuaBase::hkVector4___sub   hkbluavector4.cxx:284
namespace f4m_1419fe3b0 {
struct Vector4_1419fe3b0
{
    float x;
    float y;
    float z;
    float w;
};
void* hkbLuaBase_hkVector4_check(void*, int);
void hkbLuaBase_hkVector4_push(void* context, Vector4_1419fe3b0* value);

int hkbLuaBase_hkVector4_sub(void* context)
{
    Vector4_1419fe3b0* second = reinterpret_cast<Vector4_1419fe3b0*>(hkbLuaBase_hkVector4_check(context, 2));
    Vector4_1419fe3b0* first = reinterpret_cast<Vector4_1419fe3b0*>(hkbLuaBase_hkVector4_check(context, 1));

    __m128 a = _mm_load_ps(&first->x);
    __m128 b = _mm_load_ps(&second->x);
    __m128 result = _mm_sub_ps(a, b);
    hkbLuaBase_hkVector4_push(context, reinterpret_cast<Vector4_1419fe3b0*>(&result));
    return 1;
}
}   // namespace f4m_1419fe3b0

// @f4 0x1419fe400
// hkbLuaBase::hkVector4___mul   hkbluavector4.cxx:285
namespace f4m_1419fe410 {
namespace hkbInternal {
struct lua_State;
}

struct hkVector4f_9fe410
{
    __m128 m_quad;
};

hkVector4f_9fe410* hkbLuaBase_hkVector4_check(hkbInternal::lua_State* L, int index);
hkVector4f_9fe410* hkbLuaBase_hkVector4_push(hkbInternal::lua_State* L, const hkVector4f_9fe410& value);

class hkbLuaBase_9fe410
{
public:
    static int hkVector4___mul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe410
int hkbLuaBase_9fe410::hkVector4___mul(hkbInternal::lua_State* L)
{
    hkVector4f_9fe410* rhs = hkbLuaBase_hkVector4_check(L, 2);
    hkVector4f_9fe410* lhs = hkbLuaBase_hkVector4_check(L, 1);
    hkVector4f_9fe410 tmp;
    tmp.m_quad = _mm_mul_ps(lhs->m_quad, rhs->m_quad);
    hkbLuaBase_hkVector4_push(L, tmp);
    return 1;
}
}   // namespace f4m_1419fe410

// @f4 0x1419fe460
// hkbLuaBase::hkVector4___div   hkbluavector4.cxx:286
namespace f4m_1419fe470 {
// Havok's four-float vector.
class hkVector4f {
public:
    float operator()(int i) const { return m_quad.m128_f32[i]; }

    void setDiv(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_setr_ps(a(0) / b(0), a(1) / b(1), a(2) / b(2), a(3) / b(3));
    }

    __m128 m_quad;
};

namespace hkbInternal {
struct lua_State;
}

class hkbLuaBase {
public:
    static int hkVector4___div(hkbInternal::lua_State* L);

private:
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& v);
};

// The Lua __div metamethod of a vector: the component-wise quotient.  src: PC_PDB_2019 0x1419fe470
int hkbLuaBase::hkVector4___div(hkbInternal::lua_State* L)
{
    hkVector4f a = hkVector4_check(L, 1);
    hkVector4f b = hkVector4_check(L, 2);
    hkVector4f c;
    c.setDiv(a, b);
    hkVector4_push(L, c);
    return 1;
}
}   // namespace f4m_1419fe470

// @f4 0x1419fe500
// hkbLuaBase::hkQuaternion_set   hkbluaquaternion.cxx:12
namespace f4m_1419fe510 {
namespace hkbInternal {
struct lua_State;
} // namespace hkbInternal

class hkVector4f {
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class hkQuaternionf {
public:
    void set(float x, float y, float z, float w) { m_vec.set(x, y, z, w); }

    hkVector4f m_vec;
};

// Reads argument idx of the Lua stack as a number.
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int idx);

class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int idx);
    static int hkQuaternion_set(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe510
int hkbLuaBase::hkQuaternion_set(hkbInternal::lua_State* L) {
    checkNumArgs(L, 5, "hkQuaternion:set");
    hkQuaternion_check(L, 1).set(hkbLuaBase_hkReal_check(L, 2), hkbLuaBase_hkReal_check(L, 3), hkbLuaBase_hkReal_check(L, 4), hkbLuaBase_hkReal_check(L, 5));
    return 0;
}
}   // namespace f4m_1419fe510

// @f4 0x1419fe5c0
// hkbLuaBase::hkQuaternion_setIdentity   hkbluaquaternion.cxx:13
namespace f4m_1419fe5d0 {
extern const char DAT_142df2688[];
extern __m128 DAT_143828650;

struct Quaternion_1419fe5d0 {
    __m128 data;
};
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void* self, int count);

int hkbLuaBase_hkQuaternion_setIdentity(void* self)
{
    hkbLuaBase_checkNumArgs(self, 1, DAT_142df2688);
    Quaternion_1419fe5d0* result = hkbLuaBase_hkQuaternion_check(self, 1);
    result->data = DAT_143828650;
    return 0;
}
}   // namespace f4m_1419fe5d0

// @f4 0x1419fe600
// hkbLuaBase::hkQuaternion_setInverse   hkbluaquaternion.cxx:14
namespace f4m_1419fe610 {
struct Quaternion_1419fe5d0;

struct Vector4__1419fe610
{
    float x;    
    float y;    
    float z;    
    float w;    
};

extern char DAT_142df26a8;
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_setInverse(void* context)
{
    hkbLuaBase_checkNumArgs(context, 2, &DAT_142df26a8);
    Vector4__1419fe610* src = reinterpret_cast<Vector4__1419fe610*>(reinterpret_cast<void*>(hkbLuaBase_hkQuaternion_check(context, 2)));
    Vector4__1419fe610* dst = reinterpret_cast<Vector4__1419fe610*>(reinterpret_cast<void*>(hkbLuaBase_hkQuaternion_check(context, 1)));

    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    sign = _mm_shuffle_epi32(sign, 0x40);
    __m128 value = _mm_xor_ps(_mm_castsi128_ps(sign), *(__m128*)src);
    *(__m128*)dst = value;

    return 0;
}
}   // namespace f4m_1419fe610

// @f4 0x1419fe670
// hkbLuaBase::hkQuaternion_normalize   hkbluaquaternion.cxx:15
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fe680 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* state, int index);
    static int hkQuaternion_normalize(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fe680
int hkbLuaBase::hkQuaternion_normalize(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkQuaternion:normalize");
    hkQuaternion_check(state, 1).normalize();
    return 0;
}
}   // namespace f4m_1419fe680
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fe6f0
// hkbLuaBase::hkQuaternion_addMul   hkbluaquaternion.cxx:17
namespace f4m_1419fe700 {
namespace hkbInternal {
struct lua_State;
}

struct hkQuaternionf
{
    __m128 m_quad;
};

void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
float hkbLuaBase_hkReal_check(hkbInternal::lua_State*, int);
hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State*, int);

class hkbLuaBase_9fe700
{
public:
    static int hkQuaternion_addMul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe700
int hkbLuaBase_9fe700::hkQuaternion_addMul(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 3, "hkQuaternion:addMul");
    float scale = hkbLuaBase_hkReal_check(L, 2);
    const hkQuaternionf* rhs = hkbLuaBase_hkQuaternion_check(L, 3);
    hkQuaternionf* lhs = hkbLuaBase_hkQuaternion_check(L, 1);
    __m128 factor = _mm_set1_ps(scale);
    lhs->m_quad = _mm_add_ps(_mm_mul_ps(factor, rhs->m_quad), lhs->m_quad);
    return 0;
}
}   // namespace f4m_1419fe700

// @f4 0x1419fe770
// hkbLuaBase::hkQuaternion_setMul   hkbluaquaternion.cxx:18
namespace f4m_1419fe780 {
namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* state, int index);
    static int hkQuaternion_setMul(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fe780
int hkbLuaBase::hkQuaternion_setMul(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 3, "hkQuaternion:setMul");
    const hkQuaternionf& right = hkQuaternion_check(state, 3);
    const hkQuaternionf& left = hkQuaternion_check(state, 2);
    hkQuaternionf& output = hkQuaternion_check(state, 1);
    output.setMul(left, right);
    return 0;
}
}   // namespace f4m_1419fe780

// @f4 0x1419fe860
// hkbLuaBase::hkQuaternion_mul   hkbluaquaternion.cxx:19
namespace f4m_1419fe870 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hkQuaternion_mul@hkbLuaBase@@CAHPEAUlua_State@hkbInternal@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
class hkbLuaBase;
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
class hkbLuaBase
{
public:
private:
	static int hkQuaternion_mul(hkbInternal::lua_State * L);
	static void checkNumArgs(hkbInternal::lua_State * L, int numArgsExpected, char const * name);
	static hkQuaternionf & hkQuaternion_check(hkbInternal::lua_State * L, int i);
public:
};
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
int hkbLuaBase::hkQuaternion_mul(hkbInternal::lua_State * L)
{
    checkNumArgs(L, 2, "hkQuaternion:mul");
    hkQuaternionf& b = hkQuaternion_check(L, 2);
    hkQuaternionf& a = hkQuaternion_check(L, 1);
    a.setMul(a, b);
    return 0;
}
}   // namespace f4m_1419fe870

// @f4 0x1419fe930
// hkbLuaBase::hkQuaternion_setMulInverse   hkbluaquaternion.cxx:20
namespace f4m_1419fe940 {
namespace hkbInternal {
struct lua_State;
}

struct hkQuaternionf
{
    __m128 m_quad;
};

extern const char DAT_142df2720[];

extern "C" void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
extern "C" hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State*, int);

class hkbLuaBase_9fe940
{
public:
    static int hkQuaternion_setMulInverse(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fe940
int hkbLuaBase_9fe940::hkQuaternion_setMulInverse(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 3, "hkQuaternion:setMulInverse");
    hkQuaternionf* q2 = hkbLuaBase_hkQuaternion_check(L, 3);
    hkQuaternionf* q1 = hkbLuaBase_hkQuaternion_check(L, 2);
    hkQuaternionf* out = hkbLuaBase_hkQuaternion_check(L, 1);

    __m128 a = q1->m_quad;
    __m128 b = q2->m_quad;

    __m128 x = _mm_shuffle_ps(b, b, 0xc9);
    __m128 y = _mm_shuffle_ps(a, a, 0xc9);
    x = _mm_mul_ps(x, a);
    y = _mm_mul_ps(y, b);
    y = _mm_sub_ps(y, x);

    x = _mm_shuffle_ps(a, a, 0xff);
    y = _mm_shuffle_ps(y, y, 0xc9);
    x = _mm_mul_ps(x, b);
    y = _mm_sub_ps(y, x);

    x = _mm_shuffle_ps(b, b, 0xff);
    x = _mm_mul_ps(x, a);
    a = _mm_mul_ps(a, b);
    y = _mm_add_ps(y, x);

    x = _mm_shuffle_ps(a, a, 0x4e);
    x = _mm_add_ps(x, a);
    b = _mm_shuffle_ps(x, x, 0xb1);
    b = _mm_add_ps(b, x);

    __m128 r = _mm_unpackhi_ps(y, b);
    r = _mm_shuffle_ps(y, r, 0xc4);

    out->m_quad = r;
    return 0;
}
}   // namespace f4m_1419fe940

// @f4 0x1419fea00
// hkbLuaBase::hkQuaternion_setInverseMul   hkbluaquaternion.cxx:21
namespace f4m_1419fea10 {
struct Quaternion_1419fe5d0;
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_setInverseMul(void* context)
{
    hkbLuaBase_checkNumArgs(context, 3, "hkQuaternion:setInverseMul");
    float* a = reinterpret_cast<float*>(hkbLuaBase_hkQuaternion_check(context, 3));
    float* b = reinterpret_cast<float*>(hkbLuaBase_hkQuaternion_check(context, 2));
    float* out = reinterpret_cast<float*>(hkbLuaBase_hkQuaternion_check(context, 1));

    __m128 t0, t1, va, t2, vb;
    vb = _mm_load_ps(b);
    va = _mm_load_ps(a);
    t1 = vb;
    t2 = vb;
    t0 = va;

    t0 = _mm_shuffle_ps(t0, va, 0xC9);
    t1 = _mm_shuffle_ps(t1, vb, 0xC9);
    t2 = _mm_shuffle_ps(t2, vb, 0xFF);
    t0 = _mm_mul_ps(t0, vb);
    t1 = _mm_mul_ps(t1, va);
    t2 = _mm_mul_ps(t2, va);
    t1 = _mm_sub_ps(t1, t0);
    t0 = va;
    t0 = _mm_shuffle_ps(t0, va, 0xFF);
    t1 = _mm_shuffle_ps(t1, t1, 0xC9);
    t2 = _mm_add_ps(t2, t1);
    t0 = _mm_mul_ps(t0, vb);
    vb = _mm_mul_ps(vb, va);
    t2 = _mm_sub_ps(t2, t0);
    t0 = vb;
    t0 = _mm_shuffle_ps(t0, vb, 0x4E);
    t0 = _mm_add_ps(t0, vb);
    t1 = t0;
    t1 = _mm_shuffle_ps(t1, t0, 0xB1);
    t1 = _mm_add_ps(t1, t0);
    t0 = t2;
    t0 = _mm_unpackhi_ps(t0, t1);
    t2 = _mm_shuffle_ps(t2, t0, 0xC4);
    _mm_store_ps(out, t2);

    return 0;
}
}   // namespace f4m_1419fea10

// @f4 0x1419fead0
// hkbLuaBase::hkQuaternion_setAxisAngle   hkbluaquaternion.cxx:22
namespace f4m_1419feae0 {
struct Quaternion_1419fe5d0;

struct Quaternion_1419feae0;
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0* self, int axis);
void* hkbLuaBase_hkVector4_check(void*,int);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*,int);
void hkQuaternionf_setAxisAngle(void* a, void* b, float angle);

int hkbLuaBase_hkQuaternion_setAxisAngle(Quaternion_1419feae0* self)
{
    hkbLuaBase_checkNumArgs((void*)self, 3, "hkQuaternion:setAxisAngle");
    float angle = hkbLuaBase_hkReal_check(self, 3);
    void* axis = hkbLuaBase_hkVector4_check((void*)self, 2);
    void* out = hkbLuaBase_hkQuaternion_check((void*)self, 1);
    hkQuaternionf_setAxisAngle(out, axis, angle);
    return 0;
}
}   // namespace f4m_1419feae0

// @f4 0x1419feb50
// hkbLuaBase::hkQuaternion_removeAxisComponent   hkbluaquaternion.cxx:23
namespace f4m_1419feb60 {
void hkQuaternionf_removeAxisComponent(void*, void*);
void hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_removeAxisComponent(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 2, "hkQuaternion:removeAxisComponent");
    void* result2 = hkbLuaBase_hkVector4_check(apArg1, 2);
    void* result3 = hkbLuaBase_hkQuaternion_check(apArg1, 1);
    hkQuaternionf_removeAxisComponent(result3, result2);
    return 0;
}
}   // namespace f4m_1419feb60

// @f4 0x1419febb0
// hkbLuaBase::hkQuaternion_setSlerp   hkbluaquaternion.cxx:24
namespace f4m_1419febc0 {
struct Quaternion_1419fe5d0;
struct Quaternion_1419feae0;

struct ScriptRegistrar_1419febc0;
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0*,int);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*,int);
void hkQuaternionf_setSlerp(void* first, void* second, void* third, const __m128* values);

int hkbLuaBase_hkQuaternion_setSlerp(ScriptRegistrar_1419febc0* registrar)
{
    hkbLuaBase_checkNumArgs((void*)registrar, 4, "hkQuaternion:setSlerp");
    float scalar = hkbLuaBase_hkReal_check((Quaternion_1419feae0*)registrar, 4);
    __m128 broadcast = _mm_set1_ps(scalar);
    void* third = hkbLuaBase_hkQuaternion_check((void*)registrar, 3);
    void* second = hkbLuaBase_hkQuaternion_check((void*)registrar, 2);
    void* first = hkbLuaBase_hkQuaternion_check((void*)registrar, 1);
    hkQuaternionf_setSlerp(first, second, third, &broadcast);
    return 0;
}
}   // namespace f4m_1419febc0

// @f4 0x1419fec50
// hkbLuaBase::hkQuaternion_setReal   hkbluaquaternion.cxx:25
namespace f4m_1419fec60 {
struct Quaternion_1419fe5d0;
struct Quaternion_1419feae0;

struct Quaternion_1419fec60
{
    float x;   
    float y;   
    float z;   
    float w;   
};
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
float hkbLuaBase_hkReal_check(Quaternion_1419feae0*, int);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_setReal(void* self)
{
    hkbLuaBase_checkNumArgs(self, 2, "hkQuaternion:setReal");
    float real = hkbLuaBase_hkReal_check(reinterpret_cast<Quaternion_1419feae0*>(self), 2);
    Quaternion_1419fec60* quat = reinterpret_cast<Quaternion_1419fec60*>(hkbLuaBase_hkQuaternion_check(self, 1));
    quat->w = real;
    return 0;
}
}   // namespace f4m_1419fec60

// @f4 0x1419fecb0
// hkbLuaBase::hkQuaternion_getReal   hkbluaquaternion.cxx:26
namespace f4m_1419fecc0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    float mc; // +0xc
};

void hkbLuaBase_checkNumArgs(void*, int, const char*);
void hkbLuaBase_hkReal_push(void*, float);
Object* hkbLuaBase_hkQuaternion_check(void*, int);

int hkbLuaBase_hkQuaternion_getReal(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 1, "hkQuaternion:getReal");
    hkbLuaBase_hkReal_push(apArg1, (hkbLuaBase_hkQuaternion_check(apArg1, 1))->mc);
    return 1;
}
}   // namespace f4m_1419fecc0

// @f4 0x1419fed00
// hkbLuaBase::hkQuaternion_setImag   hkbluaquaternion.cxx:27
namespace f4m_1419fed10 {
namespace hkbInternal {
struct lua_State;
}

struct hkVector4f_9fed10
{
    __m128 m_quad;
};

struct hkQuaternionf
{
    __m128 m_quad;
};

void* hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
hkVector4f_9fed10* hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);
hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State*, int);

class hkbLuaBase_9fed10
{
public:
    static int hkQuaternion_setImag(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fed10
int hkbLuaBase_9fed10::hkQuaternion_setImag(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 2, "hkQuaternion:setImag");
    const hkVector4f_9fed10* imag = hkbLuaBase_hkVector4_check(L, 2);
    hkQuaternionf* quat = hkbLuaBase_hkQuaternion_check(L, 1);
    __m128 v = imag->m_quad;
    __m128 q = quat->m_quad;
    __m128 merged = _mm_unpackhi_ps(v, q);
    quat->m_quad = _mm_shuffle_ps(v, merged, 0xc4);
    return 0;
}
}   // namespace f4m_1419fed10

// @f4 0x1419fed60
// hkbLuaBase::hkQuaternion_getAngle   hkbluaquaternion.cxx:28
namespace f4m_1419fed70 {
namespace hkbInternal {
struct lua_State;
}

class hkbLuaBase {
    static int hkQuaternion_getAngle(hkbInternal::lua_State* L);
};

void hkbLuaBase_checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State* L, int index);
hkSimdFloat32* hkQuaternionf_getAngleSr(hkQuaternionf* quaternion, hkSimdFloat32* result);
void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);

extern const char DAT_142df2808[];

// src: PC_PDB_2019 0x1419fed70
int hkbLuaBase::hkQuaternion_getAngle(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 1, DAT_142df2808);
    hkQuaternionf* quaternion = hkbLuaBase_hkQuaternion_check(L, 1);
    hkSimdFloat32 angle;
    hkSimdFloat32* result = hkQuaternionf_getAngleSr(quaternion, &angle);
    hkbLuaBase_hkReal_push(L, result->getReal());
    return 1;
}
}   // namespace f4m_1419fed70

// @f4 0x1419fedb0
// hkbLuaBase::hkQuaternion_hasValidAxis   hkbluaquaternion.cxx:29
namespace f4m_1419fedc0 {
namespace hkbInternal {
struct lua_State;
}

struct hkQuaternionf
{
    __m128 m_quad;
};

extern "C" void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
extern "C" hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State*, int);
extern "C" void hkbLuaBase_bool_push(hkbInternal::lua_State*, bool);

extern float DAT_143828690;
extern char DAT_142df2820;

class hkbLuaBase_9fedc0
{
public:
    static int hkQuaternion_hasValidAxis(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fedc0
int hkbLuaBase_9fedc0::hkQuaternion_hasValidAxis(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 1, &DAT_142df2820);
    const hkQuaternionf* q = hkbLuaBase_hkQuaternion_check(L, 1);
    __m128 v = _mm_mul_ps(q->m_quad, q->m_quad);
    __m128 a = _mm_shuffle_ps(v, v, 0x55);
    __m128 b = _mm_shuffle_ps(v, v, 0x00);
    __m128 c = _mm_shuffle_ps(v, v, 0xaa);
    a = _mm_add_ps(a, b);
    a = _mm_add_ps(a, c);
    hkbLuaBase_bool_push(L, _mm_ucomigt_ss(a, *reinterpret_cast<const __m128*>(&DAT_143828690)) != 0);
    return 1;
}
}   // namespace f4m_1419fedc0

// @f4 0x1419fee20
// hkbLuaBase::hkQuaternion_isOk   hkbluaquaternion.cxx:30
namespace f4m_1419fee30 {
struct Quaternion_1419fe5d0;

extern "C" float DAT_142c4b194;
extern "C" const char DAT_142df2840[];
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*,int);
int hkQuaternionf_isOk(void* quaternion, float tolerance);
void hkbLuaBase_bool_push(void* context, bool valid);

int hkbLuaBase_hkQuaternion_isOk(void* context)
{
    hkbLuaBase_checkNumArgs(context, 1, DAT_142df2840);
    void* quaternion = hkbLuaBase_hkQuaternion_check(context, 1);
    int valid = hkQuaternionf_isOk(quaternion, DAT_142c4b194);
    hkbLuaBase_bool_push(context, valid != 0);
    return 1;
}
}   // namespace f4m_1419fee30

// @f4 0x1419fee80
// hkbLuaBase::hkQuaternion_push   hkbluaquaternion.cxx:59
namespace f4m_1419fee90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object4* vf1(int);
};

struct Object3
{
    __m128 m0; // +0x0
};

struct Object4
{
    __m128 m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};


extern int hkMemoryRouter_s_memoryRouter;
Object5* hkbInternal_lua_newuserdata(void*, int);
void* hkbInternal_luaL_getmetatable(void*, const char*);
void* hkbInternal_lua_setmetatable(void*, unsigned int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkbLuaBase_hkQuaternion_push(void* apArg1, Object3* apArg2)
{
    Object5* result = (Object5*)(hkbInternal_lua_newuserdata(apArg1, 8));
    Object* result2 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object4* result3 = (Object4*)result2->m58->vf1(0x10);
    if (result3 != 0)
    {
        result3->m0 = apArg2->m0;
    }
    result->m0 = result3;
    hkbInternal_luaL_getmetatable(apArg1, "Havok.hkQuaternion");
    hkbInternal_lua_setmetatable(apArg1, 0xfffffffe);
    return result->m0;
}
}   // namespace f4m_1419fee90

// @f4 0x1419fef10
// hkbLuaBase::hkQuaternion_new   hkbluaquaternion.cxx:75
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fef20 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
    struct lua_State;
    int lua_gettop(lua_State* L);
    float luaL_checknumber(lua_State* L, int index);
    int luaL_error(lua_State* L, const char* format, ...);
}
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static hkQuaternionf& hkQuaternion_push(hkbInternal::lua_State* L, const hkQuaternionf& value);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkQuaternion_new(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fef20
int hkbLuaBase::hkQuaternion_new(hkbInternal::lua_State* L)
{
    const int count = hkbInternal::lua_gettop(L);
    if (count == 0)
    {
        hkQuaternion_push(L, hkQuaternionf::getIdentity());
    }
    else if (count == 1)
    {
        hkQuaternion_push(L, hkQuaternion_check(L, 1));
    }
    else if (count == 2)
    {
        hkVector4f axis = hkVector4_check(L, 1);
        const float angle = hkbLuaBase_hkReal_check(L, 2);
        axis.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        hkQuaternionf tmp;
        tmp.setAxisAngle(axis, angle);
        hkQuaternion_push(L, tmp);
    }
    else if (count == 4)
    {
        const float x = hkbInternal::luaL_checknumber(L, 1);
        const float y = hkbInternal::luaL_checknumber(L, 2);
        const float z = hkbInternal::luaL_checknumber(L, 3);
        const float w = hkbInternal::luaL_checknumber(L, 4);
        hkQuaternionf tmp;
        tmp.m_vec.set(x, y, z, w);
        hkQuaternion_push(L, tmp);
    }
    else
    {
        hkbInternal::luaL_error(L, "Error: %s expected %s arguments, found %d.",
                               "hkQuaternion.new", "0, 1, 2 or 4", hkbInternal::lua_gettop(L));
    }
    return 1;
}
}   // namespace f4m_1419fef20
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419ff0f0
// hkbLuaBase::hkQuaternion_check   hkbluaquaternion.cxx:125
namespace f4m_1419ff100 {
extern const char DAT_142df2858[];
extern const char DAT_142df2888[];

void** hkbInternal_luaL_checkudata(void* object, int typeIndex, const char* typeName);
void hkbInternal_luaL_argcheck(void* object, uint32_t found, int typeIndex, const char* expectedName);

struct Quaternion_1419fe5d0;
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void* object, int typeIndex)
{
    void** slot = hkbInternal_luaL_checkudata(object, typeIndex, DAT_142df2858);
    hkbInternal_luaL_argcheck(object, slot != 0, typeIndex, DAT_142df2888);
    return *reinterpret_cast<Quaternion_1419fe5d0**>(slot);
}
}   // namespace f4m_1419ff100

// @f4 0x1419ff150
// hkbLuaBase::hkQuaternion_isType   hkbluaquaternion.cxx:165
namespace f4m_1419ff160 {
void hkbLuaBase_isUserData(void*, void*, const char*);

void hkbLuaBase_hkQuaternion_isType(void* apArg1, void* apArg2)
{
    hkbLuaBase_isUserData(apArg1, apArg2, "Havok.hkQuaternion");
}
}   // namespace f4m_1419ff160

// @f4 0x1419ff170
// hkbLuaBase::hkQuaternion___gc   hkbluaquaternion.cxx:170
namespace f4m_1419ff180 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkbLuaBase_hkQuaternion_check(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkQuaternion_gc(uint64_t argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = hkbLuaBase_hkQuaternion_check((uint64_t)(argument1), (uint64_t)(1));
  if (value1 != 0) {
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x10));
  }
  return 0;
}
}   // namespace f4m_1419ff180

// @f4 0x1419ff1c0
// hkbLuaBase::hkQuaternion___tostring   hkbluaquaternion.cxx:177
namespace f4m_1419ff1d0 {
namespace hkbInternal {
struct lua_State;
const char* lua_pushfstring(lua_State* L, const char* fmt, ...);
}

class hkQuaternionf {
public:
    float operator()(int i) const { return m_vec[i]; }

    float m_vec[4];
};

class hkbLuaBase {
public:
    static int hkQuaternion___tostring(hkbInternal::lua_State* L);

private:
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419ff1d0
int hkbLuaBase::hkQuaternion___tostring(hkbInternal::lua_State* L) {
    const hkQuaternionf& q = hkQuaternion_check(L, 1);
    hkbInternal::lua_pushfstring(L, "%f %f %f %f", q(0), q(1), q(2), q(3));
    return 1;
}
}   // namespace f4m_1419ff1d0

// @f4 0x1419ff230
// hkbLuaBase::hkQuaternion___index   hkbluaquaternion.cxx:184
namespace f4m_1419ff240 {
struct lua_State;

extern const char DAT_142c9c16c[];
extern const char DAT_142df1e10[];

void hkbLuaBase_checkNumArgs(lua_State* L, int numArgs, const char* funcName);
float* hkbLuaBase_hkQuaternion_check(lua_State* L, int index);
int hkbInternal_lua_isnumber(lua_State* L, int index);
int hkbInternal_lua_tointeger(lua_State* L, int index);
int hkbLuaBase_hklua_error(lua_State* L, bool condition, const char* fmt, ...);
void hkbLuaBase_hkReal_push(lua_State* L, float value);
void hkbInternal_lua_getmetatable(lua_State* L, int index);
void hkbInternal_lua_replace(lua_State* L, int index);
void hkbInternal_lua_gettable(lua_State* L, int index);

int hkbLuaBase_hkVector4_index(lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 2, DAT_142c9c16c);
    float* vec = hkbLuaBase_hkQuaternion_check(L, 1);
    if (hkbInternal_lua_isnumber(L, 2))
    {
        int idx = hkbInternal_lua_tointeger(L, 2);
        hkbLuaBase_hklua_error(L, static_cast<uint32_t>(idx) <= 3, DAT_142df1e10, idx);
        hkbLuaBase_hkReal_push(L, vec[idx]);
        return 1;
    }
    else
    {
        hkbInternal_lua_getmetatable(L, 1);
        hkbInternal_lua_replace(L, 1);
        hkbInternal_lua_gettable(L, 1);
        hkbInternal_lua_replace(L, 1);
        return 1;
    }
}
}   // namespace f4m_1419ff240

// @f4 0x1419ff310
// hkbLuaBase::hkQuaternion_open   hkbluaquaternion.cxx:271
namespace f4m_1419ff320 {
extern uint8_t hkQuaternion_lib_functions[];
extern uint8_t hkQuaternion_lib_members[];
extern void hkbInternal_luaL_newmetatable(uint64_t, uint64_t);
extern void hkbInternal_luaL_register(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_lua_pushstring(uint64_t, uint64_t);
extern void hkbInternal_lua_pushvalue(uint64_t, uint64_t);
extern void hkbInternal_lua_settable(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkQuaternion_open(uint64_t argument1)
{
  hkbInternal_luaL_newmetatable((uint64_t)(argument1), (uint64_t)("Havok.hkQuaternion"));
  hkbInternal_lua_pushstring((uint64_t)(argument1), (uint64_t)("__index"));
  hkbInternal_lua_pushvalue((uint64_t)(argument1), (uint64_t)(0xfffffffe));
  hkbInternal_lua_settable((uint64_t)(argument1), (uint64_t)(0xfffffffd));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(hkQuaternion_lib_members));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)("hkQuaternion"), (uint64_t)(hkQuaternion_lib_functions));
  return 1;
}
}   // namespace f4m_1419ff320

// @f4 0x1419ff390
// hkbLuaBase::hkQuaternion___mul   hkbluaquaternion.cxx:212
namespace f4m_1419ff3a0 {
namespace hkbInternal
{
    struct lua_State;
}

class hkbLuaBase
{
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* state, int index);
    static hkQuaternionf& hkQuaternion_push(hkbInternal::lua_State* state, const hkQuaternionf& value);
    static int hkQuaternion___mul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ff3a0
int hkbLuaBase::hkQuaternion___mul(hkbInternal::lua_State* L)
{
    const hkQuaternionf& right = hkQuaternion_check(L, 2);
    const hkQuaternionf& left = hkQuaternion_check(L, 1);
    hkQuaternionf tmp;
    tmp.setMul(left, right);
    hkQuaternion_push(L, tmp);
    return 1;
}
}   // namespace f4m_1419ff3a0

// @f4 0x1419ff460
// hkbLuaBase::hkQuaternion___div   hkbluaquaternion.cxx:213
namespace f4m_1419ff470 {
namespace hkbInternal {
struct lua_State;
}

struct hkQuaternionf
{
    __m128 m_quad;
};

hkQuaternionf* hkbLuaBase_hkQuaternion_check(hkbInternal::lua_State* L, int index);
hkQuaternionf* hkbLuaBase_hkQuaternion_push(hkbInternal::lua_State* L, const hkQuaternionf& value);

class hkbLuaBase_9ff470
{
public:
    static int hkQuaternion___div(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ff470
int hkbLuaBase_9ff470::hkQuaternion___div(hkbInternal::lua_State* L)
{
    hkQuaternionf* q2 = hkbLuaBase_hkQuaternion_check(L, 2);
    hkQuaternionf* q1 = hkbLuaBase_hkQuaternion_check(L, 1);

    __m128 xmm2 = q2->m_quad;
    __m128 xmm1 = q1->m_quad;

    __m128 xmm0 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    xmm0 = _mm_mul_ps(xmm0, xmm1);

    __m128 xmm3 = _mm_shuffle_ps(xmm1, xmm1, 0xc9);
    xmm3 = _mm_mul_ps(xmm3, xmm2);
    xmm3 = _mm_sub_ps(xmm3, xmm0);

    xmm0 = _mm_shuffle_ps(xmm1, xmm1, 0xff);
    xmm0 = _mm_mul_ps(xmm0, xmm2);
    xmm3 = _mm_shuffle_ps(xmm3, xmm3, 0xc9);
    xmm3 = _mm_sub_ps(xmm3, xmm0);

    xmm0 = _mm_shuffle_ps(xmm2, xmm2, 0xff);
    xmm2 = _mm_mul_ps(xmm2, xmm1);
    xmm0 = _mm_mul_ps(xmm0, xmm1);
    xmm3 = _mm_add_ps(xmm3, xmm0);

    xmm0 = _mm_shuffle_ps(xmm2, xmm2, 0x4e);
    xmm0 = _mm_add_ps(xmm0, xmm2);
    xmm1 = _mm_shuffle_ps(xmm0, xmm0, 0xb1);
    xmm1 = _mm_add_ps(xmm1, xmm0);

    xmm0 = xmm3;
    xmm0 = _mm_unpackhi_ps(xmm0, xmm1);
    xmm3 = _mm_shuffle_ps(xmm3, xmm0, 0xc4);

    hkQuaternionf tmp;
    tmp.m_quad = xmm3;

    hkbLuaBase_hkQuaternion_push(L, tmp);
    return 1;
}
}   // namespace f4m_1419ff470

// @f4 0x1419ff5b0
// hkbLuaBase::hkQuaternion_setShortestRotation   hkbluaquaternion.cxx:217
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419ff5c0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace hkbInternal { struct lua_State; }
class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State*, int, const char*);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State*, int);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State*, int);
    static int hkQuaternion_setShortestRotation(hkbInternal::lua_State*);
};

// src: PC_PDB_2019 0x1419ff5c0
int hkbLuaBase::hkQuaternion_setShortestRotation(hkbInternal::lua_State* L) {
    checkNumArgs(L, 3, "hkQuaternion:\"setShortestRotation\"");
    hkQuaternionf& q = hkQuaternion_check(L, 1);
    hkVector4f from = hkVector4_check(L, 2);
    hkQuaternionUtilImpl<float>::_computeShortestRotation(from, hkVector4_check(L, 3), q);
    return 0;
}
}   // namespace f4m_1419ff5c0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419ff810
// hkbLuaBase::hkQuaternion_setShortestRotationDamped   hkbluaquaternion.cxx:228
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419ff820 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatTwo hkMath_hkSse_floatTwo

namespace hkbInternal { struct lua_State; }
extern float hkbLuaBase_hkReal_check(hkbInternal::lua_State*, int);
class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State*, int, const char*);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State*, int);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State*, int);
    static int hkQuaternion_setShortestRotationDamped(hkbInternal::lua_State*);
};

// src: PC_PDB_2019 0x1419ff820
int hkbLuaBase::hkQuaternion_setShortestRotationDamped(hkbInternal::lua_State* L) {
    checkNumArgs(L, 4, "hkQuaternion:\"setShortestRotationDamped\"");
    hkQuaternionf& q = hkQuaternion_check(L, 1);
    hkVector4f from = hkVector4_check(L, 2);
    hkVector4f to = hkVector4_check(L, 3);
    hkSimdFloat32 gain = hkSimdFloat32::fromFloat(hkbLuaBase_hkReal_check(L, 4));
    hkQuaternionUtilImpl<float>::_computeShortestRotationDamped(from, to, gain, q);
    return 0;
}
}   // namespace f4m_1419ff820
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419ffa60
// hkbLuaBase::hkQuaternion_decomposeRestAxis   hkbluaquaternion.cxx:240
namespace f4m_1419ffa70 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
};

class __declspec(align(16)) hkSimdFloat32
{
public:
    __m128 m_real;
};

class __declspec(align(16)) hkQuaternionf
{
public:
    void decomposeRestAxis(const hkVector4f& restAxis, hkQuaternionf& restQuat, hkSimdFloat32& angle) const;
    hkVector4f m_vec;
};

void hkbLuaBase_hkReal_push(hkbInternal::lua_State* L, float value);     // hkbLuaBase::hkReal_push

class hkbLuaBase
{
public:
    static int hkQuaternion_decomposeRestAxis(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419ffa70
int hkbLuaBase::hkQuaternion_decomposeRestAxis(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkQuaternion:\"decomposeRestAxis\"");
    hkSimdFloat32 angle;
    hkQuaternionf restQuat;
    hkQuaternionf& q = hkQuaternion_check(L, 1);
    hkVector4f axis;
    axis.m_quad = hkVector4_check(L, 2).m_quad;
    q.decomposeRestAxis(axis, restQuat, angle);
    hkbLuaBase_hkReal_push(L, _mm_cvtss_f32(angle.m_real));
    return 1;
}
}   // namespace f4m_1419ffa70

// @f4 0x1419ffae0
// hkbLuaBase::hkQsTransform_set   hkbluaqstransform.cxx:12
namespace f4m_1419ffaf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    __m128 m0; // +0x0
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
};

struct Object3
{
    __m128 m0; // +0x0
};


void* hkbLuaBase_checkNumArgs(void*, int, const char*);
Object* hkbLuaBase_hkVector4_check(void*, int);
Object3* hkbLuaBase_hkQuaternion_check(void*, int);
Object2* hkbLuaBase_hkQsTransform_check(void*, int);

int hkbLuaBase_hkQsTransform_set(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 4, "hkQsTransform:set");
    Object* result2 = (Object*)(hkbLuaBase_hkVector4_check(apArg1, 4));
    Object3* result3 = (Object3*)(hkbLuaBase_hkQuaternion_check(apArg1, 3));
    Object* result4 = (Object*)(hkbLuaBase_hkVector4_check(apArg1, 2));
    Object2* result5 = (Object2*)(hkbLuaBase_hkQsTransform_check(apArg1, 1));
    result5->m0 = result4->m0;
    result5->m10 = result3->m0;
    result5->m20 = result2->m0;
    return 0;
}
}   // namespace f4m_1419ffaf0

// @f4 0x1419ffb80
// hkbLuaBase::hkQsTransform_setIdentity   hkbluaqstransform.cxx:13
namespace f4m_1419ffb90 {
extern const __m128 DAT_143828650;   // g_vectorfConstants[HK_QUADREAL_0001]
extern const __m128 DAT_143828480;   // g_vectorfConstants[HK_QUADREAL_1]
class hkVector4f {
public:
    void setZero() { m_quad = _mm_setzero_ps(); }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
class hkQuaternionf { public: hkVector4f m_vec; };
class hkQsTransformf {
public:
    void setIdentity() {
        m_translation.setZero();
        m_rotation.m_vec = reinterpret_cast<const hkVector4f&>(DAT_143828650);
        m_scale = reinterpret_cast<const hkVector4f&>(DAT_143828480);
    }
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
namespace hkbInternal { struct lua_State; }
class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_setIdentity(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ffb90
int hkbLuaBase::hkQsTransform_setIdentity(hkbInternal::lua_State* L) {
    checkNumArgs(L, 1, "hkQsTransform:setIdentity");
    hkQsTransformf& t = hkQsTransform_check(L, 1);
    t.setIdentity();
    return 0;
}
}   // namespace f4m_1419ffb90

// @f4 0x1419ffbe0
// hkbLuaBase::hkQsTransform_getTranslation   hkbluaqstransform.cxx:14
namespace f4m_1419ffbf0 {
extern void hkbLuaBase_checkNumArgs(uint64_t, uint64_t, uint64_t);
extern void hkbLuaBase_hkVector4_push(uint64_t, uint64_t);
extern uint64_t hkbLuaBase_hkQsTransform_check(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkQsTransform_getTranslation(uint64_t argument1)
{
  uint64_t value1;

  hkbLuaBase_checkNumArgs((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("hkQsTransform:getTranslation"));
  value1 = hkbLuaBase_hkQsTransform_check((uint64_t)(argument1), (uint64_t)(1));
  hkbLuaBase_hkVector4_push((uint64_t)(argument1), (uint64_t)(value1));
  return 1;
}
}   // namespace f4m_1419ffbf0

// @f4 0x1419ffc30
// hkbLuaBase::hkQsTransform_setTranslation   hkbluaqstransform.cxx:15
namespace f4m_1419ffc40 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
struct lua_State;
}

struct hkVector4f
{
    __m128 m_quad;
};

struct hkQsTransformf
{
    hkVector4f m_translation;
};

void* hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
hkVector4f* hkbLuaBase_hkVector4_check(hkbInternal::lua_State*, int);
hkQsTransformf* hkbLuaBase_hkQsTransform_check(hkbInternal::lua_State*, int);

class hkbLuaBase
{
public:
    static int hkQsTransform_setTranslation(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ffc40
int hkbLuaBase::hkQsTransform_setTranslation(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 2, "hkQsTransform:setTranslation");
    const hkVector4f* translation = hkbLuaBase_hkVector4_check(L, 2);
    hkQsTransformf* transform = hkbLuaBase_hkQsTransform_check(L, 1);
    transform->m_translation.m_quad = translation->m_quad;
    return 0;
}
}   // namespace f4m_1419ffc40

// @f4 0x1419ffc90
// hkbLuaBase::hkQsTransform_getScale   hkbluaqstransform.cxx:16
namespace f4m_1419ffca0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkbLuaBase_checkNumArgs(void*, int, const char*);
void hkbLuaBase_hkVector4_push(void*, void*);
Object* hkbLuaBase_hkQsTransform_check(void*, int);

int hkbLuaBase_hkQsTransform_getScale(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 1, "hkQsTransform:getScale");
    hkbLuaBase_hkVector4_push(apArg1, &(hkbLuaBase_hkQsTransform_check(apArg1, 1))->m20);
    return 1;
}
}   // namespace f4m_1419ffca0

// @f4 0x1419ffce0
// hkbLuaBase::hkQsTransform_setScale   hkbluaqstransform.cxx:17
namespace f4m_1419ffcf0 {
extern const char DAT_142df2d20[];

struct Transform_1419ffcf0
{
    float scale[4];              
};
void* hkbLuaBase_checkNumArgs(void*, int, const char*);
void* hkbLuaBase_hkVector4_check(void*, int);
void* hkbLuaBase_hkQsTransform_check(void* self, int index);

int hkbLuaBase_hkQsTransform_setScale(void* self)
{
    hkbLuaBase_checkNumArgs(self, 2, DAT_142df2d20);
    Transform_1419ffcf0* transform = reinterpret_cast<Transform_1419ffcf0*>(hkbLuaBase_hkVector4_check(self, 2));
    void* target = hkbLuaBase_hkQsTransform_check(self, 1);

    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(target) + 0x20) =
        *reinterpret_cast<const __m128*>(transform->scale);

    return 0;
}
}   // namespace f4m_1419ffcf0

// @f4 0x1419ffd40
// hkbLuaBase::hkQsTransform_getRotation   hkbluaqstransform.cxx:18
namespace f4m_1419ffd50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkbLuaBase_checkNumArgs(void*, int, const char*);
void hkbLuaBase_hkQuaternion_push(void*, void*);
Object* hkbLuaBase_hkQsTransform_check(void*, int);

int hkbLuaBase_hkQsTransform_getRotation(void* apArg1)
{
    hkbLuaBase_checkNumArgs(apArg1, 1, "hkQsTransform:getRotation");
    hkbLuaBase_hkQuaternion_push(apArg1, &(hkbLuaBase_hkQsTransform_check(apArg1, 1))->m10);
    return 1;
}
}   // namespace f4m_1419ffd50

// @f4 0x1419ffd90
// hkbLuaBase::hkQsTransform_setRotation   hkbluaqstransform.cxx:19
namespace f4m_1419ffda0 {
struct Quaternion_1419fe5d0;

extern char DAT_142df2d58[];
void* hkbLuaBase_checkNumArgs(void*,int,const char*);
Quaternion_1419fe5d0* hkbLuaBase_hkQuaternion_check(void*,int);
void* hkbLuaBase_hkQsTransform_check(void* self, int type);

int hkbLuaBase_hkQsTransform_setRotation(void* self)
{
    hkbLuaBase_checkNumArgs(self, 2, DAT_142df2d58);
    void* rotation = hkbLuaBase_hkQuaternion_check(self, 2);
    void* target = hkbLuaBase_hkQsTransform_check(self, 1);
    __m128 value = *(__m128*)rotation;
    *(__m128*)((char*)target + 0x10) = value;
    return 0;
}
}   // namespace f4m_1419ffda0

// @f4 0x1419ffdf0
// hkbLuaBase::hkQsTransform_setInterpolate4   hkbluaqstransform.cxx:20
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419ffe00 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

namespace hkbInternal
{
struct lua_State;
}

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* state, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* state, int index);
    static int hkQsTransform_setInterpolate4(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419ffe00
int hkbLuaBase::hkQsTransform_setInterpolate4(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 4, "hkQsTransform:setInterpolate4");
    const hkSimdFloat32 weight = hkSimdFloat32::convert(_mm_set1_ps(hkbLuaBase_hkReal_check(state, 4)));
    const hkQsTransformf& end = hkQsTransform_check(state, 3);
    const hkQsTransformf& start = hkQsTransform_check(state, 2);
    hkQsTransformf& output = hkQsTransform_check(state, 1);
    output.setInterpolate4(start, end, weight);
    return 0;
}

}   // namespace f4m_1419ffe00
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fff20
// hkbLuaBase::hkQsTransform_setInverse   hkbluaqstransform.cxx:21
namespace f4m_1419fff30 {
namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_setInverse(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fff30
int hkbLuaBase::hkQsTransform_setInverse(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkQsTransform:setInverse");
    const hkQsTransformf& source = hkQsTransform_check(L, 2);
    hkQsTransformf& destination = hkQsTransform_check(L, 1);
    destination.setInverse(source);
    return 0;
}
}   // namespace f4m_1419fff30

// @f4 0x1419fffe0
// hkbLuaBase::hkQsTransform_setMul   hkbluaqstransform.cxx:22
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419ffff0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

namespace hkbInternal {
struct lua_State;
}

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* functionName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& t);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
    static hkQuaternionf& hkQuaternion_push(hkbInternal::lua_State* L, const hkQuaternionf& q);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& v);
    static int hkQsTransform_setMul(hkbInternal::lua_State* L);
};

static __forceinline void quatMul(hkQuaternionf& out, const hkQuaternionf& q0, const hkQuaternionf& q1) {
    const hkSimdFloat32 q0Real = q0.getRealPart();
    const hkSimdFloat32 q1Real = q1.getRealPart();
    hkVector4f vec;
    vec.setCross(q0.getImag(), q1.getImag());
    vec.addMul(q0Real, q1.getImag());
    vec.addMul(q1Real, q0.getImag());
    const hkSimdFloat32 w = (q0Real * q1Real) - q0.getImag().dot<3>(q1.getImag());
    out.m_vec.setXYZ_W(vec, w);
}

static __forceinline void qsMul(hkQsTransformf& out, const hkQsTransformf& aTb, const hkQsTransformf& bTc) {
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(aTb.m_rotation, bTc.m_translation);
    out.m_translation.setAdd(aTb.m_translation, extraTrans);
    quatMul(out.m_rotation, aTb.m_rotation, bTc.m_rotation);
    out.m_scale.setMul(aTb.m_scale, bTc.m_scale);
}

// src: PC_PDB_2019 0x1419ffff0
int hkbLuaBase::hkQsTransform_setMul(hkbInternal::lua_State* L) {
    checkNumArgs(L, 3, "hkQsTransform:setMul");
    const hkQsTransformf& b = hkQsTransform_check(L, 3);
    const hkQsTransformf& a = hkQsTransform_check(L, 2);
    qsMul(hkQsTransform_check(L, 1), a, b);
    return 0;
}
}   // namespace f4m_1419ffff0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141a00140
// hkbLuaBase::hkQsTransform_setMulInverseMul   hkbluaqstransform.cxx:23
namespace f4m_141a00150 {
namespace hkbInternal {
struct lua_State;
}

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_setMulInverseMul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a00150
int hkbLuaBase::hkQsTransform_setMulInverseMul(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 3, "hkQsTransform:setMulInverseMul");
    const hkQsTransformf& right = hkQsTransform_check(L, 3);
    const hkQsTransformf& left = hkQsTransform_check(L, 2);
    hkQsTransform_check(L, 1).setMulInverseMul(left, right);
    return 0;
}
}   // namespace f4m_141a00150

// @f4 0x141a00330
// hkbLuaBase::hkQsTransform_setMulMulInverse   hkbluaqstransform.cxx:24
namespace f4m_141a00340 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hkQsTransform_setMulMulInverse@hkbLuaBase@@CAHPEAUlua_State@hkbInternal@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
class hkbLuaBase;
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
class hkbLuaBase
{
public:
private:
	static int hkQsTransform_setMulMulInverse(hkbInternal::lua_State * L);
	static void checkNumArgs(hkbInternal::lua_State * L, int numArgsExpected, char const * name);
	static hkQsTransformf & hkQsTransform_check(hkbInternal::lua_State * L, int i);
public:
};
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
// Lua binding: a:setMulMulInverse(b, c).
int hkbLuaBase::hkQsTransform_setMulMulInverse(hkbInternal::lua_State * L)
{
    checkNumArgs(L, 3, "hkQsTransform:setMulMulInverse");
    hkQsTransform_check(L, 1).setMulMulInverse(hkQsTransform_check(L, 2), hkQsTransform_check(L, 3));
    return 0;
}
}   // namespace f4m_141a00340

// @f4 0x141a00510
// hkbLuaBase::hkQsTransform_setMulEq   hkbluaqstransform.cxx:25
#pragma push_macro("g_vectorfConstants")
namespace f4m_141a00520 {
#define g_vectorfConstants g_vectorfConstants_f

namespace hkbInternal
{
    struct lua_State;
}

void hkbLuaBase_checkNumArgs(hkbInternal::lua_State*, int, const char*);
hkQsTransformf* hkbLuaBase_hkQsTransform_check(hkbInternal::lua_State*, int);

class hkbLuaBase
{
public:
    static int hkQsTransform_setMulEq(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a00520
int hkbLuaBase::hkQsTransform_setMulEq(hkbInternal::lua_State* L)
{
    hkbLuaBase_checkNumArgs(L, 2, "hkQsTransform:setMulEq");
    hkQsTransformf* src = hkbLuaBase_hkQsTransform_check(L, 2);
    hkQsTransformf* dst = hkbLuaBase_hkQsTransform_check(L, 1);
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(dst->m_rotation, src->m_translation);
    dst->m_translation.add(extraTrans);
    dst->m_rotation.setMul(dst->m_rotation, src->m_rotation);
    dst->m_scale.mul(src->m_scale);
    return 0;
}
}   // namespace f4m_141a00520
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141a00660
// hkbLuaBase::hkQsTransform_isOk   hkbluaqstransform.cxx:26
namespace f4m_141a00670 {
extern const float DAT_142c4b194;   // epsilon
class hkQsTransformf { public: bool isOk(float epsilon) const; };
namespace hkbInternal { struct lua_State; }
class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static void bool_push(hkbInternal::lua_State* L, bool b);
    static int hkQsTransform_isOk(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a00670
int hkbLuaBase::hkQsTransform_isOk(hkbInternal::lua_State* L) {
    checkNumArgs(L, 1, "hkQsTransform:isOk");
    bool_push(L, hkQsTransform_check(L, 1).isOk(DAT_142c4b194));
    return 1;
}
}   // namespace f4m_141a00670

// @f4 0x141a006c0
// hkbLuaBase::hkQsTransform_isApproximatelyEqual   hkbluaqstransform.cxx:27
namespace f4m_141a006d0 {
void* hkbLuaBase_checkNumArgs(void*,uint32_t,const char*);
float hkbLuaBase_hkReal_check(void* self, int count);
void* hkbLuaBase_hkQsTransform_check(void*,uint32_t);
bool hkQsTransformf_isApproximatelyEqual(void* a, void* b, float tolerance);
void hkbLuaBase_bool_push(void* self, bool value);

int hkbLuaBase_hkQsTransform_isApproximatelyEqual(void* self)
{
    hkbLuaBase_checkNumArgs(self, 3, "hkQsTransform:isApproximatelyEqual");
    float tolerance = hkbLuaBase_hkReal_check(self, 3);
    void* b = hkbLuaBase_hkQsTransform_check(self, 2);
    void* a = hkbLuaBase_hkQsTransform_check(self, 1);
    bool equal = hkQsTransformf_isApproximatelyEqual(a, b, tolerance);
    hkbLuaBase_bool_push(self, equal);
    return 1;
}
}   // namespace f4m_141a006d0

// @f4 0x141a00750
// hkbLuaBase::hkQsTransform_setZero   hkbluaqstransform.cxx:28
namespace f4m_141a00760 {
extern const char DAT_142df2e68[];

struct Transform_141a00760 {
    __m128 unk00; 
    __m128 unk10; 
    __m128 unk20; 
};

void* hkbLuaBase_checkNumArgs(void* self, uint32_t type, const char* name);
void* hkbLuaBase_hkQsTransform_check(void* self, uint32_t type);

int hkbLuaBase_hkQsTransform_setZero(void* self)
{
    hkbLuaBase_checkNumArgs(self, 1, DAT_142df2e68);
    Transform_141a00760* transform = (Transform_141a00760*)hkbLuaBase_hkQsTransform_check(self, 1);
    __m128 zero = _mm_setzero_ps();
    transform->unk00 = zero;
    transform->unk10 = zero;
    transform->unk20 = zero;
    return 0;
}
}   // namespace f4m_141a00760

// @f4 0x141a007a0
// hkbLuaBase::hkQsTransform_blendAddMul   hkbluaqstransform.cxx:29
namespace f4m_141a007b0 {
namespace hkbInternal
{
struct lua_State;
}

float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_blendAddMul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a007b0
int hkbLuaBase::hkQsTransform_blendAddMul(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 3, "hkQsTransform:blendAddMul");
    const hkSimdFloat32 weight(hkbLuaBase_hkReal_check(L, 3));
    const hkQsTransformf& source = hkQsTransform_check(L, 2);
    hkQsTransformf& destination = hkQsTransform_check(L, 1);
    destination.m_translation.addMul(weight, source.m_translation);
    destination.m_scale.addMul(weight, source.m_scale);

    hkVector4f& orientation = destination.m_rotation.m_vec;
    const hkVector4f& sourceOrientation = source.m_rotation.m_vec;
    const hkVector4fComparison opposite = sourceOrientation.dot<4>(orientation).lessZero();
    hkVector4f alignedOrientation;
    alignedOrientation.setFlipSign(sourceOrientation, opposite);
    orientation.addMul(weight, alignedOrientation);
    return 0;
}
}   // namespace f4m_141a007b0

// @f4 0x141a00870
// hkbLuaBase::hkQsTransform_blendNormalize   hkbluaqstransform.cxx:30
namespace f4m_141a00880 {
// src: PC_PDB_2019 0x141a00880 (function name, parameter name)
// src: PDB 1.10.155 (the class hkbLuaBase, its static members and the Lua state type); the behavior library is not
// in the Havok 2014.1.0 SDK we hold; hkQsTransformf::blendNormalize is the SDK's (the shared prelude)

namespace hkbInternal
{
    // src: PDB 1.10.155 (the Lua state, used only through a pointer here)
    struct lua_State;
}

// hkbLuaBase::hkReal_check (src: PDB 1.10.155): the number argument at a stack index
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

// src: PDB 1.10.155 (class, static members checkNumArgs, hkQsTransform_check, hkQsTransform_blendNormalize)
class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* functionName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_blendNormalize(hkbInternal::lua_State* L);
};

// the script binding of hkQsTransform:blendNormalize(totalWeight): the blended transform is normalized in place
int hkbLuaBase::hkQsTransform_blendNormalize(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkQsTransform:blendNormalize");
    hkQsTransform_check(L, 1).blendNormalize(hkbLuaBase_hkReal_check(L, 2));
    return 0;
}
}   // namespace f4m_141a00880

// @f4 0x141a00a10
// hkbLuaBase::hkQsTransform_fastRenormalize   hkbluaqstransform.cxx:31
namespace f4m_141a00a20 {
// src: PC_PDB_2019 0x141a00a20 (function name, parameter name)
// src: PDB 1.10.155 (the class hkbLuaBase, its static members and the Lua state type); the behavior library is not
// in the Havok 2014.1.0 SDK we hold; hkQsTransformf::fastRenormalize is the SDK's (the shared prelude)

namespace hkbInternal
{
    // src: PDB 1.10.155 (the Lua state, used only through a pointer here)
    struct lua_State;
}

// hkbLuaBase::hkReal_check (src: PDB 1.10.155): the number argument at a stack index
float hkbLuaBase_hkReal_check(hkbInternal::lua_State* L, int index);

// src: PDB 1.10.155 (class, static members checkNumArgs, hkQsTransform_check, hkQsTransform_fastRenormalize)
class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* functionName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_fastRenormalize(hkbInternal::lua_State* L);
};

// the script binding of hkQsTransform:fastRenormalize(totalWeight): the transform is renormalized in place
int hkbLuaBase::hkQsTransform_fastRenormalize(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkQsTransform:fastRenormalize");
    hkQsTransform_check(L, 1).fastRenormalize(hkbLuaBase_hkReal_check(L, 2));
    return 0;
}
}   // namespace f4m_141a00a20

// @f4 0x141a00ad0
// hkbLuaBase::hkQsTransform_push   hkbluaqstransform.cxx:56
namespace f4m_141a00ae0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

namespace hkbInternal
{
    struct lua_State;
    void* lua_newuserdata(lua_State* L, size_t size);
    void luaL_getmetatable(lua_State* L, const char* name);
    int lua_setmetatable(lua_State* L, int objindex);
}

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQsTransformf
{
public:
    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    hkVector4f m_translation;           // 0x00
    hkVector4f m_rotation;              // 0x10
    hkVector4f m_scale;                 // 0x20
};

class hkbLuaBase
{
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& a);
};

// src: PC_PDB_2019 0x141a00ae0
hkQsTransformf& hkbLuaBase::hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& a)
{
    hkQsTransformf** userdata = (hkQsTransformf**)hkbInternal::lua_newuserdata(L, sizeof(hkQsTransformf*));
    hkQsTransformf* transform = new hkQsTransformf(a);
    *userdata = transform;
    hkbInternal::luaL_getmetatable(L, "Havok.hkQsTransform");
    hkbInternal::lua_setmetatable(L, -2);
    return **userdata;
}
}   // namespace f4m_141a00ae0

// @f4 0x141a00f50
// hkbLuaBase::hkQsTransform_check   hkbluaqstransform.cxx:182
namespace f4m_141a00f60 {
extern const char DAT_142df2ee0[];
extern const char DAT_142df3020[];

void** hkbInternal_luaL_checkudata(void* object, int typeIndex, const char* typeName);
void hkbInternal_luaL_argcheck(void* object, uint32_t found, int typeIndex, const char* expectedName);

struct QsTransform_1419fe5d0;
QsTransform_1419fe5d0* hkbLuaBase_hkQsTransform_check(void* object, int typeIndex)
{
    void** slot = hkbInternal_luaL_checkudata(object, typeIndex, DAT_142df2ee0);
    hkbInternal_luaL_argcheck(object, slot != 0, typeIndex, DAT_142df3020);
    return *reinterpret_cast<QsTransform_1419fe5d0**>(slot);
}
}   // namespace f4m_141a00f60

// @f4 0x141a00fb0
// hkbLuaBase::hkQsTransform_isType   hkbluaqstransform.cxx:190
namespace f4m_141a00fc0 {
void hkbLuaBase_isUserData(void*, void*, const char*);

void hkbLuaBase_hkQsTransform_isType(void* apArg1, void* apArg2)
{
    hkbLuaBase_isUserData(apArg1, apArg2, "Havok.hkQsTransform");
}
}   // namespace f4m_141a00fc0

// @f4 0x141a00fd0
// hkbLuaBase::hkQsTransform___gc   hkbluaqstransform.cxx:195
namespace f4m_141a00fe0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkbLuaBase_hkQsTransform_check(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkQsTransform_gc(uint64_t argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = hkbLuaBase_hkQsTransform_check((uint64_t)(argument1), (uint64_t)(1));
  if (value1 != 0) {
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x30));
  }
  return 0;
}
}   // namespace f4m_141a00fe0

// @f4 0x141a01020
// hkbLuaBase::hkQsTransform___tostring   hkbluaqstransform.cxx:202
namespace f4m_141a01030 {
namespace hkbInternal
{
    struct lua_State;
    const char* lua_pushfstring(lua_State* L, const char* fmt, ...);
}

// src: Havok SDK (hkVector4f holds one __m128; operator() reads a component)
class hkVector4f
{
public:
    float operator()(int i) const { return m_quad.m128_f32[i]; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkbLuaBase
{
private:
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform___tostring(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a01030
int hkbLuaBase::hkQsTransform___tostring(hkbInternal::lua_State* L)
{
    const hkQsTransformf& t = hkQsTransform_check(L, 1);
    hkbInternal::lua_pushfstring(L, "Translation: %f %f %f  Rotation: %f %f %f %f  Scale: %f %f %f",
        t.m_translation(0), t.m_translation(1), t.m_translation(2),
        t.m_rotation.m_vec(0), t.m_rotation.m_vec(1), t.m_rotation.m_vec(2), t.m_rotation.m_vec(3),
        t.m_scale(0), t.m_scale(1), t.m_scale(2));
    return 1;
}
}   // namespace f4m_141a01030

// @f4 0x141a01120
// hkbLuaBase::hkQsTransform_open   hkbluaqstransform.cxx:263
namespace f4m_141a01130 {
extern uint8_t hkQsTransform_lib_functions[];
extern uint8_t hkQsTransform_lib_members[];
extern void hkbInternal_luaL_newmetatable(uint64_t, uint64_t);
extern void hkbInternal_luaL_register(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_lua_pushstring(uint64_t, uint64_t);
extern void hkbInternal_lua_pushvalue(uint64_t, uint64_t);
extern void hkbInternal_lua_settable(uint64_t, uint64_t);

uint64_t hkbLuaBase_hkQsTransform_open(uint64_t argument1)
{
  hkbInternal_luaL_newmetatable((uint64_t)(argument1), (uint64_t)("Havok.hkQsTransform"));
  hkbInternal_lua_pushstring((uint64_t)(argument1), (uint64_t)("__index"));
  hkbInternal_lua_pushvalue((uint64_t)(argument1), (uint64_t)(0xfffffffe));
  hkbInternal_lua_settable((uint64_t)(argument1), (uint64_t)(0xfffffffd));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(hkQsTransform_lib_members));
  hkbInternal_luaL_register((uint64_t)(argument1), (uint64_t)("hkQsTransform"), (uint64_t)(hkQsTransform_lib_functions));
  return 1;
}
}   // namespace f4m_141a01130

// @f4 0x141a011a0
// hkbLuaBase::hkQsTransform___mul   hkbluaqstransform.cxx:214
namespace f4m_141a011b0 {
extern const char DAT_142df3080[];

namespace hkbInternal
{
    struct lua_State;
    int __cdecl luaL_error(lua_State* L, const char* fmt, ...);
}

class hkbLuaBase
{
private:
    static hkQsTransformf& __cdecl hkQsTransform_check(hkbInternal::lua_State* L, int idx);
    static bool __cdecl hkQsTransform_isType(hkbInternal::lua_State* L, int idx);
    static hkQsTransformf& __cdecl hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& val);
    static bool __cdecl hkVector4_isType(hkbInternal::lua_State* L, int idx);
    static hkVector4f& __cdecl hkVector4_check(hkbInternal::lua_State* L, int idx);
    static hkVector4f& __cdecl hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& val);
    static int __cdecl hkQsTransform___mul(hkbInternal::lua_State* L);
};

static inline void mulRotScale(hkQsTransformf& out, const hkQsTransformf& a, const hkQsTransformf* __restrict b)
{
    out.m_rotation.setMul(a.m_rotation, b->m_rotation);
    out.m_scale.setMul(a.m_scale, b->m_scale);
}

// src: PDB 1.10.155
int hkbLuaBase::hkQsTransform___mul(hkbInternal::lua_State* L)
{
    hkQsTransformf& u = hkQsTransform_check(L, 1);
    if (hkQsTransform_isType(L, 2))
    {
        hkQsTransformf tmp;
        const hkQsTransformf* __restrict b = &hkQsTransform_check(L, 2);
        hkVector4f extraTrans;
        extraTrans._setRotatedDir(u.m_rotation, b->m_translation);
        tmp.m_translation.setAdd(u.m_translation, extraTrans);
        mulRotScale(tmp, u, b);
        hkQsTransform_push(L, tmp);
    }
    else if (hkVector4_isType(L, 2))
    {
        hkVector4f v = hkVector4_check(L, 2);
        hkVector4f tmp;
        tmp.setTransformedPos(u, v);
        hkVector4_push(L, tmp);
    }
    else
    {
        hkbInternal::luaL_error(L, DAT_142df3080);
    }
    return 1;
}
}   // namespace f4m_141a011b0

// @f4 0x141a01350
// hkbLuaBase::hkQsTransform___div   hkbluaqstransform.cxx:239
namespace f4m_141a01360 {
// src: PC_PDB_2019 0x141a01360

namespace hkbInternal
{
	struct lua_State;
}

class hkbLuaBase
{
private:
	static hkQsTransformf& __cdecl hkQsTransform_check(hkbInternal::lua_State* L, int idx);
	static hkQsTransformf& __cdecl hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& val);
	static int __cdecl hkQsTransform___div(hkbInternal::lua_State* L);
};

static inline void mulRotScale(hkQsTransformf& out, const hkQsTransformf* __restrict a, const hkQuaternionf& invRot, const hkVector4f& invScale)
{
	out.m_rotation.setMul(a->m_rotation, invRot);
	out.m_scale.setMul(a->m_scale, invScale);
}

int hkbLuaBase::hkQsTransform___div(hkbInternal::lua_State* L)
{
	const hkQsTransformf* __restrict b = &hkQsTransform_check(L, 2);
	const hkQsTransformf* __restrict a = &hkQsTransform_check(L, 1);
	hkQsTransformf tmp;
	tmp.m_translation.setRotatedInverseDir(b->m_rotation, b->m_translation);
	hkVector4f invTrans;
	invTrans.setNeg<4>(tmp.m_translation);
	hkQuaternionf invRot;
	invRot.setInverse(b->m_rotation);
	hkVector4f invScale;
	invScale.setReciprocal(b->m_scale);
	invScale.zeroComponent<3>();
	hkVector4f extraTrans;
	extraTrans._setRotatedDir(a->m_rotation, invTrans);
	tmp.m_translation.setAdd(a->m_translation, extraTrans);
	mulRotScale(tmp, a, invRot, invScale);
	hkQsTransform_push(L, tmp);
	return 1;
}
}   // namespace f4m_141a01360

// @f4 0x141a01600
// hkbLuaBase::hkDebugDisplay_showPoint   hkbdebugdisplay.cxx:25
namespace f4m_141a01610 {
// hkbLuaBase_hkDebugDisplay_showPoint: 306 bytes.
// Real name (PC_PDB_2019): hkbLuaBase::hkDebugDisplay_showPoint
// Declaration: static int hkbLuaBase::hkDebugDisplay_showPoint(hkbInternal::lua_State* L)
// Decorated: ?hkDebugDisplay_showPoint@hkbLuaBase@@CAHPEAUlua_State@hkbInternal@@@Z
// Locals: pos
// Original source file: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp
// Tag it: // src: PC_PDB_2019 0x141a01610   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141a01610` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace hkbInternal
{
    struct lua_State;

    int lua_gettop(lua_State* L);
    float luaL_checknumber(lua_State* L, int narg);
    int luaL_error(lua_State* L, const char* fmt, ...);
}

using hkbInternal::lua_State;

class hkVector4f;

class hkDebugDisplay
{
public:
    void displayStar(const hkVector4f& position, float scale, unsigned int color, int id, int tag);
};

class hkbLuaBase
{
public:
    static int hkDebugDisplay_showPoint(lua_State* L);

private:
    static hkVector4f& hkVector4_check(lua_State* L, int narg);
};

extern const unsigned int hkColor_BLACK;     // default point color
extern const float DAT_142c49180;            // star size
extern hkDebugDisplay* hkSingleton_s_instance;        // hkDebugDisplay singleton
extern int hkDebugDisplayProcess_m_tag;                    // debug display tag

// src: PC_PDB_2019 0x141a01610
int hkbLuaBase::hkDebugDisplay_showPoint(lua_State* L)
{
    unsigned int color = hkColor_BLACK;
    __m128 point;

    switch (hkbInternal::lua_gettop(L)) {
    case 2:
        color = (unsigned int)hkbInternal::luaL_checknumber(L, 2);
    case 1:
        point = reinterpret_cast<const __m128&>(hkVector4_check(L, 1));
        break;
    case 4:
        color = (unsigned int)hkbInternal::luaL_checknumber(L, 4);
    case 3:
        {
            float x = hkbInternal::luaL_checknumber(L, 1);
            float y = hkbInternal::luaL_checknumber(L, 2);
            float z = hkbInternal::luaL_checknumber(L, 3);
            point = _mm_setr_ps(x, y, z, 0.0f);
        }
        break;
    default:
        hkbInternal::luaL_error(L, "Error: %s expected %s arguments, found %d.", "hkDebugDisplay.showPoint", "1, 2, 3 or 4", hkbInternal::lua_gettop(L));
        break;
    }

    hkSingleton_s_instance->displayStar(reinterpret_cast<const hkVector4f&>(point), DAT_142c49180, color | 0xff000000, 0, hkDebugDisplayProcess_m_tag);
    return 1;
}
}   // namespace f4m_141a01610

// @f4 0x141a01740
// hkbLuaBase::hkDebugDisplay_showLine   hkbdebugdisplay.cxx:68
namespace f4m_141a01750 {
extern "C" int hkbInternal_lua_gettop(void* L);
extern "C" float hkbInternal_luaL_checknumber(void* L, int idx);
extern "C" int hkbInternal_luaL_error(void* L, const char* fmt, const char* a, const char* b, int n);
extern "C" hkVector4f* hkbLuaBase_hkVector4_check(void* L, int idx);
extern "C" void hkDebugDisplay_displayLine(void* self, const hkVector4f* a, const hkVector4f* b, unsigned int color, int p5, int p6);

extern "C" int hkColor_BLACK;
extern "C" int hkDebugDisplayProcess_m_tag;
extern "C" void* hkSingleton_s_instance;
extern "C" const char DAT_142df3410[];
extern "C" const char DAT_142df3420[];
extern "C" const char DAT_142df1db8[];

// src: PC_PDB_2019 0x141a01750
int hkbLuaBase_hkDebugDisplay_showLine(void* L)
{
    int color = hkColor_BLACK;
    hkVector4f start;
    hkVector4f end;
    int argc = hkbInternal_lua_gettop(L);
    switch (argc)
    {
    case 2:
        start = *hkbLuaBase_hkVector4_check(L, 1);
        end = *hkbLuaBase_hkVector4_check(L, 2);
        break;
    case 3:
        color = (int)(int64_t)hkbInternal_luaL_checknumber(L, 3);
        start = *hkbLuaBase_hkVector4_check(L, 1);
        end = *hkbLuaBase_hkVector4_check(L, 2);
        break;
    case 7:
        color = (int)(int64_t)hkbInternal_luaL_checknumber(L, 7);
    case 6:
    {
        float f1 = hkbInternal_luaL_checknumber(L, 1);
        float f2 = hkbInternal_luaL_checknumber(L, 2);
        float f3 = hkbInternal_luaL_checknumber(L, 3);
        start = hkVector4f(f1, f2, f3, 0.0f);
        float f4 = hkbInternal_luaL_checknumber(L, 4);
        float f5 = hkbInternal_luaL_checknumber(L, 5);
        float f6 = hkbInternal_luaL_checknumber(L, 6);
        end = hkVector4f(f4, f5, f6, 0.0f);
        break;
    }
    default:
    {
        int n = hkbInternal_lua_gettop(L);
        hkbInternal_luaL_error(L, DAT_142df1db8, DAT_142df3420, DAT_142df3410, n);
        break;
    }
    }

    unsigned int c = (unsigned int)(color | 0xff000000);
    int v = hkDebugDisplayProcess_m_tag;
    hkDebugDisplay_displayLine(hkSingleton_s_instance, &start, &end, c, 0, v);
    return 1;
}
}   // namespace f4m_141a01750

// @f4 0x141a01bf0
// hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>   hkbbehaviorgraph.inl:74
namespace f4m_141a01c00 {
// hkbBehaviorGraph_setVariableValueQuad: 72 bytes.
// Real name (PC_PDB_2019): hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>
// Declaration: void hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>(int externalVariableIndex, hkQuaternionf const& value)
// Decorated: ??$setVariableValueQuad@VhkQuaternionf@@@hkbBehaviorGraph@@QEAAXHAEBVhkQuaternionf@@@Z
// Original source file: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp
// Tag it: // src: PC_PDB_2019 0x141a01c00   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141a01c00` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`



class hkSymbolIdMapBase
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_indexMapping;                // 0x10
    char pad18[8];
    hkVector4f* m_quadVariableValues;   // 0x20
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueQuad(int externalVariableIndex, const T& value);

    char pad88[0x100 - 0x88];
    hkSymbolIdMapBase* m_variableIdMap;         // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

template <>
// src: PC_PDB_2019 0x141a01c00
void hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>(int externalVariableIndex, const hkQuaternionf& value)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    int index = m_variableValueSet->m_indexMapping[internalIndex];
    m_variableValueSet->m_quadVariableValues[index].m_quad = value.m_vec.m_quad;
}
}   // namespace f4m_141a01c00

// @f4 0x141a01c40
// hkbBehaviorGraph::setVariableValueQuad<hkVector4f>   hkbbehaviorgraph.inl:74
namespace f4m_141a01c50 {
class hkbBehaviorGraphData;
class hkbGeneratorSyncInfo;
class hkbVariableBindingSet;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;
};

class hkbVariableValue
{
public:
    int m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

// Member names and extents follow the executable's class reflection.
class hkbBehaviorGraph : public hkbGenerator
{
public:
    template<class Quad>
    void setVariableValueQuad(int externalId, const Quad& value);

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

static_assert(sizeof(hkbVariableValueSet) == 0x40, "Variable value set size");
static_assert(offsetof(hkbVariableValueSet, m_quadVariableValues) == 0x20, "Quad variable array");
static_assert(offsetof(hkbBehaviorGraph, m_variableIdMap) == 0x100, "Variable ID map");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");

// src: PC_PDB_2019 0x141a01c50
template<>
void hkbBehaviorGraph::setVariableValueQuad<hkVector4f>(int externalId, const hkVector4f& value)
{
    const int internalId = m_variableIdMap->getInternal(externalId);
    const int quadIndex = m_variableValueSet->m_wordVariableValues[internalId].m_value;
    m_variableValueSet->m_quadVariableValues[quadIndex] = value;
}
}   // namespace f4m_141a01c50

// @f4 0x141a01c90
// hkbBehaviorGraph::setVariableValueWord<signed char>   hkbbehaviorgraph.inl:53
namespace f4m_141a01ca0 {
class hkbSymbolIdMap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

struct hkbVariableInfo
{
    signed char m_min;      // 0x00
    char m_pad[3];
    signed char m_max;      // 0x04
    char m_pad2[3];
};

struct hkbBehaviorGraphData
{
    char pad00[0x50];
    hkbVariableInfo* m_variableInfos;   // 0x50
    int m_numVariableInfos;             // 0x58
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_wordVariableValues;          // 0x10
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueWord(int externalVariableIndex, T value, bool clamp);

    char pad88[0xc8 - 0x88];
    hkbBehaviorGraphData* m_data;               // 0xc8
    char padd0[0x100 - 0xd0];
    hkbSymbolIdMap* m_variableIdMap;            // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

// src: PC_PDB_2019 0x141a01ca0
template <>
void hkbBehaviorGraph::setVariableValueWord<signed char>(int externalVariableIndex, signed char value, bool clamp)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    if (clamp && m_data->m_numVariableInfos != 0)
    {
        const hkbVariableInfo& info = m_data->m_variableInfos[internalIndex];
        const signed char minValue = info.m_min;
        const signed char maxValue = info.m_max;
        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }
    if (internalIndex != -1)
        m_variableValueSet->m_wordVariableValues[internalIndex] = value;
}
}   // namespace f4m_141a01ca0

// @f4 0x141a01d20
// hkbBehaviorGraph::setVariableValueWord<short>   hkbbehaviorgraph.inl:53
namespace f4m_141a01d30 {
class hkbSymbolIdMap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

struct hkbVariableInfo
{
    short m_min;            // 0x00
    short m_pad;
    short m_max;            // 0x04
    short m_pad2;
};

struct hkbBehaviorGraphData
{
    char pad00[0x50];
    hkbVariableInfo* m_variableInfos;   // 0x50
    int m_numVariableInfos;             // 0x58
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_wordVariableValues;          // 0x10
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueWord(int externalVariableIndex, T value, bool clamp);

    char pad88[0xc8 - 0x88];
    hkbBehaviorGraphData* m_data;               // 0xc8
    char padd0[0x100 - 0xd0];
    hkbSymbolIdMap* m_variableIdMap;            // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

// src: PC_PDB_2019 0x141a01d30
template <>
void hkbBehaviorGraph::setVariableValueWord<short>(int externalVariableIndex, short value, bool clamp)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    if (clamp && m_data->m_numVariableInfos != 0)
    {
        const hkbVariableInfo& info = m_data->m_variableInfos[internalIndex];
        const short minValue = info.m_min;
        const short maxValue = info.m_max;
        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }
    if (internalIndex != -1)
        m_variableValueSet->m_wordVariableValues[internalIndex] = value;
}
}   // namespace f4m_141a01d30

// @f4 0x141a01db0
// hkbBehaviorGraph::setVariableValueWord<int>   hkbbehaviorgraph.inl:53
namespace f4m_141a01dc0 {
struct hkbSymbolIdMap {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual int getInternal(int external) const;
};
struct hkbVariableBounds { int m_min; int m_max; };
struct hkbBehaviorGraphData {
	char pad[0x50];
	hkbVariableBounds* m_bounds;
	int m_boundsSize;
};
struct hkbVariableValueSet {
	char pad[0x10];
	int* m_words;
};
struct hkbBehaviorGraph {
	char pad0[0xc8];
	hkbBehaviorGraphData* m_data;
	char pad1[0x100 - 0xd0];
	hkbSymbolIdMap* m_variableIdMap;
	char pad2[0x110 - 0x108];
	hkbVariableValueSet* m_variableValueSet;
	template <typename T> void setVariableValueWord(int externalVariableIndex, T value, bool clamp);
};

// src: PC_PDB_2019 0x141a01dc0
template <>
void hkbBehaviorGraph::setVariableValueWord<int>(int externalVariableIndex, int value, bool clamp)
{
	int internalVariableIndex = m_variableIdMap->getInternal(externalVariableIndex);
	if (clamp && m_data->m_boundsSize != 0) {
		const hkbVariableBounds& bounds = m_data->m_bounds[internalVariableIndex];
		value = hkMath::clamp(value, bounds.m_min, bounds.m_max);
	}
	if (internalVariableIndex != -1) {
		m_variableValueSet->m_words[internalVariableIndex] = value;
	}
}
}   // namespace f4m_141a01dc0

// @f4 0x141a01e30
// hkbBehaviorGraph::setVariableValueWord<float>   hkbbehaviorgraph.inl:53
namespace f4m_141a01e40 {
struct hkbSymbolIdMap {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual int getInternal(int external) const;
};
struct hkbVariableValue {
	int m_value;
	template <typename T> T get() const { union { int i; T t; } u; u.i = m_value; return u.t; }
};
struct hkbVariableBounds { hkbVariableValue m_min; hkbVariableValue m_max; };
struct hkbBehaviorGraphData {
	char pad[0x50];
	hkbVariableBounds* m_bounds;
	int m_boundsSize;
};
struct hkbVariableValueSet {
	char pad[0x10];
	int* m_words;
	template <typename T> void setWord(int i, T v) { union { T t; int w; } u; u.t = v; m_words[i] = u.w; }
};
struct hkbBehaviorGraph {
	char pad0[0xc8];
	hkbBehaviorGraphData* m_data;
	char pad1[0x100 - 0xd0];
	hkbSymbolIdMap* m_variableIdMap;
	char pad2[0x110 - 0x108];
	hkbVariableValueSet* m_variableValueSet;
	template <typename T> void setVariableValueWord(int externalVariableIndex, T value, bool clamp);
};

// src: PC_PDB_2019 0x141a01e40
template <>
void hkbBehaviorGraph::setVariableValueWord<float>(int externalVariableIndex, float value, bool clamp)
{
	int internalVariableIndex = m_variableIdMap->getInternal(externalVariableIndex);
	if (clamp && m_data->m_boundsSize != 0) {
		const hkbVariableBounds& bounds = m_data->m_bounds[internalVariableIndex];
		value = hkMath::clamp(value, bounds.m_min.get<float>(), bounds.m_max.get<float>());
	}
	if (internalVariableIndex != -1) {
		m_variableValueSet->setWord<float>(internalVariableIndex, value);
	}
}
}   // namespace f4m_141a01e40

// @f4 0x141a01ee0
// hkbBehaviorGraph::setVariableValueWord<bool>   hkbbehaviorgraph.inl:53
namespace f4m_141a01ef0 {
class hkbGenerator
{
public:
    virtual ~hkbGenerator();
};

class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual int getInternal(int externalId) const;
};

struct hkVariableBounds
{
    int m_min;
    int m_max;
};

struct hkVariableBoundsArray
{
    hkVariableBounds* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBehaviorGraphData
{
public:
    char pad00[0x50];
    hkVariableBoundsArray m_variableBounds;
};

struct hkWordVariableValues
{
    char pad00[0x10];
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableValueSet
{
public:
    hkWordVariableValues m_wordVariableValues;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    char pad08[0xC0];
    hkbBehaviorGraphData* m_data;
    char padD0[0x30];
    hkbSymbolIdMap* m_variableIdMap;
    char pad108[0x8];
    hkbVariableValueSet* m_variableValueSet;
};

// src: PC_PDB_2019 0x141a01ef0
void hkbBehaviorGraph_setVariableValueWord(hkbBehaviorGraph* obj, int externalVariableIndex, bool value, bool clamp)
{
    int internalVariableIndex = obj->m_variableIdMap->getInternal(externalVariableIndex);

    if (clamp && obj->m_data->m_variableBounds.m_size != 0)
    {
        hkVariableBounds* bounds = &obj->m_data->m_variableBounds.m_data[internalVariableIndex];
        bool maxValue = bounds->m_max != 0;
        bool minValue = bounds->m_min != 0;

        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }

    if (internalVariableIndex != -1)
        obj->m_variableValueSet->m_wordVariableValues.m_data[internalVariableIndex] = value;
}
}   // namespace f4m_141a01ef0

// @f4 0x141a020f0
// hkQsTransformf::operator new   hkqstransformf.h:30
namespace f4m_141a02100 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkQsTransformf_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141a02100

// @f4 0x141a02120
// hkQuaternionf::operator new   hkquaternionf.h:55
namespace f4m_141a02130 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkQuaternionf_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141a02130

// @f4 0x141a02150
// hkVector4f::operator new   hkvector4f.h:103
namespace f4m_141a02160 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkVector4f_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141a02160

// @f4 0x141a02180
// hkbLineDockingTarget::operator new   hkblinedockingtarget.h:20
namespace f4m_141a02190 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbLineDockingTarget_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a02190

// @f4 0x141a021b0
// hkbPlaneDockingTarget::operator new   hkbplanedockingtarget.h:19
namespace f4m_141a021c0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbPlaneDockingTarget_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a021c0

// @f4 0x141a021e0
// hkQsTransformf::operator delete   hkqstransformf.h:30
namespace f4m_141a021f0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkQsTransformf_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141a021f0

// @f4 0x141a02220
// hkQuaternionf::operator delete   hkquaternionf.h:55
namespace f4m_141a02230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkQuaternionf_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a02230

// @f4 0x141a02260
// hkVector4f::operator delete   hkvector4f.h:103
namespace f4m_141a02270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkVector4f_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a02270

// @f4 0x141a022a0
// hkRefPtr<hkbDockingTarget>::operator=   hkrefptr.inl:109
namespace f4m_141a022b0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141a022b0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141a022b0
template <>
void hkRefPtr<Obj_141a022b0>::operator=(Obj_141a022b0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141a022b0
