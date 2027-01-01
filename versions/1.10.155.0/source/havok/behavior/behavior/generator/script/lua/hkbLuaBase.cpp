#include <xmmintrin.h>
#include "havok/behavior/behavior/generator/script/lua/hkbluabase.h"
#include "havok/behavior/behavior/generator/script/lua/hkbluauser.h"
#include "havok/behavior/utilities/utils/hkbbehaviorqueryutils.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/script/vm/lauxlib.h"
#include "havok/script/vm/lua.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"
#include "havok/source/behavior/behavior/driver/docking/hkbdockingdriver.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/physics/interface/hkbspatialqueryinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkbInternal { int luaL_checkinteger(lua_State *, int); }
namespace hkbInternal { void lua_close(lua_State *); }
namespace hkbInternal { void luaL_openlibs(lua_State *); }
namespace hkbInternal { void luaL_unref(lua_State *, int, int); }
namespace hkbInternal { void lua_pushstring(lua_State *, const char *); }
namespace hkbInternal { void hks_pushnamedcclosure(lua_State *, int (*)(lua_State *), int, const char *, int); }
namespace hkbInternal { void lua_setfield(lua_State *, int, const char *); }
namespace hkbInternal { int lua_gc(lua_State *, int, int); }
namespace hkbInternal { void lua_pushinteger(lua_State *, int); }
namespace hkbInternal { void lua_pushboolean(lua_State *, int); }
namespace hkbInternal { const char *luaL_checklstring(lua_State *, int, unsigned __int64 *); }
namespace hkbInternal { void lua_pushnumber(lua_State *, float); }
namespace hkbInternal { int lua_gettop(lua_State *); }
namespace hkbInternal { int luaL_error(lua_State *, const char *, ...); }
namespace hkbInternal { void *lua_touserdata(lua_State *, int); }
namespace hkbInternal { int lua_getmetatable(lua_State *, int); }
namespace hkbInternal { void lua_getfield(lua_State *, int, const char *); }
namespace hkbInternal { int lua_rawequal(lua_State *, int, int); }
namespace hkbInternal { void lua_pop(lua_State *, int); }
namespace hkbInternal { void lua_getglobal(lua_State *, const char *); }
namespace hkbInternal { int lua_isnil(lua_State *, int); }
namespace hkbInternal { const void *lua_topointer(lua_State *, int); }
namespace hkbInternal { int lua_toboolean(lua_State *, int); }
namespace hkbInternal { float luaL_checknumber(lua_State *, int); }
namespace hkbInternal { int lua_isnumber(lua_State *, int); }
namespace hkbInternal { const char *lua_pushfstring(lua_State *, const char *, ...); }
namespace hkbInternal { int luaL_newmetatable(lua_State *, const char *); }
extern const hkbInternal::luaL_Reg hkVector4_lib_members[72];
namespace hkbInternal { void luaL_register(lua_State *, const char *, const luaL_Reg *); }
extern const hkbInternal::luaL_Reg hkVector4_lib_functions[2];
namespace hkbInternal { void lua_pushvalue(lua_State *, int); }
namespace hkbInternal { void lua_settable(lua_State *, int); }
extern const hkbInternal::luaL_Reg hkQuaternion_lib_members[28];
extern const hkbInternal::luaL_Reg hkQuaternion_lib_functions[2];
extern const hkbInternal::luaL_Reg hkQsTransform_lib_members[26];
extern const hkbInternal::luaL_Reg hkQsTransform_lib_functions[2];
namespace hkbInternal { int lua_tointeger(lua_State *, int); }
namespace hkbInternal { void lua_replace(lua_State *, int); }
namespace hkbInternal { void lua_gettable(lua_State *, int); }

int hkbLuaBase::hkQsTransform_set(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 4, "hkQsTransform:set");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 4);
    hkQuaternionf &kHkQuaternion_check = hkQuaternion_check(apLua_State, 3);
    hkVector4f &kHkVector4_check2 = hkVector4_check(apLua_State, 2);
    hkQsTransformf &kHkQsTransform_check = hkQsTransform_check(apLua_State, 1);
    kHkQsTransform_check.m_translation = kHkVector4_check2;
    kHkQsTransform_check.m_rotation = kHkQuaternion_check;
    kHkQsTransform_check.m_scale = kHkVector4_check;
    return 0;
}

int hkbLuaBase::hkQuaternion_set(hkbInternal::lua_State *L) {
    checkNumArgs(L, 5, "hkQuaternion:set");
    hkQuaternion_check(L, 1).m_vec.set(hkReal_check(L, 2), hkReal_check(L, 3), hkReal_check(L, 4), hkReal_check(L, 5));
    return 0;
}

int hkbLuaBase::hkQsTransform_setIdentity(hkbInternal::lua_State *L) {
    checkNumArgs(L, 1, "hkQsTransform:setIdentity");
    hkQsTransformf &t = hkQsTransform_check(L, 1);
    t.setIdentity();
    return 0;
}

int hkbLuaBase::hkQsTransform_getTranslation(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 1, "hkQsTransform:getTranslation");
    hkVector4_push(apLua_State, hkQsTransform_check(apLua_State, 1).m_translation);
    return 1;
}

int hkbLuaBase::hkQsTransform_setTranslation(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 2, "hkQsTransform:setTranslation");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 2);
    hkQsTransform_check(apLua_State, 1).m_translation = kHkVector4_check;
    return 0;
}

int hkbLuaBase::hkQuaternion_normalize(hkbInternal::lua_State *state) {
    checkNumArgs(state, 1, "hkQuaternion:normalize");
    hkQuaternion_check(state, 1).normalize();
    return 0;
}

int hkbLuaBase::hkQsTransform_getScale(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 1, "hkQsTransform:getScale");
    hkVector4_push(apLua_State, hkQsTransform_check(apLua_State, 1).m_scale);
    return 1;
}

int hkbLuaBase::hkQsTransform_setScale(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 2, "hkQsTransform:setScale");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 2);
    hkQsTransform_check(apLua_State, 1).m_scale = kHkVector4_check;
    return 0;
}

int hkbLuaBase::hkQsTransform_getRotation(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 1, "hkQsTransform:getRotation");
    hkQuaternion_push(apLua_State, hkQsTransform_check(apLua_State, 1).m_rotation);
    return 1;
}

int hkbLuaBase::hkQuaternion_setMul(hkbInternal::lua_State *state) {
    checkNumArgs(state, 3, "hkQuaternion:setMul");
    hkQuaternionf &right = hkQuaternion_check(state, 3);
    hkQuaternionf &left = hkQuaternion_check(state, 2);
    hkQuaternionf &output = hkQuaternion_check(state, 1);
    output.setMul(left, right);
    return 0;
}

int hkbLuaBase::hkQsTransform_setRotation(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 2, "hkQsTransform:setRotation");
    hkQuaternionf &kHkQuaternion_check = hkQuaternion_check(apLua_State, 2);
    hkQsTransform_check(apLua_State, 1).m_rotation = kHkQuaternion_check;
    return 0;
}

int hkbLuaBase::hkQuaternion_mul(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "hkQuaternion:mul");
    hkQuaternionf &b = hkQuaternion_check(L, 2);
    hkQuaternionf &a = hkQuaternion_check(L, 1);
    a.setMul(a, b);
    return 0;
}

int hkbLuaBase::hkVector4_sub4(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "hkVector4:sub4");
    hkVector4_check(L, 1).sub(hkVector4_check(L, 2));
    return 0;
}

int hkbLuaBase::hkVector4_sub3clobberW(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "hkVector4:sub3clobberW");
    hkVector4_check(L, 1).sub(hkVector4_check(L, 2));
    return 0;
}

int hkbLuaBase::hkQsTransform_setInverse(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "hkQsTransform:setInverse");
    hkQsTransformf &source = hkQsTransform_check(L, 2);
    hkQsTransformf &destination = hkQsTransform_check(L, 1);
    destination.setInverse(source);
    return 0;
}

int hkbLuaBase::hkQuaternion_setAxisAngle(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 3, "hkQuaternion:setAxisAngle");
    float fHkReal_check = hkReal_check(apLua_State, 3);
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 2);
    hkQuaternion_check(apLua_State, 1).setAxisAngle(kHkVector4_check, fHkReal_check);
    return 0;
}

int hkbLuaBase::hkVector4_mul4(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "hkVector4:mul4");
    hkVector4_check(L, 1).mul(*reinterpret_cast<const hkSimdFloat32 *>(&hkVector4_check(L, 2)));
    return 0;
}

int hkbLuaBase::hkQsTransform_setMulInverseMul(hkbInternal::lua_State *L) {
    checkNumArgs(L, 3, "hkQsTransform:setMulInverseMul");
    hkQsTransformf &right = hkQsTransform_check(L, 3);
    hkQsTransformf &left = hkQsTransform_check(L, 2);
    hkQsTransform_check(L, 1).setMulInverseMul(left, right);
    return 0;
}

int hkbLuaBase::hkQuaternion_removeAxisComponent(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 2, "hkQuaternion:removeAxisComponent");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 2);
    hkQuaternion_check(apLua_State, 1).removeAxisComponent(kHkVector4_check);
    return 0;
}

int hkbLuaBase::hkQsTransform_setMulMulInverse(hkbInternal::lua_State *L) {
    checkNumArgs(L, 3, "hkQsTransform:setMulMulInverse");
    hkQsTransform_check(L, 1).setMulMulInverse(hkQsTransform_check(L, 2), hkQsTransform_check(L, 3));
    return 0;
}

int hkbLuaBase::hkQuaternion_setReal(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 2, "hkQuaternion:setReal");
    float fHkReal_check = hkReal_check(apLua_State, 2);
    hkQuaternion_check(apLua_State, 1).m_vec.m_quad.m128_f32[3] = fHkReal_check;
    return 0;
}

int hkbLuaBase::hkVector4_subMul4(hkbInternal::lua_State *L) {
    checkNumArgs(L, 3, "hkVector4:subMul4");
    hkVector4f &c = hkVector4_check(L, 3);
    hkVector4f &b = hkVector4_check(L, 2);
    hkVector4_check(L, 1).subMul(*reinterpret_cast<const hkSimdFloat32 *>(&b), c);
    return 0;
}

int hkbLuaBase::hkQsTransform_isOk(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 1, "hkQsTransform:isOk");
    bool_push(apLua_State, hkQsTransform_check(apLua_State, 1).isOk(0.001f));
    return 1;
}

int hkbLuaBase::hkQuaternion_getReal(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 1, "hkQuaternion:getReal");
    hkReal_push(apLua_State, hkQuaternion_check(apLua_State, 1).m_vec.m_quad.m128_f32[3]);
    return 1;
}

int hkbLuaBase::hkQsTransform_isApproximatelyEqual(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 3, "hkQsTransform:isApproximatelyEqual");
    float fHkReal_check = hkReal_check(apLua_State, 3);
    hkQsTransformf &kHkQsTransform_check = hkQsTransform_check(apLua_State, 2);
    bool_push(apLua_State, hkQsTransform_check(apLua_State, 1).isApproximatelyEqual(kHkQsTransform_check, fHkReal_check));
    return 1;
}

int hkbLuaBase::hkQuaternion_getAngle(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 1, "hkQuaternion:getAngle");
    hkReal_push(apLua_State, hkQuaternion_check(apLua_State, 1).getAngleSr());
    return 1;
}

int hkbLuaBase::int_check(hkbInternal::lua_State *apLua_State, int aiValue) {
    return hkbInternal::luaL_checkinteger(apLua_State, aiValue);
}

int hkbLuaBase::hkQuaternion_isOk(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 1, "hkQuaternion:isOk");
    bool_push(apLua_State, hkQuaternion_check(apLua_State, 1).isOk(0.001f) != 0);
    return 1;
}

float hkbLuaBase::hkReal_check(hkbInternal::lua_State *apLua_State, int aiValue) {
    return hkbInternal::luaL_checknumber(apLua_State, aiValue);
}

void hkbLuaBase::int_push(hkbInternal::lua_State *apLua_State, int aiValue) {
    hkbInternal::lua_pushinteger(apLua_State, aiValue);
}

void hkbLuaBase::hkReal_push(hkbInternal::lua_State *apLua_State, float afValue) {
    hkbInternal::lua_pushnumber(apLua_State, afValue);
}

bool hkbLuaBase::bool_check(hkbInternal::lua_State *apLua_State, int aiValue) {
    return hkbInternal::lua_toboolean(apLua_State, aiValue) != 0;
}

bool hkbLuaBase::int_isType(hkbInternal::lua_State *apLua_State, int aiValue) {
    return hkbInternal::lua_isnumber(apLua_State, aiValue) != 0;
}

int hkbLuaBase::hkVector4_setRotatedDir(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 3, "hkVector4:setRotatedDir");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 3);
    hkQuaternionf &kHkQuaternion_check = hkQuaternion_check(apLua_State, 2);
    hkVector4_check(apLua_State, 1).setRotatedDir(kHkQuaternion_check, kHkVector4_check);
    return 0;
}

int hkbLuaBase::hkVector4_setRotatedInverseDir(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 3, "hkVector4:setRotatedInverseDir");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 3);
    hkQuaternionf &kHkQuaternion_check = hkQuaternion_check(apLua_State, 2);
    hkVector4_check(apLua_State, 1).setRotatedInverseDir(kHkQuaternion_check, kHkVector4_check);
    return 0;
}

int hkbLuaBase::hkVector4_setTransformedPos(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 3, "hkVector4:setTransformedPos");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 3);
    hkQsTransformf &kHkQsTransform_check = hkQsTransform_check(apLua_State, 2);
    hkVector4_check(apLua_State, 1).setTransformedPos(kHkQsTransform_check, kHkVector4_check);
    return 0;
}

bool hkbLuaBase::hkReal_isType(hkbInternal::lua_State *apLua_State, int aiValue) {
    return hkbInternal::lua_isnumber(apLua_State, aiValue) != 0;
}

int hkbLuaBase::hkVector4_setTransformedInversePos(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 3, "hkVector4:setTransformedInversePos");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 3);
    hkQsTransformf &kHkQsTransform_check = hkQsTransform_check(apLua_State, 2);
    hkVector4_check(apLua_State, 1).setTransformedInversePos(kHkQsTransform_check, kHkVector4_check);
    return 0;
}

void hkbLuaBase::bool_push(hkbInternal::lua_State *apLua_State, bool abValue) {
    hkbInternal::lua_pushboolean(apLua_State, abValue);
}

void hkbLuaBase::int_open(hkbInternal::lua_State *apLua_State) {}

int hkbLuaBase::hkVector4_dot3fpu(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 2, "hkVector4:dot3fpu");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 2);
    hkVector4f &kHkVector4_check2 = hkVector4_check(apLua_State, 1);
    hkReal_push(apLua_State,
        kHkVector4_check2.m_quad.m128_f32[1] * kHkVector4_check.m_quad.m128_f32[1] + kHkVector4_check2.m_quad.m128_f32[0] * kHkVector4_check.m_quad.m128_f32[0] + kHkVector4_check2.m_quad.m128_f32[2] * kHkVector4_check.m_quad.m128_f32[2]);
    return 1;
}

int hkbLuaBase::hkVector4_setDot4(hkbInternal::lua_State *L) {
    checkNumArgs(L, 3, "hkVector4:setDot4");
    hkVector4_check(L, 1).setDot4(hkVector4_check(L, 2), hkVector4_check(L, 3));
    return 0;
}

void hkbLuaBase::hkReal_open(hkbInternal::lua_State *apLua_State) {}

hkBool hkbLuaBase::hkBool_check(hkbInternal::lua_State *apLua_State, int aiValue) {
    return hkBool(hkbInternal::lua_toboolean(apLua_State, aiValue) != 0);
}

void hkbLuaBase::hkBool_push(hkbInternal::lua_State *apLua_State, int aiValue) {
    hkbInternal::lua_pushboolean(apLua_State, aiValue != 0);
}

unsigned int hkbLuaBase::hkBool32_check(hkbInternal::lua_State *apLua_State, int aiValue) {
    return hkbInternal::lua_toboolean(apLua_State, aiValue) != 0 ? 1 : 0;
}

int hkbLuaBase::hkVector4_fastNormalize3(hkbInternal::lua_State *L) {
    checkNumArgs(L, 1, "hkVector4:fastNormalize3");
    hkVector4_check(L, 1).fastNormalize3();
    return 0;
}

int hkbLuaBase::hkVector4_fastNormalizeWithLength3(hkbInternal::lua_State *L) {
    checkNumArgs(L, 1, "hkVector4:fastNormalizeWithLength3");
    hkVector4f &vector = hkVector4_check(L, 1);
    hkSimdFloat32 length = vector.fastNormalizeWithLength3();
    hkReal_push(L, length.getReal());
    return 1;
}

void hkbLuaBase::hkBool32_push(hkbInternal::lua_State *apLua_State, int aiValue) {
    hkbInternal::lua_pushboolean(apLua_State, aiValue != 0);
}

void *hkbLuaBase::initLua() {
    hkbInternal::lua_State *result = convertToLuaState(openLua());
    if (result) {
        openLuaStdLibs(result);
        openLuaBase(result);
        openLuaBehaviorBase(result);
        openLuaCharacterBase(result);
        openLuaModifierBase(result);
        openLuaUtilsBase(result);
        hkbLuaUser::openLuaUser(result);
    }
    return result;
}

int hkbLuaBase::hkVector4_setXYZ0(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "hkVector4:setXYZ0");
    hkVector4f &v = hkVector4_check(L, 2);
    hkVector4f &rVector4f = hkVector4_check(L, 1);
    rVector4f.setXYZ_0(v);
    return 0;
}

int hkbLuaBase::hkVector4_setReciprocal3(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "hkVector4:setReciprocal3");
    hkVector4f &v = hkVector4_check(L, 2);
    hkVector4f &rVector4f = hkVector4_check(L, 1);
    rVector4f.setReciprocal(v);
    rVector4f.setW(*reinterpret_cast<const hkSimdFloat32 *>(&g_vectorfConstants[3]));
    return 0;
}

void hkbLuaBase::hkBool_open(hkbInternal::lua_State *apLua_State) {}

int hkbLuaBase::hkVector4_setSqrtInverse4(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "hkVector4:setSqrtInverse4");
    hkVector4_check(L, 1).setSqrtInverse4(hkVector4_check(L, 2));
    return 0;
}

void hkbLuaBase::closeLua(void *apBuffer) {
    hkbInternal::lua_State *pConvertToLuaState = convertToLuaState(apBuffer);
    closeLuaDebugger(pConvertToLuaState);
    hkbInternal::lua_close(pConvertToLuaState);
}

void hkbLuaBase::openLuaStdLibs(hkbInternal::lua_State *apLua_State) {
    hkbInternal::luaL_openlibs(apLua_State);
}

hkQuaternionf &hkbLuaBase::hkQuaternion_check(hkbInternal::lua_State *object, int typeIndex) {
    void **slot = static_cast<void **>(hkbInternal::luaL_checkudata(object, typeIndex, "Havok.hkQuaternion"));
    hkbInternal::luaL_argcheck(object, slot != 0, typeIndex, "'hkQuaternion' expected");
    return *static_cast<hkQuaternionf *>(*slot);
}

void hkbLuaBase::openLuaBase(hkbInternal::lua_State *apLua_State) {
    hkVector4_open(apLua_State);
    hkQuaternion_open(apLua_State);
    hkQsTransform_open(apLua_State);
    registerFunction(apLua_State, "dofile", hklua_dofile);
}

void hkbLuaBase::openLuaBehaviorBase(hkbInternal::lua_State *apLua_State) {
    registerFunction(apLua_State, "hkbGetVariable", hklua_hkbGetVariable);
    registerFunction(apLua_State, "hkbSetVariable", hklua_hkbSetVariable);
    registerFunction(apLua_State, "hkbGetTimestep", hklua_hkbGetTimestep);
}

bool hkbLuaBase::hkQuaternion_isType(hkbInternal::lua_State *apLua_State, int aiValue) {
    return isUserData(apLua_State, aiValue, "Havok.hkQuaternion");
}

int hkbLuaBase::hkQuaternion___gc(hkbInternal::lua_State *apLua_State) {
    hkQuaternionf &kHkQuaternion_check = hkQuaternion_check(apLua_State, 1);
    delete &kHkQuaternion_check;
    return 0;
}

int hkbLuaBase::hkQuaternion___tostring(hkbInternal::lua_State *apLua_State) {
    hkQuaternionf &kHkQuaternion_check = hkQuaternion_check(apLua_State, 1);
    hkbInternal::lua_pushfstring(apLua_State, "%f %f %f %f", kHkQuaternion_check.m_vec.m_quad.m128_f32[0],
        kHkQuaternion_check.m_vec.m_quad.m128_f32[1], kHkQuaternion_check.m_vec.m_quad.m128_f32[2],
        kHkQuaternion_check.m_vec.m_quad.m128_f32[3]);
    return 1;
}

hkQsTransformf &hkbLuaBase::hkQsTransform_check(hkbInternal::lua_State *object, int typeIndex) {
    void **slot = static_cast<void **>(hkbInternal::luaL_checkudata(object, typeIndex, "Havok.hkQsTransform"));
    hkbInternal::luaL_argcheck(object, slot != 0, typeIndex, "'hkQsTransform' expected");
    return *static_cast<hkQsTransformf *>(*slot);
}

int hkbLuaBase::hkQuaternion___index(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 2, "[]");
    hkQuaternionf &kHkQuaternion_check = hkQuaternion_check(apLua_State, 1);
    if (hkbInternal::lua_isnumber(apLua_State, 2) != 0) {
        int iLua_tointeger = hkbInternal::lua_tointeger(apLua_State, 2);
        hklua_error(apLua_State, iLua_tointeger >= 0 && iLua_tointeger <= 3, "Requested index between 0 and 3 expected.  Got %d",
            iLua_tointeger);
        hkReal_push(apLua_State, kHkQuaternion_check.m_vec.m_quad.m128_f32[iLua_tointeger]);
    } else {
        hkbInternal::lua_getmetatable(apLua_State, 1);
        hkbInternal::lua_replace(apLua_State, 1);
        hkbInternal::lua_gettable(apLua_State, 1);
        hkbInternal::lua_replace(apLua_State, 1);
    }
    return 1;
}

bool hkbLuaBase::hkQsTransform_isType(hkbInternal::lua_State *apLua_State, int aiValue) {
    return isUserData(apLua_State, aiValue, "Havok.hkQsTransform");
}

int hkbLuaBase::hkQsTransform___gc(hkbInternal::lua_State *apLua_State) {
    hkQsTransformf &kHkQsTransform_check = hkQsTransform_check(apLua_State, 1);
    delete &kHkQsTransform_check;
    return 0;
}

int hkbLuaBase::hkQsTransform___tostring(hkbInternal::lua_State *L) {
    hkQsTransformf &t = hkQsTransform_check(L, 1);
    hkbInternal::lua_pushfstring(L, "Translation: %f %f %f  Rotation: %f %f %f %f  Scale: %f %f %f", t.m_translation(0),
        t.m_translation(1), t.m_translation(2), t.m_rotation.m_vec(0), t.m_rotation.m_vec(1), t.m_rotation.m_vec(2),
        t.m_rotation.m_vec(3), t.m_scale(0), t.m_scale(1), t.m_scale(2));
    return 1;
}

int hkbLuaBase::hkQuaternion___mul(hkbInternal::lua_State *L) {
    hkQuaternionf &right = hkQuaternion_check(L, 2);
    hkQuaternionf &left = hkQuaternion_check(L, 1);
    hkQuaternionf kQuaternionf;
    kQuaternionf.setMul(left, right);
    hkQuaternion_push(L, kQuaternionf);
    return 1;
}

bool hkbLuaBase::hkVector4_isType(hkbInternal::lua_State *apLua_State, int aiValue) {
    return isUserData(apLua_State, aiValue, "Havok.hkVector4");
}

int hkbLuaBase::hkVector4___gc(hkbInternal::lua_State *apLua_State) {
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 1);
    delete &kHkVector4_check;
    return 0;
}

void hkbLuaBase::openLuaCharacterBase(hkbInternal::lua_State *apLua_State) {
    registerFunction(apLua_State, "hkbGetNumBones", hklua_hkbGetNumBones);
    registerFunction(apLua_State, "hkbGetBoneName", hklua_hkbGetBoneName);
    registerFunction(apLua_State, "hkbGetBoneIndex", hklua_hkbGetBoneIndex);
    registerFunction(apLua_State, "hkbGetBoneParent", hklua_hkbGetBoneParent);
    registerFunction(apLua_State, "hkbGetOldBoneLocalSpace", hklua_hkbGetOldBoneLocalSpace);
    registerFunction(apLua_State, "hkbGetOldBoneModelSpace", hklua_hkbGetOldBoneModelSpace);
    registerFunction(apLua_State, "hkbGetOldWorldFromModel", hklua_hkbGetOldWorldFromModel);
    registerFunction(apLua_State, "hkbGetCharacterControllerVelocity", hklua_hkbGetCharacterControllerVelocity);
    registerFunction(apLua_State, "hkbGetCharacterControllerIsSupported", hklua_hkbGetCharacterControllerIsSupported);
    registerFunction(apLua_State, "hkbGetCharacterControllerSupportingNormal", hklua_hkbGetCharacterControllerSupportingNormal);
    registerFunction(apLua_State, "hkbAssignPlaneDockingTarget", hklua_hkbAssignPlaneDockingTarget);
    registerFunction(apLua_State, "hkbAssignLineDockingTarget", hklua_hkbAssignLineDockingTarget);
    registerFunction(apLua_State, "hkbAssignNullDockingTarget", hklua_hkbAssignNullDockingTarget);
    registerFunction(apLua_State, "hkbLoadAnimationAssets", hklua_hkbLoadAnimationAssets);
    registerFunction(apLua_State, "hkbUnloadAnimationAssets", hklua_hkbUnloadAnimationAssets);
    registerFunction(apLua_State, "hkbGetUpAxis", hklua_hkbGetUpAxis);
}

int hkbLuaBase::hkVector4___tostring(hkbInternal::lua_State *apLua_State) {
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 1);
    hkbInternal::lua_pushfstring(apLua_State, "%f %f %f %f", kHkVector4_check.m_quad.m128_f32[0], kHkVector4_check.m_quad.m128_f32[1],
        kHkVector4_check.m_quad.m128_f32[2], kHkVector4_check.m_quad.m128_f32[3]);
    return 1;
}

int hkbLuaBase::hkVector4___index(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 2, "[]");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 1);
    if (hkbInternal::lua_isnumber(apLua_State, 2) != 0) {
        int iLua_tointeger = hkbInternal::lua_tointeger(apLua_State, 2);
        hklua_error(apLua_State, iLua_tointeger >= 0 && iLua_tointeger <= 3, "Requested index between 0 and 3 expected.  Got %d",
            iLua_tointeger);
        hkReal_push(apLua_State, kHkVector4_check.m_quad.m128_f32[iLua_tointeger]);
    } else {
        hkbInternal::lua_getmetatable(apLua_State, 1);
        hkbInternal::lua_replace(apLua_State, 1);
        hkbInternal::lua_gettable(apLua_State, 1);
        hkbInternal::lua_replace(apLua_State, 1);
    }
    return 1;
}

int hkbLuaBase::hkQsTransform___pow(hkbInternal::lua_State *L) {
    hkQsTransformf &transform = hkQsTransform_check(L, 1);
    float exponent = hkReal_check(L, 2);
    hklua_error(L, exponent == -1.0f, "QsTransform power operator can currently only handle the power -1.  Found %f instead.", exponent);
    hkQsTransformf kQsTransformf;
    kQsTransformf.setInverse(transform);
    hkQsTransform_push(L, kQsTransformf);
    return 1;
}

int hkbLuaBase::hkQuaternion___pow(hkbInternal::lua_State *L) {
    hkQuaternionf &rQuaternionf = hkQuaternion_check(L, 1);
    float power = hkReal_check(L, 2);
    hklua_error(L, power == -1.0f, "Quaternion power operator can currently only handle the power -1.  Found %f instead.", power);
    hkQuaternionf kQuaternionf;
    kQuaternionf.setInverse(rQuaternionf);
    hkQuaternion_push(L, kQuaternionf);
    return 1;
}

int hkbLuaBase::hkVector4___newindex(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 3, "[]");
    hkVector4f &kHkVector4_check = hkVector4_check(apLua_State, 1);
    int iLuaL_checkinteger = hkbInternal::luaL_checkinteger(apLua_State, 2);
    hklua_error(apLua_State, iLuaL_checkinteger >= 0 && iLuaL_checkinteger <= 3, "Requested index between 0 and 3 expected.  Got %d",
        iLuaL_checkinteger);
    kHkVector4_check.m_quad.m128_f32[iLuaL_checkinteger] = hkReal_check(apLua_State, 3);
    return 0;
}

int hkbLuaBase::hkQsTransform_open(hkbInternal::lua_State *apLua_State) {
    hkbInternal::luaL_newmetatable(apLua_State, "Havok.hkQsTransform");
    hkbInternal::lua_pushstring(apLua_State, "__index");
    hkbInternal::lua_pushvalue(apLua_State, -2);
    hkbInternal::lua_settable(apLua_State, -3);
    hkbInternal::luaL_register(apLua_State, 0, &hkQsTransform_lib_members[0]);
    hkbInternal::luaL_register(apLua_State, "hkQsTransform", &hkQsTransform_lib_functions[0]);
    return 1;
}

int hkbLuaBase::hkQuaternion_open(hkbInternal::lua_State *apLua_State) {
    hkbInternal::luaL_newmetatable(apLua_State, "Havok.hkQuaternion");
    hkbInternal::lua_pushstring(apLua_State, "__index");
    hkbInternal::lua_pushvalue(apLua_State, -2);
    hkbInternal::lua_settable(apLua_State, -3);
    hkbInternal::luaL_register(apLua_State, 0, &hkQuaternion_lib_members[0]);
    hkbInternal::luaL_register(apLua_State, "hkQuaternion", &hkQuaternion_lib_functions[0]);
    return 1;
}

int hkbLuaBase::hkVector4_open(hkbInternal::lua_State *apLua_State) {
    hkbInternal::luaL_newmetatable(apLua_State, "Havok.hkVector4");
    hkbInternal::luaL_register(apLua_State, 0, &hkVector4_lib_members[0]);
    hkbInternal::luaL_register(apLua_State, "hkVector4", &hkVector4_lib_functions[0]);
    return 1;
}

void hkbLuaBase::changeLuaPath(hkbInternal::lua_State *apLua_State, const char *apString) {
    if (apString) {
        hkbInternal::lua_pushstring(apLua_State, apString);
        hklua_setglobal(apLua_State, "havok_lua_path");
    }
}

void hkbLuaBase::registerFunction(hkbInternal::lua_State *apLua_State, const char *apString, int (*apValue)(hkbInternal::lua_State *)) {
    hkbInternal::hks_pushnamedcclosure(apLua_State, apValue, 0, apString, 0);
    hklua_setglobal(apLua_State, apString);
}

void hkbLuaBase::hklua_setglobal(hkbInternal::lua_State *apLua_State, const char *apString) {
    hkbInternal::lua_setfield(apLua_State, -10002, apString);
}

int hkbLuaBase::unloadScript(const hkbLuaBase::LuaOptions *apLuaOptions) {
    if (apLuaOptions && apLuaOptions->m_refId != -1 && apLuaOptions->isValid())
        hkbInternal::luaL_unref(apLuaOptions->getLuaState(), -10000, apLuaOptions->m_refId);
    return -1;
}

void hkbLuaBase::checkNumArgs(hkbInternal::lua_State *apLua_State, int aiValue, const char *apString) {
    int iLua_gettop = hkbInternal::lua_gettop(apLua_State);
    if (iLua_gettop != aiValue)
        hkbInternal::luaL_error(apLua_State, "Error: %s expected %d arguments, found %d.", apString, aiValue, iLua_gettop);
}

int hkbLuaBase::checkNumArgs(hkbInternal::lua_State *apLua_State, int aiValue, int aiValue2, const char *apString) {
    int iLua_gettop = hkbInternal::lua_gettop(apLua_State);
    if (iLua_gettop >= aiValue && iLua_gettop <= aiValue2)
        return iLua_gettop;
    hkbInternal::luaL_error(apLua_State, "Error: %s expected between %d to %d arguments, found %d.", apString, aiValue, aiValue2,
        iLua_gettop);
    return -1;
}

bool hkbLuaBase::isUserData(hkbInternal::lua_State *apLua_State, int aiValue, const char *apString) {
    if (hkbInternal::lua_touserdata(apLua_State, aiValue) && hkbInternal::lua_getmetatable(apLua_State, aiValue) != 0) {
        hkbInternal::lua_getfield(apLua_State, -10000, apString);
        if (hkbInternal::lua_rawequal(apLua_State, -1, -2) != 0) {
            hkbInternal::lua_pop(apLua_State, 2);
            return true;
        }
        return false;
    }
    return false;
}

int hkbLuaBase::hklua_hkbGetTimestep(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 0, "getTimestep");
    hkbInternal::lua_pushnumber(apLua_State, accessTimestep(apLua_State, getOptions(apLua_State)));
    return 1;
}

const hkbLuaBase::LuaOptions *hkbLuaBase::getOptions(hkbInternal::lua_State *apLua_State) {
    hkbInternal::lua_getglobal(apLua_State, "hkbSelf");
    hklua_error(apLua_State, hkbInternal::lua_isnil(apLua_State, 1) == 0, "The Behavior Context is not available from this callback.");
    const void *pLua_topointer = hkbInternal::lua_topointer(apLua_State, -1);
    hkbInternal::lua_pop(apLua_State, 1);
    return static_cast<const hkbLuaBase::LuaOptions *>(pLua_topointer);
}

float hkbLuaBase::accessTimestep(hkbInternal::lua_State *apLua_State, const hkbLuaBase::LuaOptions *apLuaOptions) {
    float fTimestep = apLuaOptions->m_timestep;
    hklua_error(apLua_State, fTimestep >= 0.0f, "The Timestep is not available from this callback.");
    return fTimestep;
}

const hkbContext *hkbLuaBase::accessContext(hkbInternal::lua_State *apLua_State, const hkbLuaBase::LuaOptions *apLuaOptions) {
    const hkbContext *pContext = apLuaOptions->m_context;
    hklua_error(apLua_State, pContext != 0, "The Behavior Context is not available from this callback.");
    return pContext;
}

const hkbBehaviorGraph *hkbLuaBase::accessBehavior(hkbInternal::lua_State *apLua_State, const hkbContext *apHkbContext) {
    hkbBehaviorGraph *pBehavior = apHkbContext->m_behavior;
    hklua_error(apLua_State, pBehavior != 0, "The Behavior is not available from this callback.");
    return pBehavior;
}

const hkbCharacter *hkbLuaBase::accessCharacter(hkbInternal::lua_State *apLua_State, const hkbContext *apHkbContext) {
    hkbCharacter *pCharacter = apHkbContext->m_character;
    hklua_error(apLua_State, pCharacter != 0, "The Character is not available from this callback.");
    return pCharacter;
}

const hkbCharacter *hkbLuaBase::accessCharacter(hkbInternal::lua_State *apLua_State, const hkbLuaBase::LuaOptions *apLuaOptions) {
    return accessCharacter(apLua_State, accessContext(apLua_State, apLuaOptions));
}

const hkaSkeleton *hkbLuaBase::accessSkeleton(hkbInternal::lua_State *apLua_State, const hkbCharacter *apHkbCharacter) {
    const hkaSkeleton *pAnimationSkeleton = apHkbCharacter->getSetup()->m_animationSkeleton;
    hklua_error(apLua_State, pAnimationSkeleton != 0, "The Character skeleton is not available from this callback.");
    return pAnimationSkeleton;
}

const hkaSkeleton *hkbLuaBase::accessSkeleton(hkbInternal::lua_State *apLua_State, const hkbLuaBase::LuaOptions *apLuaOptions) {
    return accessSkeleton(apLua_State, accessCharacter(apLua_State, accessContext(apLua_State, apLuaOptions)));
}

hkbSpatialQueryInterface *hkbLuaBase::accessQueryInterface(hkbInternal::lua_State *apLua_State,
                                                           const hkbLuaBase::LuaOptions *apLuaOptions) {
    hkbSpatialQueryInterface *pQueryInterface = apLuaOptions->m_queryInterface;
    hklua_error(apLua_State, pQueryInterface != 0, "The Spatial Query Interface is not available from this callback.");
    return pQueryInterface;
}

const hkbEvent *hkbLuaBase::accessHandleEvent(hkbInternal::lua_State *apLua_State, const hkbLuaBase::LuaOptions *apLuaOptions) {
    hklua_error(apLua_State, apLuaOptions->m_event != 0, "The hkbEvent is not available from this callback.");
    return apLuaOptions->m_event;
}

hkbGeneratorOutput *hkbLuaBase::accessGeneratorOutput(hkbInternal::lua_State *apLua_State, const hkbLuaBase::LuaOptions *apLuaOptions) {
    hklua_error(apLua_State, isGenerating(apLuaOptions), "The Generator Output is not available from this callback.");
    return apLuaOptions->m_output;
}

bool hkbLuaBase::isGenerating(const hkbLuaBase::LuaOptions *apLuaOptions) {
    return apLuaOptions->m_output != 0;
}

int hkbLuaBase::hklua_hkbGetNumBones(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 0, "getNumBones");
    hkbInternal::lua_pushinteger(apLua_State, accessSkeleton(apLua_State, getOptions(apLua_State))->m_bones.getSize());
    return 1;
}

int hkbLuaBase::hklua_hkbGetUpAxis(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 0, "getUpAxis");
    hkVector4_push(apLua_State, accessCharacter(apLua_State, getOptions(apLua_State))->getWorld()->getUp());
    return 1;
}

int hkbLuaBase::hklua_hkbGetCharacterControllerIsSupported(hkbInternal::lua_State *apLua_State) {
    const hkbCharacter *pAccessCharacter = accessCharacter(apLua_State, getOptions(apLua_State));
    if (pAccessCharacter->getCharacterControllerDriver())
        hkBool_push(apLua_State, pAccessCharacter->getCharacterControllerDriver()->isSupported());
    else
        hkBool_push(apLua_State, 1);
    return 1;
}

int hkbLuaBase::hklua_hkbGetBoneModelSpace(hkbInternal::lua_State *L) {
    checkNumArgs(L, 1, "getBoneModelSpace");
    const LuaOptions *options = getOptions(L);
    hkbGeneratorOutput *output = accessGeneratorOutput(L, options);
    const hkaSkeleton *skeleton = accessSkeleton(L, options);
    int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
    hkQsTransformf *localPose = getLocalPose(L, output);
    hklua_error(L, localPose != 0, "Local pose is not available.");
    hkQsTransformf boneMS;
    getBoneModelSpaceInternal(boneIndex, skeleton, localPose, boneMS);
    hkQsTransform_push(L, boneMS);
    return 1;
}

int hkbLuaBase::hklua_hkbSetBoneModelSpace(hkbInternal::lua_State *L) {
    checkNumArgs(L, 2, "setBoneModelSpace");
    const LuaOptions *options = getOptions(L);
    hkbGeneratorOutput *output = accessGeneratorOutput(L, options);
    const hkaSkeleton *skeleton = accessSkeleton(L, options);
    int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
    hkQsTransformf &boneMS = hkQsTransform_check(L, 2);
    hkQsTransformf *pose = getLocalPose(L, output);
    hkQsTransformf parentMS;
    getBoneModelSpaceInternal(skeleton->m_parentIndices[boneIndex], skeleton, pose, parentMS);
    hkQsTransformf boneLocal;
    boneLocal.setMulInverseMul(parentMS, boneMS);
    pose[boneIndex] = boneLocal;
    return 0;
}

int hkbLuaBase::hklua_hkbAssignNullDockingTarget(hkbInternal::lua_State *apLua_State) {
    const hkbCharacter *pAccessCharacter = accessCharacter(apLua_State, accessContext(apLua_State, getOptions(apLua_State)));
    hklua_error(apLua_State, pAccessCharacter->getDockingDriver() != 0,
        "Cannot set the docking target of a character that doesn't support a character controller.");
    hkbDockingDriver *pDockingDriver = pAccessCharacter->getDockingDriver();
    pDockingDriver->m_dockingTarget = 0;
    return 0;
}

int hkbLuaBase::hklua_hkbIsNodeActive(hkbInternal::lua_State *apLua_State) {
    hkbInternal::lua_pushboolean(apLua_State, hkbBehaviorQueryUtils::isNodeActive(accessBehavior(apLua_State, accessContext(apLua_State,
        getOptions(apLua_State))), hkbInternal::luaL_checklstring(apLua_State, 1, 0)));
    return 1;
}

int hkbLuaBase::hklua_hkbIsBoneValid(hkbInternal::lua_State *apLua_State) {
    checkNumArgs(apLua_State, 1, "isBoneValid");
    const hkbLuaBase::LuaOptions *pOptions = getOptions(apLua_State);
    hkbInternal::lua_pushboolean(apLua_State, checkBoneIndexInternal(apLua_State, 1, accessSkeleton(apLua_State, pOptions), false,
        accessGeneratorOutput(apLua_State, pOptions)) != -1);
    return 1;
}

void hkbLuaBase::getBoneModelSpaceInternal(int bone, const hkaSkeleton *skeleton, const hkQsTransformf *poseLocal,
    hkQsTransformf &boneMSOut) {
    boneMSOut.setIdentity();
    if (!poseLocal || bone < 0)
        return;
    for (int index = bone; index >= 0; index = skeleton->m_parentIndices[index])
        boneMSOut.setMul(poseLocal[index], boneMSOut);
}

int hkbLuaBase::luaGarbageCollect(hkbInternal::lua_State *apLua_State, int aiValue, int aiValue2) {
    return hkbInternal::lua_gc(apLua_State, aiValue, aiValue2);
}

void hkbLuaBase::openLuaModifierBase(hkbInternal::lua_State *apLua_State) {
    registerFunction(apLua_State, "hkbGetHandleEventName", hklua_hkbGetHandleEventName);
    registerFunction(apLua_State, "hkbFireEvent", hklua_hkbFireEvent);
    registerFunction(apLua_State, "hkbIsNodeActive", hklua_hkbIsNodeActive);
    registerFunction(apLua_State, "hkbIsBoneValid", hklua_hkbIsBoneValid);
    registerFunction(apLua_State, "hkbGetWorldFromModel", hklua_hkbGetWorldFromModel);
    registerFunction(apLua_State, "hkbSetWorldFromModel", hklua_hkbSetWorldFromModel);
    registerFunction(apLua_State, "hkbGetBoneLocalSpace", hklua_hkbGetBoneLocalSpace);
    registerFunction(apLua_State, "hkbSetBoneLocalSpace", hklua_hkbSetBoneLocalSpace);
    registerFunction(apLua_State, "hkbGetBoneModelSpace", hklua_hkbGetBoneModelSpace);
    registerFunction(apLua_State, "hkbSetBoneModelSpace", hklua_hkbSetBoneModelSpace);
}

bool hkbLuaBase::isLuaAvailable() {
    return true;
}

bool hkbLuaBase::LuaOptions::isValid() const {
    return m_script && m_context && m_context->m_character && m_context->m_character->getLuaState();
}

hkbInternal::lua_State *hkbLuaBase::LuaOptions::getLuaState() const {
    return static_cast<hkbInternal::lua_State *>(m_context->m_character->getLuaState());
}

hkbLuaBase::LuaOptions::LuaOptions() : m_context(0), m_output(0), m_event(0), m_queryInterface(0), m_timestep(-1.0f), m_refId(-1),
                                   m_internalData(0) {}

hkbLuaBase::LuaBufferWriter::LuaBufferWriter(hkArray<char, hkContainerHeapAllocator> *apArray) : m_bytecode(apArray) {}
